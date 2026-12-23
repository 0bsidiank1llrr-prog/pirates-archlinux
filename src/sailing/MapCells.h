#ifndef SAILING_MAPCELLS_H
#define SAILING_MAPCELLS_H

#include "game/GameTypes.h"

// The map cells around the flagship for this frame (a smaller square in a sea battle): each cell's features, and for
// a town its models and name labels, the fort firing on a hostile player, the pirate hunter an angry city sends, and
// the town's ambience. The nearest town in hearing sets *townAudible (when townFade is above 0), *townNear and lowers
// *townFade to its fade (percent, distance + 10 over 2.5). When the landing party is in a town it enters the port and
// is put back outside the town, turned around.
void DrawMapCells(bool* townAudible, bool* townNear, int* townFade, bool inBattle);

#ifdef PIRATES_MODERN
// DrawMapCells' arrival of the landing party at the city: the port entered, the party put back outside the town.
// The replay of an Iron-man town fight (game/Challenge.h).
void EnterPortOverLand(int cityIndex);
#endif

#endif
