#ifndef QUEST_DELIVERYMISSIONS_H
#define QUEST_DELIVERYMISSIONS_H

#include "game/GameTypes.h"

// A random nation at war with nation: one of the four colonial nations, or the pirates too after ten draws. Never
// returns while nation is at war with none of them.
eNation PickNationAtWarWith(int nation);
// Puts the ship at the map cell, or at a random walk from it to the first cell clear of land.
void PlaceShipAtSea(int shipIndex, int xPosLo, int yPosLo);
// A delivery mission's ship sails from startTown to targetTown carrying out missionType. When hunterNation is not
// NAT_None, privateers of that nation lie in wait for it off the target (more of them on the harder levels). Returns the
// mission, -1 when no ship slot is free.
int SpawnDeliveryMission(int startTown, int targetTown, eShipType shipType, eNation hunterNation,
                         eMissionType missionType);

#endif
