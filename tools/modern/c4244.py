#!/usr/bin/env python3
"""Guard against new narrowing conversions (C4244) in the modern build.

    python tools/modern/c4244.py [--update] [-v]

The modern x64 configuration (Release|x64) is compiled, not linked, with C4244 an error: through a temporary copy of
pirates.vcxproj at the repo root (TreatSpecificWarningsAsErrors; the CL environment variable does not reach cl through
MSBuild), into build/c4244/ so the game's own objects are not touched. As an error, a file with a site never leaves an
object behind, so every run recompiles it and lists it again; the files without one are compiled only when they
change.

Every site is keyed by its file, the warning's text and the source line's text (whitespace collapsed), not by its line
number, so edits elsewhere in a file do not move it; a key can occur more than once. The baseline is
checks/c4244_baseline.tsv (count, file, warning, source line). Exit 1 when a key occurs more often than the baseline
has it (the new sites are listed with their line numbers), or when the compile failed for anything but C4244 (then
the list cannot be complete). Sites gone from the baseline are reported, not failed on; --update rewrites the baseline
from the tree (to take in removals: a new narrowing gets a cast that says it is meant, or a wider type, not a
baseline row).

The matching build is not checked: its code is the original's and compiles with cl 13.10.
"""
import argparse
import collections
import os
import re
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent / 'pirlib'))
import paths  # noqa: E402

ROOT = Path(paths.ROOT)
sys.path.insert(0, str(ROOT))
import build as build_py  # noqa: E402

PROJECT = ROOT / 'pirates.vcxproj'
TEMP_PROJECT = ROOT / 'pirates.c4244.vcxproj'
OUT = Path(paths.BUILD) / 'c4244'
BASELINE = ROOT / 'checks' / 'c4244_baseline.tsv'
DIAG_RE = re.compile(r'^\s*(?P<file>[A-Za-z]:\\[^(]+?)\((?P<line>\d+)(?:,(?P<col>\d+))?\)\s*:\s*'
                     r'(?:fatal )?(?P<kind>error|warning) (?P<code>C\d+)\s*:\s*(?P<msg>.*?)(?:\s+\[[^\]]+\])?$')
OTHER_ERROR_RE = re.compile(r'\b(?:fatal )?error [A-Z]+\d+\b')
# Where the modern configuration's ClCompile settings start (the ItemDefinitionGroup without the matching condition).
MODERN_ANCHOR = '<ItemDefinitionGroup Condition="\'$(PiratesMatching)\'!=\'true\'">'


def make_temp_project():
    text = PROJECT.read_text(encoding='utf-8')
    at = text.find(MODERN_ANCHOR)
    if at < 0:
        sys.exit('pirates.vcxproj: the modern ItemDefinitionGroup is not where this script looks for it')
    cl = text.find('<ClCompile>', at)
    if cl < 0:
        sys.exit('pirates.vcxproj: no ClCompile in the modern ItemDefinitionGroup')
    cl += len('<ClCompile>')
    text = (text[:cl] + '\n      <TreatSpecificWarningsAsErrors>4244;%(TreatSpecificWarningsAsErrors)'
            '</TreatSpecificWarningsAsErrors>' + text[cl:])
    TEMP_PROJECT.write_text(text, encoding='utf-8')


def compile_tree(verbose):
    build_py.engine('x64')
    make_temp_project()
    obj = OUT / 'obj'
    props = ['Configuration=Release', 'Platform=x64', f'IntDir={obj}\\', f'OutDir={OUT}\\']
    # PreBuildEvent: the generated build_version.h some sources include.
    cmd = [build_py.msbuild(), str(TEMP_PROJECT), '/nologo', '/m', '/v:m', '/clp:NoSummary',
           '/t:PreBuildEvent;ClCompile', '/p:' + ';'.join(props)]
    try:
        r = subprocess.run(cmd, cwd=ROOT, capture_output=True, text=True, encoding='utf-8', errors='replace')
    finally:
        TEMP_PROJECT.unlink(missing_ok=True)
    out = r.stdout + r.stderr
    (OUT / 'msbuild.log').write_text(out, encoding='utf-8')
    if verbose:
        print(out)
    return out


