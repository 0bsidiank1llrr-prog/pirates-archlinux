"""How much of the game band is claimed and what the gate says about it.

Reads checks/claims/*.tsv, checks/known_different.tsv, the gate's results (results/gate/*.tsv)
and the function list of the game band (build/<target>/libmatch/owners.tsv).

Usage: python tools/gate/progress.py
"""
import collections, glob, os, sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'pirlib'))
import paths


def rows(path):
    if not os.path.exists(path):
        return
    with open(path, encoding='utf-8', errors='replace') as f:
        for line in f:
            if not line.startswith('#') and line.strip():
                yield line.rstrip('\n').split('\t')


def main():
    size = {}
    band_end = None
    libs = []
    for r in rows(os.path.join(paths.LIBMATCH, 'owners.tsv')):
        e, n, owner = int(r[0], 16), int(r[1], 16), r[2]
        if owner == 'unclaimed':
            size[e] = n
        elif owner != 'thunk':
            libs.append(e)
    # the game band ends where library code becomes solid: the first run of 40 functions that is 90% library
    allf = sorted(list(size) + libs)
    libset = set(libs)
    for i in range(len(allf) - 40):
        if allf[i] in libset and sum(1 for x in allf[i:i + 40] if x in libset) >= 36:
            band_end = allf[i]
            break
    game = {e: n for e, n in size.items() if band_end is None or e < band_end}
    claims = {}
    for p in glob.glob(os.path.join(paths.ROOT, 'checks', 'claims', '*.tsv')):
        for r in rows(p):
            claims[r[0]] = int(r[1], 16)
    known = {r[0]: r[1] for r in rows(os.path.join(paths.ROOT, 'checks', 'known_different.tsv'))}
    verdict = {}
    for p in glob.glob(os.path.join(paths.RESULTS, 'gate', '*.tsv')):
        for r in rows(p):
            if r[0] in claims:
                verdict[r[0]] = r[2]
    st = collections.defaultdict(lambda: [0, 0])
    for sym, rva in claims.items():
        v = verdict.get(sym, 'not run')
        if v not in ('identical', 'match') and sym in known:
            v = 'known different (%s)' % known[sym]
        st[v][0] += 1
        st[v][1] += game.get(rva, 0)
    tot_n, tot_b = len(game), sum(game.values())
    # inlined+ (every difference is a helper one side inlined, checked against the original's bodies) counts as
    # done, on its own line: it is not a match
    isdone = lambda k: k in ('identical', 'match', 'inlined+') or k.startswith('known')
    done = sum(st[k][0] for k in st if isdone(k))
    done_b = sum(st[k][1] for k in st if isdone(k))
    print('game band: %d functions, %d bytes (below rva %x)' % (tot_n, tot_b, band_end or 0))
    print('claimed:   %d functions' % len(claims))
    for k in sorted(st):
        print('  %-28s %5d functions %9d bytes' % (k, st[k][0], st[k][1]))
    print('done:      %d functions (%.2f%%), %d bytes (%.2f%%)'
          % (done, 100.0 * done / max(1, tot_n), done_b, 100.0 * done_b / max(1, tot_b)))
    if st['inlined+'][0]:
        print('  of which inlined+: %d functions, %d bytes' % tuple(st['inlined+']))


if __name__ == '__main__':
    main()
