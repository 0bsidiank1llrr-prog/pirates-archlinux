#ifndef AUDIO_LANDBATTLESOUNDS_H
#define AUDIO_LANDBATTLESOUNDS_H

// The land battle's sounds: its music and ambience, the units on the march, their fire, deaths and cheers, the
// listener at the camera.

#include <NiPoint3.h>

#include "land/LandBattle.h"

class Sound2D;
class Sound3D;
class SoundGroup;

// A unit's marching sound.
struct LandUnitSound {
    Sound3D* sound;
    bool playing;
    int script;  // -1 for none
};

extern Sound2D* g_landMusic;                 // the music the audio thread started (PlayMusicIfIdle's handle)
extern bool g_bLandMusicPending;             // the pre-battle music is asked for until it plays
extern bool g_bLandBattleQuiet;              // no shot fired yet; the first starts the battle music
extern SoundGroup* g_landBirdsAmbience;      // SCAPE_LandBattle_PreBattle, stopped when the enemy is sighted
extern SoundGroup* g_landBattleAmbience;     // SCAPE_LandBattle_Bed
extern LandUnitSound g_landUnitSounds[LAND_SIDE_COUNT][LAND_UNITS_PER_SIDE];
extern NiPoint3 g_landListenerPosition;      // the camera's, each frame

void StartLandBattleSounds();
void StopLandBattleSounds();
// Each frame: the listener at the camera looking at (x, y) on the ground, the music, the marching units.
void UpdateLandBattleSounds(int x, int y);
void UpdateLandUnitSounds();
void UpdateLandBattleMusic();
// The marching sound of a unit by its type and strength, -1 for none.
int GetLandWalkScript(LandUnit* unit);
// The sound of a unit's attack by its type; melee for the shooting units' close combat.
int GetLandAttackScript(LandUnit* unit, bool melee);
// Where a figure of the unit is, on the ground; (0, 0, 0) for no unit.
NiPoint3 GetLandFigureSoundPosition(LandUnit* unit, int figure);
// The figure's shot or blow; the first of the battle starts its music.
void PlayLandUnitFireSound(LandUnit* unit, int figure, bool melee);
void PlayLandFigureDeathSound(LandUnit* unit, int figure);
// The cheer at a unit that breaks: the pirates' or the soldiers'.
void PlayLandUnitRoutSound(LandUnit* unit, bool piratesCheer);
// The sting, and the birds scattering.
void PlayLandEnemySightedSound();

#endif
