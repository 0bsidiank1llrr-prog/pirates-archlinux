#ifndef BATTLE_BATTLESHIPMOTION_H
#define BATTLE_BATTLESHIPMOTION_H

#ifdef PIRATES_MODERN
#include <math.h>
#endif

#include "game/GameGlobals.h"
#include "game/GameTypes.h"
#include "render/SceneModel.h"

class LandscapeManager;

enum {
    BATTLE_SIDE_SLOTS = 4,     // g_battleShips is two sides of four: side * BATTLE_SIDE_SLOTS + slot
    WAKE_LENGTH = 90,          // samples of a battle ship's wake history, newest first
    DEBRIS_COUNT = 40,
    BATTLE_EFFECT_COUNT = 20,
    SHOT_RANGE_UNIT = 100000,  // battle units per unit of g_shotRanges
    WRECK_DAMAGE = 100,        // hull damage (or sail damage) at which a battle ship is a wreck
};

// BattleShip.selectedShotType
enum eShotType {
    SHT_Round = 0,
    SHT_Chain = 1,
    SHT_Grape = 2,
};

// The ship models' animations (the event codes of <hull>.kfm and <hull>-battle.kfm).
enum eShipAnimation {
    SHA_SailTrim = 0,     // base_fs
    SHA_Dismasted = 1,
    SHA_Destruction = 2,  // the sinking
    SHA_GunsFore = 3,     // run_out_guns (guns_fore on the big hulls)
    SHA_GunsAft = 4,
    SHA_MainFlag = 9,
    SHA_AftFlag = 11,
    SHA_Rudder = 12,
    SHA_DeckCrew = 13,
};

// A debris model's animations (crewman_in_water_a.kfm; the other debris has none).
enum eDebrisAnimation {
    DBA_Flying = 0,
    DBA_FloatingOnPlank = 1,
    DBA_Swimming = 2,
};

enum eDebrisType {
    DBT_PlayerCrewman = 0,  // a crewman in the water, in pirate clothes
    DBT_EnemyCrewman = 1,   // a crewman in the water, in the enemy flagship's nation's clothes
    DBT_CannonBarrel = 2,
    DBT_CannonTruck = 3,
    DBT_Barrel = 4,
};

// Something thrown overboard by a hit: a crewman, a cannon or a barrel, flying and then in the water.
struct BattleDebris {
    int type;  // eDebrisType
    int x;     // battle coordinates; 0 while the slot is free
    int y;
    int height;       // above the water; negative while sinking, 0 afloat
    int velocity[3];  // per tick: x and y (times 10), up (gravity takes 10 a tick)
    int rotation[3];  // angles, drawn as angleZ, angleY, angleX
    int spin[3];      // added to rotation each tick in the air (the last at half rate)
    int animationTimeMs;
    int ticksInWater;  // the splash plays from the first
    Sound3D* screamSound;  // a crewman's, thrown overboard
};
typedef char _check_size_BattleDebris[sizeof(void*) != 4 || sizeof(BattleDebris) == 0x40 ? 1 : -1];

// An effect that plays where it was spawned, for 40 ticks.
struct BattleEffect {
    int x;  // 0 while the slot is free
    int y;
    int z;
    int angleX;
    int angleY;
    int angleZ;
    int age;
    int kind;
};
typedef char _check_size_BattleEffect[sizeof(BattleEffect) == 0x20 ? 1 : -1];

// The battle's HUD buttons: an id and the centre, in quarter pixels from the screen centre (y from a quarter of the
// height above it). The list ends with an id of -1.
struct BattleButton {
    short id;
    short x;
    short y;
};

enum eBattleButton {
    BB_Compass = 7,
    BB_Sails = 10,
    BB_Status = 15,
};

extern BattleDebris g_debris[DEBRIS_COUNT];
extern SceneModel* g_debrisModels[DEBRIS_COUNT];
extern int g_debrisThrownCount;
extern BattleEffect g_battleEffects[BATTLE_EFFECT_COUNT];
extern BattleButton g_battleButtons[];
extern int g_hoveredBattleButton;                         // the button id under the cursor, -1 for none
extern int g_battleButtonHoverFrames;
extern SceneModel g_battleButtonModels[28];               // , by button id
extern SceneModel g_battleCompassFrame;
extern SceneModel g_sailButtonModels[2][2];               // [full sails][not hovered]
extern SceneModel g_systemButtonModels[2];                // [hovered]
extern SceneModel g_bowFrothModel;
extern SceneModel g_sideFrothModels[SHIP_KINDS];          // by hull kind
extern float g_bowFrothScales[SHIP_KINDS];                // by hull kind
extern float g_sideFrothScales[SHIP_KINDS];               // by hull kind
extern float g_sideFrothDepths[SHIP_KINDS];               // by hull kind, below the froth (world map only)
extern SceneModel* g_wakeMaterial;                        // Wake3unique.dds, 128 x 128
extern SceneModel* g_wakeFoamMaterial;                    // Wake3unique.dds, 128 x 128
extern const char g_battleLandSurfaces[8];                // surface types 30 40 20 21 10 11, 0-terminated

