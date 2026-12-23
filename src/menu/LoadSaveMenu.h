#ifndef MENU_LOADSAVEMENU_H
#define MENU_LOADSAVEMENU_H

#include "core/String.h"
#include "game/GameTypes.h"

// The pause menu's Files tab (load or save a game) and its two pages.

// The saved games the pages list: "@SAVEGAME_SLOT" with the slot's number names each. The load page lists all of
// them, the save page the first SAVE_SLOT_COUNT.
enum {
#ifdef PIRATES_MODERN
    // The load page also lists the Iron-man careers' saves (game/Challenge.h) after the original's 19: all of those in
    // the save folder, newest first, LOAD_IRON_MAN_SLOTS lines at a time (as many as the page has room for) with a
    // scrollbar.
    LOAD_SLOT_IRON_MAN = 19,
    LOAD_IRON_MAN_SLOTS = 3,
    LOAD_SLOT_COUNT = LOAD_SLOT_IRON_MAN + LOAD_IRON_MAN_SLOTS,
#else
    LOAD_SLOT_COUNT = 19,
#endif
    SAVE_SLOT_COUNT = 16,
};

// What a slot's saved game says about itself: its header's description is "captain|difficulty|location|...|date".
struct SaveSlotInfo {
    SaveSlotInfo() : used(false), x(0), y(0) {}

    bool used;          // there is a saved game in the slot
    int x;              // the player's map position
    int y;
    String saveName;    // the slot's save name, also its line on the page
    String captain;
    String date;
    String difficulty;
    String location;
};

// Reads the header of the slot's saved game.
SaveSlotInfo ReadSaveSlot(int slot);

// The Files tab: "Load Game" and "Save Game"; standalone: the load page alone, without the pause menu. True when a
// game was loaded or saved.
bool RunFilesPage(bool standalone);
// The pages: true when a game was loaded (or, standalone, chosen into g_commandLineSaveFile) or saved.
bool RunLoadGamePage(bool standalone);
bool RunSaveGamePage(bool standalone);

#endif
