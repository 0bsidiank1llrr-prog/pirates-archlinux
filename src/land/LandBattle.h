// The land battle's shared state: the two sides' units, the terrain grid under them and the unit types. Every
// land/ unit uses these.
#ifndef LAND_LANDBATTLE_H
#define LAND_LANDBATTLE_H

#include <windows.h>
#include <mmsystem.h>

#include "game/GameGlobals.h"
#include "game/GameTypes.h"

class LandscapeManager;
class SceneModel;

enum {
    LAND_SIDE_PARTY = 0,         // the player's party
    LAND_SIDE_DEFENDERS = 1,
    LAND_SIDE_COUNT = 2,
    LAND_ANY_SIDE = -1,          // FindLandUnitAt / GetNearestLandUnitDistance: either side
    LAND_UNITS_PER_SIDE = 16,
    LAND_NO_UNIT = -1,           // an index in a side: none
    LAND_UNIT_ID_PER_SIDE = 256, // FindLandUnitAt with LAND_ANY_SIDE answers side * this + index
    LAND_FIGURES_PER_UNIT = 12,  // figure 0 leads; the others keep formation around it
    LAND_GRID_SIZE = 16,         // cells per side of the battlefield
    LAND_CELL_SIZE = 1000,       // world units per cell
    LAND_GATE_GRID_X = 13,       // the cell the player's party has to reach
    LAND_GATE_GRID_Y = 9,
    LAND_PANIC_STEP = 25,        // a unit's panic in steps: angry, wavering, panicked, routed
    LAND_ROUTED = 4 * LAND_PANIC_STEP,  // panic at which a unit breaks
    LAND_STEPS_DONE = -99,       // LandUnit::stepCounter of a unit that has finished its turn
    LAND_FAR = 0x7fff,           // LandUnit::targetDistance before a target is found
    // A unit fires at an enemy up to its range in cells and this much further.
    LAND_FIRE_RANGE_SLACK = LAND_CELL_SIZE * 2 / 3,
};

// A direction (eDirection) in OrderLandUnit and the path search; OrderLandUnit takes LAND_ORDER_FIRE for a volley.
enum {
    LAND_NO_DIRECTION = -1,
    LAND_ORDER_FIRE = -1,
};

// g_landTerrain cells.
enum eLandTerrain {
    LT_Open = 0,
    LT_Forest = 1,
    LT_Blocked = 2,      // a unit cannot move into it
    LT_BlockedBare = 5,  // blocked with no scenery on it (the town, the sea); LT_Blocked once the scenery is placed
};

// LandUnit::type, the row of g_landUnitTypes; the model names (g_landUnitModels) give the most.
enum {
    LUT_None = -1,          // an empty slot
    LUT_Swordsmen = 0,     // the party's, "land_battle_crew_1..3"; melee only
    LUT_Gunmen = 1,         // the party's, "land_battle_crew_4/6/7"
    LUT_Soldiers = 2,       // "musk_s"
    LUT_Cavalry = 3,        // "cav_s"; two thirds of the figures, wider formation, weak in forest
    LUT_Artillery = 4,      // "art_s"
    LUT_NativeArchers = 5,  // "indian_archer"; forest does not stop them
    LUT_Unused = 6,         // no unit gets it and no model is loaded for it; the battle's end skips it
    LUT_NativeScouts = 7,  // "indian_scout"; forest does not stop them
    LUT_Officers = 8,       // "land_battle_cpt_grd_s"
    LUT_Captain = 9,        // the first unit of the player's party, once the troops are placed
    LUT_COUNT = 10,
    LAND_MODEL_VARIANTS = 5,  // g_landUnitModels per type
};

// LandUnit::flags.
enum eLandUnitFlags {
    LUF_Visible = 0x2,          // the other side sees it this turn
    LUF_StayVisible = 0x4,      // seen since the turn began: keeps LUF_Visible over the turn change
    LUF_UnderFire = 0x8,        // hit by the current engagement
    LUF_Firing = 0x10,
    LUF_Charging = 0x20,
    LUF_Engaged = 0x40,         // in melee with the unit in front of it
    LUF_Holding = 0x80,         // held its ground (Space): sees everything within one and a half cells, not half
    LUF_ReachedGate = 0x100,
    LUF_Ambushed = 0x200,       // charged while it could not see the attacker
    LUF_Resolved = 0x400,       // the current engagement's outcome is decided, waiting to be shown
    LUF_Moving = 0x800,
    LUF_Done = 0x1000,          // has acted this turn
    LUF_FigureFired = 0x10000,  // shifted left by the figure: that figure has fired this volley
};

