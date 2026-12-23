#!/usr/bin/env python3
"""Screen-space geometry of selected draws in one frame of a capture: vertex positions in pixels and texture
coordinates, rebuilt from the vertex / index buffer contents in the trace (LockRect / Lock + memcpy blobs) and the
transforms set for each draw.

    python tools/render_oracle/verts.py <view> <side> [--frame -1] [--tex SUBSTR] [--rt SUBSTR] [--last N]
                                       [--calls A-B] [--quads] [--max-verts N]

<side>: original, ours, ours_dxvk. --tex selects draws with a bound texture whose label contains SUBSTR (labels as
diff.py prints them, e.g. "512x512 DXT5#6a7290c0"); --last N the frame's last N draws. Per draw: the screen bounding
box in pixels and, with --quads, each vertex (x, y in pixels; z; u, v). Pre-transformed (XYZRHW) vertices are pixels
already; otherwise world * view * projection and the viewport are applied (fixed function; under a vertex shader
the positions are given untransformed and marked so).
"""
import argparse
import os
import shutil
import struct
import subprocess
import sys
import tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import d3dtrace  # noqa: E402
from diff import TRACES, describe  # noqa: E402

FVF_BITS = {'D3DFVF_XYZ': 0x2, 'D3DFVF_XYZRHW': 0x4, 'D3DFVF_XYZB1': 0x6, 'D3DFVF_XYZB2': 0x8, 'D3DFVF_XYZB3': 0xa,
            'D3DFVF_XYZB4': 0xc, 'D3DFVF_XYZB5': 0xe, 'D3DFVF_XYZW': 0x4002, 'D3DFVF_NORMAL': 0x10,
            'D3DFVF_PSIZE': 0x20, 'D3DFVF_DIFFUSE': 0x40, 'D3DFVF_SPECULAR': 0x80}


def fvf_value(v):
    if isinstance(v, int):
        return v
    out = 0
    for part in str(v).split('|'):
        p = part.strip()
        if p in FVF_BITS:
            out |= FVF_BITS[p]
        elif p.startswith('D3DFVF_TEX') and p[10:].isdigit():
            out |= int(p[10:]) << 8
    return out


def fvf_layout(fvf):
    """[(name, offset, kind)] for an FVF (texture coordinates assumed 2D)."""
    off = 0
    out = []
    pos = fvf & 0x400e
    if pos == 0x4:
        out.append(('rhw', off, 'f4'))
        off += 16
    elif pos:
        out.append(('pos', off, 'f3'))
        off += 12
        off += {0x6: 4, 0x8: 8, 0xa: 12, 0xc: 16, 0xe: 20, 0x4002: 4}.get(pos, 0)
    if fvf & 0x10:
        off += 12
    if fvf & 0x20:
        off += 4
    if fvf & 0x40:
        out.append(('diffuse', off, 'c'))
        off += 4
    if fvf & 0x80:
        off += 4
    for t in range((fvf >> 8) & 0xf):
        out.append(('uv%d' % t, off, 'f2'))
        off += 8
    return out


def decl_layout(elements):
    kinds = {'D3DDECLTYPE_FLOAT1': 'f1', 'D3DDECLTYPE_FLOAT2': 'f2', 'D3DDECLTYPE_FLOAT3': 'f3',
             'D3DDECLTYPE_FLOAT4': 'f4', 'D3DDECLTYPE_D3DCOLOR': 'c'}
    out = []
    for e in elements or []:
        if not isinstance(e, dict) or e.get('Stream') != 0:
            continue
        k = kinds.get(e.get('Type'))
        if not k:
            continue
        u = str(e.get('Usage'))
        if u == 'D3DDECLUSAGE_POSITION' and not e.get('UsageIndex'):
            out.append(('pos', e['Offset'], k))
        elif u == 'D3DDECLUSAGE_POSITIONT':
            out.append(('rhw', e['Offset'], 'f4'))
        elif u == 'D3DDECLUSAGE_TEXCOORD':
            out.append(('uv%d' % (e.get('UsageIndex') or 0), e['Offset'], k))
        elif u == 'D3DDECLUSAGE_COLOR' and not e.get('UsageIndex'):
            out.append(('diffuse', e['Offset'], 'c'))
    return out


