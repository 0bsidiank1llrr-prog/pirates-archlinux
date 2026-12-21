"""Dump Adam Milazzo's annotations out of the IDA database into flat files.

The database is the only source of prior names for this image. It is read through idalib
(the `idapro` module) from a scratch copy, so the tracked pirates.idb / pirates.i64 are
never written. Output, in build/idb/:

* names.tsv     -- every name: rva, kind (func/data), user (1 = set by a person, 0 = IDA's
                   own dummy or library name), name
* functions.tsv -- per function: rva, end, user, name, type string, repeatable/regular comment
* types.h       -- the local type library as C declarations
* comments.tsv  -- every non-function comment: rva, repeatable flag, text

Usage: python tools/idb/export_names.py [path-to-.i64-or-.idb]
"""
import os, shutil, sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'pirlib'))
import paths


def esc(s):
    return (s or '').replace('\\', '\\\\').replace('\t', '\\t').replace('\r', '').replace('\n', '\\n')


def main():
    src = sys.argv[1] if len(sys.argv) > 1 else os.path.join(paths.ROOT, 'pirates.i64')
    out = os.path.join(paths.BUILD, 'idb')
    work = os.path.join(paths.SCRATCH, 'idb')
    os.makedirs(out, exist_ok=True)
    os.makedirs(work, exist_ok=True)
    db = os.path.join(work, os.path.basename(src))
    shutil.copyfile(src, db)

    import idapro
    rc = idapro.open_database(db, False)
    if rc != 0:
        raise SystemExit('open_database failed: %r' % rc)
    try:
        import idautils, idc, ida_bytes, ida_funcs, ida_nalt, ida_typeinf, ida_kernwin
        base = ida_nalt.get_imagebase()
        print('IDA %s  image base %#x' % (ida_kernwin.get_kernel_version(), base))
        n_names = n_user = n_funcs = n_ufuncs = n_typed = n_cmt = 0

        with open(os.path.join(out, 'names.tsv'), 'w', encoding='utf-8') as f:
            f.write('#rva\tkind\tuser\tname\n')
            for ea, name in idautils.Names():
                fl = ida_bytes.get_flags(ea)
                user = 1 if ida_bytes.has_user_name(fl) else 0
                kind = 'func' if ida_funcs.get_func(ea) and ida_funcs.get_func(ea).start_ea == ea else \
                       ('code' if ida_bytes.is_code(fl) else 'data')
                f.write('%x\t%s\t%d\t%s\n' % (ea - base, kind, user, name))
                n_names += 1
                n_user += user

        with open(os.path.join(out, 'functions.tsv'), 'w', encoding='utf-8') as f:
            f.write('#rva\tend\tuser\tlib\tname\ttype\trcmt\tcmt\n')
            for ea in idautils.Functions():
                fn = ida_funcs.get_func(ea)
                fl = ida_bytes.get_flags(ea)
                user = 1 if ida_bytes.has_user_name(fl) else 0
                lib = 1 if fn.flags & ida_funcs.FUNC_LIB else 0
                ty = idc.get_type(ea) or ''
                f.write('%x\t%x\t%d\t%d\t%s\t%s\t%s\t%s\n'
                        % (ea - base, fn.end_ea - base, user, lib, idc.get_func_name(ea), esc(ty),
                           esc(idc.get_func_cmt(ea, 1)), esc(idc.get_func_cmt(ea, 0))))
                n_funcs += 1
                n_ufuncs += user
                n_typed += 1 if ty else 0

        with open(os.path.join(out, 'comments.tsv'), 'w', encoding='utf-8') as f:
            f.write('#rva\trepeatable\ttext\n')
            for seg in idautils.Segments():
                for ea in idautils.Heads(seg, idc.get_segm_end(seg)):
                    for rep in (0, 1):
                        c = ida_bytes.get_cmt(ea, bool(rep))
                        if c:
                            f.write('%x\t%d\t%s\n' % (ea - base, rep, esc(c)))
                            n_cmt += 1

        n_types = 0
        with open(os.path.join(out, 'types.h'), 'w', encoding='utf-8') as f:
            til = ida_typeinf.get_idati()
            limit = ida_typeinf.get_ordinal_limit(til) if hasattr(ida_typeinf, 'get_ordinal_limit') \
                else ida_typeinf.get_ordinal_qty(til)
            flags = (ida_typeinf.PRTYPE_DEF | ida_typeinf.PRTYPE_MULTI | ida_typeinf.PRTYPE_TYPE |
                     ida_typeinf.PRTYPE_SEMI)
            for o in range(1, limit):
                tif = ida_typeinf.tinfo_t()
                if not tif.get_numbered_type(til, o):
                    continue
                nm = tif.get_type_name() or ('__ord%d' % o)
                txt = tif._print(nm, flags)
                f.write('/* %d */\n%s\n\n' % (o, txt))
                n_types += 1

        print('names      %d (%d user)' % (n_names, n_user))
        print('functions  %d (%d user-named, %d typed)' % (n_funcs, n_ufuncs, n_typed))
        print('comments   %d' % n_cmt)
        print('types      %d' % n_types)
        print('-> %s' % out)
    finally:
        idapro.close_database(False)


if __name__ == '__main__':
    main()
