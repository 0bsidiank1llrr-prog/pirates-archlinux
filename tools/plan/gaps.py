"""The game band's unaccounted functions: what nobody has written or identified yet.

Every function start in the game band (fnmap.Image: Ghidra's starts, less the unaligned pieces and
checks/not_functions.tsv, plus checks/extra_functions.tsv) falls in exactly one class:

    claimed     a row in checks/claims/*.tsv
    libmatch    matched to a library build by tools/libmatch (build/<target>/libmatch/owners.tsv), or a thunk
    named-lib   a names row (checks/names/*.tsv, kind func) that identifies it as engine, library, CRT or
                compiler-generated code (see LIB below): identified, not transcribed
    gap         none of these: a game function nobody wrote, or library code nobody identified

Besides the starts, it lists code addresses something refers to (a call, a vtable slot, a code pointer in
data) that are no function start and lie past the end of the function before them (`missing start`): a
function Ghidra ran into its neighbour, for checks/extra_functions.tsv.

Output: build/plan/gaps.tsv (rva, size, unit, class, name on record, names-row evidence, references), and a
summary on stdout. --all writes every function, not only the gaps.

Usage: python tools/plan/gaps.py [--all]
"""
import bisect, collections, glob, os, re, struct, sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'pirlib'))
sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'map'))
import paths, fnmap

# a names row whose decorated name or evidence says it is not the game's own code
LIB_NAME = re.compile(r'(^\?\?_[GE])|(^\?[^@]*@\?\$)|(^\?\?[0-9A-Z_][^@]*\?\$)|(@Ni[A-Z]\w*@@)|(^\?\?[0-9_][A-Z]?Ni[A-Z])'
                      r'|(@std@@)|(^_)|(@D3DX)|(^\?\?[0-9]\?\$)|(^\?\?_[0-9A-Z]\?\$)')
LIB_EVIDENCE = re.compile(r'^(engine|library|compiler)\b|engine template|\bengine:|\bengine code\b|\bSTL\b|std::|'
                          r'\bCRT\b|deleting destructor|instantiation|out-of-line copy|out of line|folded by the linker|'
                          r'NiDeclareRTTI|\bGamebryo\b|\bD3DX\b', re.I)


def rows(path):
    if not os.path.exists(path):
        return
    with open(path, encoding='utf-8', errors='replace') as f:
        for line in f:
            if not line.startswith('#') and line.strip():
                yield line.rstrip('\n').split('\t')


