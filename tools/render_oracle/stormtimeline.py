#!/usr/bin/env python3
"""Per frame, the storm model's draws in a capture (capture.py's `storm` view): which of its textures are drawn,
into which target, with what material alpha / colour and alpha blending.

    python tools/render_oracle/stormtimeline.py [--view storm] [--side original] [--side ours_dxvk] [--tex NAME ...]

Textures are named by matching their uploaded level-0 bytes against the DDS files under unpacked/ (texname.py).
Output: one row per frame and texture: the draw count, the render targets, the distinct material diffuse alphas and
emissive colours set for those draws (fixed function), and ALPHABLENDENABLE / SRCBLEND / DESTBLEND / alpha test / ALPHAREF.
"""
import argparse
import hashlib
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import d3dtrace  # noqa: E402
import texname  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(HERE))
TRACES = os.path.join(ROOT, 'build', 'render_oracle', 'traces')
STORM_TEXTURES = ('lightning6.dds', 'stormflash2.dds', 'rain.dds', 'storm.dds', 'stormshadow.dds')


def texture_hashes(names):
    out = {}
    for dirpath, _dirs, files in os.walk(os.path.join(ROOT, 'unpacked')):
        for f in files:
            if f.lower() in names:
                with open(os.path.join(dirpath, f), 'rb') as fh:
                    r = texname.level0(fh.read())
                if r:
                    out[hashlib.sha1(r[0]).hexdigest()[:8]] = f.lower()
    return out


def material_of(m):
    """(diffuse alpha, emissive rgb) of a D3DMATERIAL9 as apitrace prints it."""
    m = d3dtrace.deref(m) or {}
    if not isinstance(m, dict):
        return None
    dif = d3dtrace.deref(m.get('Diffuse')) or {}
    emi = d3dtrace.deref(m.get('Emissive')) or {}
    r = lambda v: round(v, 3) if isinstance(v, float) else v
    return (r(dif.get('a')), tuple(r(emi.get(k)) for k in 'rgb'))


def timeline(path, names):
    t = d3dtrace.Trace.load(path)
    by_hash = texture_hashes(names)
    material = {}
    cur = None
    for c in t.calls:
        if c.name == 'IDirect3DDevice9::SetMaterial':
            cur = material_of(c.args.get('pMaterial'))
        elif c.name.startswith('IDirect3DDevice9::Draw'):
            material[c.no] = cur
    rows = {}
    for d in t.draws:
        hit = None
        for tex in d.textures:
            if tex and '#' in tex and by_hash.get(tex.split('#')[1][:8]):
                hit = by_hash[tex.split('#')[1][:8]]
                break
        if hit is None:
            continue
        key = (d.frame, hit)
        row = rows.setdefault(key, dict(n=0, rts=set(), mats=set(), blend=set(), vsc=set()))
        row['n'] += 1
        row['rts'].add(d.rt.split('/')[0])
        row['mats'].add(material.get(d.no) if d.ff else ('shader', d.vs[:24]))
        row['blend'].add((d.rs.get('D3DRS_ALPHABLENDENABLE'), str(d.rs.get('D3DRS_SRCBLEND')).replace('D3DBLEND_', ''),
                          str(d.rs.get('D3DRS_DESTBLEND')).replace('D3DBLEND_', ''),
                          'test' if d.rs.get('D3DRS_ALPHATESTENABLE') else 'notest', d.rs.get('D3DRS_ALPHAREF')))
    return len(t.frames), rows


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('--view', default='storm')
    ap.add_argument('--side', action='append')
    ap.add_argument('--tex', action='append', help='texture file names (default: the storm model\'s)')
    a = ap.parse_args()
    names = tuple(n.lower() for n in (a.tex or STORM_TEXTURES))
    for side in a.side or ['original', 'ours_dxvk']:
        path = os.path.join(TRACES, a.view, side + '.trace')
        frames, rows = timeline(path, names)
        out = os.path.join(TRACES, a.view, side + '_storm.tsv')
        with open(out, 'w') as f:
            f.write('frame\ttexture\tdraws\ttargets\tmaterials\tblend\n')
            for (frame, tex), row in sorted(rows.items()):
                f.write('%d\t%s\t%d\t%s\t%s\t%s\n' % (frame, tex, row['n'], ','.join(sorted(row['rts'])),
                                                      sorted(row['mats'], key=str), sorted(row['blend'], key=str)))
        print('%s: %d frames, %d frame/texture rows -> %s' % (side, frames, len(rows), out))


if __name__ == '__main__':
    main()
