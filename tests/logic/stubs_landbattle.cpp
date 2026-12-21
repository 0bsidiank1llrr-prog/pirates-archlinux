// The seams the land battle's frame crosses, replaced for the headless test. Each is listed in tests/logic/README.md.
//
//   LandscapeManager::GetGroundHeight   the terrain under a point: replayed from the original's record, in call
//                                       order, its arguments checked (engine_calls.txt, "G" rows)
//   SceneModel::GetAnimation            an animation of a unit's model (its length is what the logic reads):
//                                       replayed the same way ("A" rows)
//   timeGetTime                         the scripted clock both sides share (winmm is not linked)
//   WorldToScreen, DrawHudText*         the combat notes drawn beside the units: nothing drawn
//   QueuePlaySound2D / 3D, audio        nothing heard (the land sounds run, down to the audio queue)
//   audio objects                       game/GameObjects.cpp's g_audioManager / g_audioSystem without Miles

#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "audio/AudioManager.h"
#include "audio/AudioQueue.h"
#include "audio/AudioSystem.h"
#include "audio/GameAudio.h"
#include "audio/LandBattleSounds.h"
#include "game/CityEconomy.h"
#include "game/EventLog.h"
#include "game/ShipSpawn.h"
#include "land/LandBattle.h"
#include "land/LandBattleGrid.h"
#include "render/HudDraw.h"
#include "render/SceneModel.h"
#include "terrain/LandscapeConfig.h"

#include "oracle_rt.h"

// ---- the engine's answers, replayed

namespace {
struct EngineCall {
    char kind;  // 'G' ground height, 'A' animation
    int args[4];
    double value;
    bool none;  // 'A': the model has no such animation
    int frame;  // the original's frame of the call (0: not recorded)
};
EngineCall* s_calls = NULL;
int s_callCount = 0;
int s_next = 0;
int s_mismatches = 0;
alignas(16) unsigned char s_animation[sizeof(SceneModelAnimation)];
}  // namespace

bool OracleLoadEngineCalls(const char* path)
{
    FILE* f = fopen(path, "r");
    if (f == NULL) {
        return false;
    }
    int capacity = 1024;
    s_calls = (EngineCall*)malloc(capacity * sizeof(EngineCall));
    char kind[4];
    while (fscanf(f, "%3s", kind) == 1) {
        if (s_callCount == capacity) {
            capacity *= 2;
            s_calls = (EngineCall*)realloc(s_calls, capacity * sizeof(EngineCall));
        }
        EngineCall& c = s_calls[s_callCount];
        memset(&c, 0, sizeof(c));
        c.kind = kind[0];
        if (c.kind == 'G') {
            unsigned int x, y;
            fscanf(f, "%d %x %x %d %lf", &c.args[0], &x, &y, &c.args[3], &c.value);
            c.args[1] = (int)x;
            c.args[2] = (int)y;
        } else {
            char value[64];
            fscanf(f, "%d %63s", &c.args[0], value);
            c.none = strcmp(value, "none") == 0;
            c.value = c.none ? 0.0 : atof(value);
        }
        // The rest of the row ("frame N" in newer records): the frame the original made the call in.
        char rest[64] = {0};
        if (fgets(rest, sizeof(rest), f) != NULL) {
            sscanf(rest, " frame %d", &c.frame);
        }
        s_callCount++;
    }
    fclose(f);
    return true;
}

int OracleEngineCallsLeft() { return s_callCount - s_next; }
int OracleEngineMismatches() { return s_mismatches; }

static const EngineCall* NextCall(char kind)
{
    if (s_next >= s_callCount || s_calls[s_next].kind != kind) {
        if (s_mismatches++ < 10) {
            fprintf(stderr, "engine call %d: ours asks %c, the original's record has %c\n", s_next, kind,
                    s_next < s_callCount ? s_calls[s_next].kind : '-');
        }
        return NULL;
    }
    return &s_calls[s_next++];
}

