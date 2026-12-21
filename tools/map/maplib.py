"""Read the retail05 -> gog map (tools/map/fnmap.py) and translate addresses with it.

    m = maplib.Map()
    m.fn(rva)        entry of a paired function -> gog entry, or None
    m.code(rva)      an address inside an identically paired function -> same offset in gog
    m.data(rva)      a data address -> gog address, or None

Data: datamap.tsv holds the addresses that paired functions refer to, with votes. An address
it does not hold is translated when its nearest mapped neighbours on both sides moved by the
same amount and are close: objects keep their internal layout between the two links, so a
run of data that moved together moved as a block.
"""
import bisect, os, sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'pirlib'))
import paths

NEAR = 0x1000        # how far a neighbour may be for interpolation


def rows(path):
    with open(path, encoding='utf-8') as f:
        for line in f:
            if not line.startswith('#') and line.strip():
                yield line.rstrip('\n').split('\t')


class Map:
    def __init__(self):
        d = os.path.join(paths.BUILD, 'map')
        self.fmap = {}
        for a, b, method, sim, sa, sb in rows(os.path.join(d, 'fnmap.tsv')):
            self.fmap[int(a, 16)] = (int(b, 16), float(sim), int(sa))
        self.starts = sorted(self.fmap)
        self.dmap = {}
        for a, b, votes, share in rows(os.path.join(d, 'datamap.tsv')):
            if (int(votes) >= 2 and float(share) >= 0.8) or float(share) == 1.0:
                self.dmap[int(a, 16)] = int(b, 16)
        self.dkeys = sorted(self.dmap)

    def fn(self, rva):
        v = self.fmap.get(rva)
        return v[0] if v else None

    def sim(self, rva):
        v = self.fmap.get(rva)
        return v[1] if v else None

    def code(self, rva):
        i = bisect.bisect_right(self.starts, rva) - 1
        if i < 0:
            return None
        a = self.starts[i]
        b, sim, size = self.fmap[a]
        if sim == 1.0 and rva < a + size:
            return b + (rva - a)
        return None

    def data(self, rva, interpolate=True):
        b = self.dmap.get(rva)
        if b is not None or not interpolate:
            return b
        i = bisect.bisect_left(self.dkeys, rva)
        if i == 0 or i == len(self.dkeys):
            return None
        lo, hi = self.dkeys[i - 1], self.dkeys[i]
        if rva - lo > NEAR or hi - rva > NEAR:
            return None
        dl, dh = self.dmap[lo] - lo, self.dmap[hi] - hi
        return rva + dl if dl == dh else None
