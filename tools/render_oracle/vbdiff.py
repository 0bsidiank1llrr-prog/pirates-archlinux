#!/usr/bin/env python3
"""Vertex and index data of matched draws, original against ours: the bytes each draw reads from every vertex stream
(its vertex range) and from the index buffer (its index range), rebuilt from the traces' Lock + memcpy blobs.

    python tools/render_oracle/vbdiff.py <view> [--ours ours_dxvk] [--tex SUBSTR] [--vfmt SUBSTR] [--shader SUBSTR]
                                               [--max N] [--show K]

Draws are paired as diff.py pairs them. Per pair and stream: "same" or the number of differing vertices and, with
--show K, the first K differing vertices side by side (decoded as floats / bytes per the declaration or FVF where
known, else hex). Static meshes (terrain cells, foliage, characters' rest data) should be byte-identical; dynamic
ones (water, particles, HUD text, anything rebuilt per frame from the camera) legitimately differ with the camera.
"""
import argparse
import collections
import os
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import d3dtrace  # noqa: E402
import diff  # noqa: E402
import verts  # noqa: E402


def stream_elements(t, d):
    """{stream: [(name, offset, kind)]} from the draw's declaration, or stream 0 from its FVF."""
    if d.fvfraw:
        return {0: verts.fvf_layout(verts.fvf_value(d.fvfraw))}
    r = t.objects.get(d.declp)
    out = collections.defaultdict(list)
    kinds = {'D3DDECLTYPE_FLOAT1': 'f1', 'D3DDECLTYPE_FLOAT2': 'f2', 'D3DDECLTYPE_FLOAT3': 'f3',
             'D3DDECLTYPE_FLOAT4': 'f4', 'D3DDECLTYPE_D3DCOLOR': 'c', 'D3DDECLTYPE_UBYTE4': 'u4',
             'D3DDECLTYPE_SHORT2': 's2', 'D3DDECLTYPE_SHORT4': 's4'}
    for e in (r.desc.get('elements') if r else None) or []:
        if isinstance(e, dict) and e.get('Stream') != 255:
            name = '%s%s' % (str(e.get('Usage')).replace('D3DDECLUSAGE_', '').lower(), e.get('UsageIndex') or '')
            out[e['Stream']].append((name, e['Offset'], kinds.get(e.get('Type'), 'x4')))
    return out


def decode(buf, layout):
    out = []
    for name, off, kind in layout:
        try:
            if kind[0] == 'f':
                v = struct.unpack_from('<%df' % int(kind[1]), buf, off)
                out.append('%s=(%s)' % (name, ','.join('%.4g' % x for x in v)))
            elif kind in ('u4', 'c'):
                out.append('%s=%s' % (name, buf[off:off + 4].hex()))
            elif kind[0] == 's':
                v = struct.unpack_from('<%dh' % int(kind[1]), buf, off)
                out.append('%s=%s' % (name, v))
            else:
                out.append('%s=%s' % (name, buf[off:off + 4].hex()))
        except struct.error:
            out.append('%s=?' % name)
    return ' '.join(out)


def vertex_range(d):
    a = d.args
    if 'Indexed' in d.call:
        base = a.get('BaseVertexIndex', 0) or 0
        return base + (a.get('MinVertexIndex', 0) or 0), a.get('NumVertices', 0) or 0
    pc = a.get('PrimitiveCount', 0) or 0
    n = {'D3DPT_TRIANGLELIST': 3 * pc, 'D3DPT_TRIANGLESTRIP': pc + 2, 'D3DPT_TRIANGLEFAN': pc + 2,
         'D3DPT_LINELIST': 2 * pc, 'D3DPT_LINESTRIP': pc + 1, 'D3DPT_POINTLIST': pc}.get(a.get('PrimitiveType'), 0)
    return a.get('StartVertex', 0) or 0, n


def index_bytes(t, d, data):
    if 'Indexed' not in d.call or not d.ibp:
        return None
    ib = t.objects.get(d.ibp)
    size = 4 if ib and 'INDEX32' in str(ib.desc.get('Format')) else 2
    pt, pc = d.args.get('PrimitiveType'), d.args.get('primCount', 0) or 0
    n = {'D3DPT_TRIANGLELIST': 3 * pc, 'D3DPT_TRIANGLESTRIP': pc + 2, 'D3DPT_TRIANGLEFAN': pc + 2,
         'D3DPT_LINELIST': 2 * pc, 'D3DPT_LINESTRIP': pc + 1}.get(pt, 0)
    start = (d.args.get('startIndex', 0) or 0) * size
    return data.get(d.ibp, b'')[start:start + n * size]


