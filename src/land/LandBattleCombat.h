// The land battle's per-frame update of one side: targeting, firing and melee with their on-screen breakdown, and
// the movement and animation of the figures.
#ifndef LAND_LANDBATTLECOMBAT_H
#define LAND_LANDBATTLECOMBAT_H

#include "land/LandBattle.h"

// The unit of the side whose leading figure is nearest to (x, y); -1 when the side has none.
int FindNearestLandUnit(int side, int x, int y);
void UpdateLandBattleSide(int side);

#endif
