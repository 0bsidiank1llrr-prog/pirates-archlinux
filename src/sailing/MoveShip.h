#ifndef SAILING_MOVESHIP_H
#define SAILING_MOVESHIP_H

#include "game/GameGlobals.h"
#include "game/GameTypes.h"

// One tick of one ship on the world map: steering, speed and turning, movement, and for ships outside the player's
// fleet the AI (fights, raids, convoys, pirate hunters, arrival in port). Ship 0 also advances the game clock.
void MoveShip(int shipIndex);
// The first pirate hunter on the map that is not sinking, -1 for none.
int FindActivePirateHunter();

#ifdef PIRATES_MODERN
// MoveShip's arrival of the flagship at the city's port. The replay of an Iron-man town fight (game/Challenge.h).
void EnterPortFromSea(int cityIndex);
#endif

#endif
