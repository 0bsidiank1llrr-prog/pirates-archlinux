#!/usr/bin/env python3
"""Fetch DXVK's x64 d3d9.dll and its licence into third_party/dxvk/<version>/, and the DLL as third_party/dxvk/d3d9x64.dll.

    python tools/package/fetch_dxvk.py              # the version pinned in tools/package/dxvk.lock.toml
    python tools/package/fetch_dxvk.py --latest     # the project's latest GitHub release; rewrites the lock

The release tarball's sha256 is checked against GitHub's asset digest (and against the lock when pinned); the lock
records the version, the tarball's and the DLL's sha256. package.py refuses a d3d9.dll whose hash is not the lock's.
Only x64/d3d9.dll is taken from the tarball; nothing in it is run. The modern x64 build imports Direct3D 9 from
d3d9x64.dll (third_party/d3d9x64/d3d9x64.def), so the 32-bit original in the same folder keeps the system d3d9;
pirates.vcxproj copies third_party/dxvk/d3d9x64.dll next to the exe, package.py ships it under that name.
"""
import argparse
import hashlib
import io
import json
import sys
import tarfile
import tomllib
import urllib.request
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
LOCK = Path(__file__).resolve().parent / 'dxvk.lock.toml'
REPO = 'doitsujin/dxvk'
UA = {'User-Agent': 'fetch-dxvk'}


def get(url):
    with urllib.request.urlopen(urllib.request.Request(url, headers=UA), timeout=120) as r:
        return r.read()


def sha256(data):
    return hashlib.sha256(data).hexdigest()


def release(tag):
    url = f'https://api.github.com/repos/{REPO}/releases/' + ('latest' if tag is None else f'tags/{tag}')
    rel = json.loads(get(url))
    tag = rel['tag_name']
    version = tag.lstrip('v')
    name = f'dxvk-{version}.tar.gz'
    asset = next((a for a in rel['assets'] if a['name'] == name), None)
    if asset is None:
        sys.exit(f'{tag}: no {name} among the release assets')
    digest = (asset.get('digest') or '').removeprefix('sha256:')
    return tag, version, asset['browser_download_url'], digest


def main():
    p = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    p.add_argument('--latest', action='store_true', help='take the latest release and rewrite the lock')
    a = p.parse_args()

    lock = tomllib.loads(LOCK.read_text()) if LOCK.exists() else None
    if not a.latest and lock is None:
        sys.exit(f'no {LOCK.name}: run with --latest once')
    tag, version, url, digest = release(None if a.latest else lock['tag'])

    out = ROOT / 'third_party' / 'dxvk' / version
    dll_path = out / 'x64' / 'd3d9.dll'
    lic_path = out / 'LICENSE'
    renamed = ROOT / 'third_party' / 'dxvk' / 'd3d9x64.dll'
    if not a.latest and dll_path.exists() and lic_path.exists() and sha256(dll_path.read_bytes()) == lock['d3d9_sha256']:
        renamed.write_bytes(dll_path.read_bytes())
        print(f'DXVK {version}: already in {out.relative_to(ROOT)}; {renamed.relative_to(ROOT)} refreshed')
        return

    print(f'DXVK {tag}: {url}')
    tarball = get(url)
    tar_sha = sha256(tarball)
    if digest and tar_sha != digest:
        sys.exit(f'tarball sha256 {tar_sha} differs from GitHub\'s digest {digest}')
    if not a.latest and tar_sha != lock['tarball_sha256']:
        sys.exit(f'tarball sha256 {tar_sha} differs from the lock\'s {lock["tarball_sha256"]}')

    member = f'dxvk-{version}/x64/d3d9.dll'
    with tarfile.open(fileobj=io.BytesIO(tarball), mode='r:gz') as tf:
        info = tf.getmember(member)
        if not info.isfile():
            sys.exit(f'{member} is not a regular file')
        dll = tf.extractfile(info).read()
    licence = get(f'https://raw.githubusercontent.com/{REPO}/{tag}/LICENSE')

    dll_path.parent.mkdir(parents=True, exist_ok=True)
    dll_path.write_bytes(dll)
    lic_path.write_bytes(licence)
    dll_sha = sha256(dll)
    (out / 'SHA256SUMS').write_text(f'{tar_sha}  dxvk-{version}.tar.gz\n{dll_sha}  x64/d3d9.dll\n'
                                    f'{sha256(licence)}  LICENSE\n')
    if not a.latest and dll_sha != lock['d3d9_sha256']:
        sys.exit(f'd3d9.dll sha256 {dll_sha} differs from the lock\'s {lock["d3d9_sha256"]}')
    if a.latest:
        LOCK.write_text('# Written by fetch_dxvk.py --latest. package.py checks d3d9.dll against d3d9_sha256.\n'
                        f'tag = "{tag}"\nversion = "{version}"\nurl = "{url}"\n'
                        f'tarball_sha256 = "{tar_sha}"\nd3d9_sha256 = "{dll_sha}"\n'
                        f'licence_sha256 = "{sha256(licence)}"\n')
        print(f'wrote {LOCK.relative_to(ROOT)}')
    renamed.write_bytes(dll)
    print(f'DXVK {version}: x64/d3d9.dll {len(dll)} bytes, sha256 {dll_sha}; LICENSE -> {out.relative_to(ROOT)}')


if __name__ == '__main__':
    main()