// LandUnit::figureAnim: the one-character animation codes of the crew models. The drawing picks some variants itself.
enum eLandFigureAnim {
    LFA_Walk = 'd',
    LFA_Run = 'e',                // drawn for a walking unit that is routed or in melee, and for cavalry
    LFA_Stand = 'n',
    LFA_Idle = 'o',
    LFA_Fight = 'p',  // to 's': four melee variants
    LFA_Shoot = 't',
    LFA_Stagger = 'v',
    LFA_Die = 'w',
    LFA_WalkInForest = LFA_Walk + 100,   // drawn for LFA_Walk / LFA_Stand on a forest cell (not cavalry, artillery)
    LFA_StandInForest = LFA_Stand + 100,
};

// One unit of a land battle. Positions are world units, LAND_CELL_SIZE to a cell; headings are binary angles.
struct LandUnit {
    short type;                                // the row of g_landUnitTypes; LUT_None for an empty slot
    short figures;                             // strength, in figures of g_landMenPerFigure men
    short panic;                               // LAND_PANIC_STEP angry, twice that wavering, ...
    short pendingPanic;                        // the panic the current engagement leaves when it is shown
    short shownFigures;                        // of a defender: drawn while hidden, fading 12 to 0 and back
    short target;                              // index in the other side, LAND_NO_UNIT for none
    short targetDistance;
    short liveFigures;                         // figures still standing, counted every frame
    short gridX;
    short gridY;
    short aiGoalX;
    short aiGoalY;
    short facing;                              // direction 0..7 (g_dirToXOffset)
    short stepCounter;                         // goes down by one per step; LAND_STEPS_DONE when the unit is done
    short movesLeft;
    short savedMoves;                          // the moves a unit had left when it opened fire
    unsigned int flags;                        // eLandUnitFlags
    int heading;
    int x;                                     // the centre of its cell
    int y;
    int height;                                // of the ground under it
    int destX;                                 // where figure 0 is walking to; 0 for nowhere
    int destY;
    int lastSeenX;                             // where the other side last saw it
    int lastSeenY;
    int figureFadeOut[LAND_FIGURES_PER_UNIT];  // frames since the figure fell; drawn fading out, gone at 40
    int figureX[LAND_FIGURES_PER_UNIT];        // 0 for a figure that is no longer there
    int figureY[LAND_FIGURES_PER_UNIT];
    int figureHeading[LAND_FIGURES_PER_UNIT];
    short figureAnim[LAND_FIGURES_PER_UNIT];   // eLandFigureAnim
    short figureAnimTime[LAND_FIGURES_PER_UNIT];
    short figureReload[LAND_FIGURES_PER_UNIT];
};

typedef char _check_size_LandUnit[sizeof(LandUnit) == 0x14c ? 1 : -1];

// A row of g_landUnitTypes.
struct LandUnitType {
    char moves;      // cells a turn
    char melee;      // attack and defence strength
    char unused2;    // 1 to 3 in the table; nothing reads it
    char firepower;
    char range;      // in cells; 0 for a unit that cannot shoot
    char reload;     // in units of 500 ms of a figure's firing cycle
    char modelSize;  // the figures are drawn at modelSize * 50 percent
};

// Where a figure stands relative to its unit's centre, in steps that shrink as the formation widens (cavalry).
struct LandFormationSlot {
    int across;  // to the unit's right (heading + a quarter turn)
    int ahead;
};

