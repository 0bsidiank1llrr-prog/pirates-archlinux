#!/usr/bin/env python3
"""Generate src/game/GameGlobals.cpp: definitions for the externs of src/game/GameGlobals.h.

    python tools/modern/gen_globals.py [--check]

The original's globals exist in its image; the rebuilt game needs a definition of each. For every `extern` of the
header that no source file defines already, this writes one, with the original's initial value read from the gog
image (artifacts/target/gog/Pirates!.exe) at the global's address (checks/names/*.tsv, which holds the addresses
tools/quality/strip_address_comments.py moved out of the headers, else build/gog/idb/names.tsv):

    in .bss or all zero               a plain definition (zero, or the class's constructor, as the original's static
                                      initialiser did)
    numbers (int, float, char, enum)  a brace initialiser from the bytes
    strings (const char* elements)    string literals, when every pointer points at a NUL-terminated string
    a class type                      a plain definition: its constructor
    anything else                     not defined; listed in the report (structs with data, pointers that are not
                                      strings, unknown sizes, two names for one address, the CRT's own)

--check: report only, write nothing. The report goes to stdout and build/modern/globals_report.txt.
"""
import argparse
import bisect
import re
import struct
import sys
from pathlib import Path

import pefile

sys.path.insert(0, str(Path(__file__).resolve().parent))
from globals_survey import PRIM, struct_sizes_from_idb  # noqa: E402

ROOT = Path(__file__).resolve().parents[2]
HDR = ROOT / 'src' / 'game' / 'GameGlobals.h'
OUT = ROOT / 'src' / 'game' / 'GameGlobals.cpp'
OBJ_OUT = ROOT / 'src' / 'game' / 'GameObjects.cpp'
EXTERN_RE = re.compile(r'^extern\s+(?P<type>.+?)\s*\b(?P<name>\w+)\s*(?P<dims>(\[[^\]]*\])*)\s*;(?P<rest>.*)$')
CRT = {'_acmdln', '_adjust_fdiv'}
# Lower-case structs with a class member: what the image holds for them is the member's constructor's doing.
CLASS_LIKE = {'stringp'}
# Constructor arguments of class globals, from the original's dynamic initialisers (NOTES.md 2026-11-13, build).
CTOR_ARGS = {'g_assetNameCrc': '0xedb88320u', 'g_dialogFrameTexture': '"TBB.dds"'}  # 2bb8c0, 2baa50
# Rows of arrays the header leaves unbounded and whose next label is not where they end (NOTES.md 2026-11-13, build).
ROW_COUNTS = {'g_duelAnims': 97}  # DAN_VictoryIdle (96) is the last; g_duelMoveAnims follows at 323730
# Fields whose values are flags of an enum: written as its enumerators (NOTES.md 2026-11-13, globals audit).
FIELD_FLAGS = {('DuelAnimInfo', 'flags'): ('duel/Duel.h', 'eDuelAnimFlags')}
# Engine value classes the image holds initialised: their constructor's float arguments (globals audit).
VALUE_CLASSES = {'NiPoint2': 2, 'NiPoint3': 3, 'NiColor': 3, 'NiColorA': 4}
# Globals the original's C++ static initialisers compute (tools/modern/initializers.py lists the table): the value
# as the initialiser computes it.
REMARK_GROUPS = ['g_menuRemarkGroup', 'g_mainRemarkGroup', 'g_iniParserRemarkGroup', 'g_soundRemarkGroup']
DYNAMIC_INIT = {
    'g_mainThreadId': 'GetCurrentThreadId()',  # 2baf40
    # 2badd0: four String literals and the empty string
    'g_known3DSoundProviders': '{"DirectSound3D Hardware Support", "Dolby Surround", "Creative Labs EAX (TM)", '
                               '"Miles Fast 2D Positional Audio", ""}',
}
NUMERIC = {'char': 'b', 'signed char': 'b', 'unsigned char': 'B', 'bool': '?', 'short': 'h', 'unsigned short': 'H',
           'int': 'i', 'unsigned int': 'I', 'unsigned': 'I', 'long': 'i', 'unsigned long': 'I', 'DWORD': 'I',
           'BYTE': 'B', 'WORD': 'H', 'BOOL': 'i', 'float': 'f', 'double': 'd', 'size_t': 'I'}


