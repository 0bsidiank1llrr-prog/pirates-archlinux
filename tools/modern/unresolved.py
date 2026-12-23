#!/usr/bin/env python3
"""Classify build/modern/unresolved.<platform><tag>.tsv (from linkprobe.py).

    python tools/modern/unresolved.py [-p Win32] [--tag .masked]

Classes: engine (a Gamebryo symbol: missing from 1.2.2, or a changed signature), data (a game global), function (a
game function or method), other. For game symbols: whether a source file the scan could not compile mentions the
name with a body (then it is probably defined there), and the FUN_ placeholders. Writes
build/modern/inventory.<platform><tag>.tsv.
"""
import argparse
import collections
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
OUT = ROOT / 'build' / 'modern'


def kind(pretty, dec):
    m = re.match(r'^\?([^@]+)@((?:[^@]+@)*)@([0-9A-Z])', dec)
    is_data = bool(m and m.group(3) in '0123456789') and m.group(3) in '0234'
    if re.search(r'\bNi[A-Z]\w*::|\bNSB\w*::|\bNiD3D\w*|class Ni[A-Z]\w* \w|@Ni[A-Z]\w*@@[0-9A-Z]', pretty + dec) and \
            re.match(r'^\?\??\$?\w*@?(Ni|NSB)', dec.lstrip('?')) is not None:
        return 'engine'
    if m and m.group(2).startswith(('Ni', 'NSB')):
        return 'engine'
    if dec.startswith(('?', '_')) and is_data:
        return 'data'
    if dec.startswith('?') or dec.startswith('_'):
        return 'function'
    return 'other'


def main():
    p = argparse.ArgumentParser()
    p.add_argument('-p', '--platform', default='Win32')
    p.add_argument('--tag', default='')
    a = p.parse_args()
    summ = OUT / f'summary.{a.platform}{a.tag}.tsv'
    failing = [l.split('\t')[0] for l in summ.read_text(encoding='utf-8').splitlines()[1:] if '\tfail\t' in l]
    fail_text = {f: (ROOT / f).read_text(encoding='utf-8', errors='replace') for f in failing}
    rows = []
    for line in (OUT / f'unresolved.{a.platform}{a.tag}.tsv').read_text(encoding='utf-8').splitlines()[1:]:
        sym, n, objs = line.split('\t')
        m = re.match(r'^(.*) \((\S+)\)$', sym)
        pretty, dec = (m.group(1).strip('"'), m.group(2)) if m else (sym, sym)
        k = kind(pretty, dec)
        # the bare name: last component before the parameter list
        q = re.sub(r'\(.*$', '', pretty)
        q = q.split(' ')[-1] if ' ' in q else q
        q = re.sub(r'^.*\b(\w+::)?(\w+)$', lambda mm: (mm.group(1) or '') + mm.group(2), q)
        base = q.split('::')[-1]
        where = ''
        if k in ('function', 'data'):
            for f, t in fail_text.items():
                if (k == 'function' and re.search(r'\b' + re.escape(q) + r'\s*\([^;{]*\)\s*(const\s*)?\{', t, re.S)) or \
                        (k == 'data' and re.search(r'^(?!extern|return|typedef)[A-Za-z_][\w:<>,\* ]*[\s\*&]' +
                                                   re.escape(q) + r'\s*(\[[^\]\n]*\]\s*)*(=|;|\{)', t, re.M)):
                    where = f
                    break
        rows.append((k, int(n), q, where, pretty, objs))
    rows.sort(key=lambda r: (r[0], -r[1], r[2]))
    with open(OUT / f'inventory.{a.platform}{a.tag}.tsv', 'w', encoding='utf-8') as f:
        f.write('class\trefs\tname\tin_failing_file\tsymbol\tobjects\n')
        for r in rows:
            f.write('\t'.join(map(str, r)) + '\n')
    c = collections.Counter((r[0], bool(r[3])) for r in rows)
    for (k, w), n in sorted(c.items()):
        print(f'{k:9} {"in a failing file" if w else "nowhere compiled":18} {n}')
    print('FUN_ placeholders:', sum(1 for r in rows if 'FUN_' in r[2]))


if __name__ == '__main__':
    main()
