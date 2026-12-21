#ifndef BATTLE_BATTLESETUP_H
#define BATTLE_BATTLESETUP_H

#include "game/GameGlobals.h"
#include "game/GameTypes.h"

// The sea battle with g_ships[shipIndex] (or the ship it escorts) and an escort (its own, or the nearest willing
// ship of the area above the lowest difficulty): sets up the battle ships, runs DoShipBattleCore and writes the
// damage, crews and guns back. Returns g_shipBattleOutcome, -1 when the game is quitting.
int CreateBattleShipsAndDoBattle(int shipIndex);
// The battle's scene: the sea for a battle, the battle's sounds, the blowout effects, a screen pushed, the battle's
// depths.
void BeginBattleScene();
// Takes the battle's scene down again; unless g_bKeepBattleModels, also releases the battle's models (and sets it,
// so that only the first call does).
void EndBattleScene();
// How opaque a sinking ship of the type is (percent) sinkTimeMs into its sinking animation.
int GetSinkingShipOpacity(int shipType, int sinkTimeMs);
// The two world lights (g_pSceneLight and g_pAmbientLight) off and detached from the world's scene root, or on and
// attached.
void TurnOffWorldLights();
void TurnOnWorldLights();

// Whether the world lights are on (true at start), and the states saved by the scenes that turned them off.
const int WORLD_LIGHTS_STACK_SIZE = 12;
extern bool g_bWorldLightsOn;
extern bool g_worldLightsStack[WORLD_LIGHTS_STACK_SIZE];
extern int g_worldLightsDepth;

// A scene with lights of its own turns the world lights off for its time, and back to how they were after. Every
// push in the original is followed by the g_bUpdateEffects store (as RestoreWorldLights ends with it).
inline void PushWorldLightsOff()
{
    bool on = g_bWorldLightsOn;
    g_worldLightsStack[g_worldLightsDepth++] = on;
    if (on) {
        TurnOffWorldLights();
    }
    g_bWorldLightsOn = false;
    g_bUpdateEffects = 1;
}

// A screen drawn over the world with its lights (quest/VillainQuests' summary) turns them on for its time.
inline void PushWorldLightsOn()
{
    bool on = g_bWorldLightsOn;
    g_worldLightsStack[g_worldLightsDepth++] = on;
    if (on != true) {
        TurnOnWorldLights();
    }
    g_bWorldLightsOn = true;
    g_bUpdateEffects = 1;
}

// Without the store: some scenes pop and make it themselves later, or not at all (dance/Dance).
inline void PopWorldLights()
{
    bool on = g_worldLightsStack[--g_worldLightsDepth];
    if (on != g_bWorldLightsOn) {
        if (on) {
            TurnOnWorldLights();
        } else {
            TurnOffWorldLights();
        }
    }
    g_bWorldLightsOn = on;
}
// PopWorldLights out of line, with g_bUpdateEffects set after it.
void RestoreWorldLights();

#endif
