// The land battle's loop, from SetUpLandBattle to EndLandBattle: the turn hand-over, the keys and the mouse, the
// camera scrolling at the screen edges and the frame pacing. Also the path search the defenders walk by, the unit
// type hints, opening and closing the battle's scene (its sounds and music, the ground decals, the screen state),
// and the check that every open cell of the battlefield has a path to the town gate.
#ifndef LAND_LANDBATTLELOOP_H
#define LAND_LANDBATTLELOOP_H

#include "game/GameTypes.h"

// Fights the land battle at the city (LAND_NATIVE_VILLAGE: the native village) until one side breaks, the player
// gives up or the game quits. wonLost is DO_Won or 0, playerCrew the men left in the party; enemyCrew is not set.
DuelOutcome RunLandBattle(int city);
// The direction (0..7) of the first step of a path over the grid from one cell to another, around rocks and the
// defenders' units; -1 when they are the same cell or there is no path.
int GetLandPathDirection(int fromX, int fromY, int toX, int toY);
// Shows the hint about a unit type (or LAND_HINT_GOAL_INDEX, the goal) the first time, and only at difficulty 0 and
// outside the troop placement screen; always shows it when always is set.
void ShowLandUnitHint(int type, bool always);
// Starts the battle's sounds and music, makes g_pLandGround and pushes the battle's screen state; CloseLandBattleScene
// undoes it.
void OpenLandBattleScene();
void CloseLandBattleScene();
// Whether some open cell of the battlefield has no path to the town gate (LAND_GATE_GRID_X / Y). With clear set, the
// rocks between such a cell and the gate are turned into open ground or forest until it has one; true at once when
// there are no rocks left to clear.
bool CheckLandPathsToGate(bool clear);
#ifdef PIRATES_MODERN
// Sets g_landFrameTicks for this frame; once a frame, in the battle's loop and the troop placement screen's.
void StepLandFrameTicks();
#endif

#endif
