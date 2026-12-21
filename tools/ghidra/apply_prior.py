"""Lay the other projects' mined facts (build/prior/<project>.tsv) over the target's Ghidra project.

Rows: va, image, kind, name, type, note, source (tools written by the mining pass; see NOTES).
An address for the gog image is used as it is; one for the retail image goes through the
retail05 -> gog map (tools/map/maplib.py) and is dropped when the map has no answer; steam and
unknown rows are skipped.

    func / data / vtable with a name   becomes the primary name where the project has only a default
                                       name (FUN_, DAT_, ...); otherwise a secondary label. Names are
                                       prefixed-free but sanitised; a hand name (Adam Milazzo's) is never
                                       replaced.
    every row with a note or type      a comment "<project>: [type] note (source)": the plate comment of
                                       the function at a func row, a pre-comment at any other address.

These are other people's readings, not measurements: the comment says whose. Idempotent.

Usage: python tools/ghidra/apply_prior.py [--dry-run] <project> [...]      e.g. pemf pvp unbound
"""
import collections, os, re, sys, time

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'pirlib'))
sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'map'))
import paths
from gproj import open_pirates

DEFAULT = ('FUN_', 'DAT_', 'PTR_', 'LAB_', 'thunk_FUN_', 'UNK_', 'BYTE_', 'WORD_', 'DWORD_', 'FLOAT_', 's_', 'u_', 'switchD')


def main():
    dry = '--dry-run' in sys.argv
    projects = [a for a in sys.argv[1:] if not a.startswith('--')]
    if not projects:
        sys.exit(__doc__)
    import maplib
    mp = maplib.Map()
    t0 = time.time()
    st = collections.Counter()
    with open_pirates(readonly=dry) as (project, prog):
        from ghidra.program.model.symbol import SourceType, SymbolUtilities
        from ghidra.program.model.listing import CodeUnit

        base = int(prog.getImageBase().getOffset())
        space = prog.getAddressFactory().getDefaultAddressSpace()
        fm = prog.getFunctionManager()
        listing = prog.getListing()
        symtab = prog.getSymbolTable()
        mem = prog.getMemory()
        tx = None if dry else prog.startTransaction('apply prior')
        try:
            for proj in projects:
                path = os.path.join(paths.BUILD, 'prior', proj + '.tsv')
                for line in open(path, encoding='utf-8', errors='replace'):
                    if line.startswith('#') or not line.strip():
                        continue
                    r = line.rstrip('\n').split('\t')
                    if len(r) < 7:
                        st['bad_row'] += 1
                        continue
                    va, image, kind, name, typ, note, source = r[:7]
                    try:
                        rva = int(va, 16) - 0x400000
                    except ValueError:
                        st['bad_va'] += 1
                        continue
                    if image == 'retail':
                        b = mp.fn(rva)
                        if b is None:
                            b = mp.code(rva)
                        if b is None:
                            b = mp.data(rva)
                        if b is None:
                            st[proj + ' retail_unmapped'] += 1
                            continue
                        rva = b
                    elif image == 'steam' and '--steam-is-gog' in sys.argv:
                        pass                          # the Steam exe unpacks to the gog code at the same addresses (NOTES)
                    elif image != 'gog':
                        st[proj + ' skipped_' + image] += 1
                        continue
                    addr = space.getAddress(base + rva)
                    if not mem.contains(addr):
                        st[proj + ' outside_memory'] += 1
                        continue
                    st[proj + ' rows'] += 1
                    name = name.strip()
                    if name.startswith('mod:'):       # the other project's own things, not the game's
                        continue
                    if name and kind in ('func', 'data', 'vtable') and re.match(r'^[A-Za-z_~?][\w:~<>@?$.\[\]]*$', name) \
                            and not name.startswith(DEFAULT) and not re.match(r'^(sub|loc|off|unk|byte|word|dword)_[0-9A-Fa-f]+$', name):
                        want = str(SymbolUtilities.replaceInvalidChars(name, True))
                        prim = symtab.getPrimarySymbol(addr)
                        cur = str(prim.getName()) if prim is not None else ''
                        if cur != want and symtab.getSymbol(want, addr, None) is None:
                            if not dry:
                                try:
                                    s = symtab.createLabel(addr, want, SourceType.IMPORTED)
                                    if prim is None or cur.startswith(DEFAULT) or prim.getSource() == SourceType.DEFAULT \
                                            or prim.getSource() == SourceType.ANALYSIS and cur.startswith(('FUN_', 'DAT_')):
                                        s.setPrimary()
                                        st[proj + ' named'] += 1
                                    else:
                                        st[proj + ' second_name'] += 1
                                except Exception:
                                    st[proj + ' name_failed'] += 1
                            else:
                                st[proj + ' would_name'] += 1
                    text = ' '.join(x for x in (('[%s]' % typ) if typ else '', note) if x).strip()
                    if not text:
                        continue
                    text = '%s: %s (%s)' % (proj, text, source)
                    fn = fm.getFunctionAt(addr) if kind == 'func' else None
                    if fn is not None:
                        old = fn.getComment() or ''
                        if text not in old:
                            st[proj + ' fn_comments'] += 1
                            if not dry:
                                fn.setComment((str(old) + '\n' + text).strip())
                    else:
                        cu = listing.getCodeUnitContaining(addr)
                        if cu is None:
                            st[proj + ' no_code_unit'] += 1
                            continue
                        a2 = cu.getMinAddress()
                        old = listing.getComment(CodeUnit.PRE_COMMENT, a2) or ''
                        if text not in old:
                            st[proj + ' comments'] += 1
                            if not dry:
                                listing.setComment(a2, CodeUnit.PRE_COMMENT, (str(old) + '\n' + text).strip())
        finally:
            if tx is not None:
                prog.endTransaction(tx, True)
        if not dry:
            project.save(prog)
    print('%s in %.1f min' % ('dry run' if dry else 'applied', (time.time() - t0) / 60.0))
    for k in sorted(st):
        print('  %-28s %d' % (k, st[k]))


if __name__ == '__main__':
    main()
