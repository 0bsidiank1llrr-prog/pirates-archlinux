#ifndef PLATFORM_CRASHHANDLER_H
#define PLATFORM_CRASHHANDLER_H

// The modern build's crash reports (the original has none: a crash went to Windows' error reporting). An unhandled
// exception, a stack overflow, abort(), the CRT's invalid-parameter check and a pure virtual call all end the same way:
// pirates64_crash_<yyyymmdd_hhmmss>.dmp (a minidump) and .txt (the exception, the registers, the crashing thread's
// call stack with names and lines from pirates64.pdb when it is beside the exe, the modules, the system) beside the
// exe, or in %TEMP% when the game folder cannot be written; then a message box naming both (none under
// /headlesstest), and the process ends.
//
// Installed by a static initialiser that runs before the game's own (init_seg(lib)), on the main thread; nothing calls
// it. The report is written by a thread made at installation that waits for a crash, so that a crash on an
// exhausted stack (or one whose stack cannot be trusted) is described from a stack that is whole; the crashing thread
// only hands it over and waits. dbghelp.dll is loaded from System32 at the crash, not imported.

#ifdef PIRATES_MODERN

// The build's identity, "<yyyymmdd>-<commit>[-dirty]", as the release archive is named and as the version resource and
// the crash reports give it.
const char* GetBuildId();

// Progress of the main thread, with the game's window: called by RenderFrame each frame, by each movie frame
// (BinkMovie::ShowFrame) and by WaitForKey's loop (a still picture waiting for the player). The hang watchdog (started
// by the first call, armed after s_hangArmFrames of them) writes pirates64_hang_<time>.txt / .dmp when none comes for
// 10 s while the window is in front, or for 60 s while the main thread says it is busy (CrashHandler.cpp).
void NoteFrameForHangWatchdog(void* window);
// +1 / -1 around work that legitimately draws no frame for a while (a WaitCursor shown: loading a scene or a saved
// game, making the world): the watchdog waits longer then.
void NoteBusyForHangWatchdog(int delta);

#endif

#endif
