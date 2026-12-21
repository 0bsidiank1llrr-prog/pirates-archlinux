"""Build tests/toolchain/smoke.cpp with the original toolchain.

cl 13.10.3077 /GL + link /LTCG, against the Gamebryo 1.1.2 static libs, the Summer 2004
static D3DX, the February 2003 Platform SDK and Miles: the same inputs the game was linked
from. Passing means a reconstructed translation unit can be compiled and linked the way
the original was. The flags are a starting guess (/O2 /GL /MD), not a measured match for
the game's.

Usage: python tools/toolchain/smoke.py [--run]
"""
import os, shutil, subprocess, sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'pirlib'))
import paths, vc71

LIBS = ['NiMain.lib', 'NiAnimation.lib', 'NiCollision.lib', 'NiDX9Renderer.lib', 'NiSystem.lib',
        'd3dx9.lib', 'd3d9.lib', 'dxguid.lib', 'dinput8.lib', 'mss.lib',
        'kernel32.lib', 'user32.lib', 'gdi32.lib', 'advapi32.lib', 'winmm.lib', 'ole32.lib']


def main():
    out = os.path.join(paths.BUILD, 'smoke')
    os.makedirs(out, exist_ok=True)
    src = os.path.join(paths.ROOT, 'tests', 'toolchain', 'smoke.cpp')
    vc71.run(['cl', '/nologo', '/c', '/O2', '/GL', '/MD', '/GR-', '/W3', '/DWIN32', '/DNDEBUG', '/D_WINDOWS', '/D_DX9',
              '/Fo' + os.path.join(out, 'smoke.obj'), src], cwd=out)
    vc71.run(['link', '/nologo', '/LTCG', '/SUBSYSTEM:CONSOLE', '/OPT:REF', '/MAP:' + os.path.join(out, 'smoke.map'),
              '/OUT:' + os.path.join(out, 'smoke.exe'), os.path.join(out, 'smoke.obj')] + LIBS, cwd=out)
    for dll in ('msvcr71.dll', 'msvcp71.dll', 'Mss32.dll'):
        shutil.copy2(os.path.join(paths.ROOT, dll), os.path.join(out, dll))
    print('linked %s, %d bytes' % (os.path.join(out, 'smoke.exe'), os.path.getsize(os.path.join(out, 'smoke.exe'))))
    # Not run unless asked: the evaluation SDK's NiSystem.lib carries a time lock (timelock.obj,
    # NiSystemTimelock.obj) that puts up a "NetImmerse Evaluation Copy ... has expired" message
    # box from NiInit and exits. The game's image has none of that code. NOTES 2026-11-11.
    if '--run' in sys.argv:
        r = subprocess.run([os.path.join(out, 'smoke.exe')], cwd=out, capture_output=True, text=True)
        print(r.stdout.strip())
        print('exit %d' % r.returncode)
        sys.exit(r.returncode)


if __name__ == '__main__':
    main()
