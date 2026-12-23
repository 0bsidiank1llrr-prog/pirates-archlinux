#ifndef SCENE_PIRATECAPTAINENCOUNTER_H
#define SCENE_PIRATECAPTAINENCOUNTER_H

#include <NiNode.h>
#include <NiTexture.h>

#include "game/GameState.h"
#include "game/GameTypes.h"
#include "render/SceneModel.h"

class NiCamera;
class PauseMenu;

// ---- Talking to the captain in a pirate haven (town/TownLeaders' SpeakToPirateCaptain): his room, him and the player
// at the candle-lit table, behind the dialog.

// The model shown when no captain is home: the first mate.
const int PIRATE_CAPTAIN_FIRST_MATE = 9;

// The captain's animations ("pir_hav_*"): the idle one he returns to, and his two fidgets now and then while idle (the
// first mate has only the second); the dialog queues others (the talk with each line he says).
enum {
    PIRATE_CAPTAIN_ANIM_NONE = -1,     // g_pirateCaptainNextAnimation: nothing queued
    PIRATE_CAPTAIN_ANIM_IDLE = 0,
    PIRATE_CAPTAIN_ANIM_SPEAK = 1,     // "pir_hav_talk"
    PIRATE_CAPTAIN_ANIM_FIDGET1 = 2,   // "pir_hav_fidget01", with Carib_HavenMustache
    PIRATE_CAPTAIN_ANIM_FIDGET2 = 3,   // "pir_hav_fidget02", with Carib_HavenKnife
};

// captain: the top pirate's index - 1, or negative for the first mate. The models load under the wait cursor; the
// scene's lights replace the world's until EndPirateCaptainScene.
void BeginPirateCaptainScene(int cityIndex, int captain);
// The dialog's draw callback while the scene is up.
void DrawPirateCaptainScene();
void EndPirateCaptainScene();

// The animation the captain plays next, when the one playing has run (PIRATE_CAPTAIN_ANIM_NONE: none queued).
extern int g_pirateCaptainNextAnimation;
// The captain's animation and how far into it, in milliseconds.
#ifdef PIRATES_MODERN
extern double g_pirateCaptainAnimationMs;  // exact ms (whole ms held the pose above 1000 frames a second)
#else
extern int g_pirateCaptainAnimationMs;
#endif
extern int g_pirateCaptainAnimation;
extern SceneModelPtr g_spPirateCaptain;

// ---- The top ten pirates

// g_topPirates: the player first, then the nine pirate captains (TOP_PIRATE_COUNT, game/GameTypes.h).

// Gives the top pirates their ordinals (1 to 10) by gold plundered, the most first; ties keep the lower index first.
void SortTopPirates();
// The top-ten list of the pause menu: the player and the nine pirate captains by gold plundered, with their ships
// captured, towns ransacked, promotions, treasures found and unique items. Until a click, Escape or Space.
void ShowTopTenPirates();

#endif
