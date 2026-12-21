#!/usr/bin/env python3
"""Diff one frame of the original's Direct3D 9 stream against ours, draw by draw.

    python tools/render_oracle/diff.py <view> [--ours ours|ours_dxvk] [--frame -1] [--ours-frame N]
                                              [--list] [--full] [--out FILE]

Reads build/render_oracle/traces/<view>/{original,ours}.trace (capture.py), replays each with d3dtrace.py, takes one
frame on each side (default: the last complete one), and prints:
  1. the frame summary per side: device (back buffer, depth, multisample), every render target / depth surface
     created, the texture formats created and the ones used in the frame, the passes (render target switches with
     their clears and draw counts);
  2. the alignment: per render target, the two draw lists matched in order, strict key first (shaders, textures,
     vertex format, primitive type and counts), then looser keys; unmatched draws on each side;
  3. for matched draws, every field that differs (render states, sampler / stage states, shader constants by name,
     viewport, clears before it).
--list prints both frames' draw lists. Field comparisons drop what cannot matter (blend factors with blending off,
alpha ref with alpha test off, stencil ops with stencil off, fog parameters with fog off, stage ops past the first
disabled stage or under a pixel shader, samplers without a texture).
"""
import argparse
import collections
import difflib
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import d3dtrace  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(HERE))
TRACES = os.path.join(ROOT, 'build', 'render_oracle', 'traces')


TEXNAMES = os.path.join(ROOT, 'build', 'render_oracle', 'texnames.tsv')
_texnames = {}


def texname(label):
    """The DDS file behind a texture label ('512x512 DXT5#6730e0f8' -> 'cloud_bw.dds'), from texname.py --all."""
    if not _texnames and os.path.exists(TEXNAMES):
        for line in open(TEXNAMES, encoding='utf-8'):
            f = line.rstrip('\n').split('\t')
            if len(f) == 3 and f[0] != 'sha1':
                _texnames.setdefault(f[0][:8], os.path.basename(f[2]))
    if not label or '#' not in label:
        return None
    return _texnames.get(label.split('#')[1][:8])


# Known intentional or inert differences (README "Known differences that are not bugs"): a label per diff row.
LEFTOVER = 'b: D3DX start-up leftover (original not warmed up)'


def known(view, grp, key, va, vb, o, u):
    if grp == 'tex':
        no, nu = texname(va), texname(vb)
        if no and nu and nu.lower() == no.lower().replace('.dds', '_tav.dds'):
            return 'a: PIRATES_BUGFIX crew texture names (_tav)'
    if grp == 'samp' and key.endswith(('MAGFILTER', 'MINFILTER')) and va == 'POINT' and vb == 'LINEAR':
        return LEFTOVER
    if grp == 'samp' and key.endswith(('ADDRESSU', 'ADDRESSV')) and va == 'CLAMP' and vb == 'WRAP':
        return LEFTOVER
    if grp == 'tss' and key.endswith('TEXTURETRANSFORMFLAGS') and va == 'PROJECTED' and vb == 'DISABLE':
        return LEFTOVER
    if grp == 'rs' and key.startswith(('FOG', 'RANGEFOG')) and o.rs.get('D3DRS_FOGENABLE') is True \
            and o.rs.get('D3DRS_FOGCOLOR') == 0 and u.rs.get('D3DRS_FOGENABLE') is not True:
        return LEFTOVER
    if grp == 'samp' and key.endswith('MIPFILTER'):
        stage = int(key.split('.')[0])
        levels = [x.texlevels[stage] if stage < len(x.texlevels or []) else None for x in (o, u)]
        if 1 in levels:
            return 'c: single-level texture, mip filter inert'
    if view.startswith('mainmenu') and grp in ('prim', 'ib'):
        return 'd: version text (our build id)'
    return None


def known_unmatched(d):
    names = [texname(t) or '' for t in d.textures]
    if any(n.startswith(('fx_fire_glow', 'fx_fireswirl')) for n in names):
        return 'e: random particle sprite'
    if any(n.startswith('cloud_') for n in names):
        return 'f: cloud billboard (random sky layout)'
    return None


