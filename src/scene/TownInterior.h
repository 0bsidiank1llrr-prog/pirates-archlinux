#ifndef SCENE_TOWNINTERIOR_H
#define SCENE_TOWNINTERIOR_H

#include <NiColor.h>

#include "core/Angles.h"
#include "game/GameTypes.h"
#include "render/Reflection.h"
#include "render/SceneModel.h"

// ---- The town's interiors: the tavern and the governor's study, with the people in them. BeginTownScene loads the
// room and the characters of the place under the wait cursor and gives the scene its camera, lights, fog and
// background; EndTownScene undoes it. town/Tavern and the governor's visit draw and animate them in between.

// The scenes' model colour, MODEL_WHITE, is render/SceneModel.h's.

// g_townSceneModelChoice: the place the scene shows.
enum TownScenePlace {
    TOWN_SCENE_TAVERN = 0,
    TOWN_SCENE_MANSION = 1,
};

// The characters of the scenes, by index into g_townSceneCharacters and g_townSceneModels (0 is none).
enum TownSceneCharacterId {
    TSC_CAMERA = 1,
    TSC_PLAYER = 2,
    TSC_BARMAID = 3,
    TSC_CREWMAN = 4,
    TSC_CAPTAIN = 5,
    TSC_FOREIGNER = 6,
    TSC_BARTENDER = 7,
    TSC_GOVERNOR = 8,
    TSC_BUTLER = 9,
    TSC_DAUGHTER = 10,
    TSC_CREWMAN2 = 11,
    TSC_CREWMAN3 = 12,
    TSC_BOX = 13,
    TSC_PROPS = 14,
    TSC_ANNOYING_CAPTAIN = 15,
    TSC_EXTRA_A = 16,
    TSC_EXTRA_B = 17,
    TSC_EXTRA_C = 18,
    TSC_EXTRA_D = 19,
    TSC_CUTLASS = 20,
    TSC_COUNT = 21,
};

// A character of the scenes (0x40 bytes).
struct TownSceneCharacter {
    char name[32];
    int animations[6];   // by step (TownSceneCue::animation, TOWN_STEP_*): the animation the walking scene plays
    unsigned int flags;  // TSCF_*; clear for every character
    unsigned int places; // bit (1 << TownScenePlace) for each place the character is in
};
extern TownSceneCharacter g_townSceneCharacters[TSC_COUNT];

enum {
    // The character's walking animation carries it forward: while it walks it is drawn where the walk started.
    TSCF_WALK_MOVES_MODEL = 0x1,
};
// The walking scene's steps, indexes into TownSceneCharacter::animations.
enum {
    TOWN_STEP_WALK = 4,
};

// What a character is doing (0x1c bytes); cleared by BeginTownScene. While an animation plays
// (PlayTownSceneAnimation) cue i is character i's and only animation and startMs are used. Otherwise the cues are
// slots: each names its character, walks it to its target (g_townSceneCueTargets) and plays its steps; slot 0 is the
// camera's (TSC_CAMERA), whose animation is its distance from the point it looks at and timeMs its height step.
struct TownSceneCue {
    int character;   // TownSceneCharacterId; 0 for an empty slot
    int x;
    int y;
    int heading;     // degrees, 0 .. 360 (the camera's -180 .. 180)
    int animation;   // an animation id, or a step: an index into the character's animations (4 walking)
#ifdef PIRATES_MODERN
    double timeMs;   // into the step, by 30 a tick, exact (whole ms held the poses above 1000 frames a second)
    double startMs;  // GetElapsedTimeMs when the animation started (exact: whole ms held the poses)
#else
    int timeMs;      // into the step, by 30 a frame
    int startMs;     // GetElapsedTimeMs when the animation started
#endif
};
extern TownSceneCue g_townSceneCues[TSC_COUNT];
// Where each slot is going next; copied into the slot when it arrives (character -1: nothing more).
extern TownSceneCue g_townSceneCueTargets[TSC_COUNT];
// The slots walk towards their targets while set.
extern int g_bTownSceneCuesWalk;

// The characters' models, by character, while the scene is up (NULL for one not in the place); the camera's is
// g_townSceneModels[TSC_CAMERA].
extern SceneModel* g_townSceneModels[TSC_COUNT];
// The city's romance with the governor's daughter (eRomanceProgress) when the scene began.
extern int g_townSceneRomance;
// The study's assets directory, set when the study is loaded.
extern char g_townSceneAssetDir[128];
// Set to 0 when the study is loaded; nothing reads it.
extern int g_unusedStudyState;
// The tavern's far plane (by nation), for DrawTownScene.
extern float g_tavernFarPlane;
// The black band DrawTownSceneCharacters draws along the bottom of the scene; released by EndTownScene.
extern SceneModelPtr g_spTownSceneLetterbox;
// The reflection in the study's floor.
extern Reflection g_studyFloorReflection;

