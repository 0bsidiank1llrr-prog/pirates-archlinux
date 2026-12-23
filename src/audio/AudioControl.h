#ifndef AUDIO_AUDIOCONTROL_H
#define AUDIO_AUDIOCONTROL_H

// The game's sounds above the audio manager, by scene: the scene music, the sailing world's ambience and the
// player's ship, the sneaking game's town. The handles are the AudioManager's (filled when a sound starts);
// positions of 3D sounds are in map units (hi / 1000).

#include "game/GameTypes.h"

class SceneModel;
class Sound2D;
class Sound3D;
class SoundGroup;

// One row of the music player's cue table (AudioManager::QueueMusicCues).
struct MusicCue {
    int index;
    int soundId;  // compared with the playing track's Sound::GetSoundId (MusicPlayer::FindCue)
    bool keepPosition;  // the track starts where the track of the table it replaces is (MusicPlayer::Play)
};

// The scene music: two channels, the first streamed (PrepareMusic, StartPreparedMusic), the second a music track.
extern char g_bMusicPlaying;
extern Sound2D* g_musicSound;
extern char g_bMusic2Playing;
extern Sound2D* g_music2Sound;
extern Sound2D* g_menuMusicSound;  // S2D_Generic_MenuAmb; the sixth handle AudioManager::Init forgets

// The sailing world's sounds. The g_unused handles are only forgotten and released: nothing plays a sound on them.
extern SoundGroup* g_landAmbience;      // SCAPE_Sailing_Land, while the landing party is ashore
extern SoundGroup* g_seaAmbience;       // SCAPE_Sailing_Coast; its volume follows the surf
extern SoundGroup* g_stormAmbience;     // SCAPE_Sailing_InStorm, in the eye of a storm
extern Sound2D* g_disembarkSound;       // S2D_Sailing_Disembark (sailing/LandingParty)
extern Sound2D* g_rumbleSound;          // S2D_Sailing_RumbleAmb (sailing/SailingRender); faded out when sailing ends
extern Sound2D* g_surfSound;            // S2D_Sailing_OceanWaves at sea, S2D_Sailing_BeachWaves ashore
extern Sound2D* g_unusedSailingSound3C;
extern Sound2D* g_townAmbienceMusic;    // S2D_Sailing_TownMusic (sailing/SailingRender)
extern Sound2D* g_stormSound;           // S2D_Sailing_WindStream, near a storm
extern Sound3D* g_seagullSound;         // S3D_Sailing_SeagullSingleAmb
extern Sound3D* g_shipWakeSound;        // S3D_Sailing_ShipWake, ahead of the listener; pitched by the ship's speed
extern Sound3D* g_windInSailSound;      // S3D_Sailing_WindInSail, while g_bSailsLuffing
extern Sound3D* g_landingPartySound;    // S3D_Sailing_Walking, at the landing party
extern Sound3D* g_unusedSailingSound60;
extern Sound3D* g_rudderSound;          // S3D_Sailing_Creak / S3D_Sailing_CreakChase, as the helm is put over
extern Sound3D* g_unusedSailingSound6C;
extern int g_surfTimer;                 // ms since the surf was last measured
extern int g_landingPartySoundState;    // g_landingParty.animation[0] as last seen
extern bool g_bLandSounds;              // the landing party's sounds are on
extern bool g_bPirateHunterMusic;       // a pirate hunter is about
extern bool g_bSailsWereLuffing;        // g_bSailsLuffing as of the last frame's sounds
extern bool g_bSailsLuffing;            // the flagship heads too close to the wind (sailing), cleared ashore
extern int g_stormSoundLevel;           // g_flagshipStormLevel as last seen
extern int g_shipWakePitchRange;        // Hz: the wake's pitch rises this much from a standstill to full speed

// A landmark's sound near the ship (PlayLandmarkSound): the map cell it is at, -1 for a free slot.
struct LandmarkSound {
    Sound3D* sound;
    int x;
    int y;
};
enum { LANDMARK_SOUND_COUNT = 5 };
extern LandmarkSound g_landmarkSounds[LANDMARK_SOUND_COUNT];