def gog_names():
    """name -> gog rva: the lanes' names tables (checks/names/*.tsv: rva, kind, name, ...) first, then the database's."""
    out = {}
    for p in sorted((ROOT / 'checks' / 'names').glob('*.tsv')):
        for line in p.read_text(encoding='utf-8', errors='replace').splitlines():
            f = line.split('\t')
            if len(f) < 3 or line.startswith('#'):
                continue
            name = re.sub(r'^\?(\w+)@.*$', r'\1', f[2])  # a decorated name (`?g_x@@3HA`) names g_x
            if f[1] == 'data' and re.fullmatch(r'[0-9a-f]{4,6}', f[0]) and re.fullmatch(r'\w+', name):
                out.setdefault(name, int(f[0], 16))
    for line in (ROOT / 'build' / 'gog' / 'idb' / 'names.tsv').read_text(encoding='utf-8').splitlines()[1:]:
        f = line.split('\t')
        if len(f) >= 4 and f[1] == 'data' and f[2] == '1':  # named by a person, not an auto label
            out.setdefault(f[3], int(f[0], 16))
    return out


def defined_elsewhere():
    """Names defined at file scope in some .cpp under src/ (other than the generated file)."""
    out = {}
    pat = re.compile(r'^(?!extern\b|return\b|typedef\b|using\b|static_assert\b)(?:static\s+)?(?:const\s+)?'
                     r'[A-Za-z_][\w:<>,\* ]*?[\s\*&](?P<name>\w+)\s*(\[[^\]\n]*\]\s*)*(=[^=]|;|\{)')
    for p in (ROOT / 'src').rglob('*.cpp'):
        if p in (OUT, OBJ_OUT):
            continue
        for line in p.read_text(encoding='utf-8', errors='replace').splitlines():
            if not line or line[0] in ' \t/#}' or '(' in line.split('=')[0]:
                continue
            m = pat.match(line)
            if m:
                out.setdefault(m['name'], str(p.relative_to(ROOT)).replace('\\', '/'))
    return out


def type_index():
    """Class and struct names defined in src/ headers -> the header (root-relative, forward slashes)."""
    out = {}
    for p in sorted((ROOT / 'src').rglob('*.h')):
        rel = str(p.relative_to(ROOT / 'src')).replace('\\', '/')
        for m in re.finditer(r'^(?:class|struct)\s+(\w+)\b(?![^\n;]*;\s*$)[^\n;]*$', p.read_text(encoding='utf-8',
                             errors='replace'), re.M):
            out.setdefault(m.group(1), rel)
    return out


def c_string(b):
    out = []
    for ch in b:
        if ch == 0x5c:
            out.append('\\\\')
        elif ch == 0x22:
            out.append('\\"')
        elif 0x20 <= ch < 0x7f:
            out.append(chr(ch))
        elif ch == 0x0a:
            out.append('\\n')
        elif ch == 0x09:
            out.append('\\t')
        elif ch == 0x0d:
            out.append('\\r')
        else:
            out.append('\\%03o' % ch)
    return '"' + ''.join(out) + '"'


def number(fmt, raw, enum=None):
    v = struct.unpack('<' + fmt, raw)[0]
    if fmt == 'f':
        s = '%.9g' % v
        if 'e' not in s and '.' not in s and 'n' not in s:
            s += '.0'
        return s + 'f'
    if fmt == 'd':
        s = '%.17g' % v
        if 'e' not in s and '.' not in s and 'n' not in s:
            s += '.0'
        return s
    if fmt == '?':
        return 'true' if v else 'false'
    if enum:
        return f'static_cast<{enum}>({v})'
    if fmt in ('I',) and v > 0x7fffffff:
        return f'0x{v:x}u'
    return str(v)


def class_body(name, header):
    if not header:
        return None
    text = (ROOT / 'src' / header).read_text(encoding='utf-8', errors='replace')
    m = re.search(r'^(?:struct|class)\s+' + re.escape(name) + r'\b[^;{]*\{(.*?)^\};', text, re.M | re.S)
    return m.group(1) if m else None


def class_has_ctor(name, header):
    """A class with a constructor, a virtual function or a class member: its definition runs code."""
    body = class_body(name, header)
    if body is None:
        return True  # an engine type or one we cannot see: a class
    return bool(re.search(r'\b' + re.escape(name) + r'\s*\(|\bvirtual\b|\bString\b|Ptr\b|NiPointer', body))


