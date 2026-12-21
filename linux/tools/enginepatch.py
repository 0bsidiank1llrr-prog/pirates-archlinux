"""The engine's Linux changes, kept as a patch on top of third_party/gamebryo-1.2.2/port.patch.

    python3 linux/tools/enginepatch.py apply   after tools/gamebryo/port.py prepare: patch build/gamebryo/src
    python3 linux/tools/enginepatch.py save    rewrite linux/gamebryo-linux.patch from build/gamebryo/src
    python3 linux/tools/enginepatch.py apply-mac   after apply: patch macos/gamebryo-macos.patch on top (skipped when
                                                   already applied; build.py --mac runs it)
    python3 linux/tools/enginepatch.py save-mac    rewrite macos/gamebryo-macos.patch: build/gamebryo/src against
                                                   the pristine source with port.patch and the Linux patch applied
The macOS patch's changes are all under __aarch64__ (nothing else changes), so the same working copy serves Linux.
"""
import os, shutil, subprocess, sys, tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path.insert(0, os.path.join(ROOT, 'tools', 'gamebryo'))
import port  # noqa: E402

PATCH = os.path.join(ROOT, 'linux', 'gamebryo-linux.patch')
MAC_PATCH = os.path.join(ROOT, 'macos', 'gamebryo-macos.patch')


def save():
    with tempfile.TemporaryDirectory(dir=os.path.join(ROOT, 'build')) as temp:
        base = os.path.join(temp, 'a')
        for lib, (sub, _) in port.LIBS.items():
            shutil.copytree(os.path.join(port.PRISTINE, *sub.split('/')), os.path.join(base, *sub.split('/')),
                            ignore=shutil.ignore_patterns('PS2'))
        subprocess.run(['git', 'apply', '--whitespace=nowarn', '-p1', '--directory',
                        os.path.relpath(base, ROOT), port.PATCH], cwd=ROOT, check=True)
        os.symlink(port.WORK, os.path.join(temp, 'b'))
        r = subprocess.run(['git', 'diff', '--no-index', '--no-color', '--binary', 'a', 'b/'], cwd=temp,
                           capture_output=True)
        open(PATCH, 'wb').write(r.stdout)
        print('%d files -> %s' % (r.stdout.count(b'\ndiff --git') + r.stdout.startswith(b'diff --git'), PATCH))


def apply():
    subprocess.run(['git', 'apply', '--whitespace=nowarn', '-p2', '--directory',
                    os.path.relpath(port.WORK, ROOT), PATCH], cwd=ROOT, check=True)
    print('applied %s' % PATCH)


def apply_mac():
    args = ['git', 'apply', '--whitespace=nowarn', '-p2', '--directory', os.path.relpath(port.WORK, ROOT)]
    if subprocess.run(args + ['--reverse', '--check', MAC_PATCH], cwd=ROOT, capture_output=True).returncode == 0:
        print('already applied %s' % MAC_PATCH)
        return
    subprocess.run(args + [MAC_PATCH], cwd=ROOT, check=True)
    print('applied %s' % MAC_PATCH)


def save_mac():
    with tempfile.TemporaryDirectory(dir=os.path.join(ROOT, 'build')) as temp:
        base = os.path.join(temp, 'a')
        for lib, (sub, _) in port.LIBS.items():
            shutil.copytree(os.path.join(port.PRISTINE, *sub.split('/')), os.path.join(base, *sub.split('/')),
                            ignore=shutil.ignore_patterns('PS2'))
        rel = os.path.relpath(base, ROOT)
        subprocess.run(['git', 'apply', '--whitespace=nowarn', '-p1', '--directory', rel, port.PATCH], cwd=ROOT, check=True)
        subprocess.run(['git', 'apply', '--whitespace=nowarn', '-p2', '--directory', rel, PATCH], cwd=ROOT, check=True)
        os.symlink(port.WORK, os.path.join(temp, 'b'))
        r = subprocess.run(['git', 'diff', '--no-index', '--no-color', '--binary', 'a', 'b/'], cwd=temp,
                           capture_output=True)
        open(MAC_PATCH, 'wb').write(r.stdout)
        print('%d files -> %s' % (r.stdout.count(b'\ndiff --git') + r.stdout.startswith(b'diff --git'), MAC_PATCH))


{'save': save, 'apply': apply, 'apply-mac': apply_mac, 'save-mac': save_mac}[sys.argv[1]]()
