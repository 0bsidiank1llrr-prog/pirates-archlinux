#include "audio/AudioControl.h"
#include "audio/GameAudio.h"
#include "audio/TownSounds.h"
#include "duel/Duel.h"
#include "duel/DuelSetup.h"
#include "game/Challenge.h"
#include "game/CityEconomy.h"
#include "game/CityQueries.h"
#include "game/CrewAllocation.h"
#include "game/GameGlobals.h"
#include "game/GameState.h"
#include "game/ShipSpawn.h"
#include "input/Input.h"
#include "quest/TreasureMaps.h"
#include "quest/VillainQuests.h"
#include "render/SceneLighting.h"
#include "render/TimedEffects.h"
#include "scene/MaroonAndPrison.h"
#include "scene/PirateCaptainEncounter.h"
#include "scene/TownInterior.h"
#include "terrain/LandscapeConfig.h"
#include "town/TownGossip.h"
#include "town/TownMenu.h"
#include "town/TownScene.h"
#include "ui/MapScreen.h"
#include "ui/MessageBox.h"

#include <string>

int g_tavernSceneBeginCalls = 0;
int g_tavernSceneEndCalls = 0;
int g_tavernSceneStartAudioCalls = 0;
int g_tavernSceneStopAudioCalls = 0;
int g_tavernSceneFadeCalls = 0;
int g_tavernSceneChooseCalls = 0;
std::string g_tavernSceneIntro;

int g_talkedToInTavern = 0;
int g_curSpecialItemOffered = 0;
int g_curUpgradeOffered = 0;
int g_curRecruitableMen = 0;
int g_avgMajorCityPopulationLevel = 0;
char g_bOutOfPrison = 0;
int g_townMusicVariant = 0;
int g_townSceneModelChoice = TOWN_SCENE_TAVERN;
SceneModel* g_townSceneModel0 = NULL;
SceneModel* g_townSceneModel1 = NULL;
SceneModel* g_townSceneModels[TSC_COUNT] = {};
int g_tavernMenuCursorX = -1;
int g_tavernMenuCursorY = -1;
int g_tavernHighlightMask = 0;
int g_tavernRecruitResult = TAVERN_RECRUITS_ABSENT;
char g_townSceneDialogText[1024] = {};
int g_townSceneTextPending = 0;
int g_townSceneAnimation = TOWN_ANIM_NONE;
int g_sceneEndsBoxWait = SCENE_BOX_WAIT_NONE;
Sound2D* g_tavernRecruitsSpeech = NULL;
Sound2D* g_sceneSpeech = NULL;
float g_pendingScreenFlash = 0.0f;
LandscapeManager* g_pLandscapeManager = NULL;
bool g_bPirateHavenRelations = false;
const char g_textPirateHunter[] = "Pirate hunters are not welcome here.";
int g_screenId = 0;
int g_screenDepth = 0;
int g_screenStack[100] = {};

void ResetTavernSceneCapture() {
    g_tavernSceneBeginCalls = 0;
    g_tavernSceneEndCalls = 0;
    g_tavernSceneStartAudioCalls = 0;
    g_tavernSceneStopAudioCalls = 0;
    g_tavernSceneFadeCalls = 0;
    g_tavernSceneChooseCalls = 0;
    g_tavernSceneIntro.clear();
}

void BeginTownScene(int, int) {
    ++g_tavernSceneBeginCalls;
}

void EndTownScene() {
    ++g_tavernSceneEndCalls;
}

void PlayTownSceneAnimation(int animation) {
    g_townSceneAnimation = animation;
}

void SetTavernLighting(int) {}
unsigned int DrawTownScene() { return 0; }

int ChooseTavernPerson(int) {
    ++g_tavernSceneChooseCalls;
    g_tavernSceneIntro = g_strBuffer;
    return TC_Leave;
}

int GetRoomForMoreCrew() { return 0; }
int CommentAboutDaughterOrUpgradeOrGoods(int) { return 0; }
int CommentAboutNearbyVillainQuests(int) { return 0; }
int GetRoughDistanceToCity(int, int) { return 0; }
int GetRoughDistanceBetweenShips(int, int) { return 0; }
void SortTopPirates() {}
void AddCityFavorAndUpdateLog(int, int) {}
int GetCityProsperity(int) { return 100; }
void PushTownScreenState() {}
void SetMessagePicture(int, int) {}
void ShowMap(int, int, int, int, MapOverlayFn, bool, int) {}
void ShowShipRouteOnMap(const char*, int, int) {}
void PushCamera(NiCameraPtr) {}
void PopCamera() {}
void PushModelCamera(SceneModel*, const char*) {}
void ShowSnapPicture() {}
void CaptureSceneFade() { ++g_tavernSceneFadeCalls; }
void StartTavernSounds(int, int, bool, bool) { ++g_tavernSceneStartAudioCalls; }
void StopTavernSounds(bool, bool) { ++g_tavernSceneStopAudioCalls; }
void StartTownSounds(bool) {}
void StopTownSounds(bool) {}
void PlayTownAmbience(int) {}
void StopTownAmbience(float) {}
void QueueStopAllMusic(float) {}
void ReleaseSound2D(Sound2D** sound) {
    if (sound != NULL) *sound = NULL;
}
void ForgetSound2D(Sound2D** sound) {
    if (sound != NULL) *sound = NULL;
}

void SetInputFlushing(bool) {}
eDuelingSkill GetRandomDuelingSkill(bool) { return static_cast<eDuelingSkill>(0); }
eDuelingSkill g_enemySpecialMove = static_cast<eDuelingSkill>(0);
void StopSailingSounds() {}
void ReturnToSailingScreen(bool) {}
void StartLandSounds(bool) {}
void MaroonOnDesertIsland(int) {}
void StartSeaSounds(bool) {}
void RemoveShipFromFleet(int) {}
void SetGoodPrices(int) {}
void EndShipGroupMission(int, int) {}
void SpendTimeInPrison(int) {}
void PlayFoundPersonAnimationAndUpdateState(int, int, bool) {}
void UpdateCrewAndCargoAllocation(int, int) {}
void UpdateVillainQuestInfo(int) {}
int GetClosestVillainQuestInfo(int, int) { return 0; }
int GetVillainQuestInfo(int, int) { return 0; }
void ShowVillainQuestSummary(int) {}
int AddVillainQuest(eVillainQuestType, int, int, eVillain) { return 1; }
int CreateVillainShip(int, int) { return 30; }
int GiveMapPiece(eMapQuestType, int, int, int, bool) { return 0; }
DuelOutcome* Duel(int, DuelOutcome*, int, int, int, int, int, eVillain, int, SceneModel*, DuelOptions*) {
    return NULL;
}
