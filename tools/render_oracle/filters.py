#!/usr/bin/env python3
"""Stage-0 texture filtering per view and side: how many of the last frame's draws with a texture on stage 0 sample
it with POINT / LINEAR (MAGFILTER, MINFILTER) and which MIPFILTER.

    python tools/render_oracle/filters.py [view ...] [--ours ours_dxvk]
"""
import argparse
import collections
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import d3dtrace  # noqa: E402
from diff import TRACES  # noqa: E402


def counts(path):
    t = d3dtrace.Trace.load(path, blobs=False)
    c = collections.Counter()
    for d in t.frame_draws(len(t.frames) - 1):
        if not d.textures or not d.textures[0]:
            continue
        s = dict(d3dtrace.D3DSAMP_DEFAULTS)
        s.update(d.samp.get(0, {}))
        mag = str(s['D3DSAMP_MAGFILTER']).replace('D3DTEXF_', '')
        mn = str(s['D3DSAMP_MINFILTER']).replace('D3DTEXF_', '')
        c['%s/%s' % (mag, mn)] += 1
    return c


def main():
    p = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    p.add_argument('views', nargs='*')
    p.add_argument('--ours', default='ours_dxvk')
    a = p.parse_args()
    views = a.views or sorted(v for v in os.listdir(TRACES) if os.path.isdir(os.path.join(TRACES, v)))
    print('%-14s %-34s %-34s' % ('view', 'original (MAG/MIN: draws)', a.ours))
    for v in views:
        row = []
        for side in ('original', a.ours):
            f = os.path.join(TRACES, v, side + '.trace')
            row.append(', '.join('%s %d' % kv for kv in counts(f).most_common()) if os.path.exists(f) else '-')
        print('%-14s %-34s %-34s' % (v, row[0], row[1]), flush=True)


if __name__ == '__main__':
    main()
