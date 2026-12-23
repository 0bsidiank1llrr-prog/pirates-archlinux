#!/usr/bin/env python3
"""Survey game/GameGlobals.h for the modern build: which of its externs could be defined from the header alone.

    python tools/modern/globals_survey.py

For every `extern` in src/game/GameGlobals.h: its gog rva (build/gog/idb/names.tsv, else the header's rva comment),
its size (build/idb/datatypes.tsv, through the retail05 name), and what the gog image holds there: in .bss / all
zero (a plain definition), initialised without image pointers (an initialiser can be generated from the bytes),
or initialised with values that look like pointers into the image (needs symbols: strings, functions, vtables).
Also lists the externs defined somewhere under src/ already. Output: build/modern/globals_survey.tsv.
"""
import collections
import re
from pathlib import Path

import pefile

ROOT = Path(__file__).resolve().parents[2]
HDR = ROOT / 'src' / 'game' / 'GameGlobals.h'
EXTERN_RE = re.compile(r'^extern\s+(?P<type>.+?)\s*\b(?P<name>\w+)\s*(?P<dims>(\[[^\]]*\])*)\s*;(?P<rest>.*)$')


def names(path):
    out = {}
    for line in path.read_text(encoding='utf-8').splitlines()[1:]:
        f = line.split('\t')
        if len(f) >= 4 and f[1] == 'data':
            out.setdefault(f[3], int(f[0], 16))
    return out


def sizes():
    out = {}
    for line in (ROOT / 'build' / 'idb' / 'datatypes.tsv').read_text(encoding='utf-8').splitlines()[1:]:
        f = line.split('\t')
        if len(f) >= 3:
            out.setdefault(f[2], int(f[1], 16))
    return out


PRIM = {'char': 1, 'unsigned char': 1, 'signed char': 1, 'bool': 1, 'short': 2, 'unsigned short': 2, 'int': 4,
        'unsigned int': 4, 'unsigned': 4, 'long': 4, 'unsigned long': 4, 'float': 4, 'double': 8, 'DWORD': 4,
        'BYTE': 1, 'WORD': 2, 'BOOL': 4, 'HWND': 4, 'HANDLE': 4, 'HINSTANCE': 4, 'size_t': 4, '__int64': 8,
        'unsigned __int64': 8, 'LARGE_INTEGER': 8}


def struct_sizes_from_idb():
    import json
    out = {}
    for line in (ROOT / 'build' / 'idb' / 'datatypes.tsv').read_text(encoding='utf-8').splitlines()[1:]:
        f = line.split('\t')
        if len(f) < 4:
            continue
        try:
            t = json.loads(f[3])
        except ValueError:
            continue
        while t.get('k') == 'arr':
            t = t['of']
        if t.get('k') == 'named' and 'size' in t:
            out.setdefault(t['name'], t['size'])
    return out


def declared_size(typ, dims, struct_sizes):
    t = re.sub(r'\b(const|volatile|static)\b', '', typ).strip()
    t = re.sub(r'\s+', ' ', t)
    if '*' in t:
        el = 4
    elif t.startswith('enum '):
        el = 4
    elif t in PRIM:
        el = PRIM[t]
    else:
        lower = t[:1].lower() + t[1:]
        el = struct_sizes.get(t) or struct_sizes.get(lower)
        if el is None:
            return None
    n = 1
    for d in re.findall(r'\[([^\]]*)\]', dims):
        try:
            n *= int(d, 0)
        except ValueError:
            return None
    return el * n


def definitions():
    """Names defined (not declared extern) at file scope somewhere under src/: a crude scan."""
    defined = collections.defaultdict(list)
    for p in (ROOT / 'src').rglob('*.cpp'):
        for line in p.read_text(encoding='utf-8', errors='replace').splitlines():
            if line.startswith((' ', '\t', '/', '#', '}', 'extern', 'typedef', 'return', 'class ', 'struct ')):
                continue
            m = re.match(r'^(?:static\s+)?(?:const\s+)?[\w:<>\*\s]+?\b(g_\w+|gc_\w+|a[A-Z]\w*|s_\w+)\s*(\[[^\]]*\])*\s*(=|;|\{)',
                         line)
            if m and '(' not in line.split('=')[0]:
                defined[m.group(1)].append(str(p.relative_to(ROOT)))
    return defined


def main():
    gog = names(ROOT / 'build' / 'gog' / 'idb' / 'names.tsv')
    sz = sizes()
    # Without a recorded size: the gap to the next data label of the gog image (an upper bound).
    starts = sorted(set(gog.values()))
    import bisect

    def gap(rva):
        i = bisect.bisect_right(starts, rva)
        return min(starts[i] - rva, 0x40000) if i < len(starts) else None
    pe = pefile.PE(str(ROOT / 'artifacts' / 'target' / 'gog' / 'Pirates!.exe'), fast_load=True)
    base = pe.OPTIONAL_HEADER.ImageBase
    lo, hi = base, base + pe.OPTIONAL_HEADER.SizeOfImage
    image = pe.get_memory_mapped_image()
    secs = [(s.Name.rstrip(b'\0').decode(), s.VirtualAddress, s.Misc_VirtualSize, s.SizeOfRawData) for s in pe.sections]

    def section(rva):
        for n, va, vs, raw in secs:
            if va <= rva < va + max(vs, raw):
                return n, rva >= va + raw
        return '?', False

    defined = definitions()
    struct_sizes = struct_sizes_from_idb()
    rows = []
    for line in HDR.read_text(encoding='utf-8').splitlines():
        m = EXTERN_RE.match(line)
        if not m or '(' in m['type']:
            continue
        name = m['name']
        rva = gog.get(name)
        if rva is None:
            c = re.search(r'//\s*([0-9a-f]{5,6})\b', m['rest'])
            rva = int(c.group(1), 16) if c else None
        size = declared_size(m['type'], m['dims'], struct_sizes)
        if size is None:
            size = sz.get(name)
        if size is None and rva is not None:
            size = gap(rva)
        kind = 'unknown'
        sec = ''
        if rva is not None:
            sec, bss = section(rva)
            if size is None:
                kind = 'nosize'
            elif bss:
                kind = 'bss'
            else:
                data = image[rva:rva + size]
                if not any(data):
                    kind = 'zero'
                else:
                    words = [int.from_bytes(data[i:i + 4], 'little') for i in range(0, len(data) - 3, 4)]
                    kind = 'pointers' if any(lo <= w < hi for w in words) else 'values'
        rows.append((name, m['type'] + (' ' + m['dims'] if m['dims'] else ''), f'{rva:x}' if rva is not None else '',
                     f'{size:x}' if size else '', sec, kind, ','.join(sorted(set(defined.get(name, []))))))
    out = ROOT / 'build' / 'modern' / 'globals_survey.tsv'
    out.parent.mkdir(parents=True, exist_ok=True)
    with open(out, 'w', encoding='utf-8') as f:
        f.write('name\ttype\tgog_rva\tsize\tsection\tkind\tdefined_in\n')
        for r in rows:
            f.write('\t'.join(r) + '\n')
    c = collections.Counter(r[5] for r in rows)
    print(f'{len(rows)} externs:', dict(c))
    print('already defined in src:', sum(1 for r in rows if r[6]))
    print('by section:', dict(collections.Counter(r[4] for r in rows)))


if __name__ == '__main__':
    main()
