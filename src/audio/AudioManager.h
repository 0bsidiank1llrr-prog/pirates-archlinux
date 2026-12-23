#ifndef AUDIO_AUDIOMANAGER_H
#define AUDIO_AUDIOMANAGER_H

#include <NiAVObject.h>
#include <NiPoint3.h>
#include <vector>

#include "audio/AudioQueue.h"
#include "audio/AudioScripts.h"
#include "audio/AudioSystem.h"
#include "audio/Sound.h"
#include "core/CsvTable.h"
#include "core/String.h"
#include "core/Thread.h"
#include "game/GameGlobals.h"
#include "game/GameTypes.h"

class SoundGroup;

// What the game is showing, as the audio layer loads sounds for it. Each has a sound context (GetSceneSoundContext).
enum eAudioScene {
    AS_Town = 0,
    AS_ShipBattle = 1,
    AS_Sailing = 2,
    AS_DuelDeck0 = 3,
    AS_DuelDeck1 = 4,
    AS_DuelDeck2 = 5,
    AS_DuelPool0 = 6,
    AS_DuelPool1 = 7,
    AS_DuelTavern = 8,
    AS_DuelRampart = 9,
    AS_Dance = 10,
    AS_Carib = 11,
    AS_LandBattle = 12,
    AS_Mansion = 13,
    AS_Tavern = 14,
    AS_Opening = 15,
    AS_COUNT = 16,
};

enum {
    AUDIO_QUEUE_POLL_MS = 40,
};

// The audio thread: carries out the queued commands and updates the audio system, once every
// AUDIO_THREAD_PERIOD_MS.
class AudioThread : public Thread {
public:
    AudioThread() : Thread(0, 0) {}
    virtual ~AudioThread();
    virtual void Run();
};

// The game side of the audio layer, one object: g_audioManager. It starts the audio thread, posts commands to it
// (or carries them out at once when not queued), and loads the sounds of the current scene.
//
// The sound members take a script id (eScript2D / eScript3D, audio/AudioScripts.h) and the caller's handle, which
// they fill when the sound starts. Volumes are percent and pans -100 (left) .. 100 (right); a pitch is Hz added to
// the sound's base rate, distances are the 3D sound's full-volume and silent distances, a variant picks the
// "-NNN" file of the sound; -1 for any of them is the script's own (a random variant). A volume scale is a factor
// on the volume (Sound::SetVolumeScale). The members that act on a playing sound leave it alone unless the
// handle's sound plays that script (any script for -1).
class AudioManager {
public:
    AudioManager();
    ~AudioManager();

    // Loads the definition tables, starts the audio system and the audio thread; false when the system did not
    // start.
    bool Init();
    // Releases the shared sound handles, stops the audio thread and the audio system.
    void Shutdown();

    void Set3DAudioDriver(String name);
    bool InitAudioSystem(bool use3D);
    void Pause(bool queued, bool keepGeneric) {
        if (queued) {
            AudioCommand command;
            command.args[0] = keepGeneric;
            command.type = AC_Pause;
            m_queue.Post(command);
        } else {
            GetAudioSystem().Pause(keepGeneric);
            m_pauseCount++;
            m_paused = true;
        }
    }
    void Resume(bool queued) {
        if (queued) {
            AudioCommand command;
            command.type = AC_Resume;
            m_queue.Post(command);
        } else if (m_paused) {
            if (--m_pauseCount == 0) {
                GetAudioSystem().Resume();
                m_paused = false;
            }
        }
    }
    void AttachListener(bool queued, NiAVObjectPtr spNode);
    void SetListenerTransform(bool queued, NiPoint3 position, NiPoint3 direction);
    void PushScene(int scene);
    void PopScene(int scene);
    // The sound context loaded last (eSoundContext), -1 for none. The career page reads it (inline there).
    int GetLastLoadedContext() const { return m_loadedContexts.empty() ? -1 : m_loadedContexts.back(); }

    // Loads the sounds of a context (eSoundContext); variant is AudioSystem::LoadContext's (callers pass -2).
    bool LoadSoundContext(int context, int variant);
    // Unloads the loaded contexts except those in the -1-terminated list (all when it is NULL); keepMask is passed
    // to the audio system.
    bool UnloadSoundContexts(int keepMask, const int* keepContexts);

    void PlaySoundByName(bool queued, const char* name, NiPoint3 position);

