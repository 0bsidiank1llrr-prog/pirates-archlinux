#ifndef SNEAK_SNEAKSTATE_H
#define SNEAK_SNEAKSTATE_H

#ifdef PIRATES_MODERN
#include <math.h>
#endif

// The state of the town sneaking game, shared by its files: the map of the town, the people on it (the player and
// the guards, and the townspeople), their animations, the alert. Positions are in SNEAK_CELL_SIZE units to a map
// cell; a position's cell is SneakCell(position). Maps are indexed [x][y].

class SceneModel;
class Sound3D;

enum {
    SNEAK_CELL_SIZE = 1000,            // position units in a cell
    SNEAK_MAP_SIZE = 48,               // cells on a side
    SNEAK_ACTOR_COUNT = 32,
    SNEAK_PLAYER = 0,                  // g_sneakActors[0]; the guards follow
    SNEAK_ALARM_GUARD = 8,             // placed at the mansion's door once an alert is raised
    SNEAK_TOWNSPERSON_COUNT = 128,
    SNEAK_TOWNSPERSON_TYPES = 8,
};

#ifdef PIRATES_MODERN
// The modern build runs the sneak on the frame's time (core/FrameTime.h). The original updated once a frame, a frame
// being a little over 30 ms (SneakAroundTown waits until more than 30 ms have passed, sleeping 2 ms at a time); the
// per-update steps are scaled to the frame from this.
static const double SNEAK_TICK_MS = 31.0;

// The whole units of a per-update step over a frame of `ticks` updates; the fraction is carried to the next frame.
inline int SneakStepsOverFrame(double perTick, double ticks, double& carry)
{
    double steps = perTick * ticks + carry;
    double whole = floor(steps);
    carry = steps - whole;
    return (int)whole;
}
#endif

// g_sneakMap.
enum eSneakCell {
    SNEAK_CELL_OUTSIDE = 0,            // beyond the town wall: the exits
    SNEAK_CELL_STREET = 1,
    SNEAK_CELL_BUILDING = 4,
};

// g_sneakPatrolCost: guards walk on to the neighbouring street cell of least cost.
enum {
    SNEAK_COST_CLIMBABLE = 1,          // on a building cell: a wall the player can climb
    SNEAK_COST_HIDING_PLACE = 99999,   // guards keep out; the player hides there
};

// g_sneakAlert counts down to the end of an alert; this is set when the guards have caught the player.
enum { SNEAK_ALERT_CAUGHT = 99999 };

// SneakActor::flags of the player.
enum eSneakPlayerFlags {
    SPF_MOVING = 0x2,
    SPF_RUNNING = 0x4,
    SPF_KNOCKING_OUT = 0x10,           // knocking a guard out
    SPF_CLIMBING = 0x40,
    SPF_HIDING = 0x100,
    SPF_BACKWARDS = 0x200,
};

// SneakActor::flags of a guard.
enum eSneakGuardFlags {
    SGF_TURN_CHOSEN = 0x1,             // has chosen where to go from the cell it is in
    SGF_KNOCKED_OUT = 0x20,
    SGF_SUSPICIOUS = 0x80,
    SGF_COMING_TO = 0x100,             // getting up after being knocked out
    SGF_ARRESTING = 0x400,             // has caught the player
};

// The player or a guard.
struct SneakActor {
    int active;
    int x;
    int y;
    int cellX;                         // where a guard was placed
    int cellY;
    int homeX;                         // a guard's position when it last set off or stopped to look about
    int homeY;
    int heading;                       // the player's heading; a guard's eDirection
    int turnRate;                      // the player's, added to the heading each update
    int alertTime;                     // a guard's: updates, counting down from when it saw the player
    int targetDirection;               // eDirection
    unsigned int flags;                // eSneakPlayerFlags or eSneakGuardFlags
    int animation;
#ifdef PIRATES_MODERN
    double animationTime;              // ms, exact (whole ms held the pose above 1000 frames a second)
#else
    int animationTime;                 // ms
#endif
    int waitTime;                      // updates
    int guardHeading;                  // a guard's heading as it turns toward targetDirection
    int guardTurnRate;
};
// The original's layout; the modern build's animation time is a double (a sneak is never saved).
#ifndef PIRATES_MODERN
typedef char _check_size_SneakActor[sizeof(SneakActor) == 0x44 ? 1 : -1];
#endif

