"""Name -> gog rva for the game's globals, from what the project already records, in this order:

1. the rva comment on the global's extern in src/game/GameGlobals.h (`extern int g_x;  // 45a160`), which the
   renames keep next to the current name;
2. the lanes' names tables, checks/names/*.tsv (rva, kind, name, ...);
3. the 2005 database's names carried to the gog image, build/gog/idb/names.tsv.

    python tools/oracle/symbols.py g_ships g_player      # print the rvas and where each came from
"""
import glob
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
_table = None


def table():
    global _table
    if _table is not None:
        return _table
    out = {}
    for h in [os.path.join(ROOT, 'src', 'game', 'GameGlobals.h')] + glob.glob(os.path.join(ROOT, 'src', '*', '*.h')):
        for line in open(h, encoding='utf-8', errors='replace'):
            m = re.match(r'\s*extern\b[^;]*?\b(\w+)\s*(?:\[[^\]]*\])*\s*;\s*//\s*((?=[0-9a-f]*[0-9])[0-9a-f]{5,6})\b', line)
            if m:
                out.setdefault(m.group(1), (int(m.group(2), 16), os.path.relpath(h, ROOT)))
    for p in sorted(glob.glob(os.path.join(ROOT, 'checks', 'names', '*.tsv'))):
        for line in open(p, encoding='utf-8', errors='replace'):
            f = line.rstrip('\n').split('\t')
            if len(f) >= 3 and f[1] == 'data' and re.fullmatch(r'[0-9a-f]{4,6}', f[0]) and re.fullmatch(r'\w+', f[2]):
                out.setdefault(f[2], (int(f[0], 16), os.path.relpath(p, ROOT)))
    idb = os.path.join(ROOT, 'build', 'gog', 'idb', 'names.tsv')
    if os.path.exists(idb):
        for line in open(idb, encoding='utf-8', errors='replace').read().splitlines()[1:]:
            f = line.split('\t')
            if len(f) >= 4 and f[1] == 'data' and f[2] == '1':
                out.setdefault(f[3], (int(f[0], 16), 'build/gog/idb/names.tsv'))
    _table = out
    return out


def rva(name):
    t = table()
    if name not in t:
        raise KeyError('no rva recorded for %s (GameGlobals.h comment, checks/names, idb names)' % name)
    return t[name][0]


if __name__ == '__main__':
    for n in sys.argv[1:]:
        print(n, '%x' % table()[n][0] if n in table() else '?', table().get(n, (0, ''))[1])
