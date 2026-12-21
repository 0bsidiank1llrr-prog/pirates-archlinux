"""Disassemble a range of the target exe with capstone (no Ghidra).

    python tools/oracle/disasm.py <rva> [count]       # count instructions from rva (hex)
    python tools/oracle/disasm.py <rva> --to <rva>    # up to an end rva

Import thunks and IAT slots are annotated with the imported name.
"""
import os
import sys

import capstone
import pefile

sys.path.insert(0, os.path.join(os.path.dirname(__file__), '..'))
from pirlib import paths  # noqa: E402

BASE = 0x400000


def load():
    pe = pefile.PE(str(paths.EXE), fast_load=False)
    iat = {}
    for entry in getattr(pe, 'DIRECTORY_ENTRY_IMPORT', []):
        for imp in entry.imports:
            name = imp.name.decode() if imp.name else '#%d' % imp.ordinal
            iat[imp.address] = '%s!%s' % (entry.dll.decode().lower(), name)
    return pe, iat


def main():
    pe, iat = load()
    rva = int(sys.argv[1], 16)
    end = None
    count = 60
    if '--to' in sys.argv:
        end = int(sys.argv[sys.argv.index('--to') + 1], 16)
        count = 1 << 30
    elif len(sys.argv) > 2:
        count = int(sys.argv[2])
    size = (end - rva) if end else count * 15
    data = pe.get_data(rva, size)
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    n = 0
    for ins in md.disasm(data, BASE + rva):
        note = ''
        for addr, name in iat.items():
            if ('0x%x' % addr) in ins.op_str:
                note = '  ; ' + name
        print('%06x  %-8s %s%s' % (ins.address - BASE, ins.mnemonic, ins.op_str, note))
        n += 1
        if n >= count or (end and ins.address - BASE >= end):
            break


if __name__ == '__main__':
    main()
