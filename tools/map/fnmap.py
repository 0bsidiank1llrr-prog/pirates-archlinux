"""Map functions (and the data they reference) between the two compiles.

Both images come from the same source tree, compiler and libraries, 19 months apart, so most
functions are the same instructions at different addresses. Each function is reduced to a
signature that does not depend on where the image put things, and the two sets are paired.

    signature   the function's instruction bytes with every field that holds an image address
                zeroed: absolute displacements and immediates inside the image, and call / jump
                targets outside the function. Jump tables after the code become offsets from
                the function's start. Trailing padding is dropped.
    refs        the addresses those zeroed fields held, in order.

    exact       signature occurs once in each image                      -> pair
    refs        two paired functions' refs line up one to one (instruction-aligned where the
                bodies differ); each pair of targets is a vote. A call target with a clear
                majority pairs two functions; the rest is the data map.
    order       functions between two paired neighbours, aligned in address order, pair when
                their bodies are similar enough.

A call target that is not a known function start becomes one, and the whole thing is run
again (--rounds).

Function starts: retail05 = IDA's (build/idb/functions.tsv) and Ghidra's; gog = Ghidra's;
both, every 16-aligned address that follows int3 padding and lies in no known function's
body. A function's extent is its start to the next start.

Output, in build/map/:
    fnmap.tsv     a  b  method  sim  size_a  size_b       (a = retail05 rva, b = gog rva)
    datamap.tsv   a  b  votes  share
    newstarts.<target>.tsv   function starts found here that the target's facts lack
Usage: python tools/map/fnmap.py [--rounds N]
"""
import bisect, collections, difflib, hashlib, os, struct, sys, time

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'pirlib'))
import paths
from peimg import PE
import capstone

A, B = 'retail05', 'gog'
GAME_BAND_END = 0x134a90        # gog: the game's own code is below this rva; libraries above
PAD ={b'\xcc', b'\x90', b'\x8b\xff', b'\x8d\x49\x00', b'\x8d\x40\x00', b'\x8d\x64\x24\x00',
       b'\x8d\x9b\x00\x00\x00\x00', b'\x8d\xa4\x24\x00\x00\x00\x00', b'\x8d\x80\x00\x00\x00\x00',
       b'\x8d\x89\x00\x00\x00\x00', b'\x8d\xb6\x00\x00\x00\x00', b'\x8d\xbf\x00\x00\x00\x00',
       b'\x8b\xc0', b'\x8d\x7f\x00', b'\x8d\x76\x00', b'\x8d\x5b\x00', b'\x8d\x52\x00'}


def rows(path):
    with open(path, encoding='utf-8', errors='replace') as f:
        for line in f:
            if not line.startswith('#') and line.strip():
                yield line.rstrip('\n').split('\t')


