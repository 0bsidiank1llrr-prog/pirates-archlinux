#ifndef DUEL_DUELSETUP_H
#define DUEL_DUELSETUP_H

#include "duel/Duel.h"
#include "game/GameTypes.h"

class NiAVObject;
class NiNode;
class Reflection;
class SceneModel;
template <class T> class NiPointer;

// The light of a duel stage, by the time of day.
enum eDuelLight {
    DL_Noon = 0,
    DL_Sunset = 1,
    DL_Night = 2,
};

// The times of day (hhmm) the lighting is set to for each, and where each starts (night before the day).
enum {
    DUEL_NOON_TIME = 1200,
    DUEL_SUNSET_TIME = 1930,
    DUEL_NIGHT_TIME = 2300,
    DUEL_DAY_START = 1000,
    DUEL_SUNSET_START = 1500,
    DUEL_NIGHT_START = 2030,
};

extern bool g_bNotInDuelTest;               // false while the duel-test menu's duel runs
extern const char* g_swordModels[DUEL_SWORD_MODEL_COUNT];  // the duel swords' .nif files
// The player's and his crew's swords: by the weapon picked (eDuelWeapon) and the swords he owns (the special item).
enum { DUEL_WEAPON_COUNT = DW_Cutlass + 1, DUEL_SWORD_GRADES = 3 };
extern const char* g_crewSwordModels[DUEL_WEAPON_COUNT][DUEL_SWORD_GRADES];
extern int g_duelSwordModel;                // index into g_swordModels, -1 for none
extern int g_crewSwordSet;                  // first index into g_crewSwordModels
extern int g_crewSwordIndex;                // second index
extern bool g_bTavernInterfaceLoaded;

// A villain's special move: one of the first three (firstThree) or of all six.
eDuelingSkill GetRandomDuelingSkill(bool firstThree);
// The developer's duel test: stage, difficulty, time, nationality and opponent from menus, then the duel.
void DuelTestMenu();
// Forgets about half of the opponent's g_duelAnimResults.
void ForgetDuelAnimResults();
// The animations over the stairs and the tavern's own (the fall over the railing, the climb upstairs).
bool IsDuelStairsAnim(int anim);
// 1 when the game is not paused and neither fighter is going over the stairs (IsDuelStairsAnim).
int DuelFightersFree();
// Hangs the crew's swords (g_crewSwordModels) at the model's sword nodes.
void AttachCrewSwords(SceneModel* model);
// Hangs g_duelSwordModel's sword at the model's sword nodes.
void AttachDuelSword(SceneModel* model);
// The tavern stage's interior for the nation (Spanish, English, French; any other: Dutch).
SceneModel* LoadTavernInterface(int nation);
void FreeTavernInterface(SceneModel* model);
// With pixel shaders (version above 1.0): hides the stage's plain water, shows the shader water and reflects into it.
void InitDuelWaterReflection(NiNode* stage, Reflection* reflection);
void ReleaseDuelWaterReflection(Reflection* reflection);
void RenderDuelWaterReflection(Reflection* reflection, NiAVObject* reflected);
// Sets the shadow point of the two fighters and of the extra models (three each, either list may be NULL) to the
// stage's node "shadow_<shadow>".
void SetDuelShadowPoints(int shadow, NiPointer<SceneModel>* fighters, SceneModel* stage,
                         NiPointer<SceneModel>* extras1, NiPointer<SceneModel>* extras2);
// The keypad (DrawKeypad's highlight, eKeypadHighlight, and expanded), the key of the player's current move highlighted
// too.
unsigned int DrawDuelKeypad(unsigned int highlight, int expanded);
// eDuelLight for the time (hhmm); with apply, also sets the scene's lighting for it.
int SetDuelTimeOfDay(int time, bool apply);

#endif
