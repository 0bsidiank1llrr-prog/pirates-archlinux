"""Apply the source renames (checks/rename/*.tsv) to the oracle's own files, which the rename tool does not reach:
tests/logic/*.cpp, *.h and tools/oracle/regions.py.

    python tests/logic/sync_names.py [--dry-run]

What is renamed:
- C++ (tests/logic): types, globals and functions as whole words, except after `.` / `->` (members) and the
  quoted layout names of the REGION table (a type's old name in quotes becomes the new one).
- tools/oracle/regions.py: layout names (types), region names (globals), and each layout's fields by the map's
  owner column (`field` rows).
Single pass per file, so a map with a -> b and b -> c does not chain. Idempotent. Prints every changed line.
"""
import argparse
import glob
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
WORDS = ('type', 'global', 'function', 'alias')


def load_maps():
    words, types, fields = {}, {}, {}
    for path in sorted(glob.glob(os.path.join(ROOT, 'checks', 'rename', '*.tsv'))):
        for line in open(path, encoding='utf-8'):
            if line.startswith('#') or not line.strip():
                continue
            p = line.rstrip('\n').split('\t')
            if len(p) < 3 or not p[1] or not p[2] or p[1] == p[2]:
                continue
            kind, old, new = p[0], p[1], p[2]
            if not re.fullmatch(r'[A-Za-z_]\w*', old) or not re.fullmatch(r'[A-Za-z_]\w*', new):
                continue
            if kind in WORDS:
                words[old] = new
                if kind == 'type':
                    types[old] = new
            elif kind == 'field' and len(p) > 3 and p[3]:
                fields.setdefault(p[3], {})[old] = new
    # A field's owner is named by its old type name; the layout may already carry the new one.
    for old, new in list(types.items()):
        if old in fields:
            fields.setdefault(new, {}).update(fields[old])
    return words, types, fields


def sub_words(text, mapping, quoted_only=None):
    if not mapping:
        return text
    pat = re.compile(r'(?<![\w.>])(%s)(?!\w)' % '|'.join(re.escape(k) for k in sorted(mapping, key=len, reverse=True)))
    return pat.sub(lambda m: mapping[m.group(1)], text)


def sync_cpp(text, words, types):
    # Quoted layout names first ("cityStats" -> "CityStats"), then identifiers outside strings and comments.
    text = re.sub(r'"(%s)"' % '|'.join(map(re.escape, types)) if types else r'(?!x)x',
                  lambda m: '"%s"' % types[m.group(1)], text)
    out = []
    for line in text.split('\n'):
        code, sep, comment = line.partition('//')
        parts = re.split(r'("(?:[^"\\]|\\.)*")', code)
        parts = [p if p.startswith('"') else sub_words(p, words) for p in parts]
        out.append(''.join(parts) + sep + comment)
    return '\n'.join(out)


def sync_regions(text, words, types, fields):
    lines = text.split('\n')
    layout = None
    for i, line in enumerate(lines):
        m = re.match(r"\s*'(\w+)': \[", line)
        if m:
            layout = m.group(1)
        if line.startswith('SIZES') or line.startswith('WORLDGEN') or line.startswith('def '):
            layout = None
        if layout is not None:
            fmap = fields.get(layout, {})
            line = re.sub(r"\('(\w+)',", lambda m: "('%s'," % fmap.get(m.group(1), m.group(1)), line)
        # Inside a layout, "('name'," is a field (done above); elsewhere it is a region's global.
        line = re.sub(r"(?<!\()'(\w+)'" if layout is not None else r"'(\w+)'", lambda m: "'%s'" % (types.get(m.group(1)) or
                                                      (words.get(m.group(1)) if m.group(1).startswith('g')
                                                       else None) or m.group(1)), line)
        lines[i] = line
    return '\n'.join(lines)


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('--dry-run', action='store_true')
    a = ap.parse_args()
    words, types, fields = load_maps()
    files = sorted(glob.glob(os.path.join(HERE, '*.cpp')) + glob.glob(os.path.join(HERE, '*.h')))
    regions_py = os.path.join(ROOT, 'tools', 'oracle', 'regions.py')
    changed = 0
    for path in files + [regions_py]:
        old = open(path, encoding='utf-8').read()
        new = sync_regions(old, words, types, fields) if path == regions_py else sync_cpp(old, words, types)
        if new == old:
            continue
        changed += 1
        for o, n in zip(old.split('\n'), new.split('\n')):
            if o != n:
                print('%s:\n  - %s\n  + %s' % (os.path.relpath(path, ROOT), o.strip(), n.strip()))
        if not a.dry_run:
            with open(path, 'w', encoding='utf-8', newline='') as f:
                f.write(new)
    print('%d files %s' % (changed, 'would change' if a.dry_run else 'changed'))


if __name__ == '__main__':
    main()
