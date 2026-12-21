#!/usr/bin/env python3
"""Fetch apitrace's Windows builds (win32 and win64) into artifacts/apitrace/<version>/{win32,win64}/.

    python tools/render_oracle/fetch_apitrace.py            # the version pinned in apitrace.lock.toml
    python tools/render_oracle/fetch_apitrace.py --latest   # the project's latest GitHub release; rewrites the lock

Each archive's sha256 is checked against GitHub's asset digest and against the lock when pinned. The archives are
unpacked with 7-Zip (C:\\Program Files\\7-Zip\\7z.exe) into a fresh directory; nothing in them is run by this script.
The render oracle uses lib\\wrappers\\d3d9.dll (the Direct3D 9 tracing wrapper) and bin\\apitrace.exe (dump).
"""
import argparse
import hashlib
import json
import shutil
import subprocess
import sys
import tomllib
import urllib.request
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
LOCK = Path(__file__).resolve().parent / 'apitrace.lock.toml'
REPO = 'apitrace/apitrace'
UA = {'User-Agent': 'fetch-apitrace'}
SEVEN_ZIP = r'C:\Program Files\7-Zip\7z.exe'
FLAVOURS = ('win32', 'win64')


def get(url):
    with urllib.request.urlopen(urllib.request.Request(url, headers=UA), timeout=300) as r:
        return r.read()


def sha256(data):
    return hashlib.sha256(data).hexdigest()


def release(tag):
    url = f'https://api.github.com/repos/{REPO}/releases/' + ('latest' if tag is None else f'tags/{tag}')
    rel = json.loads(get(url))
    tag = rel['tag_name']
    assets = {}
    for flavour in FLAVOURS:
        name = f'apitrace-{tag}-{flavour}.7z'
        a = next((a for a in rel['assets'] if a['name'] == name), None)
        if a is None:
            sys.exit(f'{tag}: no {name} among the release assets')
        assets[flavour] = (name, a['browser_download_url'], (a.get('digest') or '').removeprefix('sha256:'))
    return tag, assets


def unpack(archive, dest):
    if dest.exists():
        shutil.rmtree(dest)
    dest.mkdir(parents=True)
    subprocess.run([SEVEN_ZIP, 'x', '-y', '-bd', f'-o{dest}', str(archive)], check=True, capture_output=True)
    # The archives hold one top directory (apitrace-<tag>-<flavour>): flatten it.
    tops = list(dest.iterdir())
    if len(tops) == 1 and tops[0].is_dir():
        for p in tops[0].iterdir():
            p.rename(dest / p.name)
        tops[0].rmdir()


def main():
    p = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    p.add_argument('--latest', action='store_true', help='take the latest release and rewrite the lock')
    a = p.parse_args()

    lock = tomllib.loads(LOCK.read_text()) if LOCK.exists() else None
    if not a.latest and lock is None:
        sys.exit(f'no {LOCK.name}: run with --latest once')
    tag, assets = release(None if a.latest else lock['tag'])
    out = ROOT / 'artifacts' / 'apitrace' / tag
    out.mkdir(parents=True, exist_ok=True)
    rows = {}
    for flavour, (name, url, digest) in assets.items():
        wrapper = out / flavour / 'lib' / 'wrappers' / 'd3d9.dll'
        key = f'{flavour}_d3d9_sha256'
        if not a.latest and wrapper.exists() and sha256(wrapper.read_bytes()) == lock.get(key):
            print(f'apitrace {tag} {flavour}: already in {out.relative_to(ROOT)}')
            rows[flavour] = (lock[f'{flavour}_archive_sha256'], lock[key])
            continue
        print(f'apitrace {tag} {flavour}: {url}')
        data = get(url)
        h = sha256(data)
        if digest and h != digest:
            sys.exit(f'{name}: sha256 {h} differs from GitHub\'s digest {digest}')
        if not a.latest and h != lock[f'{flavour}_archive_sha256']:
            sys.exit(f'{name}: sha256 {h} differs from the lock\'s')
        archive = out / name
        archive.write_bytes(data)
        unpack(archive, out / flavour)
        if not wrapper.exists():
            sys.exit(f'{name}: no lib/wrappers/d3d9.dll after unpacking')
        wh = sha256(wrapper.read_bytes())
        if not a.latest and wh != lock[key]:
            sys.exit(f'{flavour} d3d9.dll sha256 {wh} differs from the lock\'s')
        rows[flavour] = (h, wh)
    if a.latest:
        text = '# Written by fetch_apitrace.py --latest. The render oracle (tools/render_oracle) uses these builds.\n'
        text += f'tag = "{tag}"\n'
        for flavour, (h, wh) in rows.items():
            text += (f'{flavour}_url = "{assets[flavour][1]}"\n{flavour}_archive_sha256 = "{h}"\n'
                     f'{flavour}_d3d9_sha256 = "{wh}"\n')
        LOCK.write_text(text)
        print(f'wrote {LOCK.relative_to(ROOT)}')


if __name__ == '__main__':
    main()
