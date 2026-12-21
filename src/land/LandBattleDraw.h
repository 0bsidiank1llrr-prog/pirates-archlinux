// One frame of the land battle: the turn banner, both sides' figures and their flags, the trees and rocks, the
// selected unit's label, move squares, targets and keypad, the goal hint, and the camera following the action.
#ifndef LAND_LANDBATTLEDRAW_H
#define LAND_LANDBATTLEDRAW_H

#include "land/LandBattle.h"

// Draws and presents the frame; also moves the camera towards g_cameraAimX / Y and fades hidden defenders' figures
// in and out.
void DrawLandBattle();

#endif
