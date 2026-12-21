// The duel's scenes around the fight: the opponent's introduction, and the endings played when the fight is won or
// lost. Each plays animations of the camera model and the fighters one after the other, under the letterbox, until
// the player skips with Escape, Space, Enter or a click.
#ifndef DUEL_DUELINTRO_H
#define DUEL_DUELINTRO_H

#include "game/GameTypes.h"

struct DuelOptions;
class SceneModel;
template <class T> class NiPointer;

// Plays the parts (a bit per part, the animations anim + bit number) of an introduction with the camera model, the
// scene model and a prop (or NULL), the two fighters and the text over the letterbox (NULL or empty for none); intro
// is g_duelIntro for the first part played (it starts the introduction's music) and -1 for the following ones. False
// when the player skipped it, or at once when the game is quitting.
bool PlayDuelIntro(int anim, unsigned int parts, SceneModel* camera, SceneModel* scene, SceneModel* prop,
                   NiPointer<SceneModel>* fighters, int intro, const char* text);
// The win ending's message box background behind options->text1: the stage and the fighters (tavern_victory_idle,
// on the ramparts the end of uber_villain_pc_win_s9) with the camera at the end of its animation, and the darkened
// band the text sits on. ShowMessageBox calls it each frame.
void DrawDuelVictoryBackground();
// How a pirate captain beaten in a duel goes (DuelOptions::pirateEnding): 0, 2 or 3, picked at random from a range
// that widens as more of the top pirates are out of the game (their plunder 0).
int RandomPirateEnding();
// The duel won (the opponent off the end of the deck, or pushed back all the way): the stage, the prop (the tavern
// interior, "uber_sword.kfm" on the ramparts), the smoke, the fighters, the player's crew and props with the win
// camera; then options->text1 in a message box over the last frame. A pirate captain's ending is recorded in his
// flags (TPF_PirateEnding*); options->pirateEnding replays one (the career page).
void PlayDuelVictory(SceneModel* camera, SceneModel* stage, SceneModel* prop, SceneModel* smoke,
                     NiPointer<SceneModel>* fighters, NiPointer<SceneModel>* crew, NiPointer<SceneModel>* props,
                     NiPointer<SceneModel>* duelProps, DuelOptions* options);
// The duel lost (the player driven off the deck): the same with the lose camera and the opponent's crew; in the
// tavern the player goes out through the window. Then options->text2 in a message box.
void PlayDuelDefeat(SceneModel* camera, SceneModel* stage, SceneModel* prop, SceneModel* smoke,
                    NiPointer<SceneModel>* fighters, NiPointer<SceneModel>* enemyCrew, NiPointer<SceneModel>* props,
                    NiPointer<SceneModel>* duelProps, DuelOptions* options);
// Sleeps in 10 ms steps while the background loader has files pending.
void WaitForBackgroundLoads();
// Loads the animations of PlayDuelIntro's parts (anims anim .. anim + 15, a bit each) for both fighters and the
// camera.
void PreloadDuelIntro(int anim, unsigned int parts, SceneModel* camera, NiPointer<SceneModel>* fighters);
// Loads the animations first .. end - 1 for both fighters, the camera and the props present (props may be NULL).
void PreloadDuelAnimations(int first, int end, SceneModel* camera, NiPointer<SceneModel>* fighters,
                           NiPointer<SceneModel>* props);

#endif
