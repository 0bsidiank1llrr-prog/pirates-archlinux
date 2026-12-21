#!/usr/bin/env python3
"""Pack the release archive: release/Pirates64.7z, self-contained, unpacked by the player straight into their
Pirates! folder. Normally run as `python build.py [-b]`, which builds first with -b.

    python tools/package/package.py                  # package what is already built (Release|x64)
      --no-pdb          leave pirates64.pdb out (it ships by default)
      -d, --dir         stage release/Pirates64/ only, no archive
      --install DIR     an original install to check the archive against (repeatable); default: PiratesGameDir from
                        pirates.user.props

The files and their sources are in tools/package/manifest.toml. Fails when a file is missing, when DXVK's DLL
(shipped as d3d9x64.dll) is not the one pinned in tools/package/dxvk.lock.toml, when a DLL, exe or Miles plugin is
not x64, when the archive holds a d3d9.dll or pirates64.exe imports d3d9.dll (either would reach the 32-bit original
or the system copy), or when, after the archive is extracted into an empty build/tmp/package_check/, an import of
pirates64.exe or of a shipped DLL or plugin resolves neither from that directory nor from System32. Lists every
archive entry that has the name of a file or folder of an original install (a report).
"""
import argparse
import datetime
import hashlib
import os
import re
import shutil
import struct
import subprocess
import sys
import tomllib
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
HERE = Path(__file__).resolve().parent
CONFIG_DIR = 'build/msbuild/x64/Release'
SEVENZ = 'C:/Program Files/7-Zip/7z.exe'
NAME = 'Pirates64'
IMAGE_FILE_MACHINE_AMD64 = 0x8664
PE_SUFFIXES = ('.exe', '.dll', '.asi', '.flt', '.mix')


def git(*args):
    # --no-optional-locks: read-only, never refreshes the index
    return subprocess.run(['git', '--no-optional-locks', *args], cwd=ROOT, capture_output=True, text=True)


def commit_id():
    r = git('rev-parse', '--short', 'HEAD')
    if r.returncode != 0:
        return 'nogit'
    dirty = git('diff-index', '--quiet', 'HEAD', '--', 'src').returncode != 0
    return r.stdout.strip() + ('-dirty' if dirty else '')


def pe_headers(d):
    e, = struct.unpack_from('<I', d, 0x3c)
    if d[e:e + 4] != b'PE\0\0':
        raise ValueError('not a PE image')
    machine, nsec = struct.unpack_from('<HH', d, e + 4)
    osz, = struct.unpack_from('<H', d, e + 20)
    dirs = e + 24 + (112 if struct.unpack_from('<H', d, e + 24)[0] == 0x20b else 96)
    secs = [struct.unpack_from('<IIII', d, e + 24 + osz + 40 * i + 8) for i in range(nsec)]
    return machine, dirs, secs


def pe_machine(path):
    return pe_headers(path.read_bytes())[0]


def pe_imports(path):
    """The DLL names a PE imports, delay-loaded ones included (as2's build.py)."""
    d = path.read_bytes()
    _, dirs, secs = pe_headers(d)

    def off(rva):
        for vs, va, rs, p in secs:
            if va <= rva < va + max(vs, rs):
                return rva - va + p

    def cstr(o):
        return d[o:d.index(b'\0', o)].decode('ascii')
    names = []
    for idx, size, at in ((1, 20, 12), (13, 32, 4)):  # import, delay import: entry size, name field
        rva, = struct.unpack_from('<I', d, dirs + 8 * idx)
        o = off(rva) if rva else None
        while o is not None:
            n, = struct.unpack_from('<I', d, o + at)
            if not n:
                break
            names.append(cstr(off(n)))
            o += size
    return names


def in_system32(name):
    n = name.lower()
    if n.startswith(('api-ms-', 'ext-ms-')):
        return True
    return (Path(os.environ.get('SystemRoot', r'C:\Windows')) / 'System32' / n).exists()


def default_installs():
    props = ROOT / 'pirates.user.props'
    if props.exists():
        m = re.search(r'<PiratesGameDir>([^<]+)</PiratesGameDir>', props.read_text(encoding='utf-8', errors='replace'))
        if m:
            return [Path(m.group(1).strip())]
    return []


