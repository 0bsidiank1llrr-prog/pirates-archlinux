#!/usr/bin/env python3
"""Per view, both clocks pinned and the entry state equalised: does the CRT rand stream stay the same on both sides?

    python tools/render_oracle/randcheck.py <view>[:frames] [...] [--exe-dir DIR] [--out FILE]

For each view the original and ours (DXVK) are each captured twice (o1, u1, o2, u2). Reported:

- reproducible: the frames for which each side agrees with itself (the rand state of the game thread logged at every
  RenderFrame after the gate, <side>_state.tsv). Where a side does not, both of its runs are captured again with
  --trace-rand over the frames up to the one it parts at, and rand()'s callers there are listed with their thread.
- gate: gatediff.py of each pair, minus GATE_NOISE (globals known to differ for reasons outside the game state:
  pointers, build strings, the real clocks). Anything else is printed and makes the view's result conditional.
- parts: the first frame ours' rand state differs from the original's, within the frames both sides reproduce, and
  the callers of rand() between that frame and the one before on both sides (thread marked when not the game's).

Run copies are kept in build/render_oracle/randcheck/<view>/. Results go to build/render_oracle/randcheck.txt.
"""
import argparse
import collections
import json
import os
import re
import shutil
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
TRACES = os.path.join(ROOT, 'build', 'render_oracle', 'traces')
RUNS = os.path.join(ROOT, 'build', 'render_oracle', 'randcheck')
OURS_LOG = os.path.join(ROOT, 'build', 'render_oracle', 'RenderOracleOurs', 'cdb_%s.log')
OUT = os.path.join(ROOT, 'build', 'render_oracle', 'randcheck.txt')

# Globals that differ at the gate without being game state: pointers into each side's heap, the build stamp, the
# real-clock counters taken before the pins, the audio driver name pointer.
GATE_NOISE = {
    'g_audio3DDriverName', 'g_buildVersion', 'g_commandLineSaveFile', 'g_dialogFrameTexture', 'g_landscapeMutex',
    'g_mapHeartIcons', 'g_pLandscapeManager', 'g_pSceneModelLoads', 'g_pShadowManager', 'g_qpCounter',
    'g_rendererStartCounter', 'g_spPennantModel', 'g_treasureMapButtons', 's_gamepadReadTick',
}


