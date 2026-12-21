#ifndef AUDIO_SCENESOUNDS_H
#define AUDIO_SCENESOUNDS_H

// The game-side sounds of the ship battle, the duel and the dance: what each scene starts, updates each frame and
// stops, above the audio manager (audio/AudioManager.h) and the checked calls (audio/GameAudio.h). Positions of 3D
// sounds are scene positions.

#include "battle/ShipBattleCore.h"
#include "game/GameTypes.h"

class SceneModel;
class Sound2D;
class Sound3D;
class SoundGroup;
template <class T> class NiPointer;

// The ship battle.

// Hits on one side's hulls within 3 s of the first: three make that side's crew react.
struct HullHitCount {
    float start;     // seconds (scaled clock) of the first hit; -1 for none
    float cooldown;  // only the first record's is used: seconds until the crew reacts again, -1 when it may
    int count;
};

extern float g_battleSoundTime;                     // the scaled clock at the last frame's sounds
extern HullHitCount g_hullHitCounts[BATTLE_SIDES];
extern char g_unusedBattleSoundFlagB8;              // only cleared, when the battle starts
extern char g_unusedBattleSoundFlagB9;              // only cleared, when the battle starts
extern int g_crewCheerTimeMs;                       // GetElapsedTimeMs of the hits; -1 for none
extern Sound2D* g_unusedBattleSound2D;              // only forgotten, stopped and released
extern Sound3D* g_crewReactionSound;                // S3D_ShipBattle_CrewUpset / CrewCheer at the player's hull
extern Sound3D* g_windAgainstSound;                 // S3D_ShipBattle_WindAgainst while g_bSailsLuffing
extern Sound3D* g_battleWakeSound;                  // S3D_ShipBattle_Wake, pitched by the player's speed
extern Sound3D* g_helmSound;                        // S3D_ShipBattle_Creak
extern Sound3D* g_unusedBattleSound3D;              // only forgotten and released
extern Sound3D* g_battleFireSounds[BATTLE_SIDES][BATTLE_MODEL_SLOTS];  // S3D_ShipBattle_Fire, a burning hull

void StartShipBattleSounds();
void StopShipBattleSounds();
// The listener, the debris' and the cannonballs' sounds, the wake by the player's speed (-1 leaves it alone) and the
// crew's delayed cheer, each frame of the battle.
void UpdateShipBattleSounds(int speed, SceneModel* playerHull);
// A hit on the hull of battle ship (side, slot): its fire once the hull damage has crossed 25, and the crew's
// reaction to the third hit on a side within 3 s.
void PlayHullHitSounds(SceneModel* hitHull, SceneModel* playerHull, int side, int slot);
void UpdateHullHitCounts();
// The helm's creak for battle ship (side, slot) as the helm leaves amidships or crosses it.
void PlayHelmSound(int side, int slot, int oldHelm, int newHelm);
// The whistle of a cannonball in flight by shot type, on its sound record.
void PlayCannonBallSound(int shotType, CannonBallSound* sound, NiPointer<SceneModel> ball);
// The broadside's report by the guns loaded, bronze cannon and fine powder.
void PlayBroadsideSound(BattleShip* ship);
// The variant of a ship's 2D sounds (the wreck, the sinking) by its hull kind.
int GetShipSoundVariant(int shipType);

// The duel.

enum eDuelMusicPhase {
    DMP_Start = 1,  // the introduction
    DMP_Won = 3,
    DMP_Lost = 4,
};

extern int g_duelMusicScript;          // the duel music UpdateDuelMusic last asked for
extern bool g_bDuelEndMusicPrepared;   // the ending's music is prepared; StopDuelSounds leaves the music
extern int g_duelSoundStage;           // g_duelLocation (eDuelStage) as the duel started
extern int g_duelFireSoundCount;
extern SoundGroup* g_duelAmbience;
extern int g_duelMusicPhase;           // eDuelMusicPhase
extern Sound2D* g_unusedDuelSound;     // only forgotten and released
extern Sound3D** g_duelFireSounds;     // one per fire on the deck stages (new[])

void StartDuelSounds(int intro, int location, int nation, bool uberVillain);
void StopDuelSounds(int location);
// The music of a phase of the duel: the introduction's by intro (DMP_Start), the ending's by its first animation and
// its kind.
void PlayDuelPhaseMusic(int intro, int phase, int firstAnim, int ending);
// Each frame: the duel music once the introduction's has ended, the music by how the fight goes, the listener at
// the camera.
void UpdateDuelSounds();
// The sound at the model; nothing for NULL.
void PlayDuelSound(int script, NiPointer<SceneModel> model);
void StartDuelAmbience();
// The fires at the deck stage's "dummy_fx_fire_floor_NN" nodes, the stage placed at (x, y, z) turned by heading
// (degrees).
void StartDuelFireSounds(SceneModel* stage, int heading, int x, int y, int z);
void StopDuelFireSounds();
void PickDuelMusicVariant();
void UpdateDuelMusic();
// The fountain at the garden stage's "dummy_audio_01", the stage placed at (x, y, z) turned by heading (degrees).
void PlayDuelFountainSound(SceneModel* stage, int heading, int x, int y, int z);

// The dance.

extern Sound2D* g_unusedDanceSound44;  // only forgotten and released
extern Sound2D* g_daughterVoice;
extern Sound2D* g_unusedDanceSound50;  // only forgotten and released

void StartDanceSounds();
void StopDanceSounds();
// The daughter's sigh at a missed step from score 5 up, one of three at random, as beauty sets it.
void PlayDaughterMissSound(int score, int beauty);

#endif
