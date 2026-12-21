#!/usr/bin/env python3
"""Tally build/modern/errors.<platform>.txt (from scan.py): unique diagnostics, and which header or source each
failing file fails on.

    python tools/modern/tally.py [-p x64|Win32]
"""
import argparse
import collections
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
OUT = ROOT / 'build' / 'modern'
ERR_RE = re.compile(r'^(?P<loc>.+?)\((?P<line>\d+)(?:,\d+)?\)\s*:\s*(?:fatal )?error (?P<code>C\d+)\s*:\s*(?P<msg>.*)$')


def rel(p):
    s = str(Path(p))
    r = str(ROOT) + '\\'
    return s[len(r):] if s.lower().startswith(r.lower()) else s


def main():
    p = argparse.ArgumentParser()
    p.add_argument('-p', '--platform', default='x64')
    a = p.parse_args()
    per_file = collections.defaultdict(set)
    unique = {}
    cur = None
    for line in (OUT / f'errors.{a.platform}.txt').read_text(encoding='utf-8').splitlines():
        if line.startswith('### '):
            cur = line[4:].split(' (')[0]
            continue
        m = ERR_RE.match(line)
        if not m:
            continue
        loc = rel(m['loc'])
        per_file[cur].add(loc)
        unique.setdefault((loc, int(m['line']), m['code']), m['msg'])
    print(f'{len(per_file)} failing files, {len(unique)} unique diagnostics')
    blame = collections.Counter()
    only = collections.Counter()
    for f, locs in per_file.items():
        for l in locs:
            blame[l] += 1
        if len(locs) == 1:
            only[next(iter(locs))] += 1
    print('\nfailing files per error location (files failing on that location only in brackets):')
    for l, n in blame.most_common():
        print(f'  {n:4} [{only[l]:3}]  {l}')
    combos = collections.Counter(frozenset(v) for v in per_file.values())
    print('\nfiles by exact set of error locations:')
    for c, n in combos.most_common():
        print(f'  {n:4}  {" + ".join(sorted(c))}')


if __name__ == '__main__':
    main()
