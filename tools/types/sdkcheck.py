"""Find the IDA database types that the SDK headers already define, so the game headers do not redefine them.

Regenerates build/idb/idb_types.h (mkheader.py), compiles it after <windows.h>, <d3d9.h>, <d3dx9.h>, <dinput.h>,
<NiMain.h>, <mss.h> with cl 13.10, reads the redefinition errors, adds the offending type names to
checks/sdk_types.txt and repeats until it compiles.

Usage: python tools/types/sdkcheck.py
"""
import os, re, subprocess, sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'pirlib'))
sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'toolchain'))
import paths, vc71


def main():
    lst = os.path.join(paths.ROOT, 'checks', 'sdk_types.txt')
    names = set()
    if os.path.exists(lst):
        names = {l.strip() for l in open(lst) if l.strip() and not l.startswith('#')}
    out = os.path.join(paths.BUILD, 'tmp', 'sdkcheck')
    os.makedirs(out, exist_ok=True)
    t = os.path.join(out, 't.cpp')
    with open(t, 'w') as f:
        f.write('#define DIRECTINPUT_VERSION 0x0800\n#include <windows.h>\n#include <d3d9.h>\n#include <d3dx9.h>\n'
                '#include <dinput.h>\n#include <NiMain.h>\n#include <NiAnimation.h>\n#include <NiDX9Renderer.h>\n#include <mss.h>\n'
                '#include "idb_globals.h"\nint main() { return 0; }\n')
    for rnd in range(12):
        with open(lst, 'w', newline='\n') as f:
            f.write('# Types of the IDA database that the SDK headers define (tools/types/sdkcheck.py). Generated.\n')
            f.write('\n'.join(sorted(names)) + '\n')
        subprocess.run([sys.executable, os.path.join(HERE, 'mkheader.py')], check=True, stdout=subprocess.DEVNULL)
        r = vc71.run(['cl', '/nologo', '/c', '/W3', '/DWIN32', '/DNDEBUG', '/D_WINDOWS', '/D_DX9',
                      '/I' + os.path.join(paths.BUILD, 'idb'), '/Fo' + os.path.join(out, 't.obj'), t],
                     check=False, capture=True)
        errs = [l for l in r.stdout.splitlines() if 'error C' in l]   # includes "fatal error C1001" (cl 13.10 dies on some)
        if not errs:
            print('compiles with the SDK headers; %d types left to them' % len(names))
            return
        hdr = open(os.path.join(paths.BUILD, 'idb', 'idb_types.h'), encoding='utf-8').read().split('\n')
        new = set()
        for e in errs:
            m = re.search(r"idb_types\.h\((\d+)\)\s*:\s*(?:fatal )?error C\d+", e)
            if not m:
                continue
            ln = int(m.group(1))
            # the type whose definition (or forward declaration) holds this line
            for i in range(min(ln, len(hdr)) - 1, -1, -1):
                mm = re.match(r'^(?:struct|union|enum) (\w+);?\s*$', hdr[i])
                if mm:
                    new.add(mm.group(1))
                    break
        new -= names
        if not new:
            print('\n'.join(errs[:20]))
            sys.exit('errors left that no type explains')
        print('round %d: %d errors -> %s' % (rnd + 1, len(errs), ' '.join(sorted(new))))
        names |= new
    sys.exit('did not converge')


if __name__ == '__main__':
    main()
