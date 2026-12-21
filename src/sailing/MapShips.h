#ifndef SAILING_MAPSHIPS_H
#define SAILING_MAPSHIPS_H

#include <string.h>

#include "game/GameTypes.h"

class SceneModel;

// The world map's ship models: SHIP_MODEL_SLOTS clones of the hull kinds' models (g_shipTypeModels), each held by the
// ship that drew it this frame. A slot keeps its ship from one frame to the next (g_shipModelLastOwners); a slot nobody
// holds goes to another ship of its kind once it has been unused for SHIP_MODEL_HOLD_TICKS, the oldest one is
// re-cloned for another kind when none is free.
enum {
    SHIP_MODEL_SLOTS = 20,
    // The owner arrays are cleared and copied this long; the first SHIP_MODEL_SLOTS are used.
    SHIP_MODEL_OWNER_SLOTS = 29,
    SHIP_MODEL_HOLD_TICKS = 40,  // g_sailingFrameCount
    SHIP_MODEL_NONE = -1,        // an empty slot's kind, a slot's owner when no ship holds it
};

// g_sailingFrameCount when the slot was last given to a ship.
extern int g_shipModelUsedTicks[SHIP_MODEL_SLOTS];
extern int g_shipModelLastOwners[SHIP_MODEL_OWNER_SLOTS];  // the ship that held the slot last frame
extern int g_shipModelOwners[SHIP_MODEL_OWNER_SLOTS];      // the ship holding the slot this frame
extern int g_shipModelKinds[SHIP_MODEL_SLOTS];             // hull kind (type % SHIP_KINDS) of the slot's model
extern SceneModel* g_shipModels[SHIP_MODEL_SLOTS];

// The start of a frame of ship models: the slots' owners become their last owners. Inline wherever the original
// does it (the sailing loop, the world's time passing, ReleaseShipModels).
__forceinline void NextShipModelFrame()
{
    memcpy(g_shipModelLastOwners, g_shipModelOwners, sizeof(g_shipModelOwners));
    memset(g_shipModelOwners, SHIP_MODEL_NONE, sizeof(g_shipModelOwners));
}

// The ship flies its captain's own flag rather than its nation's: a villain's ship, or a top pirate's (1..9). Never a
// ship of the player's fleet.
bool FliesCaptainsFlag(int shipIndex);
// At the model's "Dummy_bowfroth" node: the bow froth and the hull kind's side froth, sized by the root's scale. False
// when the model has no such node, or for the flagship while the landing party is ashore.
bool DrawMapBowFroth(SceneModel* model, int shipIndex);
// Animates the ship's model and draws its bow and side froth, then lays the ship's wake (g_shipWakes) behind it at
// timeMs. With keep false a ship without a wake gets none and its wake age is set to fading.
#ifdef PIRATES_MODERN
// timeMs fractional (SailingGameTickClock): in whole game ticks the wake aged in 32 Hz steps.
void UpdateShipWake(SceneModel* model, bool keep, int shipIndex, double timeMs);
#else
void UpdateShipWake(SceneModel* model, bool keep, int shipIndex, int timeMs);
#endif
// The model the ship draws with (shipType % SHIP_KINDS is its hull kind). Without assign: the slot the ship holds or
// held last frame, NULL when none. With assign: that slot, or a free or the oldest one (cloned for the kind); when
// every slot is held, g_shotModels[0].
SceneModel* GetShipModel(int shipType, int shipIndex, bool assign);
// Deletes the ship models and empties the slots (before a sea battle and the intro).
void ReleaseShipModels();

#endif
