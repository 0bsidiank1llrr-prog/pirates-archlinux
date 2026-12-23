"""The original toolchain, run in place: cl 13.10.3077 / link 7.10.3077 (VS .NET 2003).

Nothing is installed and nothing is on PATH; this builds the environment from config.toml
and runs a tool in it. INCLUDE and LIB carry, in this order: the Gamebryo 1.1.2 SDK, the
DirectX Summer 2004 SDK, the compiler's own headers, the Platform SDK (February 2003), and
the in-tree Miles SDK, and the Bink header (artifacts/extracted/bink-med2, NOTES.md "Bink and Miles in the modern
build"; INCLUDE only).

    from vc71 import run, env
    run(['cl', '/nologo', '/c', 'x.cpp'], cwd=...)

    python tools/toolchain/vc71.py cl /nologo /c x.cpp       # the same from a shell
    python tools/toolchain/vc71.py --env                     # print PATH / INCLUDE / LIB

From Git Bash a slash-led flag is rewritten into a path before it gets here; call this
from PowerShell.
"""
import os, subprocess, sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'pirlib'))
import paths

GAMEBRYO_LIBDIR = os.path.join(paths.GAMEBRYO, 'Lib', 'VC71', 'ReleaseLib')


def env():
    vc = os.path.join(paths.VS2003, 'Vc7')
    e = dict(os.environ)
    e['PATH'] = os.pathsep.join([os.path.join(vc, 'bin'), os.path.join(paths.VS2003, 'Common7', 'IDE'),
                                 os.path.join(os.environ.get('SystemRoot', r'C:\Windows'), 'System32')])
    e['INCLUDE'] = os.pathsep.join([
        os.path.join(paths.GAMEBRYO, 'Include'),
        os.path.join(paths.DXSDK, 'Include'),
        os.path.join(vc, 'include'),
        os.path.join(paths.PSDK, 'include'),
        os.path.join(paths.ROOT, 'milessrc', 'include'),
        os.path.join(paths.ROOT, 'artifacts', 'extracted', 'bink-med2', 'include'),
    ])
    e['LIB'] = os.pathsep.join([
        GAMEBRYO_LIBDIR,
        os.path.join(paths.DXSDK, 'Lib'),
        os.path.join(vc, 'lib'),
        os.path.join(paths.PSDK, 'Lib'),
        os.path.join(paths.ROOT, 'milessrc', 'lib'),
    ])
    for k in ('CL', '_CL_', 'LINK', '_LINK_', 'LIBPATH'):
        e.pop(k, None)
    return e


def run(argv, cwd=None, check=True, capture=False):
    e = env()
    exe = os.path.join(paths.VS2003, 'Vc7', 'bin', argv[0] + '.exe')
    r = subprocess.run([exe] + list(argv[1:]), cwd=cwd, env=e, text=True,
                       stdout=subprocess.PIPE if capture else None,
                       stderr=subprocess.STDOUT if capture else None)
    if check and r.returncode:
        if capture:
            sys.stdout.write(r.stdout)
        sys.exit('%s failed (%d)' % (argv[0], r.returncode))
    return r


if __name__ == '__main__':
    if sys.argv[1:] == ['--env']:
        e = env()
        for k in ('PATH', 'INCLUDE', 'LIB'):
            print(k)
            for p in e[k].split(os.pathsep):
                print('  %s%s' % (p, '' if os.path.isdir(p) else '   MISSING'))
    elif len(sys.argv) > 1:
        sys.exit(run(sys.argv[1:], check=False).returncode)
    else:
        sys.exit(__doc__)