// Battle coordinates (hundredths) to the scene's.
__forceinline int SceneX(int battleX)
{
    return battleX / 100 / 4 + g_battleOriginXPosMed;
}

__forceinline int SceneY(int battleY)
{
    return battleY / 100 / 4 + g_battleOriginYPosMed;
}

#ifdef PIRATES_MODERN
// The same in fractions of a scene unit, for the ships and the cameras that follow them: a ship moves less than a scene
// unit a frame at high frame rates, so in whole units it stepped on some frames and stood on others.
__forceinline float SceneXF(int battleX)
{
    return (float)(battleX / 400.0 + g_battleOriginXPosMed);
}

__forceinline float SceneYF(int battleY)
{
    return (float)(battleY / 400.0 + g_battleOriginYPosMed);
}
#endif

// How far the ship's guns carry the shot (eShotType), in SHOT_RANGE_UNITs; fine powder carries further.
__forceinline int GetShotRange(const BattleShip& ship, int shotType)
{
    return g_shotRanges[shotType + (ship.upgrades >> 6 & 1) * 4];
}

#ifdef PIRATES_MODERN
// The Challenge option's shot speed (g_shotSpeedMultiplier) as it was when the battle began: balls fired in it all fly
// alike. 1 is the original's flight. Not the original's.
extern int g_battleShotSpeed;

// The battle on the frame's time (core/FrameTime.h). Not the original's, which steps everything once a frame and waits
// out FRAME_MS (31 ms) between frames: its frame is the battle's nominal tick.
static const double BATTLE_TICK_MS = 31.0;

// This frame's length in nominal ticks (0 while paused), and the whole ticks g_battleFrame moved on by this frame: the
// per-tick processes that are rolled tick by tick (the broadside's stagger, the wind's wander, the reef checks) run
// that many times.
extern double g_battleTicks;
extern int g_battleWholeTicks;

// The fractions the frame's steps leave over on a battle ship's whole-unit fields (by battle ship index).
struct BattleShipCarry {
    double xPos;
    double yPos;
    double heading;
    double speed;
    double turnRate;
    double helmShown;
    double reloadTimeLeft;
    double sailChangeLeft;
    double hullDamage;
    double wreckTimeMs;
    double sinkTimeMs;
};
extern BattleShipCarry g_battleShipCarry[2 * BATTLE_SIDE_SLOTS];

// The same for the debris (by debris slot); BlastOverboard clears a slot's.
struct BattleDebrisCarry {
    double x;
    double y;
    double height;
    double rise;  // velocity[2]
    double rotation[3];
    double animationTimeMs;
};
extern BattleDebrisCarry g_debrisCarry[DEBRIS_COUNT];

// A whole-unit field stepped by a fractional amount: the whole part goes into the field, wrapping as the original's int
// arithmetic does (headings), and the rest is kept in carry for the next frame.
template <class T>
inline void StepWithCarry(T& value, double& carry, double step)
{
    double total = carry + step;
    double whole = floor(total);
    carry = total - whole;
    value = (T)(int)((unsigned int)(int)value + (unsigned int)(long long)whole);
}

// A whole-unit count down by a fractional amount: it drops a unit when a whole one has gone (carry is the part of the
// next unit gone), so that it reaches 0 when the time it counted is up, not up to a unit early.
template <class T>
inline void StepDownWithCarry(T& value, double& carry, double step)
{
    double total = carry + step;
    double whole = floor(total);
    carry = total - whole;
    value = (T)(int)((unsigned int)(int)value - (unsigned int)(long long)whole);
}

// A double to an int the way the original's int arithmetic wraps it (an angle from a clock times a rate).
inline int WrapToInt(double value)
{
    return (int)(unsigned int)(long long)floor(value);
}
#endif

// How far a cannonball of the type (eShotType) flies in a frame (battle units), at the original's speed.
__forceinline int GetBaseShotStep(int shotType)
{
    return g_shotSpeeds[shotType] * 4 / 8;
}

// How far a cannonball of the type flies in a frame in this battle: the original's step, times the battle's shot speed
// in the modern build.
__forceinline int GetShotStep(int shotType)
{
#ifdef PIRATES_MODERN
    return GetBaseShotStep(shotType) * g_battleShotSpeed;
#else
    return GetBaseShotStep(shotType);
#endif
}

bool IsLandAt(int x, int y);
void DrawBattleButtons();
bool DrawBowFroth(SceneModel* model, int side, int slot);
void DrawShipWake(SceneModel* model, int side, int slot, int frame);
void SpawnBattleEffect(int x, int y, int z, int angleX, int angleY, int angleZ, int kind);
// Throws debris (eDebrisType) overboard from (x, y, height) into a free slot of g_debris, if the random one is free;
// a crewman screams (only now and then with screamSometimes).
void BlastOverboard(int type, int x, int y, int height, int slow, int screamSometimes);
int GetPointOfSailSpeed(int shipHeading, int windFromHeading, eShipType shipType);

#endif
