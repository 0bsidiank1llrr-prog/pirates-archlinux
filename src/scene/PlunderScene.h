#ifndef SCENE_PLUNDERSCENE_H
#define SCENE_PLUNDERSCENE_H

#include "game/GameTypes.h"
#include "scene/TownInterior.h"

// ---- The plunder scene: the crew around the loot (or the men who join, the enemy captain who surrenders, the
// division of the plunder) in front of a backdrop by the time of day, behind the boxes that report it.
// BeginPlunderScene sets it up under the wait cursor, DrawPlunderScene is the boxes' frame callback, EndPlunderScene
// takes it down.

// The scenes, by what is shown (a "rich" scene is the same with the other backdrop).
enum ePlunderScene {
    PS_SHIP = 0,              // the loot of a ship: day, sunset, night by g_timeOfDay at the caller
    PS_SHIP_SUNSET = 1,
    PS_SHIP_NIGHT = 2,
    PS_TREASURE_FLEET = 3,    // a treasure fleet's chest: day, sunset, night
    PS_TREASURE_FLEET_SUNSET = 4,
    PS_TREASURE_FLEET_NIGHT = 5,
    PS_RAMPARTS = 6,          // a town taken at its ramparts
    PS_LAND_BATTLE = 7,       // a town taken in a land battle
    PS_SPECIALIST = 8,        // a specialist joins (BeginPlunderScene's specialist)
    PS_SPECIALIST_RICH = 9,
    PS_CREW_JOINS = 10,
    PS_CREW_JOINS_RICH = 11,
    PS_DIVIDE_PLUNDER_ASK = 12,
    PS_DIVIDE_PLUNDER = 13,
    PS_SURRENDER = 14,        // an enemy captain surrenders (BeginPlunderScene's specialist: his nation)
    PS_SURRENDER_RICH = 15,
    PS_COUNT = 16,
};

// Sets the scene up; specialist is the specialist who joins (PS_SPECIALIST) or the surrendering captain's nation
// (PS_SURRENDER); bUnlit leaves the scene's lights off the backdrop.
void BeginPlunderScene(int scene, int specialist, bool bUnlit);
// One frame of the scene (the frame callback of the boxes shown over it).
void DrawPlunderScene();
void EndPlunderScene();

// The scene drawn (ePlunderScene; the rich ones fold onto their plain ones) and its models' animation.
extern int g_plunderScene;
extern int g_plunderAnimation;

#endif