enum {
    STUDY_REFLECTION_MIN_PIXEL_SHADER = 10,  // the reflection needs pixel shaders above 1.0 (major * 10 + minor)
};
// The governor's study (g_townSceneModel1): the reflecting floor ("f_st_floor_shader") shown instead of the plain
// one ("f_st_floor"'s first child) and the reflection set up on it, when the pixel shaders are above 1.0.
void SetUpStudyFloorReflection();
// The study's floor reflection for this frame (with pixel shaders above 1.0).
void DrawStudyFloorReflection();

// The governor's daughter of the city: her looks (beauty 0 plain, 1 attractive, 2 beautiful), one of two variants
// (1, 2) of her face and dress, in a pose.
enum DaughterPose {
    DAUGHTER_POSE_GOVERNOR = 0,  // in the study, with her father
    DAUGHTER_POSE_DANCE_4_4 = 1, // dancing, four beats to the bar (dance/Dance)
    DAUGHTER_POSE_DANCE_3_4 = 2, // dancing, three beats to the bar
    DAUGHTER_POSE_LOST = 3,      // rescued, at the reunion
};
SceneModel* CreateDaughterModel(int cityIndex, int variant, int beauty, int pose);

// The scene of the place in the city: loads its room and characters and sets its camera, lights, fog, background
// colour and screen id, under the wait cursor.
void BeginTownScene(int place, int cityIndex);
// The player's model again, dressed in his rank with the nation (-1: the city's nation; the city's nation when it
// is a pirate or native one: as he started), after a promotion.
void RedressTownScenePlayer(int cityIndex, int nation);
// Frees the scene's models and restores what BeginTownScene changed.
void EndTownScene();

// ---- Drawing the scene (the frame callbacks of the town's dialog boxes).

// The scene's animations by number: the hundreds are the conversation, the units its step; a character plays the
// animation's number for its own part. In the tavern, while the scene is idle (TOWN_ANIM_IDLE, the closing ones
// TOWN_ANIM_AFTER_FIRST up to TOWN_ANIM_AFTER_END) the patrons the mouse is over (g_tavernHighlightMask) play
// TOWN_ANIM_HIGHLIGHT and turn back from it when it leaves.
enum TownSceneAnimation {
    TOWN_ANIM_NONE = -1,
    TOWN_ANIM_REST = 1,                // a character with nothing to play; not drawn in the study
    TOWN_ANIM_IDLE = 5000,
    TOWN_ANIM_IDLE_PATRON = 5001,
    TOWN_ANIM_HIGHLIGHT = 5004,
    TOWN_ANIM_HIGHLIGHT_LOOP = 5005,
    TOWN_ANIM_AFTER_FIRST = 5011,
    TOWN_ANIM_RECRUITS_JOINED = 5016,  // TAVERN_RECRUITS_JOINED: the crewmen get up with the captain
    TOWN_ANIM_RECRUITS_LEFT = 5020,    // TAVERN_RECRUITS_ABSENT ("tav_inter_not_there")
    TOWN_ANIM_ANNOYING_CAPTAIN = 5031,
    TOWN_ANIM_AFTER_END = 5100,
};

// g_tavernRecruitResult: the recruits at the captain's table and what became of them.
enum eTavernRecruitResult {
    TAVERN_RECRUITS_ABSENT = -1,   // the town has too few men, or they have joined and left the table
    TAVERN_RECRUITS_WAITING = 0,
    TAVERN_RECRUITS_JOINED = 1,
    TAVERN_RECRUITS_DECLINED = 2,  // the player turned them down
};

// g_sceneEndsBoxWait: while it is set, a box with a timeout times out as soon as a character of the scene has played
// its animation out.
enum eSceneBoxWait {
    SCENE_BOX_WAIT_NONE = 0,
    SCENE_BOX_WAIT_ANIMATION = 1,  // a non-looping animation's end
    SCENE_BOX_WAIT_LOOP = 2,       // a looping animation's end too (the bartender pointing to the back room)
};

// The scene the dialog boxes draw behind them: started is an animation playing (PlayTownSceneAnimation) or text
// waiting (SetTownSceneText); the characters walking their cues otherwise. Waits for the frame's 30 ms and returns
// the scene clock (g_sceneTimeMs).
unsigned int DrawTownScene();
// One frame of the animation playing: the room, the letterbox, every character at its time; then the frame wait.
unsigned int DrawTownSceneCharacters();
// Starts the animation on every character of the scene (TOWN_ANIM_NONE: none), under the wait cursor.
void PlayTownSceneAnimation(int animation);
// The text the next dialog box shows; the walking scene switches to the dialog scene when there is one.
int SetTownSceneText(const char* text, int set);
// The tavern's lights and shadows: the model's light set, and the shadow point "shadow_<set>" of the room for every
// character.
void SetTavernLighting(int lightSet);

// The animation in effect, -1 when none is (g_townSceneAnimation is the one started last).
extern int g_townSceneActiveAnimation;
// Set by PlayTownSceneAnimation: the dialog scene is drawn.
extern int g_bTownSceneAnimating;
extern int g_townSceneAnimationStartMs;

#endif
