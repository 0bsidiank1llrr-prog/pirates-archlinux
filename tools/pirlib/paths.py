"""Every path in the project, resolved once from config.toml at the repo root.

The reference exe is pinned by hash; `verify()` says whether it is still the thing every
measurement was made against.
"""
import os, sys, tomllib

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
with open(os.path.join(ROOT, 'config.toml'), 'rb') as f:
    CFG = tomllib.load(f)


def _abs(p):
    return p if os.path.isabs(p) else os.path.normpath(os.path.join(ROOT, p))


TARGETS = CFG['targets']
TARGET = os.environ.get('PIRATES_TARGET') or CFG['target']['default']
if TARGET not in TARGETS:
    raise SystemExit('unknown target %r (config.toml has: %s)' % (TARGET, ', '.join(sorted(TARGETS))))
EXE = _abs(TARGETS[TARGET]['exe'])
EXE_SHA256 = TARGETS[TARGET]['exe_sha256']

GHIDRA = _abs(CFG['toolchain']['ghidra'])
GHIDRA_HEAP = CFG['toolchain'].get('ghidra_heap', '8G')
VS2003 = _abs(CFG['toolchain']['vs2003'])
PSDK = _abs(CFG['toolchain']['psdk'])
DXSDK = _abs(CFG['toolchain']['dxsdk'])
GAMEBRYO = _abs(CFG['toolchain']['gamebryo'])
D3DX = _abs(CFG['toolchain']['d3dx'])

SRC = _abs(CFG['paths']['src'])
BUILD = _abs(CFG['paths']['build'])
RESULTS = _abs(CFG['paths']['results'])
ARTIFACTS = _abs(CFG['paths']['artifacts'])
UNPACKED = _abs(CFG['paths'].get('unpacked', 'unpacked'))
# Everything derived from one target's image sits under build/<target>/, so the two
# compiles can be analysed side by side.
TBUILD = os.path.join(BUILD, TARGET)
GHIDRA_PROJ = os.path.join(TBUILD, 'ghidra')
FACTS = os.path.join(GHIDRA_PROJ, 'facts')
LIBMATCH = os.path.join(TBUILD, 'libmatch')
# The IDA database's export. Its addresses are one target's (the one with idb = true); for
# another target it is that export re-addressed through the function map
# (tools/map/xlate_idb.py -> build/<target>/idb), once that has been run.
IDB = os.path.join(BUILD, 'idb') if TARGETS[TARGET].get('idb') else os.path.join(TBUILD, 'idb')
if not os.path.isdir(IDB):
    IDB = None

SCRATCH = os.path.join(BUILD, 'tmp')


def ensure_dirs():
    for d in (BUILD, RESULTS, SCRATCH):
        os.makedirs(d, exist_ok=True)
    return SCRATCH


def ghidra_start(verbose=False, heap=None):
    """Boot the JVM through PyGhidra and return the launcher.

    Done here rather than in each caller because two things must happen before the JVM
    exists and neither is discoverable: GHIDRA_INSTALL_DIR has to be set, and the heap
    has to be raised off the 2 GB headless default.
    """
    os.environ.setdefault('GHIDRA_INSTALL_DIR', GHIDRA)
    from pyghidra.launcher import HeadlessPyGhidraLauncher
    if HeadlessPyGhidraLauncher.has_launched():
        return None
    L = HeadlessPyGhidraLauncher(verbose=verbose, install_dir=GHIDRA)
    L.add_vmargs('-Xmx' + (heap or GHIDRA_HEAP))
    L.start()
    return L


def verify(quiet=True):
    """-> True if the pinned target still hashes to what the notes were measured against."""
    import hashlib
    if not os.path.exists(EXE):
        print('MISSING exe: %s' % EXE)
        return False
    got = hashlib.sha256(open(EXE, 'rb').read()).hexdigest()
    if got != EXE_SHA256:
        print('HASH MISMATCH %s\n  want %s\n  got  %s' % (EXE, EXE_SHA256, got))
        return False
    if not quiet:
        print('ok exe  %s' % EXE)
    return True


if __name__ == '__main__':
    for k in ('ROOT', 'TARGET', 'EXE', 'GHIDRA', 'SRC', 'BUILD', 'RESULTS', 'SCRATCH', 'GHIDRA_PROJ'):
        print('%-12s %s' % (k, globals()[k]))
    sys.exit(0 if verify(quiet=False) else 1)