def short(v):
    if isinstance(v, str):
        for p in ('D3DRS_', 'D3DSAMP_', 'D3DTSS_', 'D3DTOP_', 'D3DTA_', 'D3DBLEND_', 'D3DCMP_', 'D3DTEXF_',
                  'D3DTADDRESS_', 'D3DCULL_', 'D3DZB_', 'D3DFOG_', 'D3DSTENCILOP_', 'D3DFMT_', 'D3DTTFF_', 'D3DMCS_'):
            v = v.replace(p, '')
        return v
    if isinstance(v, float):
        return '%g' % v
    if isinstance(v, tuple):
        return '(' + ', '.join(short(x) for x in v) + ')'
    return str(v)


def rs_view(d):
    """The render states that can matter for this draw, with defaults filled in."""
    rs = dict(d3dtrace.D3DRS_DEFAULTS)
    rs.update(d.rs)
    out = {}
    keep = ['ZENABLE', 'ZWRITEENABLE', 'ZFUNC', 'ALPHABLENDENABLE', 'ALPHATESTENABLE', 'CULLMODE', 'STENCILENABLE',
            'FOGENABLE', 'COLORWRITEENABLE', 'DITHERENABLE', 'FILLMODE', 'SRGBWRITEENABLE', 'DEPTHBIAS',
            'SLOPESCALEDEPTHBIAS', 'CLIPPLANEENABLE']
    if rs['D3DRS_ALPHABLENDENABLE'] is True:
        keep += ['SRCBLEND', 'DESTBLEND', 'BLENDOP', 'SEPARATEALPHABLENDENABLE', 'SRCBLENDALPHA', 'DESTBLENDALPHA']
    if rs['D3DRS_ALPHATESTENABLE'] is True:
        keep += ['ALPHAREF', 'ALPHAFUNC']
    if rs['D3DRS_STENCILENABLE'] is True:
        keep += ['STENCILFUNC', 'STENCILREF', 'STENCILPASS', 'STENCILFAIL', 'STENCILZFAIL', 'STENCILMASK',
                 'STENCILWRITEMASK']
    if rs['D3DRS_FOGENABLE'] is True:
        keep += ['FOGCOLOR', 'FOGTABLEMODE', 'FOGVERTEXMODE', 'FOGSTART', 'FOGEND', 'FOGDENSITY', 'RANGEFOGENABLE']
    if d.ps == 'FF':
        keep += ['TEXTUREFACTOR', 'SPECULARENABLE']
    if d.vs == 'FF':
        keep += ['LIGHTING', 'NORMALIZENORMALS', 'COLORVERTEX', 'AMBIENT', 'DIFFUSEMATERIALSOURCE',
                 'AMBIENTMATERIALSOURCE', 'SPECULARMATERIALSOURCE', 'EMISSIVEMATERIALSOURCE']
    for k in keep:
        out[k] = rs.get('D3DRS_' + k, '(unset)')
    return out


def tss_view(d):
    out = {}
    for s in range(8):
        st = d.tss.get(s, {})
        def g(t):
            return st.get(t, d3dtrace.tss_default(s, t))
        if d.ps == 'FF':
            cop = g('D3DTSS_COLOROP')
            aop = g('D3DTSS_ALPHAOP')
            out['%d.COLOROP' % s] = cop
            out['%d.ALPHAOP' % s] = aop
            # Arguments of a disabled operation are inert; on stage 0, CURRENT reads as DIFFUSE (D3D9 docs).
            for op, args in ((cop, ('COLORARG1', 'COLORARG2')), (aop, ('ALPHAARG1', 'ALPHAARG2'))):
                if op == 'D3DTOP_DISABLE':
                    continue
                if op == 'D3DTOP_SELECTARG1':
                    args = args[:1]
                elif op == 'D3DTOP_SELECTARG2':
                    args = args[1:]
                for t in args:
                    a = g('D3DTSS_' + t)
                    if s == 0 and a == 'D3DTA_CURRENT':
                        a = 'D3DTA_DIFFUSE'
                    out['%d.%s' % (s, t)] = a
            if cop == 'D3DTOP_DISABLE':
                break
        if d.vs == 'FF' and s < len(d.textures) and d.textures[s]:
            for t in ('TEXCOORDINDEX', 'TEXTURETRANSFORMFLAGS'):
                out['%d.%s' % (s, t)] = g('D3DTSS_' + t)
    return out


