"""Bring the library types (tools/types/mktypes.py) into the target's Ghidra project.

build/types/libtypes.exe is imported into the same project as a second program and
analysed with its PDB, which gives Ghidra every Gamebryo, Direct3D / D3DX, Windows and
Miles type with the layout cl 13.10 gave it. Those data types are then copied into the
target program's data type manager, where the decompiler and the demangler find them by
name.

Idempotent: libtypes.exe is imported once (--force re-imports), and copying resolves each
type against what is already there (an existing empty placeholder is replaced, an identical
type is reused).

Usage: python tools/types/import_types.py [--force]
"""
import collections, os, sys, time

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'pirlib'))
sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'ghidra'))
import paths
from gproj import NAME, PROGRAM

TYPES = 'libtypes.exe'


def main():
    force = '--force' in sys.argv
    exe = os.path.join(paths.BUILD, 'types', TYPES)
    pdb = os.path.join(paths.BUILD, 'types', 'libtypes.pdb')
    if not os.path.exists(exe):
        sys.exit('missing %s: run tools/types/mktypes.py' % exe)
    t0 = time.time()
    paths.ghidra_start()

    import java.io
    from ghidra.base.project import GhidraProject
    from ghidra.app.plugin.core.analysis import PdbUniversalAnalyzer, AutoAnalysisManager
    from ghidra.program.util import GhidraProgramUtilities
    from ghidra.program.model.data import (DataTypeConflictHandler, Composite, Enum, TypeDef,
                                           FunctionDefinition)
    from ghidra.util.task import ConsoleTaskMonitor

    mon = ConsoleTaskMonitor()
    project = GhidraProject.openProject(paths.GHIDRA_PROJ, NAME, True)
    try:
        root = project.getProjectData().getRootFolder()
        have = root.getFile(TYPES)
        if have is not None and force:
            have.delete()
            have = None
        if have is None:
            tp = project.importProgram(java.io.File(exe))
            tx = tp.startTransaction('setup')
            try:
                PdbUniversalAnalyzer.setAllowUntrustedOption(tp, True)
                PdbUniversalAnalyzer.setPdbFileOption(tp, java.io.File(pdb))
            finally:
                tp.endTransaction(tx, True)
            project.saveAs(tp, '/', TYPES, True)
            tx = tp.startTransaction('analyze')
            try:
                mgr = AutoAnalysisManager.getAnalysisManager(tp)
                mgr.initializeOptions()
                mgr.reAnalyzeAll(None)
                mgr.startAnalysis(mon)
                GhidraProgramUtilities.markProgramAnalyzed(tp)
            finally:
                tp.endTransaction(tx, True)
            project.save(tp)
            print('imported and analysed %s (%.1f min)' % (TYPES, (time.time() - t0) / 60.0))
        else:
            tp = project.openProgram('/', TYPES, True)

        prog = project.openProgram('/', PROGRAM, False)
        src, dst = tp.getDataTypeManager(), prog.getDataTypeManager()
        st = collections.Counter()
        tx = prog.startTransaction('import library types')
        try:
            it = src.getAllDataTypes()
            while it.hasNext():
                dt = it.next()
                kind = ('struct' if isinstance(dt, Composite) else 'enum' if isinstance(dt, Enum)
                        else 'typedef' if isinstance(dt, TypeDef)
                        else 'funcdef' if isinstance(dt, FunctionDefinition) else None)
                if kind is None:
                    continue
                if isinstance(dt, Composite) and dt.isNotYetDefined():
                    st['empty_skipped'] += 1
                    continue
                dst.resolve(dt, DataTypeConflictHandler.REPLACE_EMPTY_STRUCTS_OR_RENAME_AND_ADD_HANDLER)
                st[kind] += 1
        finally:
            prog.endTransaction(tx, True)
        project.save(prog)
        for name in ('NiNode', 'NiAVObject', 'NiObject', 'NiRefObject', 'NiDX9Renderer', 'D3DXMATRIX', 'NiPoint3'):
            lst = java.util.ArrayList()
            dst.findDataTypes(name, lst)
            sizes = sorted({int(d.getLength()) for d in lst if isinstance(d, Composite)})
            print('  %-14s %s' % (name, sizes or 'absent'))
        project.close(tp)
        project.close(prog)
    finally:
        project.close()
    for k in sorted(st):
        print('  %-14s %d' % (k, st[k]))
    print('%.1f min' % ((time.time() - t0) / 60.0))


if __name__ == '__main__':
    main()