class Image:
    def __init__(self, target, pad=False):
        self.target = target
        cfg = paths.TARGETS[target]
        self.pe = PE(paths._abs(cfg['exe']))
        t = [s for s in self.pe.secs if s.name == '.text'][0]
        self.lo, self.hi = t.va, t.va + t.rawsize
        self.text = self.pe.d[t.rawptr:t.rawptr + t.rawsize]
        self.base = self.pe.imagebase
        self.imgend = self.base + self.pe.sizeofimage
        facts = os.path.join(paths.BUILD, target, 'ghidra', 'facts')
        self.known = set()
        body = bytearray(len(self.text))              # bytes some known function's body covers

        def cover(a, b):
            a, b = max(a, self.lo) - self.lo, min(b, self.hi) - self.lo
            if b > a:
                body[a:b] = b'\x01' * (b - a)

        for r in rows(os.path.join(facts, 'functions.tsv')):
            e = int(r[0], 16)
            if self.lo <= e < self.hi:
                self.known.add(e)
                cover(int(r[1], 16), int(r[2], 16))
        if cfg.get('idb'):
            for r in rows(os.path.join(paths.BUILD, 'idb', 'functions.tsv')):
                e = int(r[0], 16)
                if self.lo <= e < self.hi:
                    self.known.add(e)
                    cover(e, int(r[1], 16))
        self.starts = set(self.known)
        # Ghidra made "functions" out of pieces of big functions it could not follow (jump targets after an
        # unrecovered switch): 30 in gog's game band, 13 of them cutting the 14 KB SpeakToLeader (c730..fde5) into
        # a fake unit. The game's functions are all 16-aligned, so outside the mapper an unaligned start in the
        # game band is not a function; the aligned ones are listed by hand in checks/not_functions.tsv.
        if not pad and target == 'gog':
            self.starts = set(s for s in self.starts if s >= GAME_BAND_END or not s & 0xf)
            nf = os.path.join(paths.ROOT, 'checks', 'not_functions.tsv')
            if os.path.exists(nf):
                self.starts.difference_update(int(r[0], 16) for r in rows(nf))
            # and the reverse: starts Ghidra ran into the function before them (checks/extra_functions.tsv)
            xf = os.path.join(paths.ROOT, 'checks', 'extra_functions.tsv')
            if os.path.exists(xf):
                self.starts.update(int(r[0], 16) for r in rows(xf))
        # Functions are 16-aligned and separated by int3; padding inside a function is nop-like
        # (lea, mov edi,edi). So an aligned address that follows int3, in bytes no known function
        # covers, starts a function nothing calls directly. Inside a known body the same bytes
        # can be an instruction ending in 0xCC, which split the 33 KB function when tried.
        # These guesses are only for the mapper (pad=True), which checks them against the other image and
        # drops the wrong ones. Every other user of this class (the plan, the corpus, the gate) takes the
        # function starts the project has on record, which already include the guesses that survived: a
        # guess that did not is the middle of an instruction (eight of them cut `Duel` into fake units).
        self.padstarts = set()
        for o in range(16, len(self.text), 16) if pad else ():
            if self.text[o - 1] == 0xCC and self.text[o] != 0xCC and not body[o] \
                    and self.lo + o not in self.starts:
                self.starts.add(self.lo + o)
                self.padstarts.add(self.lo + o)
        self.md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
        self.md.detail = True
        self.icache = {}

    def decode(self, rva):
        """-> (length, masked bytes, [(kind, value)]) for the instruction at rva, or None.
        kind: 'c' call / jump target (rva), 'a' absolute image address (rva)."""
        c = self.icache.get(rva)
        if c is not None:
            return c
        off = rva - self.lo
        ins = next(self.md.disasm(self.text[off:off + 16], self.base + rva, 1), None)
        if ins is None:
            self.icache[rva] = False
            return False
        raw = bytearray(ins.bytes)
        refs = []
        enc = ins.encoding
        rel = None
        if raw[0] in (0xE8, 0xE9) and len(raw) == 5:
            rel = 1
        elif raw[0] == 0x0F and 0x80 <= raw[1] <= 0x8F and len(raw) == 6:
            rel = 2
        if rel is not None:
            tgt = (rva + len(raw) + struct.unpack_from('<i', raw, rel)[0]) & 0xffffffff
            refs.append(('c', tgt, rel))
        else:
            for o, n in ((enc.disp_offset, enc.disp_size), (enc.imm_offset, enc.imm_size)):
                if n == 4 and o:
                    v = struct.unpack_from('<I', raw, o)[0]
                    if self.base + 0x1000 <= v < self.imgend:
                        refs.append(('a', v - self.base, o))
        c = (len(raw), bytes(raw), tuple(refs))
        self.icache[rva] = c
        return c

    def build(self):
        """Signatures for every start. -> {start: Fn}"""
        order = sorted(self.starts)
        fns = {}
        for i, s in enumerate(order):
            e = order[i + 1] if i + 1 < len(order) else self.hi
            fns[s] = self.signature(s, e)
        self.order = order
        self.fns = fns
        return fns

    def signature(self, s, e):
        toks, refs = [], []
        tables = []
        p = s
        limit = e
        while p < limit:
            d = self.decode(p)
            if not d:
                break
            n, raw, rr = d
            if p + n > limit:
                break
            raw = bytearray(raw)
            for kind, v, o in rr:
                if kind == 'c':
                    if s <= v < e:
                        continue                      # a branch inside the function: relative, keep
                    raw[o:o + 4] = b'\0\0\0\0'
                    refs.append(('c', v))
                elif s <= v < e:                      # an address inside the function: a jump table
                    raw[o:o + 4] = struct.pack('<I', 0x7ab1e)
                    if v > p:
                        tables.append(v)
                        limit = min(limit, v)
                else:
                    raw[o:o + 4] = b'\0\0\0\0'
                    refs.append(('a', v))
            toks.append(bytes(raw))
            p += n
        while toks and toks[-1] in PAD:
            toks.pop()
        if tables:                                    # tables: dwords, as offsets when they point back in
            q = min(tables)
            while q + 4 <= e:
                v = struct.unpack_from('<I', self.text, q - self.lo)[0] - self.base
                if s <= v < e:
                    toks.append(b'T' + struct.pack('<I', v - s))
                else:
                    w = self.text[q - self.lo:q - self.lo + 4]
                    if w in (b'\xcc\xcc\xcc\xcc',):
                        break
                    toks.append(b'R' + w)
                q += 4
        h = hashlib.blake2b(b'\x01'.join(toks), digest_size=10).digest()
        return Fn(s, e, tuple(toks), tuple(refs), h)


