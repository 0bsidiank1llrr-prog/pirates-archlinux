"""What is the code in the library bands that the SDK libraries did not account for byte for byte?

For every function there that tools/libmatch/match.py left unclaimed, find the closest code section of the SDK
libraries (an index of 8-byte relocation-free probes votes for a section and an alignment) and compare byte by
byte outside relocation fields:

    exact      every compared byte equal: SDK code that match.py missed (too small, or no anchor)
    shifted    the only differences are bytes exactly 4 higher in the image (a vtable slot or a member moved by one)
    close      at least 90% of the compared bytes equal: the SDK's function, changed a little
    related    a counterpart exists but less than 90% agrees
    none       no SDK section shares an 8-byte probe with it: code the SDK does not have (or too small to tell)

Output: build/<target>/libmatch/residue.tsv (rva, size, class, library, member, symbol, bytes compared, bytes differing)
Usage: python tools/libmatch/residue.py <lib-or-dir> [...]
"""
import collections, glob, os, sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'pirlib'))
sys.path.insert(0, HERE)
import paths, match
from peimg import PE


def main():
    srcs = [a for a in sys.argv[1:] if not a.startswith('--')]
    libs = []
    for s in srcs:
        libs += sorted(glob.glob(os.path.join(s, '*.lib'))) if os.path.isdir(s) else [s]
    pe = PE(paths.EXE)
    tsec = [s for s in pe.secs if s.name == '.text'][0]
    text = pe.d[tsec.rawptr:tsec.rawptr + tsec.rawsize]
    lo = tsec.va

    secs = []                                          # (lib, member, symbol, data, keep mask)
    index = {}
    for lib in libs:
        ln = os.path.basename(lib)
        for mname, body in match.members(lib):
            for data, rel, syms in match.code_sections(body):
                n = len(data)
                if n < 12:
                    continue
                keep = bytearray(n)
                for x, y in match.runs(n, rel):
                    keep[x:y] = b'\x01' * (y - x)
                sid = len(secs)
                secs.append((ln, mname, syms[0][1] if syms else '', data, bytes(keep)))
                for x, y in match.runs(n, rel):
                    for p in range(x, y - 7, 4):
                        index.setdefault(data[p:p + 8], []).append((sid, p))
    print('SDK code sections indexed: %d, probes %d' % (len(secs), len(index)))

    owners = []
    for line in open(os.path.join(paths.LIBMATCH, 'owners.tsv'), encoding='utf-8', errors='replace'):
        if not line.startswith('#'):
            r = line.rstrip('\n').split('\t')
            owners.append((int(r[0], 16), int(r[1], 16), r[2], r[3]))
    libset = sorted(e for e, _, o, _ in owners if o not in ('unclaimed', 'thunk'))
    allf = sorted(e for e, _, _, _ in owners)
    ls = set(libset)
    band = next(allf[i] for i in range(len(allf) - 40) if allf[i] in ls and sum(1 for x in allf[i:i + 40] if x in ls) >= 36)
    todo = [(e, n, nm) for e, n, o, nm in owners if o == 'unclaimed' and e >= band and n > 0]

    st = collections.defaultdict(lambda: [0, 0])
    bylib = collections.Counter()
    rows = []
    for e, n, nm in todo:
        o = e - lo
        votes = collections.Counter()
        for p in range(0, n - 7):
            for sid, sp in index.get(text[o + p:o + p + 8], ())[:40]:
                votes[(sid, p - sp)] += 1
        cls, best = 'none', None
        if votes:
            (sid, shift), _ = votes.most_common(1)[0]
            ln, mname, sym, data, keep = secs[sid]
            # image function byte i corresponds to section byte i - shift
            cmp_ = diff = 0
            plus4 = True
            for i in range(max(0, shift), min(n, shift + len(data))):
                j = i - shift
                if keep[j]:
                    cmp_ += 1
                    if text[o + i] != data[j]:
                        diff += 1
                        if text[o + i] - data[j] != 4:
                            plus4 = False
            if cmp_ >= 8:
                cover = cmp_ / float(max(1, sum(keep)))
                if diff == 0 and cover > 0.9:
                    cls = 'exact'
                elif diff and plus4 and cover > 0.9:
                    cls = 'shifted'
                elif (cmp_ - diff) >= 0.9 * cmp_ and cover > 0.7:
                    cls = 'close'
                else:
                    cls = 'related'
                best = (ln, mname, sym, cmp_, diff)
        if cls == 'none' and n < 16:
            cls = 'tiny'
        st[cls][0] += 1
        st[cls][1] += n
        if best:
            bylib[(cls, best[0])] += 1
        rows.append((e, n, cls) + (best or ('', '', '', 0, 0)) + (nm,))
    with open(os.path.join(paths.LIBMATCH, 'residue.tsv'), 'w', encoding='utf-8', newline='\n') as f:
        f.write('#rva\tsize\tclass\tlib\tmember\tsymbol\tcompared\tdiffering\tname\n')
        for r in rows:
            f.write('%x\t%d\t%s\t%s\t%s\t%s\t%d\t%d\t%s\n' % r)
    print('unclaimed functions in the library bands: %d, %d bytes' % (len(todo), sum(n for _, n, _ in todo)))
    for k in ('exact', 'shifted', 'close', 'related', 'none', 'tiny'):
        print('  %-8s %5d functions %8d bytes' % (k, st[k][0], st[k][1]))
    for (cls, ln), c in sorted(bylib.items(), key=lambda kv: -kv[1])[:16]:
        print('     %-8s %-30s %d' % (cls, ln, c))


if __name__ == '__main__':
    main()
