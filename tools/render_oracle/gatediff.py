#!/usr/bin/env python3
"""The game state of the two sides at a view's gate: every named global of .data / .bss, original against ours.

    python tools/render_oracle/gatediff.py <view> [--ours ours_dxvk] [--all]

capture.py writes the whole .data section (with .bss) of each side at the first RenderFrame after the gate:
traces/<view>/original_gate.bin (4-byte rva, then the bytes) and <ours>_gate.bin (the bytes; the rva from our exe).
Globals are matched by name: the original's addresses from tools/oracle/symbols.py (GameGlobals.h comments,
checks/names, the 2005 database), ours from the PDB (`x pirates64!g_*` / `s_*` through cdb -z, cached in
build/render_oracle/our_symbols.tsv). A global's extent on each side is the distance to the next named symbol; only
globals whose extent is the same on both sides are compared (pointer-bearing structs differ in size between x86 and
x64 and are skipped: listed with --all). Output: every differing global, with the first differing words.
"""
import argparse
import os
import re
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'oracle'))
sys.path.insert(0, os.path.dirname(HERE))
import symbols  # noqa: E402
from capture import TRACES, OURS_DIR, CDB, OUT  # noqa: E402

OUR_SYMBOLS = os.path.join(OUT, 'our_symbols.tsv')
OUR_BASE = 0x140000000


def our_symbols(exe):
    """{name: rva} of our exe's data symbols (cached; refreshed when the exe is newer)."""
    if os.path.exists(OUR_SYMBOLS) and os.path.getmtime(OUR_SYMBOLS) > os.path.getmtime(exe):
        out = {}
        for line in open(OUR_SYMBOLS, encoding='utf-8'):
            n, a = line.rstrip('\n').split('\t')
            out[n] = int(a, 16)
        return out
    r = subprocess.run([CDB, '-z', exe, '-y', os.path.dirname(exe), '-c', 'x pirates64!g_*; x pirates64!s_*; q'],
                       capture_output=True, text=True, errors='replace')
    out = {}
    for m in re.finditer(r'^([0-9a-f]{8})`([0-9a-f]{8}) pirates64!(\w+)\s*=', r.stdout, re.M):
        out[m.group(3)] = int(m.group(1) + m.group(2), 16) - OUR_BASE
    with open(OUR_SYMBOLS, 'w', encoding='utf-8') as f:
        for n, a in sorted(out.items()):
            f.write('%s\t%x\n' % (n, a))
    return out


def extents(addr_by_name, lo, hi):
    """{name: (rva, size)} for the names inside [lo, hi), size = the distance to the next one."""
    items = sorted((a, n) for n, a in addr_by_name.items() if lo <= a < hi)
    out = {}
    for k, (a, n) in enumerate(items):
        nxt = items[k + 1][0] if k + 1 < len(items) else hi
        out[n] = (a, nxt - a)
    return out


def main():
    p = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    p.add_argument('view')
    p.add_argument('--ours', default='ours_dxvk')
    p.add_argument('--all', action='store_true', help='also list the names not compared and why')
    a = p.parse_args()
    d = os.path.join(TRACES, a.view)
    raw = open(os.path.join(d, 'original_gate.bin'), 'rb').read()
    o_rva, o_data = int.from_bytes(raw[:4], 'little'), raw[4:]
    u_data = open(os.path.join(d, a.ours + '_gate.bin'), 'rb').read()
    import pefile
    exe = os.path.join(OURS_DIR, 'pirates64.exe')
    pe = pefile.PE(exe, fast_load=True)
    sec = [s for s in pe.sections if s.Name.rstrip(b'\0') == b'.data'][0]
    u_rva = sec.VirtualAddress
    o_names = {n: v[0] for n, v in symbols.table().items()}
    u_names = our_symbols(exe)
    oe = extents(o_names, o_rva, o_rva + len(o_data))
    ue = extents(u_names, u_rva, u_rva + len(u_data))
    common = sorted(set(oe) & set(ue))
    diffs, skipped, same = [], [], 0
    for n in common:
        (oa, os_), (ua, us) = oe[n], ue[n]
        if os_ != us or os_ > 0x40000:
            skipped.append((n, os_, us))
            continue
        ob = o_data[oa - o_rva:oa - o_rva + os_]
        ub = u_data[ua - u_rva:ua - u_rva + us]
        if ob == ub:
            same += 1
            continue
        first = next(i for i in range(len(ob)) if ob[i] != ub[i])
        w = first & ~3
        diffs.append((n, os_, first, ob[w:w + 16].hex(' ', 4), ub[w:w + 16].hex(' ', 4),
                      sum(1 for i in range(len(ob)) if ob[i] != ub[i])))
    print('%s: %d names on both sides; %d compared (same extent): %d identical, %d different; %d skipped '
          '(different extent: pointer-bearing or neighbour not named on one side)'
          % (a.view, len(common), len(common) - len(skipped), same, len(diffs), len(skipped)))
    for n, size, first, ob, ub, nbytes in diffs:
        print('  %-40s size %6d, %5d bytes differ from +%d:  O %s  |  U %s' % (n, size, nbytes, first, ob, ub))
    if a.all:
        print('\nskipped:')
        for n, os_, us in skipped:
            print('  %-40s original %d bytes, ours %d bytes' % (n, os_, us))


if __name__ == '__main__':
    main()
