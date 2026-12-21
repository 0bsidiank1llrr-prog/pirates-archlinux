"""Decompile functions of the target and print the C.

    python tools/ghidra/decomp.py 14fc0              # by rva (hex)
    python tools/ghidra/decomp.py SpawnShip Duel     # by name (exact, any namespace)
    python tools/ghidra/decomp.py --asm 14fc0        # the disassembly as well
    python tools/ghidra/decomp.py --out DIR ...      # one <rva>.c per function into DIR instead of stdout

The header of each function lists its callers and callees, so one call gives the context a
transcription needs.
"""
import os, sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'pirlib'))
import paths
from gproj import open_pirates


def main():
    args = sys.argv[1:]
    asm = '--asm' in args
    outdir = None
    if '--out' in args:
        outdir = args[args.index('--out') + 1]
        args.remove(outdir)
        os.makedirs(outdir, exist_ok=True)
    args = [a for a in args if not a.startswith('--')]
    if not args:
        sys.exit(__doc__)
    with open_pirates() as (project, prog):
        from ghidra.app.decompiler import DecompInterface, DecompileOptions
        from ghidra.util.task import ConsoleTaskMonitor

        base = int(prog.getImageBase().getOffset())
        space = prog.getAddressFactory().getDefaultAddressSpace()
        fm = prog.getFunctionManager()
        listing = prog.getListing()
        mon = ConsoleTaskMonitor()
        di = DecompInterface()
        di.setOptions(DecompileOptions())
        di.openProgram(prog)

        byname = None
        fns = []
        for a in args:
            fn = None
            try:
                fn = fm.getFunctionAt(space.getAddress(base + int(a, 16)))
            except ValueError:
                pass
            if fn is None:
                if byname is None:
                    byname = {}
                    for f in fm.getFunctions(True):
                        byname.setdefault(str(f.getName()), []).append(f)
                got = byname.get(a, [])
                if not got:
                    print('// no function for %r' % a)
                fns.extend(got)
            else:
                fns.append(fn)

        for fn in fns:
            rva = int(fn.getEntryPoint().getOffset()) - base
            lines = ['// %s  rva %x  size %d' % (fn.getName(True), rva, fn.getBody().getNumAddresses())]
            plate = listing.getComment(3, fn.getEntryPoint()) if False else fn.getComment()
            if plate:
                lines += ['// ' + l for l in str(plate).split('\n')]
            callers = sorted({'%s@%x' % (c.getName(True), int(c.getEntryPoint().getOffset()) - base)
                              for c in fn.getCallingFunctions(mon)})
            callees = sorted({'%s@%x' % (c.getName(True), int(c.getEntryPoint().getOffset()) - base)
                              for c in fn.getCalledFunctions(mon)})
            lines.append('// callers (%d): %s' % (len(callers), ', '.join(callers[:40])))
            lines.append('// callees (%d): %s' % (len(callees), ', '.join(callees[:80])))
            res = di.decompileFunction(fn, 120, mon)
            if res is not None and res.decompileCompleted():
                lines.append(str(res.getDecompiledFunction().getC()))
            else:
                lines.append('// decompile failed: %s' % (res.getErrorMessage() if res else 'no result'))
            if asm:
                it = listing.getInstructions(fn.getBody(), True)
                while it.hasNext():
                    ins = it.next()
                    lines.append('// %06x  %s' % (int(ins.getAddress().getOffset()) - base, ins))
            text = '\n'.join(lines) + '\n'
            if outdir:
                with open(os.path.join(outdir, '%06x.c' % rva), 'w', encoding='utf-8') as f:
                    f.write(text)
            else:
                sys.stdout.write(text)
        di.dispose()


if __name__ == '__main__':
    main()
