// The land battle's scene and its orders: setting the battlefield up (terrain, scenery, models, both sides' troops)
// and taking it down, a unit's step / charge / volley, the defenders' choice of what to do, and the hand-over from
// one unit to the next.
#ifndef LAND_LANDBATTLESCENE_H
#define LAND_LANDBATTLESCENE_H

#include <windows.h>

#include "land/LandBattle.h"
#include "render/SceneModel.h"

enum {
    LAND_TREE_VARIANTS = 10,     // "lb_tree_01.nif".."lb_tree_10.nif"
    LAND_TREE_FADE_STEPS = 26,   // copies of each tree, at opacity 0, 4, .. 100
    LAND_SCENERY_COUNT = 512,    // the trees and rocks on the forest and blocked cells
    LAND_NATIVE_VILLAGE = 44,    // the "city" SetUpLandBattle takes for a battle at the native village
};

// The scene's models. The unit types' are g_landUnitModels (land/LandBattle.h).
extern SceneModelPtr g_landFigureModels[LAND_SIDE_COUNT][LAND_UNITS_PER_SIDE][LAND_FIGURES_PER_UNIT];
extern SceneModel* g_landTreeModels[LAND_TREE_VARIANTS][LAND_TREE_FADE_STEPS];
extern SceneModel* g_landRockModels[2];
extern SceneModel* g_landTownModel;              // by the city's nation
extern SceneModel* g_landPirateFlagModel;
extern SceneModel* g_landSpanishFlagModel;
extern SceneModel* g_landTownFlagModel;
extern SceneModel* g_landProjectedModel;         // "Projected.nif": textures laid on the ground

// The scenery: one entry per forest or blocked cell, x 0 past the last.
extern int g_landSceneryX[LAND_SCENERY_COUNT];           // world
extern int g_landSceneryY[LAND_SCENERY_COUNT];
extern int g_landSceneryZ[LAND_SCENERY_COUNT];           // the ground height; 0 until it is looked up
extern int g_landSceneryKind[LAND_SCENERY_COUNT];        // eLandTerrain: LT_Forest a tree, LT_Blocked rocks
extern unsigned short g_landSceneryVariant[LAND_SCENERY_COUNT];  // the tree, 0..LAND_TREE_VARIANTS - 1
extern short g_landCellHeight[LAND_GRID_SIZE][LAND_GRID_SIZE];  // the ground at each cell's corner
extern unsigned int g_landSavedGameFlags;                // g_gameFlags before the battle
extern bool g_landWaterWasShown;                         // the sea was shown before the battle

// Moves the unit one cell in the direction (0..7), or charges the enemy standing there; direction -1 opens fire.
// With Ctrl held a player's unit only turns to face the direction.
void OrderLandUnit(int side, int index, int direction);
// A computer unit's move: picks its target among the enemies it sees (else the ones it saw last) and fires, charges
// or walks towards it.
void RunLandUnitAI(int side, int index);
// Takes the move and attack squares off every cell.
void ClearLandMoveSquares();
// Hands the active side's turn on to its next unit that can still act, or the turn to the other side; force also
// leaves a player's unit that still has moves.
void SelectNextLandUnit(bool force);
// The arrow under the selected unit that shows where the left stick points, when the cell there is free.
void DrawLandGamepadArrow();
// Fills g_landTerrain: random walks of forest and rocks, the town and its gate at the right edge, and the sea.
void GenerateLandTerrain();
// Sets the battle at the city up: the light, the landscape, the models, the terrain and its scenery, the player's
// party (through the placement screen) and the defenders; 44 is the native village.
void SetUpLandBattle(int city);
// Puts back what SetUpLandBattle changed: the sea, the light, the game flags and the landscape around the party.
void EndLandBattle();

#endif
