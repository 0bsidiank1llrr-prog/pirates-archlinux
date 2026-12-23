"""Rebuild the IDA database's local types in the target's Ghidra project and type its globals.

Input: build/idb/types.json and datatypes.tsv (tools/idb/export_types.py). Types go into the
/idb category. A struct is created at IDA's size and each member is placed at IDA's offset,
so the layout is IDA's whatever happens to a member's type: a member whose type cannot be
rebuilt at the right size becomes undefined bytes of that size, keeping its name, with IDA's
type in the comment. A name the project already has as a real (non-empty) library type of
the same size is not rebuilt; the library's wins.

Data: each typed data item is placed at its address in this target (through the map when the
target is not the database's own), if the bytes there are not code.

Idempotent. Usage: python tools/types/import_idb_types.py [--dry-run]
"""
import collections, json, os, sys, time

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'pirlib'))
sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'ghidra'))
sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'map'))
import paths
from gproj import open_pirates


def main():
    dry = '--dry-run' in sys.argv
    src = os.path.join(paths.BUILD, 'idb')
    types = json.load(open(os.path.join(src, 'types.json'), encoding='utf-8'))
    byname = {t['name']: t for t in types}
    own = bool(paths.TARGETS[paths.TARGET].get('idb'))
    mp = None
    if not own:
        import maplib
        mp = maplib.Map()
    t0 = time.time()
    st = collections.Counter()

    with open_pirates(readonly=dry) as (project, prog):
        import java.util
        from ghidra.program.model.data import (
            CategoryPath, StructureDataType, UnionDataType, EnumDataType, TypedefDataType,
            PointerDataType, ArrayDataType, DataTypeConflictHandler, Composite, Enum, TypeDef, Undefined,
            CharDataType, ByteDataType, SignedByteDataType, ShortDataType, UnsignedShortDataType,
            IntegerDataType, UnsignedIntegerDataType, LongLongDataType, UnsignedLongLongDataType,
            FloatDataType, DoubleDataType, BooleanDataType, VoidDataType, Undefined1DataType)
        from ghidra.program.model.symbol import SourceType

        dtm = prog.getDataTypeManager()
        listing = prog.getListing()
        base = int(prog.getImageBase().getOffset())
        space = prog.getAddressFactory().getDefaultAddressSpace()
        cat = CategoryPath('/idb')
        H = DataTypeConflictHandler.REPLACE_HANDLER
        built = {}

        def undefined(n):
            if n <= 0:
                return None
            return Undefined1DataType.dataType if n == 1 else ArrayDataType(Undefined1DataType.dataType, n, 1)

        def library(name, size):
            lst = java.util.ArrayList()
            dtm.findDataTypes(name, lst)
            for d in lst:
                if str(d.getCategoryPath()).startswith('/idb'):
                    continue
                if isinstance(d, (Composite, Enum, TypeDef)) and not (isinstance(d, Composite) and d.isNotYetDefined()):
                    if size is None or int(d.getLength()) == size:
                        return d
            return None

        def of(d):
            """Type descriptor -> Ghidra data type, or None."""
            k = d['k']
            if k == 'int':
                s = d.get('size')
                if s == 1:
                    return CharDataType.dataType if d.get('char') else (
                        SignedByteDataType.dataType if d.get('signed') else ByteDataType.dataType)
                if s == 2:
                    return ShortDataType.dataType if d.get('signed') else UnsignedShortDataType.dataType
                if s == 4:
                    return IntegerDataType.dataType if d.get('signed') else UnsignedIntegerDataType.dataType
                if s == 8:
                    return LongLongDataType.dataType if d.get('signed') else UnsignedLongLongDataType.dataType
                return undefined(s or 0)
            if k == 'bool':
                return BooleanDataType.dataType if d.get('size') == 1 else of({'k': 'int', 'size': d.get('size'), 'signed': True})
            if k == 'float':
                return {4: FloatDataType.dataType, 8: DoubleDataType.dataType}.get(d.get('size')) or undefined(d.get('size') or 0)
            if k == 'void':
                return VoidDataType.dataType
            if k == 'ptr':
                to = of(d['to']) if d['to']['k'] != 'func' else None
                return PointerDataType(to if to is not None else VoidDataType.dataType, 4)
            if k == 'arr':
                el = of(d['of'])
                if el is None or d['n'] <= 0 or el.getLength() <= 0:
                    return None
                return ArrayDataType(el, d['n'], el.getLength())
            if k == 'named':
                return named(d['name'], d.get('size'))
            if k == 'func':
                return None
            return undefined(d.get('size') or 0)

        def named(name, size):
            if name in built:
                return built[name]
            rec = byname.get(name)
            lib = library(name, rec['size'] if rec else size)
            if lib is not None:
                built[name] = lib
                st['library_type_kept'] += rec is not None
                return lib
            if rec is None:
                st['unknown_name'] += 1
                built[name] = undefined(size or 0)
                return built[name]
            kind = rec['kind']
            if kind in ('struct', 'union'):
                size_ = rec['size'] or 0
                dt = StructureDataType(cat, name, size_) if kind == 'struct' else UnionDataType(cat, name)
                dt = dtm.addDataType(dt, H) if not dry else dt
                built[name] = dt                      # before the members: a struct may point at itself
                for m in rec['members']:
                    off, n = m['offset_bits'] // 8, m['size_bits'] // 8
                    if m['offset_bits'] % 8 or m['size_bits'] % 8 or m.get('bitfield') or n == 0:
                        st['member_bitfield_skipped'] += 1
                        continue
                    mt = of(m['type'])
                    cmt = m['cmt'] or None
                    if mt is None or mt.getLength() != n:
                        mt = undefined(n)
                        cmt = ('IDA: %s%s' % (json.dumps(m['type']), ('; ' + m['cmt']) if m['cmt'] else ''))[:500]
                        st['member_as_bytes'] += 1
                    try:
                        if kind == 'struct':
                            dt.replaceAtOffset(off, mt, n, m['name'] or None, cmt)
                        else:
                            dt.add(mt, n, m['name'] or None, cmt)
                        st['members'] += 1
                    except Exception as e:
                        st['member_failed'] += 1
                        if st['member_failed'] <= 5:
                            print('  member failed %s.%s: %s' % (name, m['name'], e))
                st[kind] += 1
                return dt
            if kind == 'enum':
                dt = EnumDataType(cat, name, rec['size'] or 4)
                mask = (1 << (8 * (rec['size'] or 4))) - 1
                for m in rec['members']:
                    try:
                        dt.add(m['name'], m['value'] & mask, m['cmt'] or None)
                    except Exception:
                        st['enum_member_failed'] += 1
                dt = dtm.addDataType(dt, H) if not dry else dt
                built[name] = dt
                st['enum'] += 1
                return dt
            tgt = rec.get('target')
            inner = of(tgt) if tgt else None
            if inner is None:
                inner = undefined(rec['size'] or 0)
                if inner is None:
                    built[name] = None
                    st['typedef_unresolved'] += 1
                    return None
            built[name] = None                        # guards a typedef that names itself
            dt = TypedefDataType(cat, name, inner)
            dt = dtm.addDataType(dt, H) if not dry else dt
            built[name] = dt
            st['typedef'] += 1
            return dt

        tx = None if dry else prog.startTransaction('import idb types')
        try:
            for t in types:
                named(t['name'], t['size'])

            mem = prog.getMemory()
            with open(os.path.join(src, 'datatypes.tsv'), encoding='utf-8') as f:
                for line in f:
                    if line.startswith('#'):
                        continue
                    rva, size, name, d = line.rstrip('\n').split('\t')
                    rva, size = int(rva, 16), int(size, 16)
                    st['data_items'] += 1
                    b = rva if own else mp.data(rva)
                    if b is None:
                        st['data_unmapped'] += 1
                        continue
                    dt = of(json.loads(d))
                    if dt is None or dt.getLength() <= 0 or dt.getLength() != size:
                        st['data_type_unusable'] += 1
                        continue
                    addr = space.getAddress(base + b)
                    end = addr.add(size - 1)
                    if not mem.contains(addr) or not mem.contains(end):
                        st['data_outside_memory'] += 1
                        continue
                    if listing.getInstructionContaining(addr) is not None:
                        st['data_on_code'] += 1
                        continue
                    cur = listing.getDataAt(addr)
                    if cur is not None and cur.getDataType().isEquivalent(dt):
                        st['data_already'] += 1
                        continue
                    if dry:
                        st['data_would_set'] += 1
                        continue
                    try:
                        listing.clearCodeUnits(addr, end, False)
                        listing.createData(addr, dt)
                        st['data_set'] += 1
                    except Exception as e:
                        st['data_failed'] += 1
                        if st['data_failed'] <= 5:
                            print('  data failed %x %s: %s' % (b, name, e))
            # Function prototypes, with explicit storage for every parameter: IDA's record of
            # where each argument lives is the only description of the LTCG functions' private
            # calling conventions. Library functions are left to their vendor symbols.
            from ghidra.program.model.listing import ParameterImpl, ReturnParameterImpl, VariableStorage, Function
            from ghidra.program.model.data import Float10DataType
            UPD = Function.FunctionUpdateType.CUSTOM_STORAGE
            fm = prog.getFunctionManager()
            libfn = set()
            owners = os.path.join(paths.LIBMATCH, 'owners.tsv')
            if os.path.exists(owners):
                for line in open(owners, encoding='utf-8', errors='replace'):
                    r = line.split('\t')
                    if not line.startswith('#') and r[2] not in ('unclaimed', 'thunk'):
                        libfn.add(int(r[0], 16))
            CCNAME = {'cdecl': '__cdecl', 'cdecl_ellipsis': '__cdecl', 'cc0x20': '__cdecl', 'stdcall': '__stdcall',
                      'thiscall': '__thiscall', 'fastcall': '__fastcall'}
            PURGES = ('stdcall', 'thiscall', 'fastcall', 'userpurge')

            def storage(l, dt):
                """-> (VariableStorage, data type) or None."""
                if 'reg' in l:
                    reg = prog.getRegister(l['reg'].upper())
                    if reg is None:
                        return None
                    n = int(reg.getMinimumByteSize())
                    if l['reg'].lower().startswith('st'):
                        return VariableStorage(prog, [reg]), Float10DataType.dataType
                    if dt is None or dt.getLength() != n:
                        dt = undefined(n)
                    return VariableStorage(prog, [reg]), dt
                if 'stk' in l:
                    if dt is None or dt.getLength() <= 0:
                        dt = undefined(4)
                    return VariableStorage(prog, l['stk'] + 4, dt.getLength()), dt
                return None

            sigfile = os.path.join(src, 'funcsigs.json')
            for rec in (json.load(open(sigfile, encoding='utf-8')) if os.path.exists(sigfile) else []):
                st['sigs'] += 1
                b = rec['rva'] if own else mp.fn(rec['rva'])
                if b is None:
                    st['sig_unmapped'] += 1
                    continue
                if b in libfn:
                    st['sig_library_skipped'] += 1
                    continue
                fn = fm.getFunctionAt(space.getAddress(base + b))
                if fn is None:
                    st['sig_no_function'] += 1
                    continue
                try:
                    if not rec['retloc']:
                        ret = ReturnParameterImpl(VoidDataType.dataType, VariableStorage.VOID_STORAGE, prog)
                    else:
                        got = storage(rec['retloc'], of(rec['ret']))
                        if got is None:
                            st['sig_return_unsupported'] += 1
                            continue
                        ret = ReturnParameterImpl(got[1], got[0], prog)
                    params, names, ok = java.util.ArrayList(), set(), True
                    for i, a in enumerate(rec['args']):
                        got = storage(a['loc'], of(a['type']))
                        if got is None:
                            ok = False
                            break
                        nm = a['name'] or ('a%d' % (i + 1))
                        while nm in names:
                            nm += '_'
                        names.add(nm)
                        params.add(ParameterImpl(nm, got[1], got[0], prog))
                    if not ok:
                        st['sig_arg_unsupported'] += 1
                        continue
                    if dry:
                        st['sig_would_set'] += 1
                        continue
                    fn.updateFunction(CCNAME.get(rec['cc']), ret, params, UPD, True, SourceType.IMPORTED)
                    fn.setVarArgs('ellipsis' in rec['cc'])
                    fn.setStackPurgeSize(rec['stkargs'] if rec['cc'] in PURGES else 0)
                    st['sig_set'] += 1
                except Exception as e:
                    st['sig_failed'] += 1
                    if st['sig_failed'] <= 8:
                        print('  signature failed %x %s: %s' % (b, rec['s'][:80], e))
        finally:
            if tx is not None:
                prog.endTransaction(tx, True)
        if not dry:
            project.save(prog)

    print('%s in %.1f min' % ('dry run' if dry else 'applied', (time.time() - t0) / 60.0))
    for k in sorted(st):
        print('  %-24s %d' % (k, st[k]))


if __name__ == '__main__':
    main()