class Fn:
    __slots__ = ('s', 'e', 'toks', 'refs', 'h', 'size')

    def __init__(self, s, e, toks, refs, h):
        self.s, self.e, self.toks, self.refs, self.h = s, e, toks, refs, h
        self.size = sum(len(t) for t in toks)


def sim(fa, fb):
    if fa.h == fb.h:
        return 1.0
    if not fa.toks or not fb.toks:
        return 0.0
    la, lb = len(fa.toks), len(fb.toks)
    if min(la, lb) * 2 < max(la, lb) * 0.8:           # ratio's upper bound is 2*min/(la+lb)
        return 2.0 * min(la, lb) / (la + lb)
    m = difflib.SequenceMatcher(None, fa.toks, fb.toks, autojunk=False)
    if m.real_quick_ratio() < 0.5 or m.quick_ratio() < 0.5:
        return m.quick_ratio()
    return m.ratio()


def aligned_refs(fa, fb):
    """Pairs of refs at instructions the two bodies share, in order."""
    if fa.h == fb.h:
        return zip(fa.refs, fb.refs)
    out = []
    # ref index per token: rebuild by walking tokens is not possible after masking, so align the
    # ref lists themselves on their kinds, anchored by the token alignment's equal runs being long
    ka = [k for k, _ in fa.refs]
    kb = [k for k, _ in fb.refs]
    if ka == kb:
        return zip(fa.refs, fb.refs)
    m = difflib.SequenceMatcher(None, ka, kb, autojunk=False)
    for tag, i1, i2, j1, j2 in m.get_opcodes():
        if tag == 'equal' and i2 - i1 >= 4:
            out.extend(zip(fa.refs[i1:i2], fb.refs[j1:j2]))
    return out


def lis(pairs):
    """Longest subsequence of (a, b) pairs, sorted by a, whose b increases."""
    pairs = sorted(pairs)
    tails, idx, prev = [], [], [None] * len(pairs)
    for i, (_, b) in enumerate(pairs):
        k = bisect.bisect_left(tails, b)
        if k == len(tails):
            tails.append(b)
            idx.append(i)
        else:
            tails[k] = b
            idx[k] = i
        prev[i] = idx[k - 1] if k else None
    out, i = [], idx[-1] if idx else None
    while i is not None:
        out.append(pairs[i])
        i = prev[i]
    return out[::-1]


