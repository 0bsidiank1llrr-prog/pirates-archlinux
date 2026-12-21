#ifndef CHEATS_CONSOLE_H
#define CHEATS_CONSOLE_H

#ifdef PIRATES_MODERN
#include <windows.h>

// The cheat console: the key left of 1 (VK_OEM_3 on a US keyboard, the same key on any layout) opens and closes it.
// While it is open the game stands still (the console runs its own frames from inside GetRawInput, over the last
// frame drawn) and the console takes the keyboard: typing, Backspace, Enter runs the line (cheats/CheatCommands.h),
// Escape closes, Up / Down the earlier lines, Tab completes, Page Up / Page Down scroll the output. Off with
// Config.ini's [Cheats] Enabled = 0; never opened in an Iron-man career.

// FilterInputMessage's first step: true when the console took the message.
bool ConsoleFilterMessage(UINT msg, WPARAM wParam, LPARAM lParam);
// GetRawInput's, after its message pump: runs the console when it was asked for, until it closes, and the test
// script's queued commands (platform/HeadlessScript.h), with the read's input type as the commands' place
// (g_cheatInputType). True when either ran: the read then has no input.
bool RunConsoleIfRequested(const char* inputType);
#endif

#endif