// SneakTownsperson::animation.
enum eTownspersonAnimation {
    TPA_STAND = 0,
    TPA_CHAT = 2,
    TPA_WALK = 4,
};

// SneakTownsperson::flags.
enum { STF_JUST_PARTED = 0x8 };       // left a partner in this cell; does not pair up again until the next

// SneakTownsperson::partner.
enum { SNEAK_NO_PARTNER = -1 };

// A townsperson walking the streets; two that meet face to face stop and talk.
struct SneakTownsperson {
    int type;                          // index into g_sneakTownspersonModels; 0: none
    int x;
    int y;
    unsigned char reserved0c[0x1c - 0x0c];  // no instruction addresses it
    int direction;                    // eDirection
    int unused20;
    unsigned int flags;
    int partner;                       // the townsperson this one talks to, or SNEAK_NO_PARTNER
    int unused2c;
    int animation;                     // eTownspersonAnimation
#ifdef PIRATES_MODERN
    double animationTime;              // ms, exact (whole ms held the pose above 1000 frames a second)
#else
    int animationTime;                 // ms
#endif
};
// The original's layout; the modern build's animation time is a double (a sneak is never saved).
#ifndef PIRATES_MODERN
typedef char _check_size_SneakTownsperson[sizeof(SneakTownsperson) == 0x38 ? 1 : -1];
#endif

// The player's animations that are the same for both player models.
enum eSneakPlayerAnimation {
    SPA_IDLE_START = 3,
    SPA_IDLE_END = 4,
    SPA_CLIMB = 20,
    SPA_IDLE = 21,
    // Set on the stalking player in place of the walk or the run once the stalk animation has played out.
    SPA_STALK_WALK = 26,
    SPA_STALK_RUN = 28,
};

// g_sneakHints: the hints the player no longer needs, set by doing what they say.
enum eSneakHint {
    SH_CLIMB = 0x1,
    SH_HIDE = 0x2,
    SH_KNOCK_OUT = 0x4,
    SH_RUN = 0x8,
};

// g_sneakTownModels: the buildings and things of the town, ts_<nation letter>_<name>.nif, the poor town's houses
// run down; the B houses are the A ones' index + SNEAK_HOUSE_VARIANT_B.
enum eSneakTownModel {
    STM_DECORATION = 0,                // obj_2
    STM_BLOCK = 1,
    STM_TALL_HOUSE = 2,                // two storeys
    STM_HOUSE = 3,
    STM_WALL = 4,
    STM_GROUND = 5,                    // a texture
    STM_PROPS = 6,                     // obj_1
    STM_HIDING_PLACE = 7,              // the hay bales
    STM_PALM = 8,
    STM_MANSION = 9,                   // the Governor's, or the jail the player escapes from
    STM_TAVERN = 10,
    STM_TALL_HOUSE_B = 12,
    STM_HOUSE_B = 13,
    SNEAK_TOWN_MODEL_COUNT = 14,
    SNEAK_HOUSE_VARIANT_B = STM_TALL_HOUSE_B - STM_TALL_HOUSE,
};

// The crewmen waiting at the exit marker.
enum { SNEAK_EXIT_CREW_COUNT = 3 };

__forceinline int SneakCell(int position)
{
    return (position + SNEAK_CELL_SIZE / 2) / SNEAK_CELL_SIZE;
}

// The eDirection nearest to a heading.
__forceinline int DirectionOfHeading(int heading)
{
    return (((heading >> 28) + 1) >> 1) & 7;
}