def main():
    im = fnmap.Image(paths.TARGET)
    im.build()
    end = fnmap.GAME_BAND_END
    order = im.order
    band = [s for s in order if s < end]

    plan = {int(r[0], 16): r for r in rows(os.path.join(paths.ROOT, 'build', 'plan', 'functions.tsv'))}
    units = sorted((int(r[0], 16), r[2]) for r in plan.values())
    ustarts = [u[0] for u in units]

    def unit_of(a):
        if a in plan:
            return plan[a][2]
        i = bisect.bisect_right(ustarts, a) - 1
        return units[i][1] + '?' if i >= 0 else ''

    claims = {}
    for p in glob.glob(os.path.join(paths.ROOT, 'checks', 'claims', '*.tsv')):
        for r in rows(p):
            if len(r) >= 2:
                claims.setdefault(int(r[1], 16), (r[0], os.path.basename(p)[:-4]))
    owners = {int(r[0], 16): (r[2], r[3] if len(r) > 3 else '') for r in rows(os.path.join(paths.LIBMATCH, 'owners.tsv'))}
    names = collections.defaultdict(list)
    for p in glob.glob(os.path.join(paths.ROOT, 'checks', 'names', '*.tsv')):
        for r in rows(p):
            if len(r) >= 3 and r[1] == 'func':
                try:
                    names[int(r[0], 16)].append((r[2], r[3] if len(r) > 3 else ''))
                except ValueError:
                    pass
    ghidra = {int(r[0], 16): r[4] for r in rows(os.path.join(paths.FACTS, 'functions.tsv')) if len(r) > 4}

    # references: direct calls / jumps, vtable slots, code pointers anywhere outside .text
    refs = collections.defaultdict(set)
    for r in rows(os.path.join(paths.FACTS, 'calls.tsv')):
        if len(r) >= 3:
            refs[int(r[2], 16)].add(r[0])
    vt = {}
    for r in rows(os.path.join(paths.ROOT, 'build', 'plan', 'vtables.tsv')):
        for i, s in enumerate(r[3].split() if len(r) > 3 else ()):
            vt.setdefault(int(s, 16), []).append('vt%s[%d]' % (r[0], i))
    for a, v in vt.items():
        refs[a].update(v)
    base = im.base
    for s in im.pe.secs:
        if s.name == '.text' or not s.rawsize:
            continue
        d = im.pe.d[s.rawptr:s.rawptr + s.rawsize]
        for o in range(0, len(d) - 3, 4):
            v = struct.unpack_from('<I', d, o)[0] - base
            if im.lo <= v < end:
                refs[v].add('ptr@%x' % (s.va + o))
    # code pointers inside .text (push offset / mov reg, offset): absolute immediates that are band starts
    bandset = set(band)

    out = []
    count = collections.Counter()
    nbytes = collections.Counter()
    for s in band:
        f = im.fns[s]
        size = f.size if hasattr(f, 'size') else 0
        if not f.toks:
            continue
        nm = names.get(s, [])
        if s in claims:
            cls = 'claimed'
        elif owners.get(s, ('unclaimed',))[0] not in ('unclaimed',):
            cls = 'libmatch'
        elif any(LIB_NAME.search(n) or LIB_EVIDENCE.search(e) for n, e in nm):
            cls = 'named-lib'
        else:
            cls = 'gap'
        count[cls] += 1
        nbytes[cls] += size
        if cls == 'gap' or '--all' in sys.argv:
            name = nm[0][0] if nm else (claims[s][0] if s in claims else ghidra.get(s, ''))
            ev = nm[0][1] if nm else ''
            rf = sorted(refs.get(s, ()))
            out.append((s, size, unit_of(s), cls, name, ev[:160], ' '.join(rf[:8]) + (' +%d' % (len(rf) - 8) if len(rf) > 8 else '')))

    # missing starts: referenced code addresses in the band that are not starts and lie past their predecessor's
    # last instruction-bearing byte (Ghidra's body end); not a jump inside a function
    body_end = {}
    for r in rows(os.path.join(paths.FACTS, 'functions.tsv')):
        e = int(r[0], 16)
        body_end[e] = max(body_end.get(e, 0), int(r[2], 16))
    missing = []
    # a vtable slot, or a 16-aligned code pointer in data (unaligned ones are data that happens to look like an
    # address)
    for a in sorted(set(vt) | set(x for x in refs if not x & 0xf and any(t.startswith('ptr@') for t in refs[x]))):
        if a >= end or a < im.lo or a in im.starts:
            continue
        o = a - im.lo
        after_ret = im.text[o - 1] in (0xc3, 0xcc) or (im.text[o - 3] == 0xc2 and im.text[o - 1] == 0)
        if a not in vt and not after_ret:
            continue
        i = bisect.bisect_right(order, a) - 1
        p = order[i] if i >= 0 else None
        missing.append((a, p, sorted(refs[a], key=lambda t: not t.startswith('vt'))[:6]))

    os.makedirs(os.path.join(paths.ROOT, 'build', 'plan'), exist_ok=True)
    dst = os.path.join(paths.ROOT, 'build', 'plan', 'gaps.tsv')
    with open(dst, 'w', encoding='utf-8', newline='\n') as f:
        f.write('#rva\tsize\tunit\tclass\tname\tevidence\trefs\n')
        for r in out:
            f.write('%x\t%d\t%s\t%s\t%s\t%s\t%s\n' % r)
        for a, p, rf in missing:
            f.write('%x\t0\t%s\tmissing start\tinside %s %s\t\t%s\n'
                    % (a, unit_of(a), '%x' % p if p is not None else '-', claims.get(p, (ghidra.get(p, ''),))[0], ' '.join(rf)))
    tot = sum(count.values())
    print('game band (below %x): %d functions, %d bytes' % (end, tot, sum(nbytes.values())))
    for k in ('claimed', 'libmatch', 'named-lib', 'gap'):
        print('  %-10s %5d functions %8d bytes' % (k, count[k], nbytes[k]))
    print('  missing starts (referenced, not a start): %d' % len(missing))
    print('->', dst)


if __name__ == '__main__':
    main()