def collect(manifest, subst, with_pdb):
    """[(dest, src Path, template)], missing [(dest, src)], skipped optional [(dest, src)]"""
    entries, missing, notes = [], [], []
    for f in manifest['file']:
        if f.get('pdb') and not with_pdb:
            continue
        src = f['src'].format(**subst)
        dest = f['dest']
        head, _, pattern = src.rpartition('/')
        if pattern.startswith('*'):
            d = ROOT / head
            files = sorted(p for p in d.glob(pattern) if p.is_file()) if d.is_dir() else []
            if not files:
                (notes if f.get('optional') else missing).append((dest, src))
            for p in files:
                entries.append((dest.rstrip('/') + '/' + p.name, p, False))
        else:
            p = ROOT / src
            if not p.is_file():
                (notes if f.get('optional') else missing).append((dest, src))
                continue
            entries.append((dest, p, bool(f.get('template'))))
    return entries, missing, notes


def file_list(entries):
    """The uninstall list: top-level files, and each folder once."""
    seen, out = set(), []
    for dest, *_ in entries:
        top = dest.split('/')[0]
        if top.lower() not in seen:
            seen.add(top.lower())
            out.append(top + ('\\  (the folder)' if '/' in dest else ''))
    return out


def check_install(entries, install):
    """Archive entries whose path (or a parent folder) exists in the install, case-insensitively."""
    existing = {str(p.relative_to(install)).replace('\\', '/').lower(): p.is_dir() for p in install.rglob('*')}
    hits = []
    for dest, *_ in entries:
        parts = dest.split('/')
        for i in range(1, len(parts) + 1):
            key = '/'.join(parts[:i]).lower()
            if key in existing:
                hits.append((dest, '/'.join(parts[:i]), 'folder' if existing[key] else 'file'))
                break
    return hits


def check_extracted(check_dir):
    """Every PE in the extracted tree: x64, and each import found beside the exe (the DLL search's first place) or in
    System32. Plugins in subfolders are loaded by full path; their imports resolve the same way."""
    problems, lines = [], []
    local = {p.name.lower() for p in check_dir.iterdir() if p.is_file()}
    for p in sorted(check_dir.rglob('*')):
        if not p.is_file() or p.suffix.lower() not in PE_SUFFIXES:
            continue
        rel = p.relative_to(check_dir).as_posix()
        if pe_machine(p) != IMAGE_FILE_MACHINE_AMD64:
            problems.append(f'{rel}: not x64')
        imports = pe_imports(p)
        unresolved = [d for d in imports if d.lower() not in local and not in_system32(d)]
        if unresolved:
            problems.append(f'{rel}: imports {", ".join(unresolved)}, found neither beside the exe nor in System32')
        ours = [d for d in imports if d.lower() in local]
        lines.append(f'  {rel}: {len(imports)} imports' + (f'; from the package: {", ".join(ours)}' if ours else ''))
        if rel.lower() == 'pirates64.exe':
            lower = [d.lower() for d in imports]
            if 'd3d9.dll' in lower:
                problems.append('pirates64.exe imports d3d9.dll: the SDK\'s d3d9.lib was linked, not d3d9x64.lib')
            if 'd3d9x64.dll' not in lower:
                lines.append('  WARNING: pirates64.exe does not import d3d9x64.dll (a placeholder exe, or DXVK unused)')
    if 'd3d9.dll' in local:
        problems.append('the archive has a d3d9.dll: the 32-bit original in the game folder would load it')
    return problems, lines