__forceinline bool IsInSneakMap(int x, int y)
{
    return x >= 0 && x < SNEAK_MAP_SIZE && y >= 0 && y < SNEAK_MAP_SIZE;
}

extern SneakActor g_sneakActors[SNEAK_ACTOR_COUNT];
extern SneakTownsperson g_sneakTownspeople[SNEAK_TOWNSPERSON_COUNT];
extern char g_sneakMap[SNEAK_MAP_SIZE][SNEAK_MAP_SIZE];             // eSneakCell
extern int g_sneakPatrolCost[SNEAK_MAP_SIZE][SNEAK_MAP_SIZE];       // also the search distances while on alert
extern char g_sneakReached[SNEAK_MAP_SIZE][SNEAK_MAP_SIZE];         // FloodSneakMap's marks
// Bit 0 where a townsperson stands (rebuilt each update). With g_sneakVariant clear the sneak loop keeps a torch
// flicker here instead.
extern char g_sneakCrowd[SNEAK_MAP_SIZE][SNEAK_MAP_SIZE];

// A cell of the map where the player, a guard or a neighbour of a cell may be past its edge. Past the edge is outside
// the wall: the exits along the bottom edge are there (row -1).
__forceinline char SneakMapAt(int x, int y)
{
#ifdef PIRATES_BUGFIX
    // The original reads whatever lies before or after the array there, or a cell of the next or previous column.
    if (!IsInSneakMap(x, y)) {
        return SNEAK_CELL_OUTSIDE;
    }
#endif
    return g_sneakMap[x][y];
}

extern SceneModel* g_sneakTownspersonModels[SNEAK_TOWNSPERSON_TYPES];
extern SceneModel* g_sneakGuardModels[SNEAK_ACTOR_COUNT];           // [0] is the one loaded; the rest are copies
extern SceneModel* g_sneakPlayerModel;
extern SceneModel* g_sneakTownModels[SNEAK_TOWN_MODEL_COUNT];
extern SceneModel* g_sneakCourtyardModel;
extern SceneModel* g_sneakChurchModel;
extern SceneModel* g_sneakDockModel;
extern SceneModel* g_sneakSignModel;
extern SceneModel* g_sneakExitCrewModels[SNEAK_EXIT_CREW_COUNT];
extern SceneModel* g_sneakLightRig;
extern SceneModel* g_sneakGroundModel;
extern SceneModel* g_sneakColumnFireModel;

// Animation ids. SneakAroundTown sets most of them for the models it loads (two sets, by g_sneakVariant).
extern int g_sneakAnimPlayerCaughtLoop;
extern int g_sneakAnimPlayerCaught;
extern int g_sneakAnimGuardArrest;                                  // and the one after it
extern int g_sneakAnimGuardKnockedOut;                              // one the guard model does not have
extern int g_sneakAnimGuardRun;
extern int g_sneakAnimGuardSpot;
extern int g_sneakAnimGuardTurnLeftAlert;
extern int g_sneakAnimGuardTurnRightAlert;
extern int g_sneakAnimGuardTurnLeft;
extern int g_sneakAnimGuardTurnRight;
extern int g_sneakAnimGuardLookAlert;
extern int g_sneakAnimGuardLook;
extern int g_sneakAnimGuardComeTo;                                  // one the guard model does not have
extern int g_sneakAnimPlayerStalk;
extern int g_sneakAnimPlayerKnockOut;
extern int g_sneakAnimPlayerBack;
extern int g_sneakAnimPlayerWalk;
extern int g_sneakAnimPlayerTurnLeft;
extern int g_sneakAnimPlayerTurnRight;
extern int g_sneakAnimPlayerStand;
extern int g_sneakAnimPlayerRun;
extern int g_sneakAnimPlayerHide;
extern int g_sneakAnimPlayerUnhide;
extern int g_sneakAnimGuardWalk;