def pod_fields(struct_name, header=None):
    """The fields of a struct of numbers: [(type, name, count, size, offset)], laid out as the compiler does
    (natural alignment); None when it has anything else."""
    body = class_body(struct_name, header or 'game/GameTypes.h')
    m = re.match(r'(.*)', body, re.S) if body is not None else None
    if not m:
        return None
    fields = []
    off = 0
    for line in m.group(1).splitlines():
        line = line.split('//')[0].strip()
        if not line:
            continue
        f = re.fullmatch(r'(?P<type>[\w ]+?(\s*\*)?)\s*(?<=[\s\*])(?P<name>\w+)\s*(?P<dims>(\[\s*\d+\s*\])*)\s*;', line)
        if not f:
            return None
        t = re.sub(r'\s*\*$', '*', f['type'].strip())
        if t == 'const char*':
            size, fmt = 4, 'S'
        elif t.startswith('enum '):
            size, fmt = 4, 'i'
        elif t in NUMERIC:
            fmt = NUMERIC[t]
            size = struct.calcsize('<' + fmt)
        else:
            return None
        count = 1
        for d in re.findall(r'\d+', f['dims']):
            count *= int(d)
        off = (off + size - 1) // size * size
        fields.append((t, f['name'], count if f['dims'] else 0, size, off, fmt))
        off += size * max(count, 1)
    align = max((f[3] for f in fields), default=1)
    return fields, (off + align - 1) // align * align


def enum_values(header, enum_name):
    """value -> enumerator of an enum in a src/ header (the first name of each value)."""
    text = (ROOT / 'src' / header).read_text(encoding='utf-8', errors='replace')
    m = re.search(r'\benum\s+' + re.escape(enum_name) + r'\b[^{]*\{(.*?)\}', text, re.S)
    out = {}
    for e in re.finditer(r'^\s*(\w+)\s*=\s*(0x[0-9a-fA-F]+|-?\d+)\s*,', m.group(1) if m else '', re.M):
        out.setdefault(int(e.group(2), 0), e.group(1))
    return out


def flags_text(v, names):
    """A flags value as its enumerators ORed (each a single bit), else the number."""
    if v == 0:
        return '0'
    parts = [names[b] for b in sorted(names) if b > 0 and b & (b - 1) == 0 and v & b]
    if sum(b for b in names if b > 0 and b & (b - 1) == 0 and v & b) != v:
        return str(v)
    return ' | '.join(parts)


def pod_initialiser(fields, raw, struct_name=None):
    parts = []
    for t, name, count, size, off, fmt in fields:
        enum = t[5:].strip() if t.startswith('enum ') else None
        if fmt == 'b' and count and t == 'char':
            # a name: its text when the rest is padding
            b = raw[off:off + count]
            text = b.split(b'\0')[0]
            if len(text) < count and not any(b[len(text):]) and all(0x20 <= c < 0x7f for c in text):
                parts.append(c_string(text))
                continue
        if not count and (struct_name, name) in FIELD_FLAGS:
            names = enum_values(*FIELD_FLAGS[(struct_name, name)])
            parts.append(flags_text(struct.unpack('<' + fmt, raw[off:off + size])[0], names))
            continue
        if fmt == 'S':
            vals = []
            for i in range(max(count, 1)):
                w = int.from_bytes(raw[off + i * 4:off + i * 4 + 4], 'little')
                s = STRING_AT(w) if w else None
                if w and s is None:
                    raise ValueError('a pointer that is not a string')
                vals.append('NULL' if s is None else c_string(s))
            parts.append(vals[0] if not count else '{' + ', '.join(vals) + '}')
            continue
        vals = [number(fmt, raw[off + i * size:off + (i + 1) * size], enum) for i in range(max(count, 1))]
        parts.append(vals[0] if not count else '{' + ', '.join(vals) + '}')
    return '{' + ', '.join(parts) + '}'