def samp_view(d):
    out = {}
    for s, t in enumerate(d.textures):
        if not t:
            continue
        st = dict(d3dtrace.D3DSAMP_DEFAULTS)
        st.update(d.samp.get(s, {}))
        for k in ('ADDRESSU', 'ADDRESSV', 'MAGFILTER', 'MINFILTER', 'MIPFILTER', 'MIPMAPLODBIAS', 'MAXANISOTROPY',
                  'SRGBTEXTURE'):
            out['%d.%s' % (s, k)] = st.get('D3DSAMP_' + k)
    return out


def close(a, b):
    if isinstance(a, tuple) and isinstance(b, tuple):
        return len(a) == len(b) and all(close(x, y) for x, y in zip(a, b))
    if isinstance(a, (int, float)) and isinstance(b, (int, float)) and not isinstance(a, bool):
        return abs(a - b) <= 1e-4 * max(1.0, abs(a), abs(b))
    return a == b


def field_diffs(o, u):
    rows = []

    def cmp(group, a, b):
        for k in sorted(set(a) | set(b)):
            va, vb = a.get(k, '(n/a)'), b.get(k, '(n/a)')
            if not close(va, vb):
                rows.append((group, k, short(va), short(vb)))
    cmp('prim', {'type/count/verts': o.prim}, {'type/count/verts': u.prim})
    cmp('vfmt', {'decl/stride': o.vfmt}, {'decl/stride': u.vfmt})
    cmp('ib', {'size/format': o.ib}, {'size/format': u.ib})
    cmp('shader', {'vs': o.vs, 'ps': o.ps}, {'vs': u.vs, 'ps': u.ps})
    cmp('tex', dict(enumerate(o.textures)), dict(enumerate(u.textures)))
    cmp('target', {'rt': o.rt, 'ds': o.ds, 'viewport': o.viewport}, {'rt': u.rt, 'ds': u.ds, 'viewport': u.viewport})
    cmp('clears', {'before': tuple(o.clears)}, {'before': tuple(u.clears)})
    cmp('rs', rs_view(o), rs_view(u))
    cmp('tss', tss_view(o), tss_view(u))
    cmp('samp', samp_view(o), samp_view(u))
    # Shader constants by name, when the two shaders have the same signature (matrices: rows of 4).
    if o.vs.split('#')[0] == u.vs.split('#')[0]:
        cmp('vsc', o.vsc, u.vsc)
    if o.ps.split('#')[0] == u.ps.split('#')[0]:
        cmp('psc', o.psc, u.psc)
    return rows


def describe(d):
    tex = ' '.join(((t + '=' + texname(t)) if texname(t) else t) if t else '-' for t in d.textures) or 'no texture'
    sh = 'FF' if d.vs == 'FF' and d.ps == 'FF' else '%s | %s' % (d.vs, d.ps)
    return '#%d %s %s/%s/%s  %s  [%s]  %s' % (d.no, d.call, d.prim[0], d.prim[1], d.prim[2], d.vfmt, tex, sh)


def show_draw(side, d):
    print('== %s %s' % (side, describe(d)))
    print('  rt %s  ds %s  viewport %s  ib %s  clears before: %s' % (d.rt, d.ds, short(d.viewport), d.ib,
                                                                      '; '.join(d.clears) or '-'))
    for title, view in (('render states', rs_view(d)), ('texture stages', tss_view(d)), ('samplers', samp_view(d))):
        print('  %s: %s' % (title, ', '.join('%s=%s' % (k, short(v)) for k, v in view.items())))
    for title, consts in (('vs constants', d.vsc), ('ps constants', d.psc)):
        for k, v in consts.items():
            print('  %s %s = %s' % (title, k, short(v)))


def passes(draws):
    out = []
    for d in draws:
        key = (d.rt, d.ds, d.viewport)
        if not out or out[-1][0] != key or d.clears:
            out.append([key, list(d.clears), 0])
        out[-1][2] += 1
    return out


