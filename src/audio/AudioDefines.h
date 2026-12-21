#ifndef AUDIO_AUDIODEFINES_H
#define AUDIO_AUDIODEFINES_H

#include <stdlib.h>

#include "core/CsvTable.h"

// The definition tables the audio system is set up from (AudioDefines.csv, Audio2DScripts.csv), read into
// g_audioSystem's tables and name lists.

// The contexts a sound can be loaded in: AudioDefines.csv's "In ..." columns, in order. A context's bit is
// 1 << context (AudioSystem::m_contextMasks).
enum eSoundContext {
    SC_Generic = 0,
    SC_Town = 1,
    SC_ShipBattle = 2,
    SC_Sailing = 3,
    SC_DuelDeck0 = 4,
    SC_DuelDeck1 = 5,
    SC_DuelDeck2 = 6,
    SC_DuelPool0 = 7,
    SC_DuelPool1 = 8,
    SC_DuelTavern = 9,
    SC_DuelRampart = 10,
    SC_Dance = 11,
    SC_Carib = 12,
    SC_LandBattle = 13,
    SC_DuelCapt1 = 14,
    SC_DuelCapt2 = 15,
    SC_DuelCapt3 = 16,
    SC_DuelCapt4 = 17,
    SC_DuelPir1 = 18,
    SC_DuelPir2 = 19,
    SC_DuelUber = 20,
    SC_MansionGeneric = 21,
    SC_MansionDau = 22,
    SC_MansionGov = 23,
    SC_Tavern = 24,
    SC_TavernSpeech = 25,
    SC_TavernStrange = 26,
    SC_Opening = 27,
    SC_COUNT = 28,
};

// AudioDefines.csv's "Position Types": where a 3D script places its sound.
enum ePositionType {
    PT_None = 0,
    PT_Random = 1,
    PT_All = 2,
    PT_Front = 3,
    PT_Back = 4,
    PT_BackLeft = 5,
    PT_BackRight = 6,
    PT_Left = 7,
    PT_Right = 8,
    PT_FrontLeft = 9,
    PT_FrontRight = 10,
    PT_Rears = 11,
};

// AudioDefines.csv's "Script Types": which table a sound scape's script is in.
enum eScriptType {
    SCRIPT_None = 0,
    SCRIPT_2D = 1,
    SCRIPT_3D = 2,
    SCRIPT_SoundScape = 3,
};

// AudioDefines.csv's "Load Types": how a sound's data is held. A static one is loaded with its contexts
// (AudioSystem::LoadContext); a dynamic one when a sound plays it, kept in a cache of limited size; a streamed one is
// read while it plays.
enum eSoundLoadType {
    SLT_Static = 0,
    SLT_Dynamic = 1,  // DYNAMIC_RES
    SLT_Streamed = 2,
};

// The name lists of AudioSystem, in the order of its members (AudioSystem::FindName).
enum eAudioNameList {
    ANL_SoundId = 0,
    ANL_Context = 1,
    ANL_SoundType = 2,
    ANL_Script2D = 3,
    ANL_Script3D = 4,
    ANL_SoundScape = 5,
    ANL_PositionType = 6,
    ANL_ScriptType = 7,
    ANL_LoadType = 8,
};

enum {
    AUDIO_NAME_SIZE = 32,  // each name in the name lists
    SOUND_DEFINE_COUNT = 485,
    SCRIPT2D_COUNT = 310,
    SCRIPT3D_COUNT = 244,
    SOUNDSCAPE_COUNT = 15,
    SOUNDSCAPE_SCRIPT_COUNT = 10,  // the scripts a sound scape plays
    // AudioDefines.csv after the sounds: an empty row, the type lists' header, and the lists by column
    SOUND_LOAD_TYPE_COUNT = 3,
    CONTEXT_TYPE_COUNT = SC_COUNT,
    SOUND_TYPE_COUNT = 5,
    POSITION_TYPE_COUNT = 12,
    SCRIPT_TYPE_COUNT = 4,
};

// One row of AudioDefines.csv; the index is the sound id.
struct SoundDefine {
    char filename[64];
    int loadType;  // index into m_loadTypeNames, -1 for none
    int contexts;  // the bits of the contexts it is loaded in
    bool compressed;
};

// One row of Audio2DScripts.csv; the index is the script id.
struct Script2D {
    int id;
    int soundId;
    int soundType;
    int minVolume;
    int maxVolume;
    int pitchChangeDown;
    int pitchChangeUp;
    int minLeftPan;
    int maxLeftPan;
    int minRightPan;
    int maxRightPan;
    bool looping;
    int minTimeDelay;
    int maxTimeDelay;
    bool taperForSoundtracks;
    int lengthOfSound;
};

// One row of Audio3DScripts.csv; the index is the script id. Distances and velocities are the table's integers.
struct Script3D {
    int id;
    int soundId;
    int soundType;
    int minVolume;
    int maxVolume;
    int pitchChangeDown;
    int pitchChangeUp;
    bool looping;
    int minTimeDelay;
    int maxTimeDelay;
    int startPosition;  // ePositionType
    int endPosition;    // ePositionType
    int minVelocity;
    int maxVelocity;
    int minDistFromListener;
    int maxDistFromListener;
    int minDistForMaxVolume;
    int maxDistForMaxVolume;
    int minCutoffDistance;
    int maxCutoffDistance;
    bool taperForSoundtracks;
    int lengthOfSound;
};

// One script of a sound scape: script is an id in the 2D scripts for SCRIPT_2D, in the 3D scripts otherwise; -1 with
// SCRIPT_None for an empty slot.
struct SoundScapeScript {
    int script;
    int type;  // eScriptType
};

// One row of AudioSoundScapeScripts.csv; the index is the sound scape id.
struct SoundScape {
    int id;
    int minVolume;
    int maxVolume;
    SoundScapeScript scripts[SOUNDSCAPE_SCRIPT_COUNT];
};

// Each fills its table and name list in g_audioSystem; false when the file is missing or lacks a column.
bool LoadAudioDefines();
bool LoadAudio2DScripts();
bool LoadAudio3DScripts();
bool LoadSoundScapes();

#endif