def capture(side, view, frames, exe_dir, extra=()):
    args = [sys.executable, os.path.join(HERE, 'capture.py'), side, view, '--timeout', '400']
    if frames:
        args += ['--frames', str(frames)]
    if side == 'ours':
        args += ['--dxvk', '--exe-dir', exe_dir]
    args += list(extra)
    subprocess.run(args, cwd=ROOT, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    name = 'original' if side == 'original' else 'ours_dxvk'
    return os.path.join(TRACES, view, name + '_state.tsv')


def rows(path):
    if not os.path.exists(path):
        return []
    return [line.rstrip('\n').split('\t') for line in open(path)][1:]


def steps(a, b, limit=500000):
    s = a
    for n in range(limit):
        if s == b:
            return n
        s = (s * 214013 + 2531011) & 0xffffffff
    return None


def first_diff(a, b, col=1):
    n = min(len(a), len(b))
    return next((k for k in range(n) if a[k][col] != b[k][col]), None), n


def callers_ours(view):
    text = open(OURS_LOG % view, encoding='utf-8', errors='replace').read()
    out = collections.Counter()
    for tid, frame, name in re.findall(r'RANDCALL ([0-9a-f]+) (\d+) \([0-9a-f`]+\)\s+(\S+?)(?:\+0x[0-9a-f]+)?\s', text):
        out[(int(frame), name.replace('pirates64!', ''), tid)] += 1
    return out


def callers_original(view):
    m = json.load(open(os.path.join(TRACES, view, 'original.json')))
    out = collections.Counter()
    for x in m.get('rand_calls', []):
        frame = re.search(r' @(\d+)', x)
        thread = re.search(r'\[thread ([0-9a-f]+)\]', x)
        out[(int(frame.group(1)) if frame else None, x.split('+')[0].split(' ')[0],
             thread.group(1) if thread else '')] += 1
    return out


def fmt_callers(c, game_tid=None):
    by_frame = collections.defaultdict(collections.Counter)
    for (frame, name, tid), n in c.items():
        label = name if (not tid or tid == game_tid) else '%s[thread %s]' % (name, tid)
        by_frame[frame][label] += n
    return '; '.join('%s%d calls: %s' % ('' if f is None else 'after RenderFrame %d: ' % f, sum(v.values()),
                                        ', '.join('%s %d' % kv for kv in v.most_common(8)))
                     for f, v in sorted(by_frame.items(), key=lambda kv: (kv[0] is None, kv[0])))


def ours_game_tid(c):
    # the thread with the most calls is the game thread (the others, if any, are loaders / audio)
    t = collections.Counter()
    for (_f, _n, tid), n in c.items():
        t[tid] += n
    return t.most_common(1)[0][0] if t else None


def gate(view):
    r = subprocess.run([sys.executable, os.path.join(HERE, 'gatediff.py'), view], cwd=ROOT, capture_output=True,
                       text=True, errors='replace')
    bad = []
    for line in r.stdout.splitlines()[1:]:
        m = re.match(r'\s+(\S+)\s+size', line)
        if m and m.group(1) not in GATE_NOISE:
            bad.append(line.strip())
    return bad


def trace(side, view, lo, hi, exe_dir):
    capture(side, view, hi + 1, exe_dir, ('--trace-rand', '%d-%d' % (lo, hi)))
    return callers_original(view) if side == 'original' else callers_ours(view)


def check(view, frames, exe_dir, log):
    d = os.path.join(RUNS, view)
    os.makedirs(d, exist_ok=True)
    runs, gates = {}, []
    for k in (1, 2):
        for side, tag in (('original', 'o'), ('ours', 'u')):
            dst = os.path.join(d, '%s%d_state.tsv' % (tag, k))
            for attempt in (1, 2, 3):
                p = capture(side, view, frames, exe_dir)
                got = rows(p)
                meta = os.path.join(TRACES, view, ('original' if side == 'original' else 'ours_dxvk') + '.json')
                if os.path.exists(meta):
                    shutil.copyfile(meta, os.path.join(d, '%s%d_try%d.json' % (tag, k, attempt)))
                if side == 'ours' and os.path.exists(OURS_LOG % view):
                    shutil.copyfile(OURS_LOG % view, os.path.join(d, '%s%d_try%d_cdb.log' % (tag, k, attempt)))
                if frames is None or len(got) >= frames:
                    break
                log('             %s run %d logged %d of %d frames (try %d): run again' % (side, k, len(got),
                                                                                         frames, attempt))
            if os.path.exists(p):
                shutil.copyfile(p, dst)
            runs[tag + str(k)] = rows(dst)
        gates.append(gate(view))
    o1, o2, u1, u2 = runs['o1'], runs['o2'], runs['u1'], runs['u2']
    ro, no = first_diff(o1, o2)
    ru, nu = first_diff(u1, u2)
    rep_o = no if ro is None else ro
    rep_u = nu if ru is None else ru
    log('%-12s frames logged: original %d / %d, ours %d / %d' % (view, len(o1), len(o2), len(u1), len(u2)))
    log('             reproducible: original %s, ours %s' % (
        '%d (all)' % no if ro is None else 'for %d frames (runs part at frame %s)' % (ro, o1[ro][0]),
        '%d (all)' % nu if ru is None else 'for %d frames (runs part at frame %s)' % (ru, u1[ru][0])))
    for k, g in enumerate(gates, 1):
        log('             gate pair %d: %s' % (k, 'clean' if not g else '%d differences' % len(g)))
        for line in g:
            log('               ' + line)
    for tag, rr, a, b in (('original', ro, o1, o2), ('ours', ru, u1, u2)):
        if rr is None or rr < 1:
            continue
        f = int(a[rr][0])
        lo = max(1, f - 3)
        log('             %s does not reproduce itself at frame %d (steps from frame %d: run 1 %s, run 2 %s); '
            'rand callers frames %d..%d, two traced runs:' % (
                tag, f, f - 1, steps(int(a[rr - 1][1]), int(a[rr][1])), steps(int(b[rr - 1][1]), int(b[rr][1])),
                lo, f))
        for k in (1, 2):
            c = trace(tag, view, lo, f - 1, exe_dir)
            log('               traced run %d: %s' % (k, fmt_callers(c, ours_game_tid(c) if tag == 'ours' else None)
                                                    or 'no calls'))
    limit = min(rep_o, rep_u)
    first, _n = first_diff(o1[:limit], u1[:limit])
    if first is None:
        log('             result: rand state identical for %d frames (the reproducible range)' % limit)
    else:
        f = int(o1[first][0])
        co = steps(int(o1[first - 1][1]), int(o1[first][1])) if first else None
        cu = steps(int(u1[first - 1][1]), int(u1[first][1])) if first else None
        log('             result: parts at frame %d (rand calls from frame %d: original %s, ours %s)'
            % (f, f - 1, co, cu))
        if f > 1:
            c = trace('original', view, f - 1, f - 1, exe_dir)
            log('             original callers: ' + (fmt_callers(c) or 'no calls'))
            c = trace('ours', view, f - 1, f - 1, exe_dir)
            log('             ours callers: ' + (fmt_callers(c, ours_game_tid(c)) or 'no calls'))
    crews = [(o1[k][0], o1[k][-2:], u1[k][-2:]) for k in range(min(len(o1), len(u1))) if o1[k][-2:] != u1[k][-2:]]
    if crews:
        log('             duel crews first differ at frame %s: original %s, ours %s' % crews[0])


def main():
    p = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    p.add_argument('views', nargs='+')
    p.add_argument('--exe-dir', default=os.path.join(ROOT, 'build', 'msbuild', 'x64', 'Release'))
    p.add_argument('--out', default=OUT)
    a = p.parse_args()

    def log(s):
        print(s, flush=True)
        with open(a.out, 'a', encoding='utf-8') as f:
            f.write(s + '\n')
    log('== randcheck, ours from %s' % a.exe_dir)
    for spec in a.views:
        view, _, frames = spec.partition(':')
        check(view, int(frames) if frames else None, a.exe_dir, log)


if __name__ == '__main__':
    main()
