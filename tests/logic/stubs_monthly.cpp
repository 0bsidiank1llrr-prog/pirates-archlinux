// The seams OnNewMonth crosses that are not logic, replaced for the headless monthly test. Each is listed in
// tests/logic/README.md; the original side forces the same ones (tools/oracle/dump.py, run_monthly).
//
//   ShowMessageBox      waits for a key or click: returns 0 at once (the original's is forced to return 0), counted
//   QueuePlaySound2D/3D posts a sound to the audio thread: counted only
//   audio objects       game/GameGlobals.cpp's g_audioManager / g_audioSystem: constructors without Miles

#include <windows.h>

#include "audio/AudioManager.h"
#include "audio/AudioQueue.h"
#include "audio/AudioSystem.h"
#include "audio/GameAudio.h"
#include "ui/MessageBox.h"

int g_stubMessageBoxes = 0;
int g_stubSounds = 0;

int ShowMessageBox(int, int, const char*, unsigned int, unsigned int, MessageBoxSceneFn, MessageBoxFrameFn, int, bool,
                   bool)
{
    g_stubMessageBoxes++;
    return 0;
}

void QueuePlaySound2D(int, int, int, int, Sound2D**, float, int)
{
    g_stubSounds++;
}

void QueuePlaySound3D(int, NiPoint3, int, int, int, int, Sound3D**, float, int)
{
    g_stubSounds++;
}

AudioManager::AudioManager() {}
AudioManager::~AudioManager() {}
AudioSystem::AudioSystem() {}
AudioSystem::~AudioSystem() {}
AudioQueue::AudioQueue() {}
AudioQueue::~AudioQueue() {}
void AudioSettings::Reset() {}

// The rudder's creak as a ship turns (MoveShip): nothing to hear here.
void PlayRudderSound(int, int) {}
