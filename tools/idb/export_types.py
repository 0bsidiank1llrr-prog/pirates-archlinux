"""Dump the IDA database's local types and typed data items as structure, not as C text.

types.h (export_names.py) is IDA's own C dialect and needs a parser that agrees with it.
This writes what IDA knows directly: every local type with its size and, for structs and
unions, each member's offset, size, name, comment and a type descriptor; enum members with
their values; and every data item that carries a type. A consumer rebuilds the layouts
from the offsets and cannot get them wrong.

Type descriptor (JSON): {"k": "int", "size", "signed"} | "float" | "bool" | "void" |
{"k": "ptr", "to": d} | {"k": "arr", "n", "of": d} | {"k": "named", "name", "size"} |
{"k": "func", "s": text} | {"k": "raw", "size", "s": text}.

Output, in build/idb/ (addresses are retail05's):
    types.json       [{ordinal, name, kind: struct|union|enum|typedef|other, size, ...}]
    datatypes.tsv    rva, item size, name, type descriptor
Usage: python tools/idb/export_types.py [path-to-.i64-or-.idb]
"""
import json, os, shutil, sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'pirlib'))
import paths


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
        import idautils, idc, ida_bytes, ida_nalt, ida_typeinf
        base = ida_nalt.get_imagebase()
        BAD = ida_typeinf.BADSIZE if hasattr(ida_typeinf, 'BADSIZE') else 0xffffffffffffffff

        def size_of(t):
            s = t.get_size()
            return None if s in (BAD, 0xffffffff, 0xffffffffffffffff) else int(s)

        def desc(t, depth=0):
            name = t.get_type_name()
            if name:
                return {'k': 'named', 'name': name, 'size': size_of(t)}
            if t.is_ptr():
                return {'k': 'ptr', 'to': desc(t.get_pointed_object(), depth + 1)}
            if t.is_array():
                return {'k': 'arr', 'n': int(t.get_array_nelems()), 'of': desc(t.get_array_element(), depth + 1)}
            if t.is_func():
                return {'k': 'func', 's': t.dstr()}
            if t.is_void():
                return {'k': 'void'}
            if t.is_bool():
                return {'k': 'bool', 'size': size_of(t)}
            if t.is_floating():
                return {'k': 'float', 'size': size_of(t)}
            if t.is_integral():
                return {'k': 'int', 'size': size_of(t), 'signed': bool(t.is_signed()), 'char': bool(t.is_char())}
            return {'k': 'raw', 'size': size_of(t), 's': t.dstr()}

        til = ida_typeinf.get_idati()
        limit = ida_typeinf.get_ordinal_limit(til) if hasattr(ida_typeinf, 'get_ordinal_limit') \
            else ida_typeinf.get_ordinal_qty(til)
        types = []
        for o in range(1, limit):
            t = ida_typeinf.tinfo_t()
            if not t.get_numbered_type(til, o):
                continue
            rec = {'ordinal': o, 'name': t.get_type_name() or ('__ord%d' % o), 'size': size_of(t)}
            if t.is_struct() or t.is_union():
                rec['kind'] = 'union' if t.is_union() else 'struct'
                udt = ida_typeinf.udt_type_data_t()
                t.get_udt_details(udt)
                rec['members'] = []
                for m in udt:
                    rec['members'].append({
                        'name': m.name, 'offset_bits': int(m.offset), 'size_bits': int(m.size),
                        'cmt': m.cmt or '', 'type': desc(m.type),
                        'bitfield': bool(m.type.is_bitfield()) if hasattr(m.type, 'is_bitfield') else False})
            elif t.is_enum():
                rec['kind'] = 'enum'
                ei = ida_typeinf.enum_type_data_t()
                t.get_enum_details(ei)
                rec['bitmask'] = bool(ei.is_bf()) if hasattr(ei, 'is_bf') else False
                rec['members'] = [{'name': m.name, 'value': int(m.value), 'cmt': m.cmt or ''} for m in ei]
            elif t.is_typedef() if hasattr(t, 'is_typedef') else False:
                rec['kind'] = 'typedef'
                rec['s'] = t.dstr()
            else:
                rec['kind'] = 'other'
            if rec['kind'] in ('typedef', 'other'):
                # what the name stands for: the type one level down
                u = ida_typeinf.tinfo_t()
                nm = None
                try:
                    nm = t.get_next_type_name()
                except Exception:
                    pass
                if nm and u.get_named_type(til, nm):
                    rec['target'] = {'k': 'named', 'name': nm, 'size': size_of(u)}
                else:
                    c = ida_typeinf.tinfo_t(t)
                    rec['target'] = None
                    txt = t._print(None, ida_typeinf.PRTYPE_DEF | ida_typeinf.PRTYPE_1LINE) if hasattr(t, '_print') else ''
                    rec['decl'] = txt
                    # resolve the alias by size and class where it is a scalar
                    if c.is_ptr():
                        rec['target'] = {'k': 'ptr', 'to': desc(c.get_pointed_object())}
                    elif c.is_array():
                        rec['target'] = {'k': 'arr', 'n': int(c.get_array_nelems()), 'of': desc(c.get_array_element())}
                    elif c.is_func():
                        rec['target'] = {'k': 'func', 's': c.dstr()}
                    elif c.is_floating():
                        rec['target'] = {'k': 'float', 'size': size_of(c)}
                    elif c.is_bool():
                        rec['target'] = {'k': 'bool', 'size': size_of(c)}
                    elif c.is_integral():
                        rec['target'] = {'k': 'int', 'size': size_of(c), 'signed': bool(c.is_signed()),
                                         'char': bool(c.is_char())}
                    elif c.is_void():
                        rec['target'] = {'k': 'void'}
            types.append(rec)
        with open(os.path.join(out, 'types.json'), 'w', encoding='utf-8') as f:
            json.dump(types, f, indent=1)

        n_data = 0
        with open(os.path.join(out, 'datatypes.tsv'), 'w', encoding='utf-8') as f:
            f.write('#rva\tsize\tname\ttype\n')
            for seg in idautils.Segments():
                for ea in idautils.Heads(seg, idc.get_segm_end(seg)):
                    fl = ida_bytes.get_flags(ea)
                    if not ida_bytes.is_data(fl):
                        continue
                    t = ida_typeinf.tinfo_t()
                    ok = ida_nalt.get_tinfo(t, ea)
                    if not ok and ida_bytes.is_struct(fl):
                        oi = ida_nalt.opinfo_t()
                        if ida_bytes.get_opinfo(oi, ea, 0, fl) and t.get_type_by_tid(oi.tid):
                            ok = True
                            esz = size_of(t)
                            n = ida_bytes.get_item_size(ea) // esz if esz else 0
                            if n > 1:
                                f.write('%x\t%x\t%s\t%s\n' % (ea - base, ida_bytes.get_item_size(ea),
                                                              idc.get_name(ea) or '',
                                                              json.dumps({'k': 'arr', 'n': n, 'of': desc(t)})))
                                n_data += 1
                                continue
                    if not ok:
                        continue
                    f.write('%x\t%x\t%s\t%s\n' % (ea - base, ida_bytes.get_item_size(ea), idc.get_name(ea) or '',
                                                  json.dumps(desc(t))))
                    n_data += 1
        # Function prototypes, with where each argument lives. For the game's LTCG functions
        # that is the only record of their private calling conventions (__usercall).
        import ida_funcs, ida_idp
        CC = {ida_typeinf.CM_CC_CDECL: 'cdecl', ida_typeinf.CM_CC_STDCALL: 'stdcall',
              ida_typeinf.CM_CC_THISCALL: 'thiscall', ida_typeinf.CM_CC_FASTCALL: 'fastcall',
              ida_typeinf.CM_CC_SPECIAL: 'usercall', ida_typeinf.CM_CC_SPECIALP: 'userpurge',
              ida_typeinf.CM_CC_SPECIALE: 'usercall_ellipsis', ida_typeinf.CM_CC_ELLIPSIS: 'cdecl_ellipsis',
              ida_typeinf.CM_CC_PASCAL: 'pascal'}

        def loc(al, t):
            if al.is_reg1():
                n = size_of(t) or 4
                return {'reg': ida_idp.get_reg_name(al.reg1(), n if n in (1, 2, 4) else 4) or ('r%d' % al.reg1())}
            if al.is_reg2():
                return {'reg2': [ida_idp.get_reg_name(al.reg1(), 4), ida_idp.get_reg_name(al.reg2(), 4)]}
            if al.is_stkoff():
                return {'stk': int(al.stkoff())}
            return {}

        sigs = []
        for ea in idautils.Functions():
            t = ida_typeinf.tinfo_t()
            if not ida_nalt.get_tinfo(t, ea) or not t.is_func():
                continue
            fi = ida_typeinf.func_type_data_t()
            if not t.get_func_details(fi):
                continue
            s = t.dstr()
            if hasattr(fi, 'get_cc') or hasattr(fi, 'cc'):
                cc = (fi.get_cc() if hasattr(fi, 'get_cc') else fi.cc) & ida_typeinf.CM_CC_MASK
                ccname = CC.get(cc, 'cc%#x' % cc)
            else:                                     # the API has moved between versions: read the text
                ccname = next((n for k, n in (('__userpurge', 'userpurge'), ('__usercall', 'usercall'),
                                              ('__thiscall', 'thiscall'), ('__fastcall', 'fastcall'),
                                              ('__stdcall', 'stdcall'), ('__cdecl', 'cdecl')) if k in s), 'unknown')
            rec = {'rva': ea - base, 'cc': ccname, 's': s,
                   'ret': desc(fi.rettype), 'retloc': loc(fi.retloc, fi.rettype),
                   'stkargs': int(fi.stkargs), 'args': []}
            for a in fi:
                rec['args'].append({'name': a.name, 'type': desc(a.type), 'size': size_of(a.type),
                                    'loc': loc(a.argloc, a.type)})
            sigs.append(rec)
        with open(os.path.join(out, 'funcsigs.json'), 'w', encoding='utf-8') as f:
            json.dump(sigs, f, indent=1)

        import collections
        print('function prototypes %d: %s' % (len(sigs), dict(collections.Counter(r['cc'] for r in sigs))))
        print('types %d: %s' % (len(types), dict(collections.Counter(r['kind'] for r in types))))
        print('typed data items %d' % n_data)
        print('-> %s' % out)
    finally:
        idapro.close_database(False)


if __name__ == '__main__':
    main()
