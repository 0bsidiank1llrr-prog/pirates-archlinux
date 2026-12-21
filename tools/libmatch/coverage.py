"""Who owns .text: every library match laid over the function list.

Reads build/libmatch/*.tsv (match.py), build/ghidra/facts/functions.tsv (export_facts.py)
and build/idb/functions.tsv (export_names.py). A function belongs to a library when its
entry lies inside a section that matched; everything else is unclaimed, which is the game's
own code plus whatever library code has not been matched yet.

The address map at the end shows where the claimed bytes sit: non-LTCG objects are laid
out in link order, so libraries form contiguous bands and an unclaimed function inside a
band is probably library code that did not match byte for byte.

Usage: python tools/libmatch/coverage.py [--bucket N]     (bucket in KB, default 64)
Output: build/libmatch/owners.tsv (entry, size, owner, name), and the report on stdout.
"""
import bisect, collections, glob, os, sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'pirlib'))
import paths
from peimg import PE


def rows(path):
    with open(path, encoding='utf-8', errors='replace') as f:
        for line in f:
            if not line.startswith('#') and line.strip():
                yield line.rstrip('\n').split('\t')


def main():
    bucket = (int(sys.argv[sys.argv.index('--bucket') + 1]) if '--bucket' in sys.argv else 64) * 1024
    pe = PE(paths.EXE)
    tsec = [s for s in pe.secs if s.name == '.text'][0]
    lo, n = tsec.va, tsec.rawsize
    owner = [None] * n                       # per byte: tag of the first match covering it
    libdir = paths.LIBMATCH
    tags = []
    for p in sorted(glob.glob(os.path.join(libdir, '*.tsv'))):
        tag = os.path.basename(p)[:-4]
        if tag.endswith('.names') or tag == 'owners':
            continue
        tags.append(tag)
        for rva, size, kind, lib, member, syms in (r[:6] for r in rows(p)):
            a, b = int(rva, 16) - lo, int(rva, 16) - lo + int(size, 16)
            for i in range(max(a, 0), min(b, n)):
                if owner[i] is None:
                    owner[i] = tag

    hand = {}
    idbf = os.path.join(paths.IDB, 'functions.tsv') if paths.IDB else None
    if idbf and os.path.exists(idbf):
        for r in rows(idbf):
            if r[2] == '1':
                hand[int(r[0], 16)] = r[4]

    fns = {}
    for entry, start, end, thunk, name in (r[:5] for r in rows(os.path.join(paths.FACTS, 'functions.tsv'))):
        e = int(entry, 16)
        f = fns.setdefault(e, [0, name, thunk == '1'])
        f[0] += int(end, 16) - int(start, 16)

    st = collections.defaultdict(lambda: [0, 0, 0])      # owner -> functions, bytes, hand-named
    with open(os.path.join(libdir, 'owners.tsv'), 'w', encoding='utf-8') as out:
        out.write('#entry\tsize\towner\tname\n')
        for e in sorted(fns):
            size, name, thunk = fns[e]
            o = owner[e - lo] if lo <= e < lo + n else None
            o = o or ('thunk' if thunk else 'unclaimed')
            s = st[o]
            s[0] += 1
            s[1] += size
            s[2] += e in hand
            out.write('%x\t%x\t%s\t%s\n' % (e, size, o, hand.get(e, name)))

    print('%-28s %9s %11s %11s' % ('owner', 'functions', 'fn bytes', 'hand-named'))
    for o in sorted(st, key=lambda k: -st[k][1]):
        print('%-28s %9d %11d %11d' % (o, st[o][0], st[o][1], st[o][2]))
    tot = collections.Counter(owner)
    print('\n.text bytes by owner (of %d):' % n)
    for o, c in tot.most_common():
        print('  %-28s %9d  %5.1f%%' % (o or 'unclaimed', c, 100.0 * c / n))

    print('\naddress map, %d KB buckets: share of each bucket claimed, by owner initial' % (bucket // 1024))
    key = {t: (t[0].upper() if i < 26 else '?') for i, t in enumerate(tags)}
    print('  ' + '  '.join('%s=%s' % (v, k) for k, v in key.items()) + '  .=unclaimed')
    line = []
    for b in range(0, n, bucket):
        c = collections.Counter(owner[b:b + bucket])
        top, cnt = max(((o, v) for o, v in c.items() if o), key=lambda kv: kv[1], default=(None, 0))
        share = sum(v for o, v in c.items() if o) / float(min(bucket, n - b))
        line.append('.' if share < 0.10 else (key[top].lower() if share < 0.5 else key[top]))
    for i in range(0, len(line), 16):
        print('  %06x  %s' % (lo + i * bucket, ''.join(line[i:i + 16])))


if __name__ == '__main__':
    main()
