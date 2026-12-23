"""Dump the analysed project into flat files, so nothing downstream boots a JVM.

Writes TSV into build/ghidra/facts/:

* functions.tsv -- entry, body ranges, name, thunk flag.
* symbols.tsv   -- every memory symbol (labels outside the function manager included).
* data.tsv      -- defined data items.
* calls.tsv     -- direct call/jump edges between functions (caller entry, site, target),
                   plus the coverage numbers that say how much of .text analysis reached.

Usage: python tools/ghidra/export_facts.py
"""
import collections, os, sys, time

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'pirlib'))
import paths
from gproj import open_pirates
from peimg import PE


def main():
    out = paths.FACTS
    os.makedirs(out, exist_ok=True)
    pe = PE(paths.EXE)
    tsec = [s for s in pe.secs if s.name == '.text'][0]
    text = pe.d[tsec.rawptr:tsec.rawptr + tsec.rawsize]

    t0 = time.time()
    stats = collections.Counter()
    with open_pirates() as (proj, prog):
        base = int(prog.getImageBase().getOffset())
        listing = prog.getListing()
        fm = prog.getFunctionManager()

        with open(os.path.join(out, 'functions.tsv'), 'w') as f:
            f.write('#entry\tstart\tend\tthunk\tname\n')
            for fn in fm.getFunctions(True):
                e = int(fn.getEntryPoint().getOffset()) - base
                nm = str(fn.getName(True))
                th = 1 if fn.isThunk() else 0
                stats['thunks'] += th
                nr = 0
                for r in fn.getBody().getAddressRanges():
                    a = int(r.getMinAddress().getOffset()) - base
                    b = int(r.getMaxAddress().getOffset()) - base + 1
                    f.write('%x\t%x\t%x\t%d\t%s\n' % (e, a, b, th, nm))
                    stats['fn_bytes'] += b - a
                    nr += 1
                stats['functions'] += 1
                if nr > 1:
                    stats['fn_discontiguous'] += 1

        with open(os.path.join(out, 'symbols.tsv'), 'w') as f:
            f.write('#rva\tsource\tname\n')
            for sym in prog.getSymbolTable().getAllSymbols(True):
                a = sym.getAddress()
                if a is None or not a.isMemoryAddress():
                    continue
                f.write('%x\t%s\t%s\n' % (int(a.getOffset()) - base, str(sym.getSource()),
                                          str(sym.getName(True))))
                stats['symbols'] += 1

        with open(os.path.join(out, 'data.tsv'), 'w') as f:
            f.write('#rva\tsize\ttype\tname\n')
            for d in listing.getDefinedData(True):
                a = int(d.getAddress().getOffset()) - base
                sym = d.getPrimarySymbol()
                f.write('%x\t%x\t%s\t%s\n' % (a, d.getLength(), str(d.getDataType().getName()),
                                              str(sym.getName()) if sym else ''))
                stats['data'] += 1

        # Instruction coverage of .text, and the direct call graph.
        covered = bytearray(len(text))
        lo, hi = tsec.va, tsec.va + len(text)
        with open(os.path.join(out, 'calls.tsv'), 'w') as f:
            f.write('#caller\tsite\ttarget\tkind\n')
            it = listing.getInstructions(True)
            while it.hasNext():
                ins = it.next()
                rva = int(ins.getAddress().getOffset()) - base
                n = ins.getLength()
                stats['instrs'] += 1
                if lo <= rva < hi:
                    covered[rva - lo:rva - lo + n] = b'\x01' * n
                ft = ins.getFlowType()
                if not (ft.isCall() or ft.isJump()) or ft.isComputed():
                    if ft.isCall() and ft.isComputed():
                        stats['calls_indirect'] += 1
                    continue
                fn = fm.getFunctionContaining(ins.getAddress())
                caller = int(fn.getEntryPoint().getOffset()) - base if fn else -1
                for t in ins.getFlows():
                    tgt = int(t.getOffset()) - base
                    if ft.isCall():
                        f.write('%x\t%x\t%x\tcall\n' % (caller & 0xffffffff, rva, tgt))
                        stats['calls_direct'] += 1
                    elif fm.getFunctionAt(t) is not None and (fn is None or t != fn.getEntryPoint()):
                        f.write('%x\t%x\t%x\ttail\n' % (caller & 0xffffffff, rva, tgt))
                        stats['tailcalls'] += 1

        stats['text_bytes'] = len(text)
        stats['text_instr_bytes'] = sum(covered)
        gap = pad = 0
        for i, c in enumerate(covered):
            if not c:
                if text[i] in (0xCC, 0x00, 0x90):
                    pad += 1
                else:
                    gap += 1
        stats['text_pad_bytes'] = pad
        stats['text_unreached_bytes'] = gap

    with open(os.path.join(out, 'stats.tsv'), 'w') as f:
        for k in sorted(stats):
            f.write('%s\t%d\n' % (k, stats[k]))
    print('%.1f min' % ((time.time() - t0) / 60.0))
    for k in sorted(stats):
        print('  %-22s %d' % (k, stats[k]))
    print('-> %s' % out)


if __name__ == '__main__':
    main()