def main():
    p = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    p.add_argument('--no-build', action='store_true')
    p.add_argument('--no-pdb', action='store_true')
    p.add_argument('-d', '--dir', action='store_true')
    p.add_argument('--install', action='append', type=Path)
    a = p.parse_args()

    if not a.dir and not Path(SEVENZ).exists():
        sys.exit(f'7-Zip not found at {SEVENZ} (install 7-Zip, or -d to stage without an archive)')

    lock = tomllib.loads((HERE / 'dxvk.lock.toml').read_text())
    manifest = tomllib.loads((HERE / 'manifest.toml').read_text(encoding='utf-8'))
    entries, missing, notes = collect(manifest, {'dxvk': lock['version'], 'config': CONFIG_DIR}, not a.no_pdb)
    for dest, src in missing:
        print(f'missing: {dest}  <-  {src}', file=sys.stderr)
    if missing:
        sys.exit(f'{len(missing)} file(s) missing')
    for dest, src in notes:
        print(f'note: optional {dest} not packaged ({src} does not exist)')

    for dest, src, _ in entries:
        if dest.lower() == 'd3d9x64.dll':
            h = hashlib.sha256(src.read_bytes()).hexdigest()
            if h != lock['d3d9_sha256']:
                sys.exit(f'd3d9x64.dll (DXVK) sha256 {h} is not the lock\'s {lock["d3d9_sha256"]}')

    date = datetime.date.today().strftime('%Y%m%d')
    commit = commit_id()
    fills = {'{DXVK_VERSION}': lock['version'], '{DATE}': date, '{COMMIT}': commit,
             '{FILE_LIST}': '\n'.join('    ' + n for n in file_list(entries))}

    # Stage release/Pirates64/ (as2's shape), then pack it.
    stage = ROOT / 'release' / NAME
    if stage.exists():
        shutil.rmtree(stage)
    stage.mkdir(parents=True)
    for dest, src, template in entries:
        out = stage / dest
        out.parent.mkdir(parents=True, exist_ok=True)
        if template:
            text = src.read_text(encoding='utf-8')
            for k, v in fills.items():
                text = text.replace(k, v)
            out.write_bytes(text.replace('\r\n', '\n').replace('\n', '\r\n').encode('utf-8'))
        else:
            shutil.copy2(src, out)

    check_from = stage
    archive = None
    if not a.dir:
        # A plain name, as in as2: the date and commit are in the readme inside and in the exe's version.
        archive = ROOT / 'release' / f'{NAME}.7z'
        archive.unlink(missing_ok=True)
        subprocess.run([SEVENZ, 'a', '-t7z', str(archive), str(stage / '*'), '-mx=9', '-mmt=on'], check=True,
                       stdout=subprocess.DEVNULL)
        # The archive as a player gets it: extracted into an empty directory, then checked.
        check_from = ROOT / 'build' / 'tmp' / 'package_check'
        if check_from.exists():
            shutil.rmtree(check_from)
        check_from.mkdir(parents=True)
        subprocess.run([SEVENZ, 'x', str(archive), '-o' + str(check_from), '-y'], check=True,
                       stdout=subprocess.DEVNULL)

    problems, lines = check_extracted(check_from)
    print(f'import check ({check_from.relative_to(ROOT)}):')
    print('\n'.join(lines))
    if problems:
        sys.exit('\n'.join(problems))
    print('  every import resolves beside pirates64.exe or in System32')

    installs = a.install if a.install else default_installs()
    for inst in installs:
        if not (inst / 'Pirates!.exe').is_file():
            print(f'install check: {inst} has no Pirates!.exe; skipped')
            continue
        hits = check_install(entries, inst)
        print(f'install check: {inst}: ' + ('no name in the archive exists there' if not hits else
                                             f'{len(hits)} name(s) exist there:'))
        for dest, path, kind in hits:
            print(f'    {dest}  (the install has the {kind} {path})')
    if not installs:
        print('install check: no install given (--install, or PiratesGameDir in pirates.user.props); skipped')

    total = 0
    print(f'\n{(archive or stage).relative_to(ROOT)}')
    files = sorted(p for p in check_from.rglob('*') if p.is_file())
    width = max(len(p.relative_to(check_from).as_posix()) for p in files)
    for p in files:
        size = p.stat().st_size
        total += size
        print(f'  {p.relative_to(check_from).as_posix():<{width}}  {size:>11,}')
    print(f'  {len(files)} files, {total:,} bytes' + (f'; archive {archive.stat().st_size:,} bytes' if archive else ''))


if __name__ == '__main__':
    main()