extern LandUnit g_landUnits[LAND_SIDE_COUNT][LAND_UNITS_PER_SIDE];
extern char g_landTerrain[LAND_GRID_SIZE][LAND_GRID_SIZE];        // eLandTerrain by [gridX][gridY]
extern LandUnitType g_landUnitTypes[];
extern LandFormationSlot g_landFormation[2][LAND_FIGURES_PER_UNIT]; // [1] the player's party, [0] the defenders
extern SceneModel* g_landUnitModels[LUT_COUNT][LAND_MODEL_VARIANTS];  // by type; the captain's are five
extern int g_landMenPerFigure;
extern int g_landTownX;                                            // the town's cell on the grid
extern int g_landTownY;
extern bool g_landNativeVillage;                                   // the battle is at the native village
extern char g_landShowGrid;                                        // the grid is drawn (difficulty 0)
extern int g_landPlayerSide;                                       // the side the player's orders go to
extern int g_landOriginX;                                          // world x of grid column 0
extern int g_landOriginY;
extern int g_landGridOriginX;
extern int g_landGridOriginY;
extern int g_landGateX;                                            // where the party marches once it won
extern int g_landGateY;
extern int g_landCameraX;                                          // world; follows g_cameraAimX at first
extern int g_landCameraY;
extern int g_landCameraDistance;
extern int g_landNextUnit;                                         // where the cycle through the units goes on
extern int g_landNewTurn;                                          // set for the first update of a turn
extern int g_landFireTargetIndex;
extern int g_landFireTargets[];                                    // the player's choice of target to fire at
extern int g_landTimeStep;                                         // game time of this frame
extern int g_landMessageTimer;                                     // frames left; LAND_NO_MESSAGE for none
extern char g_landMessage[];
extern int g_landSelectedUnit;                                     // LAND_NO_UNIT for none
extern int g_landActiveSide;                                       // whose turn it is
extern int g_landCombatActive;
extern int g_landCombatResolveTime;                                // GetElapsedTimeMs() at which a fight ends
extern int g_landBattleOutcome;                                    // sign the winner, size frames since
extern unsigned int g_landHintsShown;
extern int g_landPlacingTroops;                                    // set while the troop placement screen is up
extern bool g_landReachedGate;
extern bool g_landEnemySighted;
extern int g_landFrame;                                            // frames since the battle began, less paused ones
extern int g_landCity;                                             // the city the battle is at
extern bool g_landCameraMayRecentre;                               // cleared while the mouse scrolls at a screen edge
extern int g_landCameraSpeed;                                      // towards g_cameraAimX / Y, world units a frame
extern int g_landHintHold;                                         // a hint waits while it is not 0; nothing sets it
extern int g_landCameraZoomRate;                                   // change of g_landCameraDistance a frame
extern int g_landFireTargetCount;                                  // entries of g_landFireTargets
#ifdef PIRATES_MODERN
// The battle runs on the frame's time (core/FrameTime.h). Its per-frame logic counts ticks of the original's frame,
// which its loop waited out.
enum {
    LAND_TICK_MS = 30,
};
extern double g_landTicks;      // g_landFrame with its fraction
extern int g_landFrameTicks;    // the whole ticks this frame, for the counters kept in ticks (the fraction carried)
#endif

enum {
    LAND_HINT_GOAL_INDEX = 15,                  // ShowLandUnitHint's goal hint, after the unit types
    LAND_HINT_GOAL = 1 << LAND_HINT_GOAL_INDEX,  // g_landHintsShown: "Your goal is to defeat the enemy..."
    LAND_MESSAGE_LINE_LENGTH = 40,              // g_landMessage is word-wrapped to this
    LAND_HINT_FRAMES = 150,                     // a hint stays up this long
    LAND_NO_MESSAGE = -1,                       // g_landMessageTimer
};
// g_landHintsShown once a shot is fired: no more hints.
const unsigned int LAND_ALL_HINTS = 0xffffffff;
// Targeting (LandBattleCombat and the scene's AI): an enemy in forest counts this much further for a melee unit
// of s_landStrongMelee or more; one only last seen counts as further, and is forgotten nearer than the forget range.
const int s_landForestPenalty = 3 * LAND_CELL_SIZE;
const int s_landLastSeenPenalty = 2 * LAND_CELL_SIZE;
const int s_landLastSeenForget = 3 * LAND_CELL_SIZE;
const int s_landStrongMelee = 5;  // LandUnitType::melee from which forest is shunned

#endif
