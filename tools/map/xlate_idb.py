"""Re-address the IDA database's export from retail05 to gog through the function map.

build/idb/*.tsv (tools/idb/export_names.py) is addressed in the 2005 image. This writes the
same three tables addressed in the 2007 one, into build/gog/idb/, where apply_idb.py picks
them up when the target is gog.

    function rows    the entry through fnmap.tsv. A pair whose bodies differ gets a note in
                     its comment with the retail05 address and the similarity.
    data labels      through the data map (tools/map/maplib.py): voted addresses, and
                     addresses between two voted neighbours that moved by the same amount.
    code labels and
    line comments    inside a function whose pair has the identical signature: same offset
                     from the entry. On data: through datamap.tsv. Otherwise dropped.

Usage: python tools/map/xlate_idb.py
"""
import bisect, collections, os, sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'pirlib'))
sys.path.insert(0, HERE)
import paths
import maplib


def rows(path):
    with open(path, encoding='utf-8') as f:
        for line in f:
            if not line.startswith('#'):
                yield line.rstrip('\n').split('\t')


def header(path):
    with open(path, encoding='utf-8') as f:
        return f.readline()


def main():
    src = os.path.join(paths.BUILD, 'idb')
    mapdir = os.path.join(paths.BUILD, 'map')
    out = os.path.join(paths.BUILD, 'gog', 'idb')
    os.makedirs(out, exist_ok=True)
    st = collections.Counter()

    mp = maplib.Map()
    fmap, dmap, inside = mp.fmap, mp, mp.code

    with open(os.path.join(out, 'functions.tsv'), 'w', encoding='utf-8', newline='\n') as f:
        f.write(header(os.path.join(src, 'functions.tsv')))
        for r in rows(os.path.join(src, 'functions.tsv')):
            a = int(r[0], 16)
            st['functions'] += 1
            if a not in fmap:
                st['functions_unmapped'] += 1
                st['hand_named_unmapped'] += r[2] == '1'
                continue
            b, sim, _ = fmap[a]
            r = list(r)
            r[1] = '%x' % (b + int(r[1], 16) - a)
            r[0] = '%x' % b
            if sim < 1.0:
                note = 'retail05 %x: the body differs in gog (similarity %.2f)' % (a, sim)
                r[7] = (r[7] + '\\n' + note) if r[7] else note
                st['functions_differ'] += 1
            f.write('\t'.join(r) + '\n')
            st['functions_mapped'] += 1

    with open(os.path.join(out, 'names.tsv'), 'w', encoding='utf-8', newline='\n') as f:
        f.write(header(os.path.join(src, 'names.tsv')))
        for rva, kind, user, name in rows(os.path.join(src, 'names.tsv')):
            a = int(rva, 16)
            if kind == 'func':
                b = fmap[a][0] if a in fmap else None
            elif kind == 'data':
                b = dmap.data(a)
            else:
                b = inside(a)
            key = '%s_labels%s' % (kind, '_hand' if user == '1' else '')
            st[key] += 1
            if b is None:
                st[key + '_unmapped'] += 1
                continue
            f.write('%x\t%s\t%s\t%s\n' % (b, kind, user, name))

    with open(os.path.join(out, 'comments.tsv'), 'w', encoding='utf-8', newline='\n') as f:
        f.write(header(os.path.join(src, 'comments.tsv')))
        for rva, rep, text in rows(os.path.join(src, 'comments.tsv')):
            a = int(rva, 16)
            b = inside(a)
            if b is None:
                b = dmap.data(a)
            st['comments'] += 1
            if b is None:
                st['comments_unmapped'] += 1
                continue
            f.write('%x\t%s\t%s\n' % (b, rep, text))

    for k in sorted(st):
        print('  %-28s %d' % (k, st[k]))
    print('-> %s' % out)


if __name__ == '__main__':
    main()
