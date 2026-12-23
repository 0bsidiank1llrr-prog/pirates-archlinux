"""Carry the IDA database's annotations (tools/idb/export_names.py) into the Ghidra project.

What is applied:

* every function name the database has (hand-set ones as IMPORTED, IDA's own library
  names as ANALYSIS); a function is created where Ghidra has none at that entry
* hand-set data and code labels
* each function's IDA type string and function comments, as a plate comment. The type
  string is the record of the calling convention (`__usercall ... @<eax>`) for LTCG
  functions; it is kept as text, not parsed into a Ghidra signature
* line comments (regular -> EOL, repeatable -> REPEATABLE)

Idempotent: a second run changes nothing. Types (build/idb/types.h) are not imported.

Usage: python tools/ghidra/apply_idb.py [--dry-run]
"""
import collections, os, sys, time

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'pirlib'))
import paths
from gproj import open_pirates


def unesc(s):
    out, i = [], 0
    while i < len(s):
        c = s[i]
        if c == '\\' and i + 1 < len(s):
            n = s[i + 1]
            out.append({'n': '\n', 't': '\t', '\\': '\\'}.get(n, '\\' + n))
            i += 2
        else:
            out.append(c)
            i += 1
    return ''.join(out)


def rows(name):
    if not paths.IDB:
        raise SystemExit('the IDA database is not addressed in target %r; '
                         'run with PIRATES_TARGET set to the one with idb = true' % paths.TARGET)
    with open(os.path.join(paths.IDB, name), encoding='utf-8') as f:
        for line in f:
            if line.startswith('#'):
                continue
            yield line.rstrip('\n').split('\t')


def main():
    dry = '--dry-run' in sys.argv
    t0 = time.time()
    st = collections.Counter()
    with open_pirates(readonly=dry) as (project, prog):
        from ghidra.program.model.symbol import SourceType, SymbolUtilities
        from ghidra.program.model.listing import CommentType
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

        def A(rva):
            return space.getAddress(base + rva)

        def clean(name):
            return str(SymbolUtilities.replaceInvalidChars(name, True))

        def set_comment(addr, kind, text):
            if listing.getCodeUnitAt(addr) is None:
                st['comment_no_codeunit'] += 1
                return
            if listing.getComment(kind, addr) == text:
                return
            st['comments_set'] += 1
            if not dry:
                listing.setComment(addr, kind, text)

        tx = None if dry else prog.startTransaction('apply idb')
        try:
            # functions: names, creation, plate comments
            for rva, end, user, lib, name, ty, rcmt, cmt in rows('functions.tsv'):
                addr = A(int(rva, 16))
                if not mem.contains(addr):
                    st['fn_outside_memory'] += 1
                    continue
                fn = fm.getFunctionAt(addr)
                if fn is None:
                    st['fn_missing_in_ghidra'] += 1
                    if dry:
                        continue
                    if listing.getInstructionAt(addr) is None:
                        DisassembleCommand(addr, None, True).applyTo(prog, mon)
                    if not CreateFunctionCmd(addr).applyTo(prog, mon):
                        st['fn_create_failed'] += 1
                        continue
                    fn = fm.getFunctionAt(addr)
                    st['fn_created'] += 1
                user = user == '1'
                dummy = name.startswith(('sub_', 'nullsub_', 'j_', 'unknown_libname_'))
                if not dummy:
                    want = clean(name)
                    if str(fn.getName()) != want:
                        st['fn_renamed_user' if user else 'fn_renamed_lib'] += 1
                        if not dry:
                            try:
                                fn.setName(want, SourceType.IMPORTED if user else SourceType.ANALYSIS)
                            except Exception as e:
                                st['fn_rename_failed'] += 1
                                print('  rename failed %s %s: %s' % (rva, name, e))
                plate = []
                if user and ty:
                    plate.append('IDA: ' + unesc(ty))
                for c in (rcmt, cmt):
                    if c:
                        plate.append(unesc(c))
                if plate:
                    set_comment(addr, CommentType.PLATE, '\n'.join(plate))

            # hand-set labels that are not function entries
            for rva, kind, user, name in rows('names.tsv'):
                if user != '1' or kind == 'func':
                    continue
                addr = A(int(rva, 16))
                if not mem.contains(addr):
                    st['label_outside_memory'] += 1
                    continue
                want = clean(name)
                prim = symtab.getPrimarySymbol(addr)
                if prim is not None and str(prim.getName()) == want:
                    continue
                st['labels_set'] += 1
                if not dry:
                    try:
                        s = symtab.createLabel(addr, want, SourceType.IMPORTED)
                        s.setPrimary()
                    except Exception as e:
                        st['label_failed'] += 1
                        print('  label failed %s %s: %s' % (rva, name, e))

            for rva, rep, text in rows('comments.tsv'):
                addr = A(int(rva, 16))
                if not mem.contains(addr):
                    continue
                set_comment(addr, CommentType.REPEATABLE if rep == '1' else CommentType.EOL, unesc(text))
        finally:
            if tx is not None:
                prog.endTransaction(tx, True)
        if not dry:
            project.save(prog)
        print('functions now %d' % fm.getFunctionCount())

    print('%s in %.1f min' % ('dry run' if dry else 'applied', (time.time() - t0) / 60.0))
    for k in sorted(st):
        print('  %-22s %d' % (k, st[k]))


if __name__ == '__main__':
    main()