def read(buf, off, kind):
    n = {'f1': 1, 'f2': 2, 'f3': 3, 'f4': 4}.get(kind)
    if n:
        return struct.unpack_from('<%df' % n, buf, off) if off + 4 * n <= len(buf) else None
    return struct.unpack_from('<I', buf, off)[0] if off + 4 <= len(buf) else None


def mul(v, m):
    return [sum(v[i] * m[i][j] for i in range(4)) for j in range(4)]


def to_screen(p, d):
    w, v, pr = d.xf['D3DTS_WORLD'], d.xf['D3DTS_VIEW'], d.xf['D3DTS_PROJECTION']
    ident = [[1, 0, 0, 0], [0, 1, 0, 0], [0, 0, 1, 0], [0, 0, 0, 1]]
    c = mul(mul(mul([p[0], p[1], p[2], 1.0], w or ident), v or ident), pr or ident)
    if abs(c[3]) < 1e-12:
        return None
    x, y, z = c[0] / c[3], c[1] / c[3], c[2] / c[3]
    vx, vy, vw, vh = d.viewport or (0, 0, 0, 0)
    return ((x + 1) / 2 * vw + vx, (1 - y) / 2 * vh + vy, z)


def buffers_for(t, draws):
    """Replay Lock / memcpy for the vertex and index buffers the draws use: {draw no: (vb bytes, ib bytes)}."""
    allb = buffer_contents(t, draws)
    return {d.no: (allb[d.no].get(d.stream0[0], b'') if d.stream0 else b'',
                   allb[d.no].get(d.ibp, b'') if d.ibp else b'') for d in draws}