    void PlaySound2D(bool queued, int script, int volume, int pan, int pitch, int variant, Sound2D** handle,
                     float fadeIn);
    // PlaySound2D, reporting in g_audioSystem.m_startPosition when the sound starts.
    void PlayStreamed2D(bool queued, int script, int volume, int pan, int pitch, int variant, Sound2D** handle,
                        float fadeIn);
    // PlaySound2D, unless the handle's sound is this script's and playing; a stopped one is played again.
    void PlayOrResume2D(bool queued, int script, int volume, int pan, int pitch, int variant, Sound2D** handle,
                        float fadeIn);
    // Stops the sound (fading out over fadeTime seconds when it is positive) and clears the handle.
    void StopSound2D(bool queued, int script, Sound2D** handle, float fadeTime);
    void FadeOutSound2D(bool queued, int script, Sound2D** handle, float time);
    void SetSound2DVolume(bool queued, int script, Sound2D** handle, float volume);
    void SetSound2DVolumeScale(bool queued, int script, Sound2D** handle, float scale);
    void SetSound2DPitchShift(bool queued, int script, Sound2D** handle, int pitch);
    void SetSound2DPitchShiftAndScale(bool queued, int script, Sound2D** handle, int pitch, float volumeScale);

    void PlaySound3D(bool queued, int script, NiAVObjectPtr spNode, NiPoint3 position, int volume, int pitch,
                     int minDistance, int maxDistance, int variant, Sound3D** handle, float fadeIn);
    // PlaySound3D, unless the handle's sound is this script's and playing.
    void PlayOrResume3D(bool queued, int script, NiAVObjectPtr spNode, NiPoint3 position, int volume, int pitch,
                        int minDistance, int maxDistance, int variant, Sound3D** handle, float fadeIn);
    // unused is posted with the command but not passed on.
    void PlaySoundFile3D(bool queued, const char* name, NiPoint3 position, int volume, int pitch, int minDistance,
                         int maxDistance, NiAVObjectPtr spNode, int unused, Sound3D** handle);
    void StopSound3D(bool queued, int script, Sound3D** handle, float fadeTime);
    void FadeOutSound3D(bool queued, int script, Sound3D** handle, float time);
    // Moves the sound; a handle whose sound plays another script is cleared.
    void SetSound3DPosition(bool queued, int script, Sound3D** handle, NiPoint3 position);
    void SetSound3DVolume(bool queued, int script, Sound3D** handle, float volume);
    void SetSound3DVolumeScale(bool queued, int script, Sound3D** handle, float scale);
    void SetSound3DPitchShift(bool queued, int script, Sound3D** handle, int pitch);
    void SetSound3DPitchShiftAndScale(bool queued, int script, Sound3D** handle, int pitch, float volumeScale);

    // Stops the group, fading out over fadeTime seconds when it is positive.
    void StopSoundGroup(bool queued, SoundGroup** group, float fadeTime);
    void SetSoundGroupVolume(bool queued, SoundGroup** group, int volume);

    void PlayMusic(bool queued, int script, int volume, int pan, int pitch, bool loop, float fadeTime, bool fullFadeOut,
                   Sound2D** handle, int variant);
    void PlayMusicIfIdle(bool queued, int script, int volume, int pan, int pitch, bool loop, float fadeTime,
                         bool fullFadeOut, Sound2D** handle, int variant);
    void StartMusicTrack(bool queued, int script, int volume, Sound2D** handle, int variant);
    void QueueMusicTrack(bool queued, int script, int volume, Sound2D** handle, int variant);
    // Stops the music if it plays this script's sound.
    void StopMusic(bool queued, int script, float fadeTime);
    // Sets the music player's volume, if the handle's sound is this script's.
    void SetMusicVolume(bool queued, int script, Sound2D** handle, int volume);

    // The commands below have no member that carries them out: the audio thread acts on them itself
    // (ExecuteAudioCommand). Each is inline in the original wherever it is posted.
    __forceinline void QueueListenerPosition(NiPoint3 position) {
        AudioCommand command;
        command.type = AC_SetListenerPosition;
        command.points[0] = position;
        m_queue.Post(command);
    }
    __forceinline void QueueDopplerFactor(float factor) {
        AudioCommand command;
        command.type = AC_SetDopplerFactor;
        command.values[0] = factor;
        m_queue.Post(command);
    }
    __forceinline void QueueSetDistanceFactor(float value) {
        AudioCommand command;
        command.type = AC_SetDistanceFactor;
        command.values[0] = value;
        m_queue.Post(command);
    }
    // The music player's m_cues / m_cueCount: a table of count MusicCue rows (audio/AudioControl.h).
    __forceinline void QueueMusicCues(const void* cues, int count) {
        AudioCommand command;
        command.type = AC_SetMusicCues;
        command.objects[0] = const_cast<void*>(cues);
        command.args[0] = count;
        m_queue.Post(command);
    }
    __forceinline void QueueClearMusicCues() {
        AudioCommand command;
        command.type = AC_ClearMusicCues;
        m_queue.Post(command);
    }
    // audio/GameAudio.h's QueueStopAllMusic without its initialised test (the battle's and the dance's ends).
    __forceinline void QueueStopAllMusic(float fadeTime) {
        AudioCommand command;
        command.type = AC_StopAllMusic;
        command.values[0] = fadeTime;
        m_queue.Post(command);
    }
    // Plays the handle's sound (a Sound2D* or Sound3D*) again; with markStart, m_musicStartTime is set when it does.
    __forceinline void QueueResumeSound(void* handle, bool markStart) {
        AudioCommand command;
        command.type = AC_ResumeSoundB;
        command.objects[0] = handle;
        command.args[0] = markStart;
        m_queue.Post(command);
    }
    // Starts one of the sound groups (SoundGroup, audio/SharedSoundData.h); the handle is set when it starts.
    __forceinline void QueueSoundGroup(int group, int volume, SoundGroup** handle, float fadeIn) {
        if (!m_queueDisabled) {
            AudioCommand command;
            command.type = AC_PlaySoundGroup;
            command.objects[0] = handle;
            command.args[0] = group;
            command.args[1] = volume;
            command.values[0] = fadeIn;
            m_queue.Post(command);
        }
    }

