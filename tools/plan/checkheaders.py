"""Compile every header under src/ together with the original compiler: do the tree's declarations agree?

Usage: python tools/plan/checkheaders.py
"""
import glob, os, sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'pirlib'))
sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'toolchain'))
import paths, vc71


def main():
    hs = sorted(glob.glob(os.path.join(paths.SRC, '**', '*.h'), recursive=True))
    out = os.path.join(paths.BUILD, 'tmp', 'hdrs')
    os.makedirs(out, exist_ok=True)
    t = os.path.join(out, 'all.cpp')
    with open(t, 'w') as f:
        for h in hs:
            f.write('#include "%s"\n' % os.path.relpath(h, paths.SRC).replace(os.sep, '/'))
        f.write('int main() { return 0; }\n')
    r = vc71.run(['cl', '/nologo', '/c', '/W3', '/DWIN32', '/DNDEBUG', '/D_WINDOWS', '/D_DX9', '/I' + paths.SRC,
                  '/Fo' + os.path.join(out, 'all.obj'), t], check=False, capture=True)
    errs = [l for l in r.stdout.splitlines() if ': error' in l]
    print('%d headers; errors: %d' % (len(hs), len(errs)))
    for e in errs[:40]:
        print('  ' + e[-200:])
    sys.exit(1 if errs else 0)


if __name__ == '__main__':
    main()
