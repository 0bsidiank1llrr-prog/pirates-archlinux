#ifndef SNEAK_SNEAKDRAW_H
#define SNEAK_SNEAKDRAW_H

#include "sneak/SneakState.h"

// DrawSneakTown's mode.
enum eSneakDrawMode {
    SDM_OVERVIEW = 0,                  // from high up, the whole town
    SDM_NEAR_CELLS = 1,                // the cells round the point looked at
    SDM_ALL_CELLS = 2,                 // and above: every cell and no guards
};

// One frame of the town sneaking game: the camera's target moves toward (lookX, lookY); the player, the guards, the
// exit crew, the townspeople and the town are drawn (and listed for the shadows); the camera is placed. mode is an
// eSneakDrawMode; SneakAroundTown passes SDM_NEAR_CELLS.
void DrawSneakTown(int lookX, int lookY, int mode);

#endif