// The sneaking game's town.
enum {
    SNEAK_GUARD_FLOOD_SIZE = 48,  // SNEAK_MAP_SIZE
    SNEAK_GUARD_SLOTS = 32,       // SNEAK_ACTOR_COUNT
};
// g_sneakAlertMusic and g_sneakMusicPlaying (sneak/SneakState.h): which music the sneak game wants.
enum eSneakMusic {
    SNM_Calm = 0,        // S2D_Town_Sneak_Level1_Music
    SNM_Alarm = 1,       // the alarm is raised: S2D_Town_Sneak_Level3_Music and S2D_Town_Sneak_Alarm
    SNM_GuardsNear = 2,  // AreGuardsNear: S2D_Town_Sneak_Level2_Music
};
extern Sound3D* g_unusedSneakSound;  // only forgotten, stopped and released: nothing plays a sound on it
extern int g_sneakMusicTimer;        // ms
extern int g_sneakGuardTimer;        // ms
extern SoundGroup* g_sneakAmbience;  // SCAPE_Town
// Steps along the streets from the player's cell (0xff: not reached); the guards' entries in g_sneakGuardSteps.
extern unsigned char g_sneakGuardFlood[SNEAK_GUARD_FLOOD_SIZE][SNEAK_GUARD_FLOOD_SIZE];
extern int g_sneakGuardSteps[SNEAK_GUARD_SLOTS];  // -1: out of reach; [0] is the player's slot

// Sets the scene music up: track streamed on the first channel and track2 as a music track on the second (-1 for
// none). The music waits for StartPreparedMusic.
void PrepareMusic(int track, int track2, int variant, int variant2);
// Starts the music PrepareMusic set up and waits up to 5 s for the first channel to be heard; when it does not
// start, it is stopped.
void StartPreparedMusic();
// Stops the first channel and / or the second; fadeTime -1 is 1 s for the second (and nothing else is stopped).
void StopPreparedMusic(bool music, bool music2, float fadeTime);
// PlayUiSound's sounds: the same as PlayMenuSound's (input/Input.h), numbered differently.
enum eUiSound {
    UIS_MoveCursor = 0,     // S2D_Generic_IFMoveCursor
    UIS_Select = 1,         // S2D_Generic_IFSelect
    UIS_Back = 2,           // S2D_Generic_IFBack
    UIS_ButtonClick = 3,    // S2D_Generic_IFButtonClick, on g_menuSelectSound
    UIS_MouseOver = 4,      // S2D_Generic_IFMouseOver, on g_menuHighlightSound
    UIS_Continue = 5,       // S2D_Generic_IFContinue
    UIS_CoinClick = 6,      // S2D_Generic_IFCoinClick
    UIS_CoinMouseOver = 7,  // S2D_Generic_IFCoinMouseOver, on g_menuHighlightSound
    UIS_ParchPopUp = 8,     // S2D_Generic_IFParchPopUp
    UIS_BoxPopUp = 9,       // S2D_Generic_IFBoxPopUp
    UIS_CheckBoxClick = 10, // S2D_Generic_IFCheckBoxClick
    UIS_Select2 = 11,       // a second number for S2D_Generic_IFSelect
    UIS_CoinClickMany = 12, // S2D_Generic_IFCoinClickMany
    UIS_Error = 13,         // S2D_Generic_IFError, on g_menuRefusedSound
};
// Plays one of the interface sounds (eUiSound).
void PlayUiSound(int sound);

void StartSailingSounds();
void StopSailingSounds();
// Stops the sea's ambience: the groups, the storm, the wind, the surf.
void StopSeaAmbience();
// The listener at the model (the player's ship, or the landing party when ashore), the sounds around it; shipSpeed
// -1 leaves the ship's wind alone.
void UpdateSailingSounds(SceneModel* model, int shipSpeed);
// The rudder's sound as the helm leaves amidships or crosses it.
void PlayRudderSound(int previous, int rudder);
void UpdateStormSounds();
// The pirate hunter's music and its sound at the hunter.
void StartPirateHunterMusic(Ship* hunter);
// Plays a landmark's sound when the ship comes within 5000 of map cell (x, y) and a slot is free.
void PlayLandmarkSound(Ship* ship, int x, int y);
// Releases the landmark sounds the ship is more than 5000 from.
void StopFarLandmarkSounds(Ship* ship);
void StartLandSounds(bool stopSeaAmbience);
void StartSeaSounds(bool startSeaAmbience);

void StartSneakSounds();
void StopSneakSounds();
// The sneak game's town sounds, each frame, for the player's model in its cell.
void UpdateSneakSounds(SceneModel* playerModel, int cellX, int cellY);
void UpdateSneakMusic();
// Marks the street cells within depth steps of (x, y) in g_sneakGuardFlood with their step count.
void FloodGuardSteps(int depth, int x, int y, int steps);
// g_sneakGuardSteps for the guards from the player's cell (x, y).
void MeasureGuardSteps(int depth, int x, int y);
// Two guards within 3 steps, four within 6 or five within 9.
bool AreGuardsNear();

#endif
