#ifndef AUDIO_SHAREDSOUNDDATA_H
#define AUDIO_SHAREDSOUNDDATA_H

#include <list>
#include <string>
#include <vector>

#include "audio/AudioDefines.h"
#include "audio/Sound.h"
#include "core/String.h"
#include "game/GameTypes.h"

struct AssetEntry;

// A sound scape played as one: its 2D and 3D sounds, faded and stopped together (AudioSystem::PlaySoundGroup, the
// audio commands 0x22, 0x23, 0x2c).
class SoundGroup {
public:
    __forceinline SoundGroup() {
        std::vector<Sound2D*>().swap(m_sounds2D);
        std::vector<Sound3D*>().swap(m_sounds3D);
        m_volume = 1.0f;
        m_started = false;
        m_unused31 = false;
        m_active = false;
        m_count2D = 0;
        m_count3D = 0;
        m_fadeTime = -1.0f;
        m_fadeTarget = 0.0f;
        m_level = 1.0f;
        m_fadeStart = 0.0f;
        m_fadeFrom = 0.0f;
    }

    // Starts sound scape id at volume (0..1; -1: a random volume between the scape's minimum and maximum); the
    // group is active from then on.
    void Start(int id, float volume);
    // Moves the fade on and applies the level to the sounds still playing.
    void Update(float elapsed);
    // Forgets sound (a 2D sound being destroyed).
    void Remove(Sound2D* sound);
    // Stops every sound at once and empties the group.
    void StopAll();
    // Fades the level to 0 over time seconds; the group stops at the end.
    void FadeOut(float time);
    // Sets the volume and the level; each sound's scale becomes its volume times this.
    void SetVolume(float volume);

    std::vector<Sound2D*> m_sounds2D;
    std::vector<Sound3D*> m_sounds3D;
    SoundScape* m_scape;
    int m_id;  // the sound scape
    float m_volume;
    float m_level;  // what the fade moves
    bool m_started;
    bool m_unused31;
    bool m_active;  // the commands leave the group alone while it is clear
    int m_count2D;
    int m_count3D;
    float m_fadeTime;    // -1 when not fading
    float m_fadeStart;   // the audio system's time the fade started
    float m_fadeTarget;  // the level at the end of the fade
    float m_fadeFrom;    // the level when the fade started

private:
    void ApplyLevel2D();
    void ApplyLevel3D();
};

enum {
    SOUND_GROUP_COUNT = 5,  // the groups (sound scapes) that play at once
};

enum {
    SOUND_VARIANT_COUNT = 32,
};

// What a SharedSoundData holds: the variants of one sound ("name-NNN.wav") in memory, and its state. A file played
// from memory fills one (AudioSystem::PlaySoundFile2D) and hands it over whole (SharedSoundData::SetMemory).
struct SoundMemory {
    SoundMemory() {
        Reset();
    }

    void Reset();

    void* data[SOUND_VARIANT_COUNT];
    DWORD size[SOUND_VARIANT_COUNT];  // bytes
    int variantCount;
    int soundId;         // -2: a file played from memory
    int refCount;        // the sounds playing it
    bool unloadPending;  // not needed by the loaded contexts: freed once no sound plays it
    int loadType;        // eSoundLoadType
};

// Sound data: a file loaded for the sounds that play it, or streamed (the image's own name, from its
// error text). The audio system keeps every one that is loaded (AudioSystem::m_loadedSounds); Init adds it there. The
// pool makes them; m_poolIndex is -1 while one is free.
class SharedSoundData {
public:
    SharedSoundData() {
        m_memory.Reset();
        m_hasMemory = false;
    }
    ~SharedSoundData() {
        Unload();
        m_memory.Reset();
        m_hasMemory = false;
    }

    // Takes the data of a file played from memory (a copy of *memory); false when it already has some.
    virtual bool SetMemory(SoundMemory* memory);
    // Unloads it and gives it back to its pool.
    virtual void Destroy();
    // variant: the variant a streamed sound plays (-2: none); name: the file of a sound played from memory.
    // A stream opens its variant in the driver (-1: the first; -2: a random one); the others load every variant into
    // memory, or the one given.
    virtual bool Init(int soundId, int loadType, int variant, const char* name);
    // Frees the data and takes it out of the audio system's list; false while the audio system is not running.
    virtual bool Unload();
    // The data of a variant; NULL when it is not loaded.
    virtual void* GetData(int variant);
    virtual DWORD GetDataSize(int variant);
    virtual size_t GetSize();  // bytes
    virtual int GetSoundId();
    virtual bool IsStreamed();
    virtual int GetLoadType();  // eSoundLoadType
    virtual int GetRefCount();  // the sounds playing it
    virtual bool AddRef();
    // Reports a release past zero, and decrements anyway.
    virtual bool Release();

    int m_poolIndex;
    SoundMemory m_memory;
    bool m_hasMemory;
    int m_stream;  // the driver's handle of the Miles stream of a streamed sound

private:
    // Loads "name-NNN.ext" into memory: the variant given, or every one there is for a negative variant; "name.ext"
    // when that found none.
    static void LoadSoundVariants(const char* name, const char* extension, SoundMemory* memory, int variant);
};

// The objects of one kind the audio system hands out: all it ever made, and the indexes of those free.
template <class T>
class SoundPool {
public:
    // Makes count more objects; false when one could not be allocated.
    bool Grow(unsigned int count);
    // A free object (the pool grows when there is none).
    T* Alloc();
    // Gives object back.
    void Release(T* object);
    // Deletes every object.
    void Free();

    std::vector<T*> m_objects;
    std::vector<int> m_free;
};

extern SoundPool<SharedSoundData> g_soundDataPool;
extern std::list<std::string> g_audioLog;          // the last 1000 lines of AudioReport / AudioError
extern SoundPool<Sound2D> g_sound2DPool;
extern SoundPool<Sound3D> g_sound3DPool;

// The callbacks the audio driver is given (AudioDriverBase::SetCallbacks). The four end callbacks find their sound in
// g_audioSystem by the driver's handle of its sample or stream and tell it (Sound::OnEnd).
void OnSampleEnd(int sample);
void On3DSampleEnd(int sample);
void OnStreamEnd(int stream);
void On3DStreamEnd(int stream);
// Miles' memory (AIL_mem_use_malloc / AIL_mem_use_free through the driver): 16-aligned blocks counted in
// AudioSystem::m_bytesAllocated.
void* AllocMilesMemory(size_t size);
void FreeMilesMemory(void* block);

// The full path of an asset entry: its folder (with a backslash) and its name.
String GetAssetEntryPath(AssetEntry* entry);
// How many variants of a sound exist ("name-000.wav", "name-001.wav", ...; else 1 for "name.wav"; else the same for
// .mp3); 0 when there is no file.
int CountSoundVariants(const char* name);
// The file of a sound with the extension, through FindSoundFile: "name-NNN.ext" (NNN the variant) when it exists,
// else "name.ext"; NULL when neither does. The result is in g_soundFilePath.
const char* MakeSoundFileName(const char* name, const char* extension, int variant);

#endif
