#ifndef SCENE_MAROONANDPRISON_H
#define SCENE_MAROONANDPRISON_H

#include <NiColor.h>

#include "game/GameTypes.h"

class NiNode;

// ---- The player loses everything: marooned on a desert island, or a prison sentence. Both scenes play under the
// letterbox until a key; the months pass while the player is away.

// The island scene; the ship that marooned the player (-1 for none) sails off past it. The player is reset with
// nothing (ResetPlayer) where he was; a ship signal shortens his stay.
void MaroonOnDesertIsland(int shipIndex);

// The prison cell (the scene's models, its lights, background colour and screen id) until EndPrisonScene; each does
// nothing when the scene is already up / down, so the sentence can leave it for the town and come back.
void BeginPrisonScene();
void EndPrisonScene();
// The prison camera's opening move, until it ends or a key.
void PlayPrisonIntro();
// The message boxes' draw callback while the prison scene is up: the cell, the player and the rat.
void DrawPrisonScene();
// The player is caught in the city: a bribe if he has the gold, an escape with lockpicks, months in the cell and an
// escape through the window (both through SneakAroundTown), or the full sentence. He loses some of his crew.
void SpendTimeInPrison(int cityIndex);

#ifdef PIRATES_MODERN
// Where an Iron-man career in prison was saved (game/Challenge.h), each just before what it names.
enum ePrisonStage {
    PRISON_STAGE_BRIBE,          // the bribe's offer (and the lockpicks' chance)
    PRISON_STAGE_LOCKPICK_SNEAK, // the escape with the lockpicks
    PRISON_STAGE_MONTHS,         // the first months
    PRISON_STAGE_WINDOW,         // the window's choice: escape or stay
    PRISON_STAGE_WINDOW_SNEAK,   // the escape through the window
    PRISON_STAGE_SENTENCE,       // the rest of the sentence
};
// A loaded save made in prison: the prison from that stage on; an escape a close cut short is caught.
void ResumeIronManPrison(int cityIndex, int stage);
#endif

// ---- Rescue scenes

// Who the player finds: a relative of his lost family, or (LR_Daughter) the governor's daughter he rescued.
enum eLostRelative {
    LR_Sister = 0,
    LR_Grandfather = 1,
    LR_Aunt = 2,
    LR_Uncle = 3,
    LR_COUNT = 4,
    LR_Daughter = LR_COUNT,
};

// The reunion in the relative's room. With bOfferLostCityMap the relative tells his story: a piece of a lost city's
// map, or Montalban's mission when the player has not been given it; the Raymondo mission is cancelled.
void PlayFoundPersonAnimationAndUpdateState(int relative, int daughterCity, bool bOfferLostCityMap);

// The player and his crew digging up a treasure, until the animations end or a key.
void PlayTreasureDigScene();

#endif
