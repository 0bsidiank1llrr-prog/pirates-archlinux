#ifndef SNEAK_SNEAKSUPPORT_H
#define SNEAK_SNEAKSUPPORT_H

// The town sneaking game's map and the people on it; SneakAroundTown runs them.

#include "sneak/SneakState.h"

// A new town: blocks of buildings in a 3-cell grid, streets between them, the wall round it narrowing toward the
// middle of each side, the Governor's mansion and the tavern.
void GenerateSneakMap();
// Marks in g_sneakReached the street cells reachable from (x, y); with g_sneakFloodLimit set (not -1), only within
// that many steps of distance, writing each cell's distance into g_sneakPatrolCost where it is the shorter one.
void FloodSneakMap(int x, int y, int distance);
void UpdateSneakTownspeople();
// The player's controls and the guards: seeing, chasing, catching, being knocked out; the alert and the exit marker.
void UpdateSneakPlayerAndGuards();

#endif
