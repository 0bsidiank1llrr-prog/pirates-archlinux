"""Apply or regenerate the Gamebryo Linux patch."""

import os
import shutil
import subprocess
import sys
import tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path.insert(0, os.path.join(ROOT, 'tools', 'gamebryo'))
import port  # noqa: E402

PATCH = os.path.join(ROOT, 'linux', 'gamebryo-linux.patch')


def save():
    with tempfile.TemporaryDirectory(dir=os.path.join(ROOT, 'build')) as temp:
        base = os.path.join(temp, 'a')
        for lib, (sub, _) in port.LIBS.items():
            shutil.copytree(os.path.join(port.PRISTINE, *sub.split('/')), os.path.join(base, *sub.split('/')),
                            ignore=shutil.ignore_patterns('PS2'))
        subprocess.run(['git', 'apply', '--whitespace=nowarn', '-p1', '--directory',
                        os.path.relpath(base, ROOT), port.PATCH], cwd=ROOT, check=True)
        os.symlink(port.WORK, os.path.join(temp, 'b'))
        result = subprocess.run(['git', 'diff', '--no-index', '--no-color', '--binary', 'a', 'b/'], cwd=temp,
                                capture_output=True)
        with open(PATCH, 'wb') as output:
            output.write(result.stdout)
        print('%d files -> %s' % (result.stdout.count(b'\ndiff --git') + result.stdout.startswith(b'diff --git'),
                                  PATCH))


def apply():
    subprocess.run(['git', 'apply', '--whitespace=nowarn', '-p2', '--directory',
                    os.path.relpath(port.WORK, ROOT), PATCH], cwd=ROOT, check=True)
    print('applied %s' % PATCH)


if __name__ == '__main__':
    commands = {'apply': apply, 'save': save}
    if len(sys.argv) != 2 or sys.argv[1] not in commands:
        sys.exit('usage: enginepatch.py {apply|save}')
    commands[sys.argv[1]]()