def run(ia, ib, log):
    fa, fb = ia.build(), ib.build()
    pair = {}                 # a -> (b, method, sim)
    used = {}                 # b -> a

    def add(a, b, method, s):
        if a in pair or b in used:
            return False
        pair[a] = (b, method, s)
        used[b] = a
        return True

    ha, hb = collections.defaultdict(list), collections.defaultdict(list)
    for s, f in fa.items():
        if len(f.toks) >= 4:
            ha[f.h].append(s)
    for s, f in fb.items():
        if len(f.toks) >= 4:
            hb[f.h].append(s)
    for h, la in ha.items():
        lb = hb.get(h)
        if lb and len(la) == 1 and len(lb) == 1:
            add(la[0], lb[0], 'exact', 1.0)
    log('  exact, unique signature: %d' % len(pair))

    datavotes = collections.defaultdict(collections.Counter)
    for rnd in range(8):
        n0 = len(pair)
        votes = collections.defaultdict(collections.Counter)
        datavotes.clear()
        for a, (b, _, _) in pair.items():
            for (ka, va), (kb, vb) in aligned_refs(fa[a], fb[b]):
                if ka != kb:
                    continue
                if ia.lo <= va < ia.hi and ib.lo <= vb < ib.hi:
                    votes[va][vb] += 1
                elif not (ia.lo <= va < ia.hi) and not (ib.lo <= vb < ib.hi):
                    datavotes[va][vb] += 1
        cand = []
        for va, c in votes.items():
            (vb, n), tot = c.most_common(1)[0], sum(c.values())
            if va in pair or vb in used:
                continue
            if n * 10 >= tot * 8:
                cand.append((n, va, vb))
        for n, va, vb in sorted(cand, reverse=True):
            if va in fa and vb in fb:
                s = sim(fa[va], fb[vb])
                if s >= 0.35 or n >= 3:
                    add(va, vb, 'refs', s)
            else:                                     # a code address one image has no start for
                if va not in fa and ia.lo <= va < ia.hi:
                    ia.starts.add(va)
                if vb not in fb and ib.lo <= vb < ib.hi:
                    ib.starts.add(vb)

        # address order: between paired neighbours
        mono = lis([(a, b) for a, (b, _, _) in pair.items()])
        ma = [a for a, _ in mono]
        ia_order, ib_order = ia.order, ib.order
        posa = {s: i for i, s in enumerate(ia_order)}
        posb = {s: i for i, s in enumerate(ib_order)}
        bounds = [(-1, -1)] + [(posa[a], posb[b]) for a, b in mono] + [(len(ia_order), len(ib_order))]
        for (pa0, pb0), (pa1, pb1) in zip(bounds, bounds[1:]):
            sa = [s for s in ia_order[pa0 + 1:pa1] if s not in pair]
            sb = [s for s in ib_order[pb0 + 1:pb1] if s not in used]
            if not sa or not sb:
                continue
            if len(sa) * len(sb) > 6000:
                # too many to compare all against all: same-signature runs first
                m = difflib.SequenceMatcher(None, [fa[s].h for s in sa], [fb[s].h for s in sb], autojunk=False)
                for i, j, n in m.get_matching_blocks():
                    for k in range(n):
                        if len(fa[sa[i + k]].toks) >= 2:
                            add(sa[i + k], sb[j + k], 'order', 1.0)
                continue
            # Needleman-Wunsch on similarity
            na, nb = len(sa), len(sb)
            S = [[0.0] * nb for _ in range(na)]
            for i in range(na):
                for j in range(nb):
                    S[i][j] = sim(fa[sa[i]], fb[sb[j]])
            D = [[0.0] * (nb + 1) for _ in range(na + 1)]
            for i in range(1, na + 1):
                for j in range(1, nb + 1):
                    D[i][j] = max(D[i - 1][j], D[i][j - 1], D[i - 1][j - 1] + (S[i - 1][j - 1] if S[i - 1][j - 1] >= 0.5 else -1.0))
            i, j = na, nb
            while i and j:
                s = S[i - 1][j - 1]
                if s >= 0.5 and D[i][j] == D[i - 1][j - 1] + s:
                    add(sa[i - 1], sb[j - 1], 'order', s)
                    i -= 1
                    j -= 1
                elif D[i][j] == D[i - 1][j]:
                    i -= 1
                else:
                    j -= 1
        log('  pass %d: %d pairs' % (rnd + 1, len(pair)))
        if len(pair) == n0:
            break
    return fa, fb, pair, datavotes


