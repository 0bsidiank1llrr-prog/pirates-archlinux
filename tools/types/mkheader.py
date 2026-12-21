"""Write IDA's game types and typed globals as C++ headers that compile with cl 13.10.

Input: build/idb/types.json, datatypes.tsv, names.tsv (tools/idb/export_types.py,
export_names.py). Output, generated and regenerable:

    build/idb/idb_types.h     every struct, union and enum the database defines for the game,
                              packed, each member at IDA's offset (gaps become _pad members),
                              followed by a compile-time check of its size
    build/idb/idb_globals.h   extern declarations of the hand-named, typed globals

A starting point for the reconstruction's own headers and what the pilot and the gate compile
against; not part of src/. A type the database only borrows from a library or from Windows
(it has no definition here) is written as bytes of the right size.

Usage: python tools/types/mkheader.py
"""
import json, os, re, sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'pirlib'))
import paths

KEYWORDS = {'class', 'this', 'new', 'delete', 'template', 'operator', 'private', 'public', 'protected',
            'virtual', 'friend', 'namespace', 'default', 'register', 'near', 'far', 'bool', 'int', 'char',
            'short', 'long', 'float', 'double', 'signed', 'unsigned', 'union', 'struct', 'enum', 'typename',
            'export', 'try', 'catch', 'throw', 'mutable', 'explicit', 'inline', 'static', 'const', 'volatile'}
INT = {(1, True): 'signed char', (1, False): 'unsigned char', (2, True): 'short', (2, False): 'unsigned short',
       (4, True): 'int', (4, False): 'unsigned int', (8, True): '__int64', (8, False): 'unsigned __int64'}


def ident(s, fallback):
    s = re.sub(r'\W', '_', s or '') or fallback
    if s[0].isdigit() or s in KEYWORDS:
        s = '_' + s
    return s


