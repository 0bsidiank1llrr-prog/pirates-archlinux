#ifndef TOWN_GOVERNOR_H
#define TOWN_GOVERNOR_H

#include "game/GameTypes.h"

// The visit to the city's leader. A pirate haven, a settlement, a Jesuit mission or an Indian village has its own
// (town/TownLeaders.h); a colonial city's governor greets the player, tells of the nation's wars and treaties and of
// what the player did for or against it, offers a letter of marque or promotes him (with an estate), points out the
// nearest enemy city and a ship to prey on, sends him to the fencing master after a lost duel, and lets his
// daughter in (the ball and the dance, her gifts, the jealous fiance, Mendoza's kidnapping, the marriage). Last come
// the nation's own ultimatums and peace offers to escort, and the farewell.
void SpeakToLeader(int cityIndex);

#endif
