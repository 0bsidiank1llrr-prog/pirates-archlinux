#ifndef SAILING_WORLDCLOCK_H
#define SAILING_WORLDCLOCK_H

#include "game/GameTypes.h"

// Time passing away from the map (a town visit, the prison, being marooned, dividing the plunder): the world's
// ships move and the clock runs ticks game ticks at the fast world rate (500), a month's update at each month's end
// and two career ships spawned a tick. Sounds are not queued meanwhile.
void PassTime(int ticks);
// One step of the world on the sailing screen: the sight range eases to the telescope's, every ship other than the
// flagship moves (or only g_onlyShipToMove), and the world rate and camera zoom follow the nearest ship and the
// land; a ship coming near the first time shows its colours.
void UpdateWorldShips();

#endif