float LandscapeManager::GetGroundHeight(bool atLeastSeaLevel, float x, float y, bool waitForLoad)
{
    const EngineCall* c = NextCall('G');
    if (c == NULL) {
        return 0.0f;
    }
    int xBits, yBits;
    memcpy(&xBits, &x, 4);
    memcpy(&yBits, &y, 4);
    if (c->args[0] != (int)atLeastSeaLevel || c->args[1] != xBits || c->args[2] != yBits ||
        c->args[3] != (int)waitForLoad) {
        if (s_mismatches++ < 10) {
            fprintf(stderr, "GetGroundHeight %d: ours (%d, %g, %g, %d), the original's (%d, %08x, %08x, %d)\n",
                    s_next - 1, atLeastSeaLevel, x, y, waitForLoad, c->args[0], c->args[1], c->args[2], c->args[3]);
        }
    }
    return (float)c->value;
}

SceneModelAnimation* SceneModel::GetAnimation(int animation)
{
    const EngineCall* c = NextCall('A');
    if (c == NULL || c->none) {
        return NULL;
    }
    if (c->args[0] != animation && s_mismatches++ < 10) {
        fprintf(stderr, "GetAnimation %d: ours %d, the original's %d\n", s_next - 1, animation, c->args[0]);
    }
    SceneModelAnimation* found = (SceneModelAnimation*)s_animation;
    found->m_duration = (float)c->value;
    return found;
}

// ---- the clock: GetElapsedTimeMs reads timeGetTime; winmm is not linked, so this is it.

unsigned int g_oracleClock = 0;

extern "C" DWORD WINAPI OracleTimeGetTime(void)
{
    return g_oracleClock;
}
extern "C" DWORD(WINAPI* oracle_timeGetTime_import)(void) = OracleTimeGetTime;
#ifdef _M_X64
#pragma comment(linker, "/alternatename:__imp_timeGetTime=oracle_timeGetTime_import")
#else
#pragma comment(linker, "/alternatename:__imp__timeGetTime@0=_oracle_timeGetTime_import")
#endif

// ---- nothing drawn, nothing heard

// The ground's decals (the move / attack squares under the selected unit): an object to write into, SetCell draws
// nothing.
namespace {
alignas(16) unsigned char s_landGround[sizeof(LandGroundDecals)];
}
void LandGroundDecals::SetCell(unsigned short, unsigned short, unsigned short, bool, float) {}
// OrderLandUnit reads Ctrl from the live keyboard; the original's is pinned to "no key down" too.
static SHORT WINAPI NoKeyDown(int)
{
    return 0;
}

void OracleSetUpLandStubs()
{
    g_pLandGround = (LandGroundDecals*)s_landGround;
    if (!OracleReplaceImport("USER32.dll", "GetAsyncKeyState", (void*)NoKeyDown)) {
        fprintf(stderr, "warning: GetAsyncKeyState not replaced\n");
    }
}

bool WorldToScreen(int, int, int, int* screenX, int* screenY)
{
    *screenX = 0;
    *screenY = 0;
    return false;
}
void DrawHudTextCentred(const char*, int, int, int, FFont*) {}
void DrawHudTextRight(const char*, int, int, int, FFont*) {}
void DrawHudTextLeft(const char*, int, int, int, FFont*) {}
// The land sounds themselves are linked (audio/LandBattleSounds.cpp): they ask the ground's height for a figure's
// sound position, which is one of the engine calls the original makes and the replay must see. Below them:
void QueuePlaySound2D(int, int, int, int, Sound2D**, float, int) {}
void QueuePlaySound3D(int, NiPoint3, int, int, int, int, Sound3D**, float, int) {}
bool AudioSystem::IsInitialised() { return false; }
bool OutputSoundRemarksF(int, const char*, ...) { return false; }
bool AudioQueue::Post(AudioCommand) { return true; }

AudioManager::AudioManager() {}
AudioManager::~AudioManager() {}
AudioSystem::AudioSystem() {}
AudioSystem::~AudioSystem() {}
AudioQueue::AudioQueue() {}
AudioQueue::~AudioQueue() {}
void AudioSettings::Reset() {}
