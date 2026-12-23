"""Open the analysed Ghidra project.

Read-only by default: nothing downstream should be able to mutate the analysis that the
extracted facts were derived from. Scripts that write names or types back pass
readonly=False and save explicitly.

    from gproj import open_pirates
    with open_pirates() as (project, program):
        ...
"""
import contextlib, os, sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'pirlib'))
import paths

NAME = 'pirates'
PROGRAM = 'Pirates!.exe'


@contextlib.contextmanager
def open_pirates(readonly=True):
    paths.ghidra_start()
    from ghidra.base.project import GhidraProject
    project = GhidraProject.openProject(paths.GHIDRA_PROJ, NAME, True)
    program = project.openProgram('/', PROGRAM, readonly)
    try:
        yield project, program
    finally:
        project.close(program)
        project.close()


def rva_of(program, addr):
    """Ghidra addresses are VAs; everything of ours is an RVA."""
    return int(addr.getOffset()) - int(program.getImageBase().getOffset())


if __name__ == '__main__':
    with open_pirates() as (proj, prog):
        fm = prog.getFunctionManager()
        mem = prog.getMemory()
        print('%s  base %s  %d functions  %d symbols'
              % (prog.getName(), prog.getImageBase(), fm.getFunctionCount(),
                 prog.getSymbolTable().getNumSymbols()))
        for b in mem.getBlocks():
            print('  %-10s %s..%s  %8d  %s%s%s'
                  % (b.getName(), b.getStart(), b.getEnd(), b.getSize(),
                     'r' if b.isRead() else '-', 'w' if b.isWrite() else '-',
                     'x' if b.isExecute() else '-'))
