"""The oracle's standing check: for each scenario, the original's dump, our build and run, the comparison.

    python tests/logic/run.py worldgen [seed ...]        one scenario; seeds default to 1 2 3
    python tests/logic/run.py --all [--seeds N]          every scenario, seeds 1..N (default 3)
    options: --redump (dump the original again), --months N (monthly, default 24), --patch SRC=FILE, --max N

The original is dumped only when its dump for the seed is missing (or with --redump). Prints each stage's time and
a line per seed; exits non-zero on any difference (a region, the random state) or any failed run.
"""
import argparse
import os
import subprocess
import sys
import time

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, os.path.join(ROOT, 'tools', 'oracle'))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import compare  # noqa: E402
from pirlib import paths  # noqa: E402

SCENARIOS = ['worldgen', 'monthly', 'monthly.repairs', 'monthly.desertion', 'monthly.starving', 'landbattle',
             'landbattle.attack', 'landbattle.concede', 'landbattle.rout', 'save', 'save.repairs', 'sailing',
             'sailing.left', 'sailing.right', 'sailing.sails', 'sailing.cardinal']
SAIL_FRAMES = 3000
# Land battles: frames at most (the attack and concede scripts run until the battle is decided) and between dumps.
LAND_FRAMES = {'landbattle': 600, 'landbattle.attack': 600, 'landbattle.concede': 3000, 'landbattle.rout': 3000}
LAND_DUMP_EVERY = 30


def build_suffix(flags):
    """build.py's folder suffix for its variant flags."""
    names = [('x64', '-x64'), ('fast', '-fast'), ('bugfix', '-BUGFIX'), ('modern', '-MODERN')]
    return ''.join(s for f, s in names if f in flags)


def month_seed(seed):
    return (seed * 1000 + 1) & 0xffffffff  # tools/oracle/dump.py run_monthly


def have_dump(scenario, seed, months):
    root = os.path.join(paths.BUILD, 'oracle', scenario, str(seed), 'original')
    if scenario.startswith('landbattle'):
        return os.path.exists(os.path.join(root, 'run.json')) and os.path.exists(os.path.join(root, 'start'))
    if scenario.startswith('save'):
        return os.path.exists(os.path.join(root, 'original.pirates_savegame'))
    if scenario.startswith('sailing'):
        return os.path.exists(os.path.join(root, 'sailing_calls.bin'))
    last = 'after' if scenario == 'worldgen' else 'month%02d' % months
    return os.path.exists(os.path.join(root, last, 'manifest.json'))


def run_ours(scenario, seed, exe, side, months):
    root = os.path.join(paths.BUILD, 'oracle', scenario, str(seed))
    if scenario == 'worldgen':
        cmd = [exe, str(seed), paths.ROOT, os.path.join(root, 'original', 'before'), os.path.join(root, side, 'after')]
    elif scenario.startswith('save'):
        cmd = [exe, paths.ROOT, os.path.join(root, 'original', 'start'), os.path.join(root, side),
               os.path.join(root, 'original', 'original.pirates_savegame')]
    elif scenario.startswith('sailing'):
        cmd = [exe, paths.ROOT, os.path.join(root, 'original', 'start'), os.path.join(root, side),
               scenario.partition('.')[2] or 'calm']
    elif scenario.startswith('landbattle'):
        land_seed = (seed * 7919 + 17) & 0xffffffff
        cmd = [exe, str(land_seed), str(LAND_FRAMES[scenario]), str(LAND_DUMP_EVERY), paths.ROOT,
               os.path.join(root, 'original', 'start'), os.path.join(root, side), scenario.partition('.')[2] or 'advance']
    else:
        cmd = [exe, str(month_seed(seed)), str(months), paths.ROOT, os.path.join(root, 'original', 'start'),
               os.path.join(root, side)]
    return subprocess.run(cmd, stdout=subprocess.DEVNULL).returncode


def compare_save_files(scenario, seed, side):
    """Our save file against the original's, byte for byte: [] when equal, else one 'phase' naming the first
    difference."""
    root = os.path.join(paths.BUILD, 'oracle', scenario, str(seed))
    a = open(os.path.join(root, 'original', 'original.pirates_savegame'), 'rb').read()
    pb = os.path.join(root, side, 'ours.pirates_savegame')
    b = open(pb, 'rb').read() if os.path.exists(pb) else b''
    if a == b:
        return []
    first = next((i for i in range(min(len(a), len(b))) if a[i] != b[i]), min(len(a), len(b)))
    count = sum(1 for i in range(min(len(a), len(b))) if a[i] != b[i]) + abs(len(a) - len(b))
    rep = {'identical': 0, 'regions': 1, 'rng': {'holdrand_after': [0, 0]},
           'results': [{'name': 'save file (%d / %d bytes; first difference at %d; %d bytes differ)'
                        % (len(a), len(b), first, count), 'status': 'differs'}]}
    return [('file', rep)]


def phases(scenario, months, seed=None):
    if scenario.startswith('save'):
        return ['loaded']
    if scenario.startswith('landbattle'):
        import json
        run = json.load(open(os.path.join(paths.BUILD, 'oracle', scenario, str(seed), 'original', 'run.json')))
        return sorted(run.get('holdrand', {}))
    return ['after'] if scenario == 'worldgen' else ['month%02d' % m for m in range(1, months + 1)]


