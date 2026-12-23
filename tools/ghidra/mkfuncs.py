"""Create functions at a list of entry addresses the project has none for.

Input: TSVs whose first column is an rva (tools/map/fnmap.py's newstarts.<target>.tsv).
Where the address is not disassembled yet, it is disassembled first. Where it lies inside
another function's body, that function is re-created afterwards so its body stops at the
new entry. Idempotent.

Usage: python tools/ghidra/mkfuncs.py [--dry-run] <starts.tsv> [...]
"""
import collections, os, sys, time

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'pirlib'))
import paths
from gproj import open_pirates


def main():
    dry = '--dry-run' in sys.argv
    files = [a for a in sys.argv[1:] if not a.startswith('--')]
    if not files:
        sys.exit(__doc__)
    rvas = set()
    for p in files:
        with open(p, encoding='utf-8') as f:
            for line in f:
                if not line.startswith('#') and line.strip():
                    rvas.add(int(line.split('\t')[0], 16))
    t0 = time.time()
    st = collections.Counter()
    with open_pirates(readonly=dry) as (project, prog):
        from ghidra.app.cmd.function import CreateFunctionCmd
        from ghidra.app.cmd.disassemble import DisassembleCommand
        from ghidra.util.task import ConsoleTaskMonitor

        base = int(prog.getImageBase().getOffset())
        space = prog.getAddressFactory().getDefaultAddressSpace()
        fm = prog.getFunctionManager()
        listing = prog.getListing()
        mon = ConsoleTaskMonitor()
        tx = None if dry else prog.startTransaction('mkfuncs')
        try:
            for rva in sorted(rvas):
                addr = space.getAddress(base + rva)
                if fm.getFunctionAt(addr) is not None:
                    st['already'] += 1
                    continue
                st['missing'] += 1
                if dry:
                    continue
                if listing.getInstructionAt(addr) is None:
                    DisassembleCommand(addr, None, True).applyTo(prog, mon)
                    st['disassembled'] += 1
                    if listing.getInstructionAt(addr) is None:
                        st['not_code'] += 1
                        continue
                outer = fm.getFunctionContaining(addr)
                if outer is not None:
                    entry = outer.getEntryPoint()
                    name, src = outer.getName(), outer.getSymbol().getSource()
                    fm.removeFunction(entry)
                    ok = CreateFunctionCmd(addr).applyTo(prog, mon)
                    CreateFunctionCmd(entry).applyTo(prog, mon)
                    again = fm.getFunctionAt(entry)
                    if again is not None and not str(name).startswith('FUN_'):
                        again.setName(name, src)
                    st['split_from_outer'] += 1
                else:
                    ok = CreateFunctionCmd(addr).applyTo(prog, mon)
                st['created' if ok else 'create_failed'] += 1
        finally:
            if tx is not None:
                prog.endTransaction(tx, True)
        if not dry:
            project.save(prog)
        print('functions now %d' % fm.getFunctionCount())
    print('%s in %.1f min' % ('dry run' if dry else 'applied', (time.time() - t0) / 60.0))
    for k in sorted(st):
        print('  %-18s %d' % (k, st[k]))


if __name__ == '__main__':
    main()