    // Loads m_cues for a 2D script's sound: its .cue file, made again from the .wav's cue points when the .wav is
    // newer. variant picks the "-%03d" file of the sound when there is one.
    bool LoadDanceCues(int script, int variant);
    // The time of a cue of the music LoadDanceCues loaded, -1 past the last one. Inline in the original (Dance).
    int GetCueTimeMs(unsigned int cue) const {
        if (cue < m_cues.count) {
            return m_cues.points[cue].position;
        }
        return -1;
    }

    Thread* m_thread;
    AudioQueue m_queue;
    Mutex m_contextMutex;
    String m_3dDriverName;
    std::vector<int> m_loadedContexts;
    std::vector<int> m_scenes;  // eAudioScene, the current one last
    int m_pauseCount;
    bool m_paused;
    bool m_unused274D;
    bool m_musicStarted;       // set by PlayMusic; the audio thread clears it with m_unused274D
    bool m_queueDisabled;  // queued calls are dropped; direct ones still run
    int m_musicStartTime;  // ms of game time, -1 after StartMusicTrack until a resumed sound sets it
    CueList m_cues;
};

extern AudioManager g_audioManager;

// Whether commands can go to the audio system now.
inline bool IsAudioAvailable() {
    return GetAudioSystem().IsInitialised() && (!g_bQuitting || g_bAudioDuringQuit);
}

// A percent volume, or a pan of -100 (left) .. 100 (right), as the audio system takes it (0..1); -1 stays -1.
__forceinline float PercentToVolume(int volume) {
    return volume == -1 ? -1.0f : volume * 0.01f;
}
__forceinline float PercentToPan(int pan) {
    return pan == -1 ? -1.0f : (pan + 100.0f) * 0.005f;
}

// Inline here: the scenes' QueuePlayMusicIfIdle (audio/GameAudio.h) has it inlined in the original.
inline void AudioManager::PlayMusicIfIdle(bool queued, int script, int volume, int pan, int pitch, bool loop,
                                          float fadeTime, bool fullFadeOut, Sound2D** handle, int variant) {
    if (!m_queueDisabled) {
        if (queued) {
            AudioCommand command;
            command.args[1] = fullFadeOut;
            command.args[2] = volume;
            command.args[6] = variant;
            command.args[3] = pan;
            command.values[0] = fadeTime;
            command.type = AC_PlayMusicIfIdle;
            command.args[0] = script;
            command.args[4] = pitch;
            command.args[5] = loop;
            command.objects[0] = handle;
            m_queue.Post(command);
            return;
        }
    } else if (queued) {
        return;
    }
    float musicVolume = PercentToVolume(volume);
    float musicPan = PercentToPan(pan);
    g_audioSystem.PlayMusicIfIdle(script, musicVolume, musicPan, pitch, loop, fadeTime, fullFadeOut, handle, variant);
}

// Inline here: the sailing and sneak scenes (audio/AudioControl) have it inlined in the original.
inline void AudioManager::StopSoundGroup(bool queued, SoundGroup** group, float fadeTime) {
    if (queued) {
        AudioCommand command;
        command.objects[0] = group;
        command.type = AC_StopSoundGroup;
        command.values[0] = fadeTime;
        m_queue.Post(command);
        return;
    }
    if (group != NULL && *group != NULL && (*group)->m_active) {
        if (fadeTime > 0.0f) {
            (*group)->FadeOut(fadeTime);
        } else {
            (*group)->StopAll();
        }
    }
}

// The sound context (eSoundContext) of a scene (eAudioScene), -1 for none.
int GetSceneSoundContext(int scene);

// The volume a movie plays at.
float GetMovieVolume();

#endif