def main():
    rounds = int(sys.argv[sys.argv.index('--rounds') + 1]) if '--rounds' in sys.argv else 3
    t0 = time.time()
    ia, ib = Image(A, pad=True), Image(B, pad=True)
    log = print
    for r in range(rounds):
        na, nb = len(ia.starts), len(ib.starts)
        log('round %d: %d starts in %s, %d in %s' % (r + 1, na, A, nb, B))
        fa, fb, pair, datavotes = run(ia, ib, log)
        # A pair whose two sides differ a lot in size: the shorter side was cut by a
        # padding-derived start that the other image shows to be inside the function
        # (the bytes were in no known body only because analysis never reached them).
        dropped = 0
        for a, (b, _, s) in pair.items():
            if s == 1.0:
                continue
            la, lb = fa[a].e - a, fb[b].e - b
            if la > lb * 1.2:
                bad = [p for p in ib.padstarts if b < p < b + la]
                ib.starts.difference_update(bad)
                ib.padstarts.difference_update(bad)
                dropped += len(bad)
            elif lb > la * 1.2:
                bad = [p for p in ia.padstarts if a < p < a + lb]
                ia.starts.difference_update(bad)
                ia.padstarts.difference_update(bad)
                dropped += len(bad)
        if dropped:
            log('  dropped %d padding-derived starts inside functions' % dropped)
            continue
        if len(ia.starts) == na and len(ib.starts) == nb:
            break

    out = os.path.join(paths.BUILD, 'map')
    os.makedirs(out, exist_ok=True)
    with open(os.path.join(out, 'fnmap.tsv'), 'w') as f:
        f.write('#a\tb\tmethod\tsim\tsize_a\tsize_b\n')
        for a in sorted(pair):
            b, m, s = pair[a]
            f.write('%x\t%x\t%s\t%.3f\t%d\t%d\n' % (a, b, m, s, fa[a].size, fb[b].size))
    nd = 0
    with open(os.path.join(out, 'datamap.tsv'), 'w') as f:
        f.write('#a\tb\tvotes\tshare\n')
        for va in sorted(datavotes):
            c = datavotes[va]
            (vb, n), tot = c.most_common(1)[0], sum(c.values())
            f.write('%x\t%x\t%d\t%.2f\n' % (va, vb, n, n / tot))
            nd += 1
    for im in (ia, ib):
        new = sorted(im.starts - im.known)
        with open(os.path.join(out, 'newstarts.%s.tsv' % im.target), 'w') as f:
            f.write('#rva\n')
            for s in new:
                f.write('%x\n' % s)
        log('%s: %d new function starts' % (im.target, len(new)))

    meth = collections.Counter(m for _, m, _ in pair.values())
    log('pairs %d: %s' % (len(pair), ', '.join('%s %d' % kv for kv in meth.most_common())))
    log('identical signature %d, similar %d (mean sim %.3f)'
        % (sum(1 for a, (b, m, s) in pair.items() if s == 1.0),
           sum(1 for a, (b, m, s) in pair.items() if s < 1.0),
           (sum(s for _, _, s in pair.values() if s < 1.0) / max(1, sum(1 for _, _, s in pair.values() if s < 1.0)))))
    log('data addresses mapped: %d' % nd)
    log('%.1f min -> %s' % ((time.time() - t0) / 60.0, out))


if __name__ == '__main__':
    main()