def main():
    p = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    p.add_argument('view')
    p.add_argument('--ours', default='ours_dxvk')
    p.add_argument('--frame', type=int, default=-1)
    p.add_argument('--tex')
    p.add_argument('--vfmt')
    p.add_argument('--shader')
    p.add_argument('--max', type=int, default=40, help='at most this many pairs')
    p.add_argument('--show', type=int, default=2, help='differing vertices to print per stream')
    a = p.parse_args()
    d0 = os.path.join(diff.TRACES, a.view)
    to = d3dtrace.Trace.load(os.path.join(d0, 'original.trace'), blobs=bool(a.tex))
    tu = d3dtrace.Trace.load(os.path.join(d0, a.ours + '.trace'), blobs=bool(a.tex))
    fo = len(to.frames) + a.frame if a.frame < 0 else a.frame
    fu = len(tu.frames) + a.frame if a.frame < 0 else a.frame
    od, ud = to.frame_draws(fo), tu.frame_draws(fu)
    pairs = []
    for g, i, j, lv in diff.align(od, ud):
        if i is None or j is None:
            continue
        x = od[i]
        if a.tex and not any(s and a.tex in s for s in x.textures):
            continue
        if a.vfmt and a.vfmt not in x.vfmt:
            continue
        if a.shader and a.shader not in (x.vs + x.ps):
            continue
        pairs.append((x, ud[j], lv))
    pairs = pairs[:a.max]
    if not pairs:
        sys.exit('no matched draws selected')
    bo = verts.buffer_contents(to, [x for x, _y, _l in pairs])
    bu = verts.buffer_contents(tu, [y for _x, y, _l in pairs])
    totals = collections.Counter()
    for x, y, lv in pairs:
        print('O %s\nU %s  (level %d)' % (diff.describe(x), diff.describe(y), lv))
        lx, ly = stream_elements(to, x), stream_elements(tu, y)
        (fx, nx), (fy, ny) = vertex_range(x), vertex_range(y)
        for s in sorted(set(lx) | set(ly) or {0}):
            sx, sy = x.streams.get(s), y.streams.get(s)
            if not sx or not sy or not sx[0] or not sy[0]:
                continue
            stx, sty = sx[2] or 0, sy[2] or 0
            if stx != sty or nx != ny:
                print('   stream %d: stride %s / %s, vertices %d / %d: not comparable' % (s, stx, sty, nx, ny))
                totals['not comparable'] += 1
                continue
            bx = bo[x.no].get(sx[0], b'')[sx[1] + fx * stx:sx[1] + (fx + nx) * stx]
            by = bu[y.no].get(sy[0], b'')[sy[1] + fy * sty:sy[1] + (fy + ny) * sty]
            if len(bx) < nx * stx or len(by) < ny * sty:
                print('   stream %d: data missing in the trace (%d / %d of %d bytes)' % (s, len(bx), len(by), nx * stx))
                totals['missing'] += 1
                continue
            diffs = [k for k in range(nx) if bx[k * stx:(k + 1) * stx] != by[k * sty:(k + 1) * sty]]
            if not diffs:
                print('   stream %d: same (%d vertices x %d bytes)' % (s, nx, stx))
                totals['same'] += 1
                continue
            totals['different'] += 1
            lsb = all(abs(p - q) <= 1 for p, q in zip(bx, by))
            print('   stream %d: %d of %d vertices differ%s' % (s, len(diffs), nx,
                                                              '   (known g: every byte within 1: rounding)' if lsb
                                                              else ''))
            for k in diffs[:a.show]:
                print('     v%-5d O %s' % (k, decode(bx[k * stx:(k + 1) * stx], lx.get(s, [])) or
                                       bx[k * stx:(k + 1) * stx].hex()))
                print('            U %s' % (decode(by[k * sty:(k + 1) * sty], ly.get(s, [])) or
                                          by[k * sty:(k + 1) * sty].hex()))
        ix, iy = index_bytes(to, x, bo[x.no]), index_bytes(tu, y, bu[y.no])
        if ix is not None and iy is not None:
            print('   indices: %s' % ('same' if ix == iy else 'differ (%d / %d bytes)' % (len(ix), len(iy))))
            totals['indices same' if ix == iy else 'indices differ'] += 1
    print('\ntotals: ' + ', '.join('%s %d' % kv for kv in sorted(totals.items())))


if __name__ == '__main__':
    main()
