#ifndef MENU_INTROSCENE_H
#define MENU_INTROSCENE_H

#include <NiLight.h>
#include <NiTexture.h>

#include "game/GameState.h"
#include "game/GameTypes.h"
#include "menu/NewGame.h"
#include "platform/MovieAndGamepad.h"
#include "render/SceneModel.h"

class NiCamera;

// The opening of a new career: the tavern where the player signs on with one of the four nations' captains.

// The tavern of the opening: who sits in it and what it is lit by. The captains are the merchant captains at the
// four tables, in the order f, s, d, e of their model names.
struct IntroTavernScene {
    SceneModelPtr camera;
    SceneModelPtr bartender;
    SceneModelPtr tavern;
    SceneModelPtr captains[4];
    SceneModelPtr paper;
    SceneModelPtr player;
    SceneModelPtr bar;                    // a black bar, drawn at the top and the bottom of the screen
    SceneModelPtr candleFlame;
    SceneModelPtr lanternFlame;
    NiLight* captainLights[4];            // the candle by each captain, lighting only that captain
    NiTexturePtr background;              // the picture behind the scene
    int animation;                        // the animation the scene plays, the same id in every model
#ifdef PIRATES_MODERN
    double animationMs;                   // how far into it, exact (whole ms held the pose above 1000 frames a second)
#else
    int animationMs;                      // how far into it
#endif
};

// The models of the tavern scene, its camera and lights. Shows the wait cursor meanwhile.
void LoadIntroTavernScene(IntroTavernScene* scene);
// Moves the tavern's four candle lights ("omni_light_myster_candle01".."04") from the scene to the captains.
void AttachCaptainCandleLights(IntroTavernScene* scene);
// Undoes LoadIntroTavernScene: lights, camera, models and the screen state.
void UnloadIntroTavernScene(IntroTavernScene* scene);
// Draws the scene playing (the scene PlayIntroTavernShot set up) and advances its animation by the frame's time.
void DrawIntroTavernScene();
// One shot of the opening: the scene plays the animation over the background picture, with the text in g_strBuffer
// as its caption, for durationMs (-1: the player model's animation's length). True when a key cut it short or the
// game is quitting.
bool PlayIntroTavernShot(IntroTavernScene* scene, const char* background, int animation, int durationMs);
// Lights the candle of the captain (0..3, else none) and dims the previous one's.
void HighlightIntroCaptain(IntroTavernScene* scene, int captain, int previous);
// The tavern: the sign-up sheet, then the choice of the nation to sail for, which picks the starting city
// (g_playersInitialCity).
void PlayIntroTavern();
// The opening movies around the tavern, on a fresh event log and city table. False when the game is quitting.
bool StartNewCareer();

#endif
