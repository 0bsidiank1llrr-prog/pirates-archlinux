"""Demangle the vendor symbols and apply what they say.

tools/ghidra/apply_names.py puts the libraries' mangled names on their functions. A mangled
MSVC name is a complete declaration: class, calling convention, return and parameter types.
This runs Ghidra's Microsoft demangler over every function whose name starts with '?', which
moves the function into its class namespace and gives it that signature, with the parameter
types resolved against the library types (tools/types/import_types.py: run that first).
The mangled name stays on the address as a secondary label.

Idempotent: a function that no longer has a mangled primary name is left alone.

Usage: python tools/ghidra/demangle.py [--dry-run]
"""
import collections, os, sys, time

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'pirlib'))
import paths
from gproj import open_pirates


def main():
    dry = '--dry-run' in sys.argv
    t0 = time.time()
    st = collections.Counter()
    with open_pirates(readonly=dry) as (project, prog):
        from ghidra.app.util.demangler import DemanglerUtil, DemanglerOptions
        from ghidra.program.model.symbol import SourceType
        from ghidra.util.task import ConsoleTaskMonitor

        mon = ConsoleTaskMonitor()
        fm = prog.getFunctionManager()
        symtab = prog.getSymbolTable()
        opts = DemanglerOptions()
        opts.setApplySignature(True)
        opts.setDoDisassembly(False)
        todo = []
        for fn in fm.getFunctions(True):
            name = str(fn.getName())
            if name.startswith('?'):
                todo.append((fn.getEntryPoint(), name))
        st['mangled'] = len(todo)
        tx = None if dry else prog.startTransaction('demangle')
        try:
            for addr, name in todo:
                try:
                    objs = DemanglerUtil.demangle(prog, name, addr)
                except Exception:
                    objs = None
                if not objs:
                    st['not_demangled'] += 1
                    continue
                if dry:
                    st['would_apply'] += 1
                    continue
                d = objs[0]
                try:
                    ok = d.applyTo(prog, addr, opts, mon)
                except Exception as e:
                    ok = False
                    if st['apply_failed'] < 5:
                        print('  %s %s: %s' % (addr, name, e))
                st['applied' if ok else 'apply_failed'] += 1
                if ok and symtab.getSymbol(name, addr, None) is None:
                    try:
                        symtab.createLabel(addr, name, SourceType.IMPORTED)
                    except Exception:
                        st['mangled_label_failed'] += 1
        finally:
            if tx is not None:
                prog.endTransaction(tx, True)
        if not dry:
            project.save(prog)
    print('%s in %.1f min' % ('dry run' if dry else 'applied', (time.time() - t0) / 60.0))
    for k in sorted(st):
        print('  %-20s %d' % (k, st[k]))


if __name__ == '__main__':
    main()