def rel(p):
    p = os.path.normpath(p)
    try:
        return Path(p).resolve().relative_to(ROOT).as_posix()
    except ValueError:
        return Path(p).as_posix()


_lines_cache = {}


def source_line(f, n):
    if f not in _lines_cache:
        try:
            _lines_cache[f] = (ROOT / f).read_text(encoding='utf-8', errors='replace').splitlines()
        except OSError:
            _lines_cache[f] = []
    lines = _lines_cache[f]
    return ' '.join(lines[n - 1].split()) if 0 < n <= len(lines) else ''


def collect(out):
    """-> ({key: [line numbers]}, [other error lines]). A header's site is reported once per translation unit that
    includes it: sites are made unique by file, line, column and text first."""
    seen = set()
    sites = collections.defaultdict(list)
    other = []
    for line in out.splitlines():
        m = DIAG_RE.match(line)
        if m and m['code'] == 'C4244':
            f = rel(m['file'])
            n = int(m['line'])
            where = (f, n, m['col'], m['msg'])
            if where in seen:
                continue
            seen.add(where)
            sites[(f, m['msg'], source_line(f, n))].append(n)
        elif OTHER_ERROR_RE.search(line) and not (m and m['kind'] == 'warning'):
            other.append(line.strip())
    return sites, other


def read_baseline():
    base = collections.Counter()
    if BASELINE.exists():
        for row in BASELINE.read_text(encoding='utf-8').splitlines():
            if not row or row.startswith('#'):
                continue
            count, f, msg, src = row.split('\t')
            base[(f, msg, src)] = int(count)
    return base


def write_baseline(sites):
    rows = ['# tools/modern/c4244.py --update: the modern build\'s narrowing conversions (C4244) as they stand.',
            '# count\tfile\twarning\tsource line (whitespace collapsed)']
    for key in sorted(sites):
        rows.append('\t'.join([str(len(sites[key]))] + list(key)))
    BASELINE.write_text('\n'.join(rows) + '\n', encoding='utf-8', newline='\n')


def main():
    p = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    p.add_argument('--update', action='store_true', help='rewrite the baseline from the tree')
    p.add_argument('-v', '--verbose', action='store_true', help="print MSBuild's output")
    a = p.parse_args()

    OUT.mkdir(parents=True, exist_ok=True)
    sites, other = collect(compile_tree(a.verbose))
    total = sum(len(v) for v in sites.values())
    if other:
        print(f'the compile failed for more than C4244 ({OUT / "msbuild.log"}); the list is not complete:')
        for line in other[:20]:
            print('  ' + line)
        sys.exit(1)

    if a.update:
        write_baseline(sites)
        print(f'{total} sites, {len(sites)} keys -> {BASELINE.relative_to(ROOT).as_posix()}')
        return

    base = read_baseline()
    new = []
    gone = []
    for key, lines in sorted(sites.items()):
        if len(lines) > base.get(key, 0):
            new.append((key, sorted(lines), len(lines) - base.get(key, 0)))
    for key, count in sorted(base.items()):
        have = len(sites.get(key, ()))
        if have < count:
            gone.append((key, count - have))
    print(f'{total} sites, baseline {sum(base.values())}')
    if gone:
        print(f'{sum(n for _, n in gone)} gone from the baseline (python tools/modern/c4244.py --update takes them out):')
        for (f, msg, src), n in gone:
            print(f'  {f}: {msg}\n      {src}' + (f'  (x{n})' if n > 1 else ''))
    if new:
        print(f'{sum(n for *_, n in new)} new:')
        for (f, msg, src), lines, n in new:
            where = ', '.join(str(x) for x in lines)
            print(f'  {f}({where}): {msg}\n      {src}' + (f'  ({n} more than the baseline)' if len(lines) > 1 else ''))
        sys.exit(1)


if __name__ == '__main__':
    main()
