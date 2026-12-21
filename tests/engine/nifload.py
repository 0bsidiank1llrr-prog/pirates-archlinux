"""Load the game's NIF / KF / KFM files with the modern build's engine (Gamebryo 1.2.2 + port.patch).

    python tests/engine/nifload.py build [--x86]             compile tests/engine/nifload.cpp against build/gamebryo/<arch>
    python tests/engine/nifload.py run [--sample N] [--x86]  load a sample spread over the archives (default 200), or
                                                             every file with --sample 0; results to
                                                             build/tmp/engine/nifload_<n>.tsv and a summary
    python tests/engine/nifload.py bind [--x86]              every NIF / KF: controllers left without an interpolator,
                                                             empty / half-filled sequence slots, emitter conversion;
                                                             -> build/tmp/engine/bind_<arch>.tsv and a summary

The engine libraries come from `python tools/gamebryo/port.py build [--x86]`. A file that kills the process is
recorded as `died` and the run resumes after it.
"""
import collections, glob, os, random, re, subprocess, sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, os.path.join(ROOT, 'tools', 'gamebryo'))
sys.path.insert(0, os.path.join(ROOT, 'tools', 'pirlib'))
import port, paths

OUT = os.path.join(paths.BUILD, 'tmp', 'engine')
ASSETS = os.path.join(ROOT, 'unpacked')
LIBS = ['NiOldParticle', 'NiAnimation', 'NiParticle', 'NiCollision', 'NiMain', 'NiSystem']


def exe(arch):
    return os.path.join(OUT, 'nifload_%s.exe' % arch)


def build(arch):
    env = port.setup(arch, port.WORK)
    os.makedirs(OUT, exist_ok=True)
    libdir = os.path.join(paths.BUILD, 'gamebryo', arch)
    flags = ['/nologo', '/O2', '/MT', '/EHs-c-', '/GR-', '/std:c++17', '/permissive', '/Zc:strictStrings-',
             '/D_HAS_EXCEPTIONS=0', '/D_CRT_SECURE_NO_WARNINGS', '/DWIN32', '/DNDEBUG', '/D_DX9', '/wd4996',
             '/Fe' + exe(arch), '/Fo' + os.path.join(OUT, 'nifload_%s.obj' % arch)]
    flags += ['/I' + i for i in port.include_dirs(port.WORK)]
    src = os.path.join(HERE, 'nifload.cpp')
    link = ['/link', '/LIBPATH:' + libdir] + [l + '.lib' for l in LIBS] + \
        ['winmm.lib', 'user32.lib', 'gdi32.lib', 'advapi32.lib', 'ole32.lib']
    r = subprocess.run([port.shutil.which('cl', path=env.get('PATH') or env.get('Path'))] + flags + [src] + link,
                       env=env, capture_output=True, text=True)
    if r.returncode:
        print(r.stdout[-4000:])
        sys.exit('build failed')
    print('->', exe(arch))


def all_files():
    out = []
    for ext in ('nif', 'kf', 'kfm'):
        out += glob.glob(os.path.join(ASSETS, 'Pak*', '*.' + ext))
    return sorted(out)


def sample(files, n):
    """n files spread over the archives and the extensions (round-robin over (archive, extension) groups)."""
    groups = collections.defaultdict(list)
    for f in files:
        groups[(os.path.basename(os.path.dirname(f)), os.path.splitext(f)[1].lower())].append(f)
    rnd = random.Random(1)
    for g in groups.values():
        rnd.shuffle(g)
    keys = sorted(groups)
    out, i = [], 0
    while len(out) < n and any(groups.values()):
        k = keys[i % len(keys)]
        if groups[k]:
            out.append(groups[k].pop())
        i += 1
    return sorted(out)


