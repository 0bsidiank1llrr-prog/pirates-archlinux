#!/usr/bin/env python3
"""Compile every source of pirates.vcxproj with the modern toolchain, one file at a time, and tally the errors.

    python tools/modern/scan.py [-p x64|Win32] [-j N] [files...]

The compiler, its flags and the include path come from MSBuild (a /v:diag ClCompile run of one file of the project's
Release configuration), not from this script, so they follow the project. Differences from the project's build, all
for the measurement: no unity build, no /GL (plain COFF objects, so they can be linked and inspected), no /Zi, no /MP.

Output, under build/modern/:
    errors.<platform>.txt        every error line, grouped by source file
    summary.<platform>.tsv       file, status, error count, first error
    obj/<platform>/...           the objects of the files that compiled
"""
import argparse
import os
import re
import shlex
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
OUT = ROOT / 'build' / 'modern'
ERR_RE = re.compile(r'^(?P<loc>.+?)\((?P<line>\d+)(?:,\d+)?\)\s*:\s*(?:fatal )?error (?P<code>C\d+)\s*:\s*(?P<msg>.*)$')


def msbuild():
    vswhere = Path(os.environ.get('ProgramFiles(x86)', r'C:\Program Files (x86)')) / \
        'Microsoft Visual Studio' / 'Installer' / 'vswhere.exe'
    out = subprocess.run([str(vswhere), '-latest', '-prerelease', '-products', '*', '-requires',
                          'Microsoft.Component.MSBuild', '-find', r'MSBuild\**\Bin\amd64\MSBuild.exe'],
                         capture_output=True, text=True).stdout
    for line in out.splitlines():
        if Path(line.strip()).exists():
            return line.strip()
    sys.exit('MSBuild not found (vswhere)')


def sources():
    text = (ROOT / 'pirates.vcxproj').read_text(encoding='utf-8')
    return [m.group(1) for m in re.finditer(r'<ClCompile Include="([^"]+)"\s*/>', text)]


def probe(platform, sample):
    """The cl command line and INCLUDE that MSBuild uses for one file of Release|<platform>."""
    # Per process: several workers run this at once. The finished log replaces probe_<platform>.log (linkprobe.py
    # reads that) in one step.
    probe_dir = OUT / 'probe' / f'{platform}.{os.getpid()}'
    log = OUT / f'probe_{platform}.{os.getpid()}.log'
    props = ';'.join([f'Configuration=Release', f'Platform={platform}', 'EnableUnitySupport=false',
                      f'SelectedFiles={sample}', f'IntDir={probe_dir}\\', f'OutDir={probe_dir}\\'])
    with open(log, 'w', encoding='utf-8', errors='replace') as f:
        subprocess.run([msbuild(), str(ROOT / 'pirates.vcxproj'), '/nologo', '/t:ClCompile', '/v:diag', '/p:' + props],
                       cwd=ROOT, stdout=f, stderr=subprocess.STDOUT)
    text = log.read_text(encoding='utf-8', errors='replace')
    os.replace(log, OUT / f'probe_{platform}.log')
    import shutil
    shutil.rmtree(probe_dir, ignore_errors=True)
    cmd = include = external = None
    for line in text.splitlines():
        s = line.strip()
        if cmd is None and re.match(r'^\S+\\CL\.exe /c ', s, re.I) and s.endswith(')'):
            cmd = re.sub(r'\s*\(TaskId:\d+\)$', '', s)
        if include is None and s.startswith('IncludePath = '):
            include = s[len('IncludePath = '):]
        if external is None and s.startswith('ExternalIncludePath = '):
            external = s[len('ExternalIncludePath = '):]
    if not cmd or not include:
        sys.exit(f'could not find the cl command line or IncludePath in {log}')
    return cmd, include, external or ''


def flags_from(cmd, sample):
    args = shlex.split(cmd, posix=False)
    exe = args[0]
    keep = []
    for a in args[1:]:
        u = a.strip('"')
        if u == sample or u.endswith(sample):
            continue
        if a in ('/GL', '/Zi', '/MP', '/c') or a.startswith(('/Fo', '/Fd', '/errorReport')):
            continue
        keep.append(a)
    return exe, keep


def compile_one(exe, flags, env, platform, src):
    obj = OUT / 'obj' / platform / Path(src).with_suffix('.obj')
    obj.parent.mkdir(parents=True, exist_ok=True)
    cmd = f'"{exe}" /c ' + ' '.join(flags) + f' /Fo"{obj}" {src}'
    r = subprocess.run(cmd, cwd=ROOT, env=env, capture_output=True, text=True, errors='replace')
    out = r.stdout + r.stderr
    errors = [l.strip() for l in out.splitlines() if ERR_RE.match(l.strip())]
    warnings = [l.strip() for l in out.splitlines() if ': warning C' in l]
    if r.returncode != 0 and obj.exists():
        obj.unlink()
    return src, r.returncode, errors, warnings


def main():
    p = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    p.add_argument('-p', '--platform', choices=('x64', 'Win32'), default='x64')
    p.add_argument('-j', '--jobs', type=int, default=os.cpu_count())
    p.add_argument('--extra', default='', help='more cl flags (e.g. /FI a header that masks a known error)')
    p.add_argument('--tag', default='', help='suffix for the output names and object folder')
    p.add_argument('files', nargs='*')
    a = p.parse_args()

    OUT.mkdir(parents=True, exist_ok=True)
    srcs = sources()
    sample = srcs[0]
    cmd, include, external = probe(a.platform, sample)
    exe, flags = flags_from(cmd, sample)
    if a.extra:
        flags += a.extra.split()
    env = dict(os.environ)
    env['INCLUDE'] = include
    env['EXTERNAL_INCLUDE'] = external
    exe_dir = str(Path(exe).parent)
    env['PATH'] = exe_dir + os.pathsep + env.get('PATH', '')
    (OUT / f'flags.{a.platform}.txt').write_text(exe + '\n' + ' '.join(flags) + '\nINCLUDE=' + include + '\n',
                                                 encoding='utf-8')

    todo = a.files or srcs
    objdir = a.platform + a.tag
    with ThreadPoolExecutor(a.jobs) as pool:
        results = list(pool.map(lambda s: compile_one(exe, flags, env, objdir, s), todo))

    ok = [r for r in results if r[1] == 0]
    bad = [r for r in results if r[1] != 0]
    suffix = a.tag + ('' if not a.files else '.partial')
    with open(OUT / f'errors.{a.platform}{suffix}.txt', 'w', encoding='utf-8') as f:
        for src, rc, errors, _ in sorted(bad):
            f.write(f'### {src} ({len(errors)} errors)\n')
            for e in errors:
                f.write(e + '\n')
            f.write('\n')
    with open(OUT / f'warnings.{a.platform}{suffix}.txt', 'w', encoding='utf-8') as f:
        for src, rc, _, warnings in sorted(results):
            for w in sorted(set(warnings)):
                f.write(f'{src}\t{w}\n')
    with open(OUT / f'summary.{a.platform}{suffix}.tsv', 'w', encoding='utf-8') as f:
        f.write('file\tstatus\terrors\twarnings\tfirst_error\n')
        for src, rc, errors, warnings in sorted(results):
            f.write(f'{src}\t{"ok" if rc == 0 else "fail"}\t{len(errors)}\t{len(warnings)}\t'
                    f'{errors[0] if errors else ""}\n')
    print(f'{a.platform}: {len(ok)} compile, {len(bad)} fail, of {len(results)}')


if __name__ == '__main__':
    main()
