"""Does the tree still compile? Fast: syntax-only with the original compiler, no comparison.

    python tools/gate/buildcheck.py                      every .cpp under src/
    python tools/gate/buildcheck.py game/GameTypes.h     only the .cpp files that include that header, directly or
                                                         through other headers (give several; paths relative to src/)
    python tools/gate/buildcheck.py src/core/String.cpp  just those files

Run it after changing a header other files use. Prints the first errors of each file that fails and exits 1.
"""
import concurrent.futures, glob, os, re, sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'pirlib'))
sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'toolchain'))
import paths, vc71

FLAGS = ['/nologo', '/c', '/Zs', '/O2', '/MD', '/GR-', '/W3', '/DWIN32', '/DNDEBUG', '/D_WINDOWS', '/D_DX9']
SKIP = ('scaffold.cpp', 'cpu_gate.cpp', 'EvalTimelock.cpp')


def includes(path):
    try:
        t = open(path, encoding='utf-8', errors='replace').read()
    except OSError:
        return []
    out = []
    for m in re.finditer(r'^\s*#\s*include\s*"([^"]+)"', t, re.M):
        for base in (paths.SRC, os.path.dirname(path)):
            p = os.path.normpath(os.path.join(base, m.group(1)))
            if os.path.exists(p):
                out.append(p)
                break
    return out


def closure(path, memo):
    if path in memo:
        return memo[path]
    memo[path] = set()
    acc = set()
    for i in includes(path):
        acc.add(i)
        acc |= closure(i, memo)
    memo[path] = acc
    return acc


def main():
    args = sys.argv[1:]
    cpps = sorted(f for f in glob.glob(os.path.join(paths.SRC, '**', '*.cpp'), recursive=True)
                  if os.path.basename(f) not in SKIP)
    if args:
        want_h = [os.path.normpath(os.path.join(paths.SRC, a)) for a in args if a.endswith('.h')]
        want_c = [os.path.abspath(a) for a in args if a.endswith('.cpp')]
        memo = {}
        cpps = [c for c in cpps if c in want_c or (want_h and (closure(c, memo) & set(want_h)))]

    def one(c):
        r = vc71.run(['cl'] + FLAGS + ['/I' + paths.SRC, c], cwd=paths.ensure_dirs(), check=False, capture=True)
        return c, [l for l in r.stdout.splitlines() if 'error C' in l]

    bad = 0
    with concurrent.futures.ThreadPoolExecutor(8) as ex:
        for c, errs in ex.map(one, cpps):
            if errs:
                bad += 1
                print('%s: %d errors' % (os.path.relpath(c, paths.ROOT).replace('\\', '/'), len(errs)))
                for e in errs[:6]:
                    print('    ' + e[-210:])
    print('%d files checked, %d fail' % (len(cpps), bad))
    sys.exit(1 if bad else 0)


if __name__ == '__main__':
    main()
