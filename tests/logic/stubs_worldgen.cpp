// The engine-side seams InitializeWorld crosses, replaced for the headless world-generation test. Each is listed in
// tests/logic/README.md. None of them writes game state the oracle compares.
//
//   g_pSkyDome->m_pEntity->SetPosition / Update   the sky dome's model is put back over the sea: no-op entity
//   LandscapeManager::AddFeature                  a flat spot in the terrain under each new place: counted only
//   LandscapeManager::DeleteFlatSpots             (PIRATES_BUGFIX) the previous world's flat spots: none, no-op
//   LandscapeManager::UnloadTerrains              (PIRATES_BUGFIX) the terrains still loaded: none, no-op
//   LandscapeManager::ProbeLand / GetGroundHeight  only when piratemap*.dta are missing: abort (they are in the FPKs)
//   SceneModel::GetRoot / Clone                   the flag clones and the ship models' nodes: no scene graph
//   ShowNumberedNodes                             hides the ship models' crew / gunports / cannon: no-op

#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "audio/AudioManager.h"
#include "audio/AudioQueue.h"
#include "audio/AudioSystem.h"
#include "game/GameGlobals.h"
#include "render/FEntity.h"
#include "render/SceneGraph.h"
#include "render/SceneModel.h"
#include "render/Sky.h"
#include "sailing/WorldLocations.h"
#include "terrain/LandscapeConfig.h"

int g_stubAddFeatureCalls = 0;


// FEntity's constructor is in render/FEntity.cpp (not linked). The stub entity derives from it so that the two
// virtuals InitializeWorld calls land on no-ops; the rest of its vtable stays undefined.
FEntity::FEntity() {}

namespace {
class StubEntity : public FEntity {
public:
    StubEntity() {}
    void Update(float) override {}
    void SetPosition(float, float, float) override {}
};

alignas(16) unsigned char s_skyDome[sizeof(SkyDome)];
alignas(16) unsigned char s_landscape[sizeof(LandscapeManager)];
alignas(16) unsigned char s_flagModels[NAT_Pirate + 1][sizeof(SceneModel)];
alignas(16) unsigned char s_flagClones[NAT_Pirate + 1][sizeof(SceneModel)];
int s_cloneCount = 0;
}  // namespace

void LandscapeManager::AddFeature(bool, float, float, float, float)
{
    g_stubAddFeatureCalls++;
}

// PIRATES_BUGFIX's InitializeWorld clears the previous world's flat spots: none here.
void LandscapeManager::DeleteFlatSpots() {}

// PIRATES_BUGFIX's InitializeWorld drops the terrains still loaded: there are none here.
#ifdef PIRATES_BUGFIX
void LandscapeManager::UnloadTerrains() {}
#endif

unsigned char LandscapeManager::ProbeLand(int, int, int)
{
    fprintf(stderr, "stub: LandscapeManager::ProbeLand called (piratemap.dta missing?)\n");
    _exit(4);
}

float LandscapeManager::GetGroundHeight(bool, float, float, bool)
{
    fprintf(stderr, "stub: LandscapeManager::GetGroundHeight called (piratemap.dta missing?)\n");
    _exit(4);
}

NiNode* SceneModel::GetRoot()
{
    return NULL;
}

SceneModel* SceneModel::Clone(bool)
{
    return (SceneModel*)s_flagClones[s_cloneCount++ % (NAT_Pirate + 1)];
}

// game/GameGlobals.cpp defines the audio objects; their constructors are in audio/ (Miles), not linked. Nothing here
// plays sound: empty bodies, so that the static initialisers run.
AudioManager::AudioManager() {}
AudioManager::~AudioManager() {}
AudioSystem::AudioSystem() {}
AudioSystem::~AudioSystem() {}
AudioQueue::AudioQueue() {}
AudioQueue::~AudioQueue() {}
void AudioSettings::Reset() {}

void ShowNumberedNodes(NiAVObject*, const char*, size_t, int, int) {}

void SetUpWorldgenStubs()
{
    SkyDome* sky = (SkyDome*)s_skyDome;
    sky->m_pEntity = new StubEntity();
    g_pSkyDome = sky;
    g_pLandscapeManager = (LandscapeManager*)s_landscape;
    for (int n = 0; n <= NAT_Pirate; n++) {
        g_flagModels[n] = (SceneModel*)s_flagModels[n];
    }
}