def run(arch, files, tag):
    env = dict(os.environ)
    env['NIFLOAD_DIRS'] = ';'.join(sorted(glob.glob(os.path.join(ASSETS, 'Pak*'))))
    results, todo = {}, list(files)
    while todo:
        lst = os.path.join(OUT, 'nifload_list.txt')
        with open(lst, 'w') as f:
            f.write('\n'.join(todo) + '\n')
        r = subprocess.run([exe(arch), lst], capture_output=True, text=True, env=env)
        for line in r.stdout.splitlines():
            parts = line.split('\t')
            if len(parts) >= 6:
                results[parts[0]] = parts
        missing = [t for t in todo if t not in results]
        if missing:
            # files are done in order: the process died on the first one without a result
            results[missing[0]] = [missing[0], 'died', '', '', '', 'process exit 0x%x' % (r.returncode & 0xffffffff)]
            missing = missing[1:]
        todo = missing
    path = os.path.join(OUT, 'nifload_%s.tsv' % tag)
    with open(path, 'w') as f:
        f.write('#path\tstatus\tversion\tobjects\troots\tdetail\n')
        for fn in files:
            f.write('\t'.join([os.path.relpath(fn, ROOT).replace('\\', '/')] + results[fn][1:]) + '\n')
    summary(files, results)
    print('->', path)


def summary(files, results):
    by = collections.Counter()
    versions = collections.Counter()
    roots = collections.Counter()
    for fn in files:
        p = results[fn]
        by[(os.path.splitext(fn)[1].lower(), p[1])] += 1
        if p[2] and p[2] != 'kfm':
            versions[p[2]] += 1
        if p[1] == 'ok' and p[4]:
            roots[(os.path.splitext(fn)[1].lower(), p[4].split('+')[0])] += 1
    print('status by extension:')
    for k in sorted(by):
        print('  %-5s %-9s %5d' % (k[0], k[1], by[k]))
    print('versions:', dict(versions))
    print('first root type:')
    for k, n in roots.most_common(20):
        print('  %-5s %-32s %5d' % (k[0], k[1], n))
    bad = [results[fn] for fn in files if results[fn][1] not in ('ok',)]
    if bad:
        print('not ok (first 40):')
        for p in bad[:40]:
            print('  %s  %s  %s' % (os.path.relpath(p[0], ROOT), p[1], p[5][:200]))


def bind(arch):
    files = [f for f in all_files() if not f.lower().endswith('.kfm')]
    lst = os.path.join(OUT, 'bind_list.txt')
    with open(lst, 'w') as f:
        f.write('\n'.join(files) + '\n')
    r = subprocess.run([exe(arch), '--bind', lst], capture_output=True, text=True)
    rows = [l.split('\t') for l in r.stdout.splitlines() if l.count('\t') >= 2]
    path = os.path.join(OUT, 'bind_%s.tsv' % arch)
    with open(path, 'w') as f:
        f.write('#path\tstatus\tdetail\n')
        for p in rows:
            f.write('\t'.join([os.path.relpath(p[0], ROOT).replace('\\', '/')] + p[1:]) + '\n')
    print('%d of %d files reported (exit 0x%x)' % (len(rows), len(files), r.returncode & 0xffffffff))
    tot = collections.Counter()
    files_with = collections.Counter()
    types = collections.Counter()
    type_files = collections.Counter()
    for p in rows:
        if p[1] != 'ok':
            tot['not ok'] += 1
        d = p[2]
        m = re.search(r'\[(.*?)\]', d)
        if m and m.group(1):
            for t in m.group(1).split(','):
                name, n = t.rsplit(':', 1)
                types[name] += int(n)
                type_files[name] += 1
        for k, v in re.findall(r'(\w+)=(\d+)', d):
            tot[k] += int(v)
            if int(v):
                files_with[k] += 1
    print('totals (files with a nonzero count):')
    for k in tot:
        print('  %-18s %7d  (%d files)' % (k, tot[k], files_with[k]))
    print('controllers left without an interpolator, by class (files):')
    for k, n in types.most_common():
        print('  %-40s %6d  (%d files)' % (k, n, type_files[k]))
    print('->', path)


def main():
    args = sys.argv[1:]
    arch = 'x86' if '--x86' in args else 'x64'
    if not args:
        sys.exit(__doc__)
    if args[0] == 'build':
        build(arch)
    elif args[0] == 'bind':
        bind(arch)
    elif args[0] == 'run':
        n = int(args[args.index('--sample') + 1]) if '--sample' in args else 200
        files = all_files()
        if n:
            files = sample(files, n)
        run(arch, files, 'all' if not n else 'sample%d' % n)
    else:
        sys.exit(__doc__)


if __name__ == '__main__':
    main()
