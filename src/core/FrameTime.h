#ifndef CORE_FRAMETIME_H
#define CORE_FRAMETIME_H

#ifdef PIRATES_MODERN
#include <math.h>
#include <stdlib.h>

#include "game/GameGlobals.h"

// The modern build runs the scenes' logic on the frame's time (render/FramePacing.h). A scene converts its per-tick
// logic with its nominal tick, the frame time the original was tuned at (about 30 ms; each scene names its own), so
// that at that frame rate it plays as the original did.

// This frame's length in the scene's nominal ticks (fractional): the scaled game time of the frame, which stops while
// paused and is at most 0.2 s (platform/MovieAndGamepad.cpp's UpdateInputLogTime). Read the double, not
// g_elapsedScaledInputLogTimeMs, which drops the fraction of each frame.
inline double FrameTicks(double nominalTickMs)
{
    return g_elapsedScaledInputLogTimeSecs * 1000.0 / nominalTickMs;
}

// A chance the original rolled once a tick (perTick, 0 .. 1), over a frame of `ticks` ticks: 1 - (1 - p)^ticks, so
// that it comes as often a second at any frame rate. One rand() draw, at a finer grain than rand() % n.
inline bool ChanceOverFrame(double perTick, double ticks)
{
    if (perTick <= 0.0 || ticks <= 0.0) {
        return false;
    }
    double chance = perTick >= 1.0 ? 1.0 : 1.0 - pow(1.0 - perTick, ticks);
    return rand() * (1.0 / (RAND_MAX + 1.0)) < chance;
}

// A share the original moved each tick (x += (target - x) * k), over a frame of `ticks` ticks: 1 - (1 - k)^ticks.
inline double EaseOverFrame(double perTick, double ticks)
{
    if (perTick >= 1.0) {
        return 1.0;
    }
    return 1.0 - pow(1.0 - perTick, ticks);
}
#endif

#endif
