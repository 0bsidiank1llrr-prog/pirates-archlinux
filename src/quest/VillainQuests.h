#ifndef QUEST_VILLAINQUESTS_H
#define QUEST_VILLAINQUESTS_H

#include "game/GameTypes.h"
#include "render/SceneModel.h"

// The villain quests (g_villainQuests). Slot 0 is never used: a quest index of 0 means none.
enum {
    // The hints a quest can give, one per bit of its flags from VQF_Active up (a quest has VQF_Active, so that
    // one is never given).
    VILLAIN_QUEST_HINT_COUNT = 7,
};

// sqrt(x * x + y * y), rounded to the nearest integer (halves toward zero).
int GetRoundedDistance(double xDist, double yDist);
// Takes a free slot for a new quest; returns its index, or 0 when all are taken.
int AddVillainQuest(eVillainQuestType type, int targetShip, int missionIndex, eVillain villain);
// Records where the quest's villain ship is now and where it sails.
void UpdateVillainQuestInfo(int questIndex);
// A new hint (in g_strBuffer) on the quest nearest the position that still has one to give; returns the quest
// index, or 0 when there is none.
int GetClosestVillainQuestInfo(int xPosLo, int yPosLo);
// A random hint the quest has not given yet, in g_strBuffer, now marked as given; returns the quest index, or 0
// when no new hint could be found. pirateOrdinal: the top pirate's rank for the text, -1 to leave it out.
int GetVillainQuestInfo(int questIndex, int pirateOrdinal);
// Appends what the quest is about to the text ("Wanted Criminal", ...).
void SummarizeVillainQuest(int questIndex);
// A new model of the villain for the summary screen, or NULL for a villain without one.
SceneModel* CreateVillainModel(int villain);
// value - origin scaled from [0, range) to [0, size), rounded (halves toward zero), plus offset.
int ScaleToRange(int value, int origin, int range, int size, int offset);
// The screen with everything known about the quest's villain: name, home port, dueling skill, where last seen
// (with the map), ship and upgrades. Returns when it is left.
void ShowVillainQuestSummary(int questIndex);
#ifdef PIRATES_MODERN
// The same as a page of the pause menu's Quests tab (quest/TreasureMaps.h's ShowTreasureMapsPage): over the menu's
// tabs, without its own exit; previous / next say the tab's arrows are on. Returns the key that leaves it: Left or
// Right (another quest), Escape, or MI_PageChanged.
int ShowVillainQuestPage(int questIndex, bool previous, bool next);
#endif
// The parchment announcing a top pirate's defeat, until a key is pressed.
void ShowDefeatedTopPirateAnimation(int topPirate);


#endif
