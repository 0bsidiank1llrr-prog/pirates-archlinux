"""Import Pirates!.exe into a Ghidra project and run auto-analysis.

Run once; everything downstream is a query against the saved project (gproj.py) or the
flat facts export_facts.py writes. The project lives in build/ghidra and is gitignored.
There is no PDB to attach: names come from analysis, the import table, and whatever we
write back ourselves.

Usage: python tools/ghidra/mkproject.py [--force] [--no-analyze]
"""
import os, shutil, sys, time

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'pirlib'))
import paths

NAME = 'pirates'


def main():
    force = '--force' in sys.argv
    proj = paths.GHIDRA_PROJ
    marker = os.path.join(proj, NAME + '.gpr')
    if os.path.exists(marker) and not force:
        raise SystemExit('project already exists: %s\n(use --force to rebuild)' % marker)
    if force and os.path.isdir(proj):
        shutil.rmtree(proj)
    os.makedirs(proj, exist_ok=True)

    if not paths.verify():
        raise SystemExit('target hash mismatch; refusing to analyse')

    t0 = time.time()
    paths.ghidra_start(verbose=True)

    import java.io
    from ghidra.base.project import GhidraProject
    from ghidra.app.plugin.core.analysis import AutoAnalysisManager
    from ghidra.program.util import GhidraProgramUtilities
    from ghidra.util.task import ConsoleTaskMonitor

    print('creating project %s in %s' % (NAME, proj))
    project = GhidraProject.createProject(proj, NAME, False)
    program = project.importProgram(java.io.File(paths.EXE))
    print('imported: %s  %s  %d bytes'
          % (program.getName(), program.getLanguageID(),
             program.getMemory().getSize()))

    # Give the program a home in the project *before* analysing. importProgram() hands
    # back an object with no location, so a plain save() at the end throws
    # ReadOnlyException and takes the entire analysis down with it.
    project.saveAs(program, '/', program.getName(), True)
    print('saved to project (pre-analysis)')

    if '--no-analyze' not in sys.argv:
        monitor = ConsoleTaskMonitor()
        tx = program.startTransaction('analyze')
        try:
            mgr = AutoAnalysisManager.getAnalysisManager(program)
            mgr.initializeOptions()
            mgr.reAnalyzeAll(None)
            mgr.startAnalysis(monitor)
            GhidraProgramUtilities.markProgramAnalyzed(program)
        finally:
            program.endTransaction(tx, True)
        fm = program.getFunctionManager()
        print('analysis done: %d functions, %d symbols'
              % (fm.getFunctionCount(),
                 program.getSymbolTable().getNumSymbols()))
        project.save(program)
    project.close()
    print('elapsed %.1f min -> %s' % ((time.time() - t0) / 60.0, marker))


if __name__ == '__main__':
    main()