def run_scenario(scenario, seeds, a, times):
    py = sys.executable
    t = time.time()
    missing = [s for s in seeds if a.redump or not have_dump(scenario, s, a.months)]
    if missing:
        extra = ['--frames', str(LAND_FRAMES[scenario]), '--timeout', '900'] if scenario in LAND_FRAMES else []
        if scenario.startswith('sailing'):
            extra = ['--frames', str(SAIL_FRAMES), '--timeout', '1200']
        r = subprocess.run([py, os.path.join(ROOT, 'tools', 'oracle', 'dump.py'), scenario] +
                           [str(s) for s in missing] + ['--months', str(a.months)] + extra, stdout=subprocess.DEVNULL)
        if r.returncode:
            print('%s: the original side failed' % scenario)
            return False
    times['%s: original (%d seeds)' % (scenario, len(missing))] = time.time() - t

    t = time.time()
    test = scenario.split('.')[0]  # monthly.<variant> runs the monthly test
    cmd = [py, os.path.join(HERE, 'build.py'), test] + ['--' + f for f in a.build]
    for p in a.patch:
        cmd += ['--patch', p]
    if subprocess.run(cmd, stdout=subprocess.DEVNULL).returncode:
        print('%s: our build failed (python tests/logic/build.py %s shows why)' % (scenario, scenario))
        return False
    times['%s: build' % scenario] = time.time() - t

    suffix = ('-patched' if a.patch else '') + build_suffix(a.build)
    side = 'ours' + suffix
    exe = os.path.join(paths.BUILD, 'oracle', 'logic', test + suffix, test + '.exe')
    ok = True
    t_run = t_cmp = 0.0
    for s in seeds:
        t = time.time()
        rc = run_ours(scenario, s, exe, side, a.months)
        t_run += time.time() - t
        if rc:
            print('%s seed %d: our run failed (exit %d)' % (scenario, s, rc))
            ok = False
            continue
        t = time.time()
        bad = []
        if scenario.startswith('sailing'):
            # every frame's globals and random state (tools/oracle/compare_sailing.py)
            r = subprocess.run([py, os.path.join(ROOT, 'tools', 'oracle', 'compare_sailing.py'), str(s), '--script',
                                scenario.partition('.')[2] or 'calm', '--side', side], capture_output=True, text=True)
            t_cmp += time.time() - t
            lines = r.stdout.strip().splitlines()
            print('%s seed %d: %s' % (scenario, s, 'identical (%d frames)' % SAIL_FRAMES if r.returncode == 0
                                     else lines[0] if lines else 'compare failed'))
            ok &= r.returncode == 0
            continue
        if scenario.startswith('save'):
            bad += compare_save_files(scenario, s, side)
        for ph in phases(scenario, a.months, s):
            out = [] if not a.verbose else None
            if scenario.startswith('save'):
                # our loader's reading of the original's file against the original's state
                rep = compare.compare(scenario, s, 'start', 'original', side, a.max, phase_b='loaded', roles=['out'],
                                      out=(lambda _l: None) if not a.verbose else print)
            else:
                rep = compare.compare(scenario, s, ph, 'original', side, a.max,
                                      out=(lambda _l: None) if not a.verbose else print)
            rng = rep['rng']['holdrand_after']
            if rep['identical'] != rep['regions'] or rng[0] != rng[1]:
                bad.append((ph, rep))
        t_cmp += time.time() - t
        n = len(phases(scenario, a.months, s))
        if bad:
            ok = False
            ph, rep = bad[0]
            regs = ', '.join(x['name'] for x in rep['results'] if x['status'] != 'identical')
            print('%s seed %d: %d of %d phases differ; first %s (%s%s)' % (
                scenario, s, len(bad), n, ph, regs or 'regions identical',
                '' if rep['rng']['holdrand_after'][0] == rep['rng']['holdrand_after'][1] else '; random state'))
        else:
            print('%s seed %d: identical (%d phase%s, %d regions each)' % (scenario, s, n, 's' if n > 1 else '',
                                                                          rep['regions']))
    times['%s: our runs' % scenario] = t_run
    times['%s: compare' % scenario] = t_cmp
    return ok


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('scenario', nargs='?', choices=SCENARIOS)
    ap.add_argument('seeds', nargs='*', type=int)
    ap.add_argument('--all', action='store_true')
    ap.add_argument('--seeds', dest='nseeds', type=int, help='seeds 1..N')
    ap.add_argument('--months', type=int, default=24)
    ap.add_argument('--redump', action='store_true')
    ap.add_argument('--patch', action='append', default=[])
    ap.add_argument('--build', action='append', default=[], choices=['x64', 'fast', 'bugfix', 'modern'],
                    help="build.py's variant flags (repeatable): our side is then ours-<variant>")
    ap.add_argument('--max', type=int, default=6)
    ap.add_argument('-v', '--verbose', action='store_true', help='print every comparison in full')
    a = ap.parse_args()
    if not a.all and not a.scenario:
        ap.error('a scenario or --all')
    seeds = a.seeds or list(range(1, (a.nseeds or 3) + 1))
    times = {}
    ok = True
    for scenario in (SCENARIOS if a.all else [a.scenario]):
        ok &= run_scenario(scenario, seeds, a, times)
    print('times: ' + ', '.join('%s %.1f s' % kv for kv in times.items()))
    print('ALL IDENTICAL' if ok else 'DIFFERENCES')
    sys.exit(0 if ok else 1)


if __name__ == '__main__':
    main()
