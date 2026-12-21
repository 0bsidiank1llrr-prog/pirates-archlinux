#!/usr/bin/env python3
"""The original's C++ static initialisers (the __xc_a..__xc_z table of the gog image) and what each one stores into a
named global, so the modern build's definitions can be checked against them.

    python tools/modern/initializers.py

For every function in the table: the globals it writes directly (mov [abs], ...), and the functions it calls (a
constructor with ECX / EDI / ESI = &global, or an atexit registration). Output: build/modern/initializers.tsv
(initialiser rva, global rva, global name, what is stored).
"""
import re
import struct
from pathlib import Path

import pefile
from capstone import Cs, CS_ARCH_X86, CS_MODE_32

ROOT = Path(__file__).resolve().parents[2]


def names():
    out = {}
    for p in sorted((ROOT / 'checks' / 'names').glob('*.tsv')):
        for line in p.read_text(encoding='utf-8', errors='replace').splitlines():
            f = line.split('\t')
            if len(f) >= 3 and re.fullmatch(r'[0-9a-f]{4,6}', f[0]):
                out.setdefault(int(f[0], 16), f[2])
    for line in (ROOT / 'build' / 'gog' / 'idb' / 'names.tsv').read_text(encoding='utf-8').splitlines()[1:]:
        f = line.split('\t')
        if len(f) >= 4:
            out.setdefault(int(f[0], 16), f[3])
    return out


def main():
    pe = pefile.PE(str(ROOT / 'artifacts' / 'target' / 'gog' / 'Pirates!.exe'), fast_load=True)
    img = pe.get_memory_mapped_image()
    base = pe.OPTIONAL_HEADER.ImageBase
    nm = names()
    # the table: the run of code pointers around the initialiser of g_mainThreadId (2baf40)
    i = img.find((base + 0x2baf40).to_bytes(4, 'little'))
    s, e = i, i
    while 0x401000 <= struct.unpack_from('<I', img, s - 4)[0] < 0x700000:
        s -= 4
    while 0x401000 <= struct.unpack_from('<I', img, e)[0] < 0x700000:
        e += 4
    md = Cs(CS_ARCH_X86, CS_MODE_32)
    rows = []
    for a in range(s, e, 4):
        f = struct.unpack_from('<I', img, a)[0] - base
        regs = {}
        for ins in md.disasm(bytes(img[f:f + 0x400]), base + f):
            op = ins.op_str
            m = re.match(r'(e\w\w), (0x[0-9a-f]+)$', op)
            if ins.mnemonic == 'mov' and m:
                regs[m.group(1)] = int(m.group(2), 16)
            if ins.mnemonic in ('mov', 'movss', 'movsd', 'fstp', 'movq') and op.split(',')[0].strip().endswith(']'):
                m = re.search(r'\[0x([0-9a-f]+)\]', op.split(',')[0])
                if m:
                    g = int(m.group(1), 16) - base
                    rows.append((f, g, nm.get(g, ''), f'{ins.mnemonic} {op}'))
            if ins.mnemonic == 'call':
                for r in ('ecx', 'edi', 'esi'):
                    if r in regs and 0x300000 <= regs[r] - base < 0x600000:
                        g = regs[r] - base
                        rows.append((f, g, nm.get(g, ''), f'call {op} with {r} = &global'))
                regs = {}
            if ins.mnemonic in ('ret', 'jmp'):
                break
    out = ROOT / 'build' / 'modern' / 'initializers.tsv'
    with open(out, 'w', encoding='utf-8') as fh:
        fh.write('initialiser\tglobal\tname\tstore\n')
        for r in rows:
            fh.write(f'{r[0]:x}\t{r[1]:x}\t{r[2]}\t{r[3]}\n')
    print(f'{(e - s) // 4} initialisers, {len(rows)} stores / constructions -> {out.relative_to(ROOT)}')


if __name__ == '__main__':
    main()
