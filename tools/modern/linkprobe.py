#!/usr/bin/env python3
"""Link the objects tools/modern/scan.py left under build/modern/obj/<platform><tag>/ with the modern build's
libraries, and list what the link is missing.

    python tools/modern/linkprobe.py [-p x64|Win32] [--tag .masked]

The library path and libraries come from MSBuild's diag log of scan.py's probe (build/modern/probe_<platform>.log).
Output: build/modern/link.<platform><tag>.txt (the linker's output) and unresolved.<platform><tag>.tsv:
symbol, undecorated, number of referencing objects, the referencing objects.
"""
import argparse
import collections
import re
import subprocess
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
OUT = ROOT / 'build' / 'modern'


def main():
    p = argparse.ArgumentParser()
    p.add_argument('-p', '--platform', default='Win32')
    p.add_argument('--tag', default='')
    p.add_argument('--force', metavar='EXE', help='link anyway (/FORCE:UNRESOLVED: a call to a missing function '
                   'jumps to 0) with a PDB, to EXE; for running what exists, never for shipping')
    a = p.parse_args()
    log = (OUT / f'probe_{a.platform}.log').read_text(encoding='utf-8', errors='replace')
    libpath = re.search(r'^\s*LibraryPath = (.*)$', log, re.M).group(1)
    libs = re.search(r'^\s*PiratesGamebryo122Libs = (.*)$', log, re.M).group(1)
    milib = 'mss64.lib' if a.platform == 'x64' else 'mss32.lib'
    binklib = 'binkw64.lib' if a.platform == 'x64' else 'binkw32.lib'
    cl = (OUT / f'flags.{a.platform}.txt').read_text(encoding='utf-8').splitlines()[0]
    link = str(Path(cl).parent / 'link.exe')
    objs = sorted(str(o) for o in (OUT / 'obj' / (a.platform + a.tag)).rglob('*.obj'))
    rsp = OUT / f'link.{a.platform}{a.tag}.rsp'
    lines = ['/NOLOGO', '/SUBSYSTEM:WINDOWS', f'/OUT:{a.force or OUT / ("probe" + a.platform + a.tag + ".exe")}',
             '/INCREMENTAL:NO', '/DYNAMICBASE:NO', '/HIGHENTROPYVA:NO']
    if a.force:
        lines += ['/FORCE:UNRESOLVED', '/DEBUG:FULL']
    lines += [f'/LIBPATH:"{d}"' for d in libpath.split(';') if d]
    lines += [f'"{o}"' for o in objs]
    lines += libs.split(';') + ['d3dx9.lib', 'd3d9.lib', 'dxguid.lib', 'dinput8.lib', milib, binklib, 'winmm.lib',
                                'kernel32.lib', 'user32.lib', 'gdi32.lib', 'advapi32.lib', 'ole32.lib', 'oleaut32.lib', 'shell32.lib', 'version.lib']
    rsp.write_text('\n'.join(lines) + '\n', encoding='utf-8')
    r = subprocess.run([link, f'@{rsp}'], capture_output=True, text=True, errors='replace')
    text = r.stdout + r.stderr
    (OUT / f'link.{a.platform}{a.tag}.txt').write_text(text, encoding='utf-8')

    refs = collections.defaultdict(set)
    for line in text.splitlines():
        m = re.match(r'^(\S+?\.obj) : error LNK20(?:19|01): unresolved external symbol (.*?)(?: referenced in function .*)?$',
                     line.strip())
        if m:
            sym = m.group(2).strip()
            refs[sym].add(Path(m.group(1)).stem)
    syms = list(refs)
    und = {}
    if syms:
        tool = Path(cl).parent / 'undname.exe'
        chunk = 200
        for i in range(0, len(syms), chunk):
            part = syms[i:i + chunk]
            decorated = [re.search(r'\((\S+)\)\s*$', s).group(1) if re.search(r'\((\S+)\)\s*$', s) else s for s in part]
            for s, d in zip(part, decorated):
                und[s] = s
    with open(OUT / f'unresolved.{a.platform}{a.tag}.tsv', 'w', encoding='utf-8') as f:
        f.write('symbol\trefs\tobjects\n')
        for s in sorted(syms, key=lambda s: (-len(refs[s]), s)):
            f.write(f'{und[s]}\t{len(refs[s])}\t{",".join(sorted(refs[s]))}\n')
    print(f'{len(objs)} objects; link exit {r.returncode}; {len(syms)} unresolved symbols')
    others = [l for l in text.splitlines() if 'error LNK' in l and 'unresolved external' not in l]
    print(f'{len(others)} other link errors')
    for l in others[:20]:
        print('  ' + l)


if __name__ == '__main__':
    main()
