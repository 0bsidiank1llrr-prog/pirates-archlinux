#ifndef GAME_CREWALLOCATION_H
#define GAME_CREWALLOCATION_H

#include "game/GameTypes.h"

// The crew the ship needs to sail at full speed.
int CalculateCrewRequirement(int shipIndex);
// The room for more crew in the player's fleet (each ship's type's capacity, without upgrades).
int GetCrewSpaceAvailable();
// Shares the player's crew out over the fleet: each ship gets what it needs (the flagship the rest), no ship more
// than its capacity (the overflow goes to the ships after it), and "Insufficient Crew" (GF_ShortOfCrew) when there are
// not enough men; gatherFleet also puts the fleet behind the flagship, updateCargo dumps what no longer fits.
void UpdateCrewAndCargoAllocation(int gatherFleet, int updateCargo);

// The rest of u040's range is not crew code: the ships' home ports are in sailing/ShipNavigation, the sails' trim in
// sailing/FleetAndLandmarks, the sailing master's card in sailing/SailingLoop, the landing party in
// sailing/LandingParty.

#endif
