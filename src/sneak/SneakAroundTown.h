#ifndef SNEAK_SNEAKAROUNDTOWN_H
#define SNEAK_SNEAKAROUNDTOWN_H

#include "game/GameTypes.h"

// SneakAroundTown's cityIndex for a test town, the nation and prosperity asked for.
enum { SNEAK_TEST_TOWN = -1 };

// The town sneaking game in the city (or SNEAK_TEST_TOWN): loads the town, runs it until the player leaves town,
// reaches the tavern or the Governor's mansion, or is caught, and unloads it. Escaping from prison starts at the
// jail's door and ends only at an exit. variant goes to g_sneakVariant (every caller passes 0): set, the town has
// townspeople whose crowds hide the player, the other animation set and no torch flicker; its townsperson models
// are never loaded. Returns 0 when the guards caught the player, 1 otherwise; -1 when the test town was cancelled.
// g_sneakDestination says where the player went.
int SneakAroundTown(int cityIndex, eNation nation, int variant, int bEscapingPrison);

// SneakAroundTown's scene set-up and tear-down: sounds, g_pSneakShadows, the keypad, the screen, the camera's clip
// planes, the fog.
void SetUpSneakScene();
void TearDownSneakScene();

#endif
