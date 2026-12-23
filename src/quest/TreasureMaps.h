#ifndef QUEST_TREASUREMAPS_H
#define QUEST_TREASUREMAPS_H

#include <NiTArray.h>

#include "game/GameTypes.h"

class NiAVObject;

// The treasure-map screen: a quest's map drawn on parchment (the coast around the X and the landmark, the features
// and their names, the pieces still missing masked), shown when a piece is given and on the pause menu's treasure
// maps page.

const int MAP_QUEST_MISSING_PIECES = MQF_MissingPieces;

// Loads the map's pictures (the parchment, the four corner masks, the icons), once.
void LoadTreasureMapArt();
// Releases them again (when they are loaded).
void ReleaseTreasureMapArt();
// GiveMapPiece's modes.
enum {
    MAP_PIECE_START = -1,  // start the quest if it is not on; otherwise draw its map twice
    MAP_PIECE_SHOW = 0,    // show the map as it is
    MAP_PIECE_GIVE = 1,    // start the quest if it is not on, then give pieces and show the map
};

// Shows the quest's map until a key and returns the key. With MAP_PIECE_GIVE or MAP_PIECE_START a quest that is not
// on (or is found) is started first, its site chosen near (xPosLo, yPosLo), and MAP_PIECE_START returns there (a
// buried treasure needs a top pirate whose treasure is left: without one the quest is not started). MAP_PIECE_GIVE
// draws the map once, then gives pieces (5 / (difficulty + 1) of them) and shows it; MAP_PIECE_START on a quest that
// is on draws it twice and returns. bPlayMusic plays the map's music.
int GiveMapPiece(eMapQuestType questType, int xPosLo, int yPosLo, int mode, bool bPlayMusic);
// The pause menu's treasure maps page, from the map of that quest (the next one that is on when it is not): the
// Left / Right arrows go through the maps that are on.
void ShowTreasureMapsPage(int quest);
#ifdef PIRATES_MODERN
// The page is the Quests tab (docs/features/gamepad.md D53): after the maps, a page per villain quest. quest is an
// entry: a map quest (eMapQuestType), or GetQuestEntryForVillainQuest's. The menu's m_treasureMap remembers the last.
int GetQuestEntryForVillainQuest(int questIndex);
// A map or villain quest is on (the Quests tab has a page to show).
bool HasAnyQuest();
#endif

#endif
