"""Extract the game's .FPK archives (the Firaxis format Civ4 also uses).

    u32 version (2), u32 count
    count x { u32 namelen, char name[namelen rounded up to 4] (every byte +1), u32 checksum, u32 tag,
              u32 length, u32 offset }
    bodies

The namespace is flat. Each archive goes to its own folder so that a name present in two
archives stays visible; the index records every entry.

    python tools/fpk/unfpk.py [--list] [archive ...]     default: Assets/*.FPK

Output: unpacked/<archive stem>/<name>, unpacked/index.tsv (config.toml [paths] unpacked; tracked in git)
        (archive, name, length, offset, checksum, tag)
"""
import glob, os, struct, sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'pirlib'))
import paths


def entries(f):
    version, count = struct.unpack('<II', f.read(8))
    if version != 2:
        raise ValueError('FPK version %d' % version)
    out = []
    for _ in range(count):
        n, = struct.unpack('<I', f.read(4))
        raw = f.read((n + 3) & ~3)[:n]
        name = bytes((b - 1) & 0xFF for b in raw).decode('latin1')
        if not name or name in ('.', '..') or any(c in name for c in '/\\:\0'):
            raise ValueError('unsafe name %r' % name)
        checksum, tag, length, offset = struct.unpack('<IIII', f.read(16))
        out.append((name, length, offset, checksum, tag))
    return out


def main():
    listing = '--list' in sys.argv
    args = [a for a in sys.argv[1:] if not a.startswith('--')]
    archives = args or sorted(glob.glob(os.path.join(paths.ROOT, 'Assets', '*.FPK')))
    outroot = paths.UNPACKED
    os.makedirs(outroot, exist_ok=True)
    seen, total, nbytes = {}, 0, 0
    with open(os.path.join(outroot, 'index.tsv'), 'w') as idx:
        idx.write('#archive\tname\tlength\toffset\tchecksum\ttag\n')
        for a in archives:
            stem = os.path.splitext(os.path.basename(a))[0]
            size = os.path.getsize(a)
            with open(a, 'rb') as f:
                ents = entries(f)
                if not listing:
                    os.makedirs(os.path.join(outroot, stem), exist_ok=True)
                for name, length, offset, checksum, tag in ents:
                    if offset + length > size:
                        raise ValueError('%s: %s runs past the end' % (stem, name))
                    idx.write('%s\t%s\t%d\t%d\t%08x\t%08x\n' % (stem, name, length, offset, checksum, tag))
                    seen.setdefault(name.lower(), []).append(stem)
                    if not listing:
                        f.seek(offset)
                        with open(os.path.join(outroot, stem, name), 'wb') as o:
                            o.write(f.read(length))
                    total += 1
                    nbytes += length
            print('%-10s %6d entries' % (stem, len(ents)))
    dup = {k: v for k, v in seen.items() if len(v) > 1}
    print('%d entries, %d bytes, %d names in more than one archive' % (total, nbytes, len(dup)))
    ext = {}
    for k in seen:
        e = os.path.splitext(k)[1]
        ext[e] = ext.get(e, 0) + 1
    print('  '.join('%s %d' % kv for kv in sorted(ext.items(), key=lambda kv: -kv[1])))
    print('-> %s' % outroot)


if __name__ == '__main__':
    main()
