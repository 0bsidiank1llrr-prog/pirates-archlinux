#!/usr/bin/env python3
"""The camera per frame on both sides (the last N frames of each trace, aligned from the end): the eye position from
the first back-buffer draw's view matrix. With the clock pinned, frame k from the end is the same game time on both
sides, so the first frame where the eyes part is where the scenes stopped being the same.

    python tools/render_oracle/camera.py <view> [--ours ours_dxvk] [--frames 100] [--every 5]
"""
import argparse
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import d3dtrace  # noqa: E402
from diff import TRACES  # noqa: E402


def eyes(path, n):
    t = d3dtrace.Trace.load(path, blobs=False)
    out = []
    for f in range(max(0, len(t.frames) - n), len(t.frames)):
        eye = None
        for d in t.frame_draws(f):
            v = d.xf.get('D3DTS_VIEW') if d.xf else None
            if d.rt == 'backbuffer' and v:
                # The eye of a view matrix [R 0; t 1] is -t R^T.
                tx, ty, tz = v[3][0], v[3][1], v[3][2]
                eye = tuple(-(tx * v[i][0] + ty * v[i][1] + tz * v[i][2]) for i in range(3))
                break
        out.append(eye)
    return out


def main():
    p = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    p.add_argument('view')
    p.add_argument('--ours', default='ours_dxvk')
    p.add_argument('--frames', type=int, default=100)
    p.add_argument('--every', type=int, default=5)
    a = p.parse_args()
    eo = eyes(os.path.join(TRACES, a.view, 'original.trace'), a.frames)
    eu = eyes(os.path.join(TRACES, a.view, a.ours + '.trace'), a.frames)
    n = min(len(eo), len(eu))
    first = None
    for k in range(n):
        o, u = eo[len(eo) - n + k], eu[len(eu) - n + k]
        dist = sum((x - y) ** 2 for x, y in zip(o, u)) ** 0.5 if o and u else None
        if dist is not None and dist > 1.0 and first is None:
            first = k
        if k % a.every == 0 or k == n - 1:
            print('frame %3d  original %s  ours %s  distance %s' % (
                k, tuple(round(x, 1) for x in o) if o else '-', tuple(round(x, 1) for x in u) if u else '-',
                '%.1f' % dist if dist is not None else '-'))
    print('first frame more than 1 unit apart: %s' % first)


if __name__ == '__main__':
    main()
