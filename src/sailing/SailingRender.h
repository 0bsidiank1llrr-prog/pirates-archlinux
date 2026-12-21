#ifndef SAILING_SAILINGRENDER_H
#define SAILING_SAILINGRENDER_H

#include "game/GameTypes.h"

// The overworld's frame (the sailing screen and the landing party ashore). x, y: where the camera looks (medium
// units); placeCamera, when set, places the camera instead (the one caller passes NULL); updateSounds: the
// flagship's sounds follow its model.
void SailingRender(int x, int y, void (*placeCamera)(), bool updateSounds);

#ifdef PIRATES_MODERN
// How long each line of a ship's hail is shown, in percent of the original's time ([Modern] ShipHailTime; the
// options page's "Ship Hails" row steps through 100, 150, 200 and 300).
enum {
    SHIP_HAIL_PERCENT_DEFAULT = 100,
    SHIP_HAIL_PERCENT_MAX = 400,
};
extern int g_shipHailPercent;
// SailingRender's calls, paused or not: a count of drawn frames, not for timing (nothing reads it since the pad's
// zoom went on the clock, input/Input.cpp).
extern int g_sailingDrawnFrames;
// The overhead view's camera stops at its nearest and farthest distance while the zoom level goes on; a step of the
// level (-1 in, +1 out) is taken only when the camera can reach that level's distance, so it eases to a stop at either
// end. The chase view takes every level.
bool CanStepSeaZoom(int step);
#endif

#endif
