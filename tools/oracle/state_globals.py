"""The game's plain-data globals with a known address: what a logic test loads from the original's whole .data
snapshot, so that every number the logic reads (not only the compared regions) starts as the original's.

    python tools/oracle/state_globals.py            # list them, and what is left out and why

A global is taken when its extern (in src/game/GameGlobals.h and the other headers) is a number, an enum, or a
struct of src/game/GameTypes.h without pointers, or an array of those, and tools/oracle/symbols.py knows its rva.
Left out: pointers, handles, classes, Strings and name records (the process's own), consts, and names that say
pointer or handle (g_p*, g_h*, g_sp*).
"""
import glob
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, HERE)
import layouts  # noqa: E402
import symbols  # noqa: E402

DECL = re.compile(r'^\s*extern\s+(?!const\b)((?:enum\s+|unsigned\s+|signed\s+|struct\s+)*\w+)\s+(\w+)\s*((?:\[[^\]]*\])*)\s*;')
_definitions = None


def definition_size(typ, name):
    """For an extern declared without a size (`extern int x[];`): sizeof(type) * the dimensions of its definition
    in src/ (a C++ expression), or None when there is none."""
    global _definitions
    if _definitions is None:
        _definitions = '\n'.join(open(f, encoding='utf-8', errors='replace').read()
                                 for f in glob.glob(os.path.join(ROOT, 'src', '**', '*.cpp'), recursive=True))
    m = re.search(r'^\s*(?:static\s+)?%s\s+%s\s*((?:\[[^\]]+\])+)\s*[=;]' % (re.escape(typ), re.escape(name)),
                  _definitions, re.M)
    if not m:
        return None
    return 'sizeof(%s)%s' % (typ, ''.join(' * (%s)' % d for d in re.findall(r'\[([^\]]+)\]', m.group(1))))


def _plain(type_name):
    t = re.sub(r'^(enum|struct) ', '', type_name.strip())
    if t in layouts.SCALARS or t in ('unsigned int', 'unsigned short', 'unsigned char', 'signed char'):
        return True
    if t in layouts._enums():
        return True
    try:
        return all(f != 'P' for _n, f, _c in layouts.checked_layout(t))
    except Exception:
        return False


def collect():
    taken, left = [], []
    seen = set()
    headers = [os.path.join(ROOT, 'src', 'game', 'GameGlobals.h')] + sorted(
        glob.glob(os.path.join(ROOT, 'src', '*', '*.h')))
    for h in headers:
        for line in open(h, encoding='utf-8', errors='replace'):
            m = DECL.match(line)
            if not m:
                continue
            typ, name = m.group(1), m.group(2)
            if name in seen:
                continue
            seen.add(name)
            if re.match(r'g_(p|h|sp)[A-Z]', name):
                left.append((name, 'pointer or handle by name'))
                continue
            if not _plain(typ):
                left.append((name, 'type %s' % typ))
                continue
            try:
                rva = symbols.rva(name)
            except KeyError:
                left.append((name, 'no rva'))
                continue
            size = None
            if '[]' in m.group(3):
                size = definition_size(typ, name)
                if size is None:
                    left.append((name, 'declared without a size, no definition found'))
                    continue
            taken.append((name, rva, os.path.relpath(h, os.path.join(ROOT, 'src')).replace('\\', '/'), size))
    return taken, left


if __name__ == '__main__':
    taken, left = collect()
    for n, rva, h, size in taken:
        print('%-40s %06x %s%s' % (n, rva, h, '' if size is None else '  ' + size))
    print('%d taken, %d left out' % (len(taken), len(left)))
    for n, why in left:
        print('  left out %-36s %s' % (n, why))
