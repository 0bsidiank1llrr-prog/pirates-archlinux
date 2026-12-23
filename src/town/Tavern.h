#ifndef TOWN_TAVERN_H
#define TOWN_TAVERN_H

#include "game/GameTypes.h"

// The fewest men a tavern must have for recruiting (the tavern's menu and the gossip about it).
const int TAVERN_MIN_RECRUITS = 3;

class SceneModel;

// The tavern of a city, until the player leaves it (or a duel ends the visit): the bartender's gossip and the
// villains he points out, the barmaid's rumours (or the captain of the guard pestering her), the men who want to
// join the crew, and the mysterious traveler's maps, news and trinkets.
void VisitTavern(int cityIndex);

#endif
