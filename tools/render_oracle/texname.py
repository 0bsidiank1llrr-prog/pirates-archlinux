#!/usr/bin/env python3
"""Name the textures behind diff.py's labels: the sha1 of a texture's uploaded level-0 bytes against the level-0 data
of every DDS under unpacked/ (the FPKs unpacked; uncompressed and DXTn DDS files).

    python tools/render_oracle/texname.py <hash prefix> [...]      # e.g. b5146712 0d19ee32
    python tools/render_oracle/texname.py --all                     # write build/render_oracle/texnames.tsv

A texture the game converts at load (format change, resize) will not match; render targets and textures filled at
run time have no file.
"""
import argparse
import hashlib
import os
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
UNPACKED = os.path.join(ROOT, 'unpacked')
OUT = os.path.join(ROOT, 'build', 'render_oracle', 'texnames.tsv')


def level0(data):
    """The DDS's level-0 bytes, or None."""
    if data[:4] != b'DDS ' or len(data) < 128:
        return None
    height, width = struct.unpack_from('<II', data, 12)
    pf_flags = struct.unpack_from('<I', data, 80)[0]
    fourcc = data[84:88]
    bits = struct.unpack_from('<I', data, 88)[0]
    if pf_flags & 0x4:
        block = {b'DXT1': 8, b'DXT2': 16, b'DXT3': 16, b'DXT4': 16, b'DXT5': 16}.get(fourcc)
        if block is None:
            return None
        size = max(1, (width + 3) // 4) * max(1, (height + 3) // 4) * block
        label = fourcc.decode()
    else:
        size = width * height * bits // 8
        label = '%dbpp' % bits
    return data[128:128 + size], '%dx%d %s' % (width, height, label)


def table():
    rows = []
    for dirpath, _dirs, files in os.walk(UNPACKED):
        for f in files:
            if not f.lower().endswith('.dds'):
                continue
            p = os.path.join(dirpath, f)
            with open(p, 'rb') as fh:
                r = level0(fh.read())
            if r:
                rows.append((hashlib.sha1(r[0]).hexdigest(), r[1], os.path.relpath(p, ROOT)))
    return rows


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('prefixes', nargs='*')
    ap.add_argument('--all', action='store_true')
    a = ap.parse_args()
    rows = table()
    if a.all:
        with open(OUT, 'w', encoding='utf-8') as f:
            f.write('sha1\tsize_format\tfile\n')
            for row in sorted(rows):
                f.write('\t'.join(row) + '\n')
        print('%d textures -> %s' % (len(rows), OUT))
    for pre in a.prefixes:
        hits = [r for r in rows if r[0].startswith(pre)]
        print('%s: %s' % (pre, '; '.join('%s (%s)' % (r[2], r[1]) for r in hits) or 'no file'))


if __name__ == '__main__':
    main()
