#ifndef SAILING_MAPSHOTS_H
#define SAILING_MAPSHOTS_H

#include "game/GameTypes.h"

// Cannon shots on the world map (forts firing on the flagship, ships at war, a raider bombarding a city): each flies
// from where it was fired to where it was aimed, a frame at a time, then shows where it came down.
enum {
    MAP_SHOT_COUNT = 32,
    MAP_SHOT_ANY_HEADING = -1,  // FireMapShot's arcHeading: fired whatever the guns' arc
    MAP_SHOT_NO_CITY = -1,      // MapShot.city: not fired by a city
};

// MapShot.flags
enum eMapShotFlags {
    MSF_None = 0,
    MSF_Hit = 0x1,       // it hit a ship (or is to show a hit where it lands)
    MSF_InWater = 0x2,   // where it came down: open water
    MSF_OnLand = 0x4,    // on land
    MSF_NearTown = 0x8,  // within 500 of a city's fort
};

struct MapShot {
    int fromX;  // med units, where it was fired (the muzzle flash)
    int fromY;
    int fromZ;
    int x;      // 0: a free slot
    int y;
    int z;      // the height it flies at, under the arc
    int heading;
    short frame;
    short flightFrames;  // frames to where it was aimed (one per 50 units); 0 lands at once
    unsigned short flags;  // eMapShotFlags
    short city;          // the city that fired it, MAP_SHOT_NO_CITY
};
typedef char _check_size_MapShot[sizeof(MapShot) == 36 ? 1 : -1];

extern MapShot g_mapShots[MAP_SHOT_COUNT];

// Fires a shot at height from (fromX, fromY) at (toX, toY), with the cannon's sound when sound is set. With arcHeading
// not MAP_SHOT_ANY_HEADING the shot is fired only within the guns' arc: 90 degrees either side of arcHeading, or with
// its lowest bit set 45 degrees either side of its broadsides. Returns the shot's slot, -1 when the game is paused, no
// slot is free or the target is out of the arc.
int FireMapShot(int height, int fromX, int fromY, int toX, int toY, int arcHeading, int flags, int city, bool sound);
// Once a frame: flies the shots, tests them against the first four ships of the player's fleet (damage by difficulty)
// and plays where they come down: a splash, dust on land, an impact on a hit or near a town.
void UpdateMapShots();

#endif