def summary(t, name, frame, draws):
    print('== %s: %s' % (name, os.path.relpath(t.path, ROOT)))
    pp = t.device_pp or {}
    print('  device: back buffer %sx%s %s x%s, depth %s (auto %s), multisample %s q%s, swap %s, interval %s' % (
        pp.get('BackBufferWidth'), pp.get('BackBufferHeight'), short(pp.get('BackBufferFormat')),
        pp.get('BackBufferCount'), short(pp.get('AutoDepthStencilFormat')), pp.get('EnableAutoDepthStencil'),
        short(pp.get('MultiSampleType')), pp.get('MultiSampleQuality'), short(pp.get('SwapEffect')),
        short(pp.get('PresentationInterval'))))
    print('  frames: %d in the trace; this one: %d (calls %d..%d), %d draws' % (
        len(t.frames), frame, t.frames[frame][0], t.frames[frame][1], len(draws)))
    rts = [r for r in t.created if r.kind in ('RenderTarget', 'DepthStencilSurface', 'OffscreenPlainSurface')
           or (r.kind == 'texture' and 'RENDERTARGET' in str(r.desc.get('Usage')))
           or (r.kind == 'texture' and 'DEPTHSTENCIL' in str(r.desc.get('Usage')))]
    c = collections.Counter('%s %s %s' % (r.kind, r.size_fmt(), short(str(r.desc.get('Usage')))) for r in rts)
    print('  render targets / depth surfaces created: ' + ('; '.join('%s x%d' % kv for kv in sorted(c.items()))
                                                          or 'none'))
    fmts = collections.Counter(short(str(r.desc.get('Format'))) for r in t.created if r.kind == 'texture')
    print('  texture formats created: ' + ', '.join('%s %d' % kv for kv in fmts.most_common()))
    used = collections.Counter()
    for d in draws:
        for x in d.textures:
            if x:
                used[x.split('#')[0].split(' ')[-1].split('/')[0]] += 1
    print('  texture formats bound by this frame\'s draws: ' + ', '.join('%s %d' % kv for kv in used.most_common()))
    print('  passes (render target, depth, viewport: clears, draws):')
    for (rt, ds, vp), clears, n in passes(draws):
        print('    %-28s ds=%-22s vp=%-22s %3d draws  %s' % (rt, ds, short(vp), n, '; '.join(clears)))
    shaders = collections.Counter((d.vs, d.ps) for d in draws)
    print('  shader pairs (vs | ps: draws):')
    for (vs, ps), n in shaders.most_common():
        print('    %4d  %s | %s' % (n, vs, ps))


def align(od, ud):
    """[(o index | None, u index | None, level)] per render target group, in order."""
    groups = collections.OrderedDict()
    for i, d in enumerate(od):
        groups.setdefault(rt_key(d), ([], []))[0].append(i)
    for i, d in enumerate(ud):
        groups.setdefault(rt_key(d), ([], []))[1].append(i)
    result = []
    for g, (oi, ui) in groups.items():
        matched = {}
        # level 0: in-order alignment on the strict key
        sm = difflib.SequenceMatcher(None, [od[i].key(0) for i in oi], [ud[i].key(0) for i in ui], autojunk=False)
        for blk in sm.get_matching_blocks():
            for k in range(blk.size):
                matched[oi[blk.a + k]] = (ui[blk.b + k], 0)
        used = {v[0] for v in matched.values()}
        for level in (1, 2, 3, 4):
            for i in oi:
                if i in matched:
                    continue
                k = od[i].key(level)
                for j in ui:
                    if j not in used and ud[j].key(level) == k:
                        matched[i] = (j, level)
                        used.add(j)
                        break
        for i in oi:
            result.append((g, i, matched[i][0] if i in matched else None, matched[i][1] if i in matched else None))
        for j in ui:
            if j not in used:
                result.append((g, None, j, None))
    return result


def rt_key(d):
    return d.rt.split('#')[0] if d.rt else 'backbuffer'