def buffer_contents(t, draws):
    """{draw no: {buffer pointer: bytes}} for every vertex stream and the index buffer of each draw, as they were
    when it ran (a buffer created again at the same address starts empty)."""
    want = set()
    for d in draws:
        for s in (d.streams or {}).values():
            if s and s[0]:
                want.add(s[0])
        if d.ibp:
            want.add(d.ibp)
    last = max(d.no for d in draws)
    locks = {}
    fills = []      # (call no, buffer pointer, offset); offset None: the buffer was (re)created
    for c in t.calls:
        if c.no > last:
            break
        n = c.name
        if n in ('IDirect3DDevice9::CreateVertexBuffer', 'IDirect3DDevice9::CreateIndexBuffer'):
            p = d3dtrace.ref(c.args.get('ppVertexBuffer') or c.args.get('ppIndexBuffer'))
            if p in want:
                fills.append((c.no, p, None))
        elif n in ('IDirect3DVertexBuffer9::Lock', 'IDirect3DIndexBuffer9::Lock') and c.args.get('this') in want:
            locks[d3dtrace.ref(c.args.get('ppbData'))] = (c.args['this'], c.args.get('OffsetToLock') or 0)
        elif n == 'memcpy' and locks:
            dest = c.args.get('dest')
            for base, (buf, off) in locks.items():
                if isinstance(dest, int) and base <= dest < base + (1 << 24):
                    fills.append((c.no, buf, off + dest - base))
                    break
        elif n in ('IDirect3DVertexBuffer9::Unlock', 'IDirect3DIndexBuffer9::Unlock'):
            locks = {k: v for k, v in locks.items() if v[0] != c.args.get('this')}
    tmp = tempfile.mkdtemp(prefix='render_oracle_vb_')
    data = {no: (buf, None, b'') for no, buf, off in fills if off is None}
    fills = [f for f in fills if f[2] is not None]
    try:
        nos = [f[0] for f in fills]
        for i in range(0, len(nos), 1500):
            subprocess.run([d3dtrace.APITRACE, 'dump', '--blobs', '--calls=' + ','.join(map(str, nos[i:i + 1500])),
                            '--color=never', t.path], cwd=tmp, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
        for no, buf, off in fills:
            f = os.path.join(tmp, 'blob_call%d.bin' % no)
            if os.path.exists(f):
                data[no] = (buf, off, open(f, 'rb').read())
    finally:
        shutil.rmtree(tmp, ignore_errors=True)
    contents = {}
    out = {}
    pending = sorted(data.items())
    k = 0
    for d in sorted(draws, key=lambda d: d.no):
        while k < len(pending) and pending[k][0] < d.no:
            _no, (buf, off, blob) = pending[k]
            k += 1
            if off is None:
                contents[buf] = bytearray()
                continue
            b = contents.setdefault(buf, bytearray())
            if len(b) < off + len(blob):
                b.extend(b'\0' * (off + len(blob) - len(b)))
            b[off:off + len(blob)] = blob
        ptrs = [s[0] for s in (d.streams or {}).values() if s and s[0]] + ([d.ibp] if d.ibp else [])
        out[d.no] = {p: bytes(contents.get(p, b'')) for p in ptrs}
    return out


def vertices(t, d, vb, ib):
    layout = fvf_layout(fvf_value(d.fvfraw)) if d.fvfraw else decl_layout(
        t.objects[d.declp].desc.get('elements') if d.declp in t.objects else None)
    _ptr, offset, stride = d.stream0 or (0, 0, 0)
    a = d.args
    if 'Indexed' in d.call:
        base = a.get('BaseVertexIndex', 0) or 0
        first, count = a.get('MinVertexIndex', 0) or 0, a.get('NumVertices', 0) or 0
        idx = range(base + first, base + first + count)
    else:
        start = a.get('StartVertex', 0) or 0
        pc = a.get('PrimitiveCount', 0) or 0
        n = {'D3DPT_TRIANGLELIST': 3 * pc, 'D3DPT_TRIANGLESTRIP': pc + 2, 'D3DPT_TRIANGLEFAN': pc + 2,
             'D3DPT_LINELIST': 2 * pc, 'D3DPT_LINESTRIP': pc + 1, 'D3DPT_POINTLIST': pc}.get(a.get('PrimitiveType'), 0)
        idx = range(start, start + n)
    out = []
    for i in idx:
        o = offset + i * stride
        rec = {}
        for name, off, kind in layout:
            rec[name] = read(vb, o + off, kind)
        if rec.get('rhw'):
            x, y, z, _w = rec['rhw']
            rec['screen'] = (x, y, z)
        elif rec.get('pos') and d.vs == 'FF':
            rec['screen'] = to_screen(rec['pos'], d)
        out.append(rec)
    return out


def main():
    p = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    p.add_argument('view')
    p.add_argument('side')
    p.add_argument('--frame', type=int, default=-1)
    p.add_argument('--tex')
    p.add_argument('--rt')
    p.add_argument('--last', type=int)
    p.add_argument('--calls')
    p.add_argument('--quads', action='store_true', help='print every vertex')
    p.add_argument('--max-verts', type=int, default=64)
    a = p.parse_args()
    t = d3dtrace.Trace.load(os.path.join(TRACES, a.view, a.side + '.trace'), blobs=bool(a.tex))
    f = a.frame if a.frame >= 0 else len(t.frames) + a.frame
    draws = t.frame_draws(f)
    if a.tex:
        draws = [d for d in draws if any(x and a.tex in x for x in d.textures)]
    if a.rt:
        draws = [d for d in draws if a.rt in (d.rt or '')]
    if a.calls:
        lo, hi = (int(x) for x in a.calls.split('-'))
        draws = [d for d in draws if lo <= d.no <= hi]
    if a.last:
        draws = draws[-a.last:]
    if not draws:
        sys.exit('no draws selected')
    bufs = buffers_for(t, draws)
    print('%s, frame %d: %d draws; viewport per draw; screen = pixels' % (a.side, f, len(draws)))
    for d in draws:
        vb, ib = bufs[d.no]
        vs = vertices(t, d, vb, ib)
        pts = [v['screen'] for v in vs if v.get('screen')]
        print(describe(d))
        if pts:
            xs, ys = [q[0] for q in pts], [q[1] for q in pts]
            print('  bbox x %.1f..%.1f  y %.1f..%.1f  (%.1f x %.1f)  vp %s' % (min(xs), max(xs), min(ys), max(ys),
                                                                          max(xs) - min(xs), max(ys) - min(ys),
                                                                          d.viewport))
        else:
            print('  (no screen positions: %s)' % ('vertex shader' if d.vs != 'FF' else 'no data'))
        if a.quads:
            for v in vs[:a.max_verts]:
                s = v.get('screen')
                uv = v.get('uv0')
                print('    %s  uv %s  col %s' % ('(%.2f, %.2f, %.4f)' % s if s else v.get('pos'),
                                               '(%.4f, %.4f)' % uv if uv else '-',
                                               '%08x' % v['diffuse'] if v.get('diffuse') is not None else '-'))


if __name__ == '__main__':
    main()