// The player's idle animation: start, loop and end lengths (ms), and the time into it (negative: not idle yet).
extern int g_sneakIdleEndLength;
extern int g_sneakIdleLoopLength;
extern int g_sneakIdleStartLength;
#ifdef PIRATES_MODERN
extern double g_sneakIdleTime;  // exact (whole ms held the pose above 1000 frames a second)
#else
extern int g_sneakIdleTime;
#endif

extern int g_sneakNearestGuardDistance;                             // this update's, so far
extern int g_sneakLastNearestGuardDistance;
extern int g_sneakPlayerCellY;
extern int g_sneakPlayerCellX;
extern int g_sneakAlert;
extern int g_sneakSpottedTime;                                      // counts down from a guard seeing the player
extern int g_sneakFloodLimit;                                       // FloodSneakMap's; -1: no distances
extern int g_sneakCaughtTime;                                       // updates since the guards caught the player
extern int g_sneakFrame;

// The nearest exit (a cell outside the wall) and the marker that shows it, faded out and in when it moves.
enum { SNEAK_NO_EXIT = -1 };                                        // g_sneakExitX / g_sneakShownExitX: not found yet
extern int g_sneakExitX;
extern int g_sneakExitY;
extern int g_sneakShownExitX;
extern int g_sneakShownExitY;
extern int g_sneakExitMarkerX;
extern int g_sneakExitMarkerY;
extern int g_sneakExitMarkerFade;                                   // 0 to 100
extern int g_sneakExitMarkerFadeStep;

extern int g_sneakMansionCellX;                                     // the cell at the Governor's door
extern int g_sneakMansionCellY;
extern int g_sneakTavernCellX;
extern int g_sneakTavernCellY;

// Where the player hides: the cell and the heading out of it.
extern int g_sneakHideCellX;
extern int g_sneakHideCellY;
extern int g_sneakHideHeading;

extern int g_sneakCameraDistance;
#ifdef PIRATES_MODERN
extern double g_sneakCameraDistanceRate;                            // StepTurnRateFrame's, per update
#else
extern int g_sneakCameraDistanceRate;                               // StepTurnRate's, toward the distance wanted
#endif
extern int g_sneakCameraHeading;
extern int g_sneakCameraYaw;                                        // added to the camera's heading
extern int g_sneakCameraHeadingRate;                                // StepTurnRate's; worked out and not applied
// StepTurnRate's for the point the camera looks at (g_cameraTargetX / Y), moving toward the one DrawSneakTown is given.
#ifdef PIRATES_MODERN
extern double g_sneakCameraTargetRateX;
extern double g_sneakCameraTargetRateY;
#else
extern int g_sneakCameraTargetRateX;
extern int g_sneakCameraTargetRateY;
#endif
extern int g_sneakStalking;                                         // the player creeps up behind a guard
// How far the stalk animation has played (ms): it counts up while stalking, then back down to 0 (negative).
extern int g_sneakStalkSwing;
extern int g_sneakUnused;                                           // cleared by GenerateSneakMap; never read
extern int g_sneakAlertMusic;                                       // eSneakMusic (audio/AudioControl.h)
extern int g_sneakMusicPlaying;                                     // the eSneakMusic whose music is playing

// The handles of the looping sounds SneakAroundTown starts: the town, or the town when escaping from prison, and
// the tavern.
extern Sound3D* g_sneakMansionSound;
extern Sound3D* g_sneakJailSound;
extern Sound3D* g_sneakTavernSound;
// The crewmen's sound at the exit marker: started by DrawSneakTown while the flag is set (the audio's reset sets it),
// otherwise moved with them.
extern Sound3D* g_sneakCrewSound;
extern bool g_sneakCrewSoundPending;

// The size (percent) DrawSneakTown draws at: the people at 1100 (1000 in the close camera), the town at 1200.
extern int g_sneakModelSize;

#endif