def main():
    p = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    p.add_argument('view')
    p.add_argument('--ours', default='ours', help='which of our traces: ours (system d3d9) or ours_dxvk')
    p.add_argument('--frame', type=int, default=-1, help='frame index on the original side (default: the last)')
    p.add_argument('--ours-frame', type=int, help='frame index on our side (default: --frame)')
    p.add_argument('--list', action='store_true', help='print both draw lists')
    p.add_argument('--full', action='store_true', help='print every differing field of every matched draw')
    p.add_argument('--no-blobs', action='store_true', help='skip texture content hashing (faster)')
    p.add_argument('--draw', type=int, nargs='+', help='print these draws (call numbers, either side) in full')
    a = p.parse_args()
    d = os.path.join(TRACES, a.view)
    to = d3dtrace.Trace.load(os.path.join(d, 'original.trace'), blobs=not a.no_blobs)
    tu = d3dtrace.Trace.load(os.path.join(d, a.ours + '.trace'), blobs=not a.no_blobs)
    fo = a.frame if a.frame >= 0 else len(to.frames) + a.frame
    uf = a.ours_frame if a.ours_frame is not None else a.frame
    fu = uf if uf >= 0 else len(tu.frames) + uf
    od, ud = to.frame_draws(fo), tu.frame_draws(fu)
    if a.draw:
        for side, draws in (('original', od), (a.ours, ud)):
            for x in draws:
                if x.no in a.draw:
                    show_draw(side, x)
        return
    summary(to, 'original', fo, od)
    summary(tu, a.ours, fu, ud)
    if a.list:
        for name, draws in (('original', od), (a.ours, ud)):
            print('\n== draw list, %s' % name)
            for x in draws:
                print('  [%s] %s' % (rt_key(x), describe(x)))
    rows = align(od, ud)
    print('\n== alignment (per render target; level 0 strict ... 4 textures + primitive type only)')
    by_level = collections.Counter(r[3] for r in rows if r[1] is not None and r[2] is not None)
    print('  matched: %s; original only: %d; ours only: %d' % (
        ', '.join('level %s: %d' % kv for kv in sorted(by_level.items())),
        sum(1 for r in rows if r[2] is None), sum(1 for r in rows if r[1] is None)))
    print('\n-- draws the original has and we lack:   (known: label at the end of the line)')
    for g, i, j, lv in rows:
        if j is None:
            print('  [%s] %s%s' % (g, describe(od[i]), '   (known %s)' % known_unmatched(od[i])
                                   if known_unmatched(od[i]) else ''))
    print('\n-- draws we have and the original lacks:')
    for g, i, j, lv in rows:
        if i is None:
            print('  [%s] %s%s' % (g, describe(ud[j]), '   (known %s)' % known_unmatched(ud[j])
                                   if known_unmatched(ud[j]) else ''))
    print('\n-- matched draws: differing fields (original -> ours)')
    common = collections.Counter()
    labels = {}
    consts_diff = collections.defaultdict(list)
    consts_seen = collections.Counter()
    for g, i, j, lv in rows:
        if i is None or j is None:
            continue
        diffs = field_diffs(od[i], ud[j])
        for grp, k, va, vb in diffs:
            if grp not in ('vsc', 'psc'):
                common[(grp, k, va, vb)] += 1
                if not labels.get((grp, k, va, vb)):
                    labels[(grp, k, va, vb)] = known(a.view, grp, k, va, vb, od[i], ud[j])
            else:
                consts_diff[(grp, od[i].vs if grp == 'vsc' else od[i].ps, k)].append((va, vb))
        for grp, sh in (('vsc', od[i].vs), ('psc', od[i].ps)):
            if sh != 'FF':
                consts_seen[(grp, sh)] += 1
        if a.full and diffs:
            print('  [%s] level %d\n    O %s\n    U %s' % (g, lv, describe(od[i]), describe(ud[j])))
            for grp, k, va, vb in diffs:
                lab = known(a.view, grp, k, va, vb, od[i], ud[j]) if grp not in ('vsc', 'psc') else None
                print('      %-6s %-26s %s  ->  %s%s' % (grp, k, va, vb, '   (known %s)' % lab if lab else ''))
    print('  (most frequent, over all matched draws; --full for each draw; known differences labelled, README)')
    for (grp, k, va, vb), n in common.most_common(60):
        lab = labels.get((grp, k, va, vb))
        print('  %4d  %-6s %-26s %s  ->  %s%s' % (n, grp, k, va, vb, '   (known %s)' % lab if lab else ''))
    print('\n-- shader constants that differ (per shader and register / name: draws differing of draws with that '
          'shader; first example original -> ours)')
    for (grp, sh, k), ex in sorted(consts_diff.items(), key=lambda kv: (-len(kv[1]), kv[0])):
        print('  %3d/%-3d %s %-40s %-10s %s  ->  %s' % (len(ex), consts_seen[(grp, sh)], grp, sh[:40], k,
                                                        ex[0][0], ex[0][1]))


if __name__ == '__main__':
    main()
