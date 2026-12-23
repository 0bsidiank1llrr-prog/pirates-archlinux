#ifndef CHEATS_CHEATCOMMANDS_H
#define CHEATS_CHEATCOMMANDS_H

#ifdef PIRATES_MODERN
#include <stddef.h>

// The cheats' one command layer: a table of commands, each a name, its arguments' help and a handler. A front end
// (the console, cheats/Console.h; the test harness's `cmd` action, platform/HeadlessScript.h) hands it a line of
// text and shows the lines it prints. Names are matched without regard to case, spaces or punctuation, and any
// unique start of a name will do ("port" is ambiguous, "portroy" is Port Royale). A command sets a value once; the
// few cheats that last are the flags below, tested where the game does the thing.

// Config.ini's [Cheats] Enabled (platform/WinMain.cpp): false turns the console off. No cheat runs in an Iron-man
// career (game/Challenge.h), whatever the setting.
extern bool g_bCheatsEnabled;

// The cheats that last, for this session (not saved):
extern bool g_bCheatInvulnerable;  // the player's ships take no hull or sail damage, at sea and in battle
extern bool g_bCheatNoReload;      // the player's guns are loaded again at once in a sea battle
extern bool g_bCheatImmortal;      // the player's units in a land battle lose no men
extern bool g_bCheatDanceAuto;     // the dance steps itself: each move is made on its beat
extern bool g_bCheatDancePerfect;  // every move the player makes in the dance counts as made on the beat
// The input type (GetRawInput's) of the read the commands run from: "Sail" is the sailing screen itself.
extern const char* g_cheatInputType;
// The flagship's sailing speed, in percent (100: the game's own).
extern int g_cheatFleetSpeedPercent;

// A duel is on while one of these lives (duel/Duel.cpp's Duel): `duel win` is refused outside one.
struct CheatDuelScope {
    CheatDuelScope();
    ~CheatDuelScope();
};
// The duel's, each frame: true once after `duel win`, when the duel is to end as won.
bool TakeCheatDuelWin();

// Where a command's lines go.
class CheatOutput {
public:
    virtual void Line(const char* text) = 0;
    void Print(const char* format, ...);
};

// Runs one line. False when nothing ran (no such command, a bad argument, cheats unavailable); the reason is printed.
bool RunCheatCommand(const char* line, CheatOutput& out);
// Completes the word at the end of the line (a command's name, or a name its argument there takes): a single match is
// written into the line, several are printed and their common start written.
void CompleteCheatCommand(char* line, size_t capacity, CheatOutput& out);
#endif

#endif
