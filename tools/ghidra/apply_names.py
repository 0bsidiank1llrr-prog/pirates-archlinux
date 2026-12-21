"""Apply (rva, symbol) name tables to the Ghidra project.

Input: TSVs with `rva<TAB>symbol` rows (tools/libmatch/match.py's *.names.tsv, or any
table of the same shape). A vendor library symbol is the strongest name an address can
have, so it becomes the primary label; whatever was primary before (an IDA hand name,
say) stays as a secondary label. Where the address is in .text, starts a COMDAT (symbol
offset 0 is not known here, so: Ghidra has no function there and the bytes disassemble),
a function is created.

Idempotent. Mangled names are applied as they are; Ghidra's demangler is not run.

Usage: python tools/ghidra/apply_names.py [--dry-run] [--no-create] <names.tsv> [...]
"""
import collections, os, sys, time

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'pirlib'))
import paths
from gproj import open_pirates


def rows(path):
    with open(path, encoding='utf-8') as f:
        for line in f:
            if line.startswith('#') or not line.strip():
                continue
            rva, name = line.rstrip('\n').split('\t')[:2]
            yield int(rva, 16), name


def main():
    dry = '--dry-run' in sys.argv
    create = '--no-create' not in sys.argv
    files = [a for a in sys.argv[1:] if not a.startswith('--')]
    if not files:
        sys.exit(__doc__)
    t0 = time.time()
    st = collections.Counter()
    with open_pirates(readonly=dry) as (project, prog):
        from ghidra.program.model.symbol import SourceType, SymbolUtilities
        from ghidra.app.cmd.function import CreateFunctionCmd
        from ghidra.app.cmd.disassemble import DisassembleCommand
        from ghidra.util.task import ConsoleTaskMonitor

        base = int(prog.getImageBase().getOffset())
        space = prog.getAddressFactory().getDefaultAddressSpace()
        fm = prog.getFunctionManager()
        listing = prog.getListing()
        symtab = prog.getSymbolTable()
        mem = prog.getMemory()
        mon = ConsoleTaskMonitor()

        tx = None if dry else prog.startTransaction('apply names')
        try:
            for path in files:
                for rva, name in rows(path):
                    addr = space.getAddress(base + rva)
                    blk = mem.getBlock(addr)
                    if blk is None:
                        st['outside_memory'] += 1
                        continue
                    want = str(SymbolUtilities.replaceInvalidChars(name, True))
                    if create and blk.isExecute() and fm.getFunctionContaining(addr) is None:
                        st['fn_missing'] += 1
                        if not dry:
                            if listing.getInstructionAt(addr) is None:
                                DisassembleCommand(addr, None, True).applyTo(prog, mon)
                            if listing.getInstructionAt(addr) is not None and CreateFunctionCmd(addr).applyTo(prog, mon):
                                st['fn_created'] += 1
                            else:
                                st['fn_create_failed'] += 1
                    prim = symtab.getPrimarySymbol(addr)
                    if prim is not None and str(prim.getName()) == want:
                        st['already'] += 1
                        continue
                    st['named'] += 1
                    if prim is not None and prim.getSource() == SourceType.IMPORTED:
                        st['over_hand_name'] += 1
                    if dry:
                        continue
                    try:
                        fn = fm.getFunctionAt(addr)
                        if fn is not None:
                            old = None if prim is None or prim.getSource() == SourceType.DEFAULT else (str(prim.getName()), prim.getSource())
                            fn.setName(want, SourceType.IMPORTED)
                            if old and old[0] != want:
                                symtab.createLabel(addr, old[0], old[1])
                        else:
                            symtab.createLabel(addr, want, SourceType.IMPORTED).setPrimary()
                    except Exception as e:
                        st['failed'] += 1
                        print('  failed %x %s: %s' % (rva, name, e))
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