def main():
    src = os.path.join(paths.BUILD, 'idb')
    types = json.load(open(os.path.join(src, 'types.json'), encoding='utf-8'))
    byname = {t['name']: t for t in types}
    # Which names are the game's own: a struct / union / enum with members. Library names that
    # IDA carries (Windows, CRT, Direct3D) are recognised by living in its type libraries, which
    # shows here only as "defined but not ours"; the Ghidra import settled that by name against
    # the compiler's PDB, and the same rule is applied: skip names the SDK headers define.
    lib = set()
    libfile = os.path.join(paths.BUILD, 'types', 'libtypes.cpp')
    sdk = set()
    if os.path.exists(libfile):
        sdk = set(re.findall(r'^(?:class|struct|union) (\w+)\* volatile', open(libfile).read(), re.M))
    # Names the Windows / Direct3D / engine headers define themselves (found by compiling: tools/types/sdkcheck.py).
    # The game headers include <windows.h>, so these are used as they are, not redefined.
    sdkx = set()
    sx = os.path.join(paths.ROOT, 'checks', 'sdk_types.txt')
    if os.path.exists(sx):
        sdkx = {l.strip() for l in open(sx) if l.strip() and not l.startswith('#')}
    sdk |= sdkx
    own = {}
    for t in types:
        if t['kind'] in ('struct', 'union', 'enum') and t['members'] and t['name'] not in sdk \
                and not t['name'].startswith(('_', 'tag', '$')) and re.match(r'^[A-Za-z]\w*$', t['name']):
            # IDA's stand-ins for Windows macro groups (MACRO_NULL { NULL }, GENERIC_READ, ...): their members
            # are macros in the real headers. The game's own enumerators have lower-case letters (SF_Unknown11).
            if t['kind'] == 'enum' and (t['name'].startswith('MACRO_')
                                        or all(re.match(r'^[A-Z0-9_]+$', m['name']) for m in t['members'])):
                continue
            own[t['name']] = t
    out = []
    emitted, active = set(), set()

    def ctype(d, name):
        """-> (declaration text for a member of this type, size) or None."""
        k = d['k']
        if k == 'int':
            if d.get('char') and d.get('size') == 1:
                return 'char %s' % name
            t = INT.get((d.get('size'), bool(d.get('signed'))))
            return ('%s %s' % (t, name)) if t else None
        if k == 'bool':
            return ('bool %s' % name) if d.get('size') == 1 else ('int %s' % name)
        if k == 'float':
            return {4: 'float %s', 8: 'double %s'}.get(d.get('size'), '%s') % name if d.get('size') in (4, 8) else None
        if k == 'ptr':
            to = d['to']
            if to['k'] == 'named' and to['name'] in own:
                kw = {'struct': 'struct', 'union': 'union', 'enum': 'enum'}[own[to['name']]['kind']]
                return '%s %s* %s' % (kw, to['name'], name) if kw != 'enum' else 'int* %s' % name
            if to['k'] in ('int', 'bool', 'float'):
                inner = ctype(to, '')
                return ('%s* %s' % (inner.strip(), name)) if inner else 'void* %s' % name
            if to['k'] == 'ptr':
                inner = ctype(to, '')
                return ('%s* %s' % (inner.strip(), name)) if inner else 'void* %s' % name
            return 'void* %s' % name
        if k == 'arr':
            if d['n'] <= 0:
                return None
            return ctype(d['of'], '%s[%d]' % (name, d['n']))
        if k == 'named':
            t = own.get(d['name'])
            if t is None:
                return ('%s %s' % (d['name'], name)) if d['name'] in sdkx else None
            if t['kind'] == 'enum':
                if t['size'] == 4:
                    return 'enum %s %s' % (d['name'], name)
                it = INT.get((t['size'], True))
                return ('%s %s' % (it, name)) if it else None
            emit(d['name'])
            return '%s %s' % (d['name'], name)
        return None

    def emit(name):
        if name in emitted or name in active:
            return
        t = own[name]
        active.add(name)
        if t['kind'] == 'enum':
            lines = ['enum %s' % name, '{']
            for m in t['members']:
                v = m['value']
                if v >= 1 << 63:
                    v -= 1 << 64                      # IDA gives -1 as an unsigned 64-bit value
                elif v >= 1 << 31:
                    v -= 1 << 32
                vs = '(-2147483647 - 1)' if v == -(1 << 31) else '%d' % v
                lines.append('    %s = %s,%s' % (ident(m['name'], 'e'), vs, ('  // ' + m['cmt'].replace('\n', ' ')) if m['cmt'] else ''))
            lines.append('};')
        else:
            body, pos, used = [], 0, set()
            for i, m in enumerate(t['members']):
                off, n = m['offset_bits'] // 8, m['size_bits'] // 8
                if m['offset_bits'] % 8 or m['size_bits'] % 8 or n == 0:
                    continue
                nm = ident(m['name'], 'field_%X' % off)
                while nm in used:
                    nm += '_'
                used.add(nm)
                if t['kind'] == 'struct':
                    if off < pos:
                        continue                       # overlaps the previous member: IDA variant, skipped
                    if off > pos:
                        body.append('    unsigned char _pad_%X[%d];' % (pos, off - pos))
                decl = ctype(m['type'], nm)
                note = ''
                if decl is None:
                    decl = 'unsigned char %s[%d]' % (nm, n)
                    note = 'IDA: %s' % json.dumps(m['type'])
                cmt = '; '.join(x for x in (m['cmt'].replace('\n', ' '), note) if x)
                body.append('    %s;%s' % (decl, ('  // ' + cmt) if cmt else ''))
                if t['kind'] == 'struct':
                    pos = off + n
            if t['kind'] == 'struct' and t['size'] and pos < t['size']:
                body.append('    unsigned char _pad_%X[%d];' % (pos, t['size'] - pos))
            lines = ['%s %s' % (t['kind'], name), '{'] + body + ['};']
            if t['size']:
                lines.append('typedef char _check_size_%s[sizeof(%s) == %d ? 1 : -1];' % (name, name, t['size']))
        active.discard(name)
        emitted.add(name)
        out.append('\n'.join(lines))

    for name, t in own.items():
        if t['kind'] == 'enum':
            emit(name)
    fwd = ['%s %s;' % (t['kind'], n) for n, t in own.items() if t['kind'] != 'enum']
    for name, t in own.items():
        emit(name)

    with open(os.path.join(src, 'idb_types.h'), 'w', encoding='utf-8', newline='\n') as f:
        f.write('// Generated by tools/types/mkheader.py from the IDA database. Do not edit.\n')
        f.write('#pragma once\n#include <windows.h>\n\n#pragma pack(push, 1)\n\n')
        f.write('\n'.join(fwd) + '\n\n')
        f.write('\n\n'.join(out) + '\n\n#pragma pack(pop)\n')

    user = {int(r[0], 16) for r in (l.rstrip('\n').split('\t') for l in open(os.path.join(src, 'names.tsv'), encoding='utf-8'))
            if not r[0].startswith('#') and r[1] == 'data' and r[2] == '1'}
    n = 0
    with open(os.path.join(src, 'idb_globals.h'), 'w', encoding='utf-8', newline='\n') as f:
        f.write('// Generated by tools/types/mkheader.py from the IDA database. Do not edit.\n')
        f.write('#pragma once\n#include "idb_types.h"\n\n')
        for line in open(os.path.join(src, 'datatypes.tsv'), encoding='utf-8'):
            if line.startswith('#'):
                continue
            rva, size, name, d = line.rstrip('\n').split('\t')
            if int(rva, 16) not in user or not re.match(r'^[A-Za-z_]\w*$', name):
                continue
            decl = ctype(json.loads(d), name)
            if decl:
                f.write('extern %s;\n' % decl)
                n += 1
    print('%d types, %d globals -> %s' % (len(emitted), n, src))


if __name__ == '__main__':
    main()