def probe_sizes(names_, includes):
    """sizeof each global and of its element, from the modern x86 compiler (the original's sizes): a probe .cpp
    with the generated file's includes, compiled with tools/modern/scan.py's flags, read back from the object."""
    import os
    import subprocess
    flags_file = ROOT / 'build' / 'modern' / 'flags.Win32.txt'
    if not flags_file.exists() or not names_:
        return {}
    exe, flags, inc = flags_file.read_text(encoding='utf-8').splitlines()[:3]
    src = ROOT / 'build' / 'modern' / 'sizeprobe.cpp'
    obj = ROOT / 'build' / 'modern' / 'sizeprobe.obj'
    lines = ['#include "game/GameGlobals.h"', '#include <type_traits>']
    lines += [f'#include {i}' for i in sorted(includes)]
    for i, n in enumerate(names_):
        # "name[0]": an array of unknown bound, probed for the size of one row
        base = n.split('[')[0]
        lines.append(f'extern "C" const unsigned int probe_{i}[2] = {{sizeof({n}), '
                     f'sizeof(std::remove_all_extents_t<decltype({base})>)}};')
    src.write_text('\n'.join(lines) + '\n', encoding='utf-8')
    env = dict(os.environ)
    env['INCLUDE'] = inc[len('INCLUDE='):]
    log = (ROOT / 'build' / 'modern' / f'probe_Win32.log').read_text(encoding='utf-8', errors='replace')
    m = re.search(r'^\s*ExternalIncludePath = (.*)$', log, re.M)
    env['EXTERNAL_INCLUDE'] = m.group(1) if m else ''
    r = subprocess.run(f'"{exe}" /c {flags} /Fo"{obj}" "{src}"', cwd=ROOT, env=env, capture_output=True, text=True)
    if r.returncode != 0:
        print('size probe failed:\n' + '\n'.join(l for l in r.stdout.splitlines() if 'error' in l)[:3000])
        return {}
    data = obj.read_bytes()
    nsec = struct.unpack_from('<H', data, 2)[0]
    symptr, nsym = struct.unpack_from('<II', data, 8)
    secs = [struct.unpack_from('<8sIIIIIIHHI', data, 20 + 40 * i) for i in range(nsec)]
    strtab = symptr + nsym * 18
    out = {}
    i = 0
    while i < nsym:
        e = data[symptr + i * 18:symptr + i * 18 + 18]
        nm = e[:8]
        if nm[:4] == b'\0\0\0\0':
            off = struct.unpack_from('<I', nm, 4)[0]
            nm = data[strtab + off:data.index(b'\0', strtab + off)]
        else:
            nm = nm.rstrip(b'\0')
        value, secno = struct.unpack_from('<Ih', e, 8)
        naux = e[17]
        if nm.startswith(b'_probe_') and secno > 0:
            raw_ptr = secs[secno - 1][4]
            total, el = struct.unpack_from('<II', data, raw_ptr + value)
            out[names_[int(nm[7:])]] = (total, el)
        i += 1 + naux
    return out


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('--check', action='store_true')
    ap.add_argument('--out-dir', help='write the two files there instead of src/game (to compare with the tree)')
    a = ap.parse_args()

    names = gog_names()
    pe = pefile.PE(str(ROOT / 'artifacts' / 'target' / 'gog' / 'Pirates!.exe'), fast_load=True)
    base = pe.OPTIONAL_HEADER.ImageBase
    image = pe.get_memory_mapped_image()
    secs = [(s.VirtualAddress, s.Misc_VirtualSize, s.SizeOfRawData) for s in pe.sections]
    starts = sorted(set(names.values()))
    struct_sizes = struct_sizes_from_idb()
    elsewhere = defined_elsewhere()
    types = type_index()

    def in_bss(rva):
        for va, vs, raw in secs:
            if va <= rva < va + max(vs, raw):
                return rva >= va + raw
        return False

    def string_at(va):
        rva = va - base
        if not (0 < rva < len(image)):
            return None
        end = image.find(b'\0', rva, rva + 4096)
        if end < 0:
            return None
        s = image[rva:end]
        if any(c < 0x20 and c not in (9, 10, 13) for c in s):
            return None
        return s

    global STRING_AT
    STRING_AT = string_at

    by_rva = {}
    decls = []
    seen = set()
    includes_needed = set()
    headers = [HDR] + sorted(p for p in (ROOT / 'src').rglob('*.h') if p != HDR)
    for h in headers:
        rel_h = str(h.relative_to(ROOT / 'src')).replace('\\', '/')
        for line in h.read_text(encoding='utf-8', errors='replace').splitlines():
            m = EXTERN_RE.match(line)
            if not m or '(' in m['type'] or m['type'].startswith('"') or m['name'] in seen:
                continue
            if any(d.strip() and not re.fullmatch(r'\d+|0x[0-9a-fA-F]+', d.strip())
                   for d in re.findall(r'\[([^\]]*)\]', m['dims'])):
                includes_needed.add(f'"{rel_h}"')  # a named bound: the header defines it
            seen.add(m['name'])
            rva = names.get(m['name'])
            decls.append((m['type'].strip(), m['name'], m['dims'], rva, rel_h))
            if rva is not None:
                by_rva.setdefault(rva, []).append(m['name'])

    probe_inc = {f'"{d[4]}"' for d in decls if d[4] != 'game/GameGlobals.h'} | set(includes_needed)
    for d in decls:
        for ident in re.findall(r'\b[A-Za-z_]\w*\b', d[0]):
            if ident in types:
                probe_inc.add(f'"{types[ident]}"')
    mask = ROOT / 'build' / 'modern' / 'mask_h3d.h'
    if mask.exists():
        probe_inc.add(f'"{mask.as_posix()}"')
    probe_list = []
    for d in decls:
        if d[1] in elsewhere or d[1] in CRT:
            continue
        if d[2].replace(' ', '').startswith('[]'):
            probe_list.append(d[1] + '[0]')
        else:
            probe_list.append(d[1])
            if d[2].count('[') >= 2:
                probe_list.append(d[1] + '[0]')
    sizes_ = probe_sizes(probe_list, probe_inc)
    if probe_list and not sizes_:
        sys.exit('the size probe failed (a header does not compile): nothing written')

    def next_label(rva):
        i = bisect.bisect_right(starts, rva)
        return starts[i] if i < len(starts) else None

    out_lines = []
    object_lines = []  # class objects with constructors: game/GameObjects.cpp
    statics = []
    used_types = set()
    report = {k: [] for k in ('defined elsewhere', 'CRT', 'alias', 'struct with data', 'pointers, not strings',
                              'unknown size', 'sized from the gap', 'class object (GameObjects.cpp)', 'no address', 'plain', 'numbers', 'strings', 'class')}
    for typ, name, dims, rva, rel_h in decls:
        if rel_h != 'game/GameGlobals.h':
            includes_needed.add(f'"{rel_h}"')
        if name in CRT:
            report['CRT'].append(name)
            continue
        if name in elsewhere:
            report['defined elsewhere'].append(f'{name} ({elsewhere[name]})')
            continue
        if rva is not None and len(by_rva.get(rva, [])) > 1:
            report['alias'].append(f'{name} ({rva:x}: {", ".join(by_rva[rva])})')
            continue
        base_t = re.sub(r'\b(volatile)\b', '', typ).strip()
        el_t = re.sub(r'^const\s+', '', base_t).strip()
        is_ptr = el_t.rstrip().endswith('*')
        is_enum = el_t.startswith('enum ')
        dim_vals = re.findall(r'\[([^\]]*)\]', dims)
        if dim_vals and dim_vals[0].strip() == '':
            # no bound in the header: as many rows as fit before the next label of the image
            row = sizes_.get(name + '[0]', (0, 0))[0]
            nxt = next_label(rva) if rva is not None else None
            if name in ROW_COUNTS and row:
                rows_n = ROW_COUNTS[name]
            elif not row or nxt is None or (nxt - rva) % row >= 4 or (nxt - rva) < row:  # up to 3 bytes of padding
                report['unknown size'].append(name)
                continue
            else:
                rows_n = (nxt - rva) // row
            dims = re.sub(r'\[\s*\]', f'[{rows_n}]', dims, count=1)
            dim_vals = re.findall(r'\[([^\]]*)\]', dims)
            sizes_[name] = (rows_n * row, sizes_[name + '[0]'][1])
            report['sized from the gap'].append(f'{name}[{rows_n}] ({rel_h})')
        count = 1
        for d in dim_vals:
            try:
                count *= int(d, 0)
            except ValueError:
                count = None
                break
        for ident in re.findall(r'\b[A-Za-z_]\w*\b', el_t):
            used_types.add(ident)
        decl = f'{typ} {name}{dims}'
        if name in CTOR_ARGS:
            decl += f'({CTOR_ARGS[name]})'
        if name in DYNAMIC_INIT:
            out_lines.append(f'{decl} = {DYNAMIC_INIT[name]};')
            report['numbers'].append(name)
            continue
        if is_ptr:
            el = 4
        elif is_enum:
            el = 4
        elif el_t in PRIM:
            el = PRIM[el_t]
        else:
            el = struct_sizes.get(el_t) or struct_sizes.get(el_t[:1].lower() + el_t[1:])
        size = el * count if (el and count) else None
        if name in sizes_:
            size, el = sizes_[name]
            count = size // el if el else None
        if not is_ptr and not is_enum and el_t not in PRIM and el_t in types and \
                not pod_fields(el_t, types.get(el_t)) and class_has_ctor(el_t, types[el_t]):
            # A game class with a constructor: defining it here would pull its code into everything that links this
            # file. Its owning unit defines it.
            object_lines.append(decl + ';')
            report['class object (GameObjects.cpp)'].append(f'{name} ({el_t}, {rel_h})')
            continue
        if rva is None or (size is None and not in_bss(rva)):
            if rva is None or el_t not in PRIM and not is_ptr and not is_enum:
                # no address, or a class whose size we do not know: its constructor
                out_lines.append(decl + ';')
                report['class' if rva is not None else 'no address'].append(f'{name} ({rel_h}, zero / constructor)')
                continue
            report['unknown size'].append(name)
            continue
        data = b'' if in_bss(rva) else bytes(image[rva:rva + size]).ljust(size, b'\0')
        if not any(data):
            out_lines.append(decl + ';')
            report['plain'].append(name)
            continue
        if is_ptr:
            strs = []
            for i in range(count):
                w = int.from_bytes(data[i * 4:i * 4 + 4], 'little')
                strs.append(None if w == 0 else string_at(w))
                if w != 0 and strs[-1] is None:
                    strs = None
                    break
            if strs is None or not re.fullmatch(r'(const\s+)?char\s*\*', el_t if not el_t.startswith('const') else
                                                el_t[5:].strip()) and 'char' not in el_t:
                report['pointers, not strings'].append(name)
                continue
            vals = []
            for i, s in enumerate(strs):
                if s is None:
                    vals.append('NULL')
                elif base_t.startswith('const'):
                    vals.append(c_string(s))
                else:
                    sname = f's_{name}{i}'
                    statics.append(f'static char {sname}[] = {c_string(s)};')
                    vals.append(sname)
            init = vals[0] if not dim_vals else '{' + ', '.join(vals) + '}'
            out_lines.append(f'{decl} = {init};')
            report['strings'].append(name)
            continue
        if el_t in NUMERIC or is_enum:
            fmt = NUMERIC.get(el_t, 'i')
            n = struct.calcsize('<' + fmt)
            if size % n or el != n:
                report['unknown size'].append(f'{name} (sizeof {size}, element {el}, {el_t})')
                continue
            vals =[number(fmt, data[i:i + n], el_t[5:].strip() if is_enum else None) for i in range(0, size, n)]
            if 'char' in el_t and dim_vals and len(dim_vals) == 1 and data.endswith(b'\0') and \
                    b'\0' not in data[:-1] and all(0x20 <= c < 0x7f or c in (9, 10, 13) for c in data[:-1]):
                init = c_string(data[:-1])
            elif not dim_vals:
                init = vals[0]
            else:
                while len(vals) > 1 and vals[-1] in ('0', '0.0f', '0.0', 'false', f'static_cast<{el_t[5:].strip()}>(0)'):
                    vals.pop()
                rows = [', '.join(vals[i:i + 8]) for i in range(0, len(vals), 8)]
                init = '{\n    ' + ',\n    '.join(rows) + ',\n}' if len(rows) > 1 else '{' + rows[0] + '}'
            out_lines.append(f'{decl} = {init};')
            report['numbers'].append(name)
            continue
        pod = pod_fields(el_t, types.get(el_t))
        if pod and pod[1] == el and len(dim_vals) <= 2:
            fields, _ = pod
            try:
                items = [pod_initialiser(fields, data[i * el:(i + 1) * el], el_t) for i in range(count)]
            except ValueError:
                report['struct with data'].append(f'{name} ({el_t}, {rel_h}: a pointer that is not a string)')
                continue
            if len(dim_vals) == 2:
                inner = sizes_[name + '[0]'][0] // el
                items = ['{' + ', '.join(items[i:i + inner]) + '}' for i in range(0, len(items), inner)]
            init = items[0] if not dim_vals else '{\n    ' + ',\n    '.join(items) + ',\n}'
            out_lines.append(f'{decl} = {init};')
            report['numbers'].append(name)
            continue
        if el_t in VALUE_CLASSES and el == 4 * VALUE_CLASSES[el_t] and count and len(dim_vals) <= 1:
            nf = VALUE_CLASSES[el_t]
            items = [f'{el_t}(' + ', '.join(number('f', data[i * el + k * 4:i * el + k * 4 + 4]) for k in range(nf))
                     + ')' for i in range(count)]
            if dim_vals:
                out_lines.append(f'{decl} = {{' + ', '.join(items) + '};')
            else:
                out_lines.append(f'{typ} {name}{items[0][len(el_t):]};')
            report['numbers'].append(name)
            continue
        if not pod and (el_t.startswith('Ni') or el_t in CLASS_LIKE or class_has_ctor(el_t, types.get(el_t))):
            out_lines.append(decl + ';')
            report['class'].append(name)
            continue
        report['struct with data'].append(f'{name} ({el_t}, {rel_h})')

    includes = set(includes_needed)
    for t in used_types:
        if t in types:
            includes.add(f'"{types[t]}"')
        elif re.fullmatch(r'Ni[A-Z]\w*', t):
            base_name = t[:-3] if t.endswith('Ptr') else t  # NiFooPtr: NiSmartPointer(NiFoo) in NiFoo.h
            hdrname = {'NiPointer': 'NiSmartPointer.h', 'NiTStringPointerMap': 'NiTStringMap.h'}.get(
                base_name, base_name + '.h')
            if not any((ROOT / 'build' / 'gamebryo' / 'src').rglob(hdrname)):
                continue
            includes.add(f'<{hdrname}>')
    includes.discard('"game/GameGlobals.h"')

    def head(what):
        t = [f'// Generated by tools/modern/gen_globals.py from the headers\' externs and the original image: {what}.',
             '// Do not edit: change the header (or the generator) and run it again.', '#include "game/GameGlobals.h"',
             '']
        sys_inc = sorted(i for i in includes if i.startswith('<'))
        own_inc = sorted(i for i in includes if i.startswith('"'))
        t += [f'#include {i}' for i in sys_inc]
        if sys_inc:
            t.append('')
        t += [f'#include {i}' for i in own_inc]
        t.append('')
        return t

    text = head('the data (no constructors run; class objects are in game/GameObjects.cpp)')
    text += statics
    if statics:
        text.append('')
    text += out_lines
    objects = head('the game\'s class objects, constructed at startup as the original\'s static initialisers did')
    objects.insert(3, '#include "core/Remarks.h"')
    objects += object_lines
    # The remark groups the original's static initialisers register (2ba750 Menu, 2bb800 MAIN, 2bb820 IniParser,
    # 2bbe60 Sound); the units' own groups are registered beside their definitions.
    defined = {d[1] for d in decls}
    regs = [g for g in REMARK_GROUPS if g in defined or g in elsewhere]
    if regs:
        objects.append('')
        objects += [f'static const char* s_{g[2:]}Id = RegisterRemarkGroup({g});' for g in regs]
    rep = []
    for k, v in report.items():
        rep.append(f'{k}: {len(v)}')
        if k not in ('plain', 'numbers', 'strings', 'class'):
            for x in v:
                rep.append(f'    {x}')
    rep_text = '\n'.join(rep)
    (ROOT / 'build' / 'modern').mkdir(parents=True, exist_ok=True)
    (ROOT / 'build' / 'modern' / 'globals_report.txt').write_text(rep_text + '\n', encoding='utf-8')
    print(rep_text)
    if not a.check:
        out, obj_out = OUT, OBJ_OUT
        if a.out_dir:
            Path(a.out_dir).mkdir(parents=True, exist_ok=True)
            out, obj_out = Path(a.out_dir) / OUT.name, Path(a.out_dir) / OBJ_OUT.name
        out.write_text('\n'.join(text) + '\n', encoding='utf-8')
        print(f'wrote {out}: {len(out_lines)} definitions')
        obj_out.write_text('\n'.join(objects) + '\n', encoding='utf-8')
        print(f'wrote {obj_out}: {len(object_lines)} definitions')


if __name__ == '__main__':
    main()
