#include "scene/WeddingAndLostCity.h"

#include <windows.h>

#include <NiCamera.h>
#include <NiMain.h>

#include "audio/AudioControl.h"
#include "audio/GameAudio.h"
#include "battle/BattleSetup.h"
#include "core/Angles.h"
#include "game/GameGlobals.h"
#include "game/GameState.h"
#include "game/GameTypes.h"
#include "game/ShipSpawn.h"
#include "input/Input.h"
#include "render/FrameRender.h"
#include "render/HudDraw.h"
#include "render/ModelParts.h"
#include "render/SceneLighting.h"
#include "render/SceneModel.h"
#include "render/SceneModelSetup.h"
#include "render/Sky.h"
#include "scene/CrewModels.h"
#include "scene/TownInterior.h"
#ifdef PIRATES_MODERN
#include "ui/PadLegend.h"
#include "ui/PadSkip.h"
#endif

// The cutscenes' screen id.
static const int SCREEN_ID_CUTSCENE = SCREEN_DRAW_ALL & ~SCREEN_DRAW_WIDGETS;
// Before the scene's text (g_strBuffer) is shown in the letterbox, in ms.
static const int CUTSCENE_CAPTION_DELAY_MS = 4000;

// The camera ranges of the wedding and the lost city.
static const float WEDDING_NEAR_PLANE = 0.01f;
static const float LOST_CITY_NEAR_PLANE = 0.1f;
static const float CUTSCENE_FAR_PLANE = 100000.0f;
// The fade of the music that plays before the wedding's, in seconds.
static const float WEDDING_MUSIC_FADE_S = 2.0f;
// The wedding camera's animations, 3001 to 3005; the lost city's, 101 and 102.
static const int WEDDING_ANIM_FIRST = 3001;
static const int WEDDING_ANIM_END = 3006;
static const int LOST_CITY_ANIM_FIRST = 101;
static const int LOST_CITY_ANIM_END = 103;

static inline bool CutsceneSkipKey(int key)
{
#ifdef PIRATES_MODERN
    if (IsPadSkipKey(key)) {
        return true;
    }
#endif
    return key == VK_ESCAPE || key == VK_SPACE || key == VK_RETURN || g_clickButton != 0 || g_bQuitting;
}

void PlayWeddingScene(int cityIndex, SceneModel* player, SceneModel* bride)
{
    if (g_bQuitting) {
        return;
    }
    QueueStopAllMusic(WEDDING_MUSIC_FADE_S);
    PrepareMusic(S2D_Generic_Wedding, -1, -1, -1);
    g_bWeddingMusicPlaying = 1;
    WaitCursor waitCursor;
    bool createdModels = false;
    PushWorldLightsOff();
    PushScreenState(SCREEN_ID_CUTSCENE);
    bool wasPaused = (g_gameFlags & GF_Paused) != 0;
    g_gameFlags &= ~GF_Paused;
    SceneModelPtr spLetterbox = CreateLetterbox();
    if (player == NULL || bride == NULL) {
        createdModels = true;
        player = LoadCharacterModel(g_spActorRoot, "pc_govm.kfm", 0, 0, 0, 0, MODEL_WHITE, 0, 0, 0, 0, 0);
        char cityNation = g_cityStats[cityIndex].nation;
        if (cityNation < NAT_Pirate) {
            int promotion = (unsigned char)g_player.promotions[cityNation];
            eRank rank;
            if (promotion < R_None) {
                rank = R_None;
            } else if (promotion > R_Duke) {
                rank = R_Duke;
            } else {
                rank = (eRank)promotion;
            }
            DressPlayerModel(player, rank, (eNation)cityNation, g_player.aging);
        } else {
            DressPlayerModel(player, R_None, (eNation)g_player.allegiance, g_player.aging);
        }
        bride = CreateDaughterModel(cityIndex, (cityIndex & 1) + 1, g_cities[cityIndex].daughterBeauty % 3,
                                    DAUGHTER_POSE_GOVERNOR);
    }
    SceneModelPtr spBackground = new SceneModel("wed_background.nif", 0, g_spSetRoot, 0, 0, 0, 0,
                                                MODEL_WHITE, 0, 0, 0, 0);
    SceneModelPtr spAbbot = new SceneModel("wed_abbott.kfm", 0, g_spActorRoot, 0, 0, 0, 0, MODEL_WHITE, 0,
                                           0, 0, 0);
    SceneModelPtr spPetals = new SceneModel("wed_swords_petals.kfm", 0, g_spActorRoot, 0, 0, 0, 0,
                                            MODEL_WHITE, 0, 0, 0, 0);
    SceneModelPtr spSplashes = new SceneModel("fx_fountain_splashes.nif", 0, g_spActorRoot, 0, 0, 0, 0,
                                              MODEL_WHITE, 0, 0, 0, 0);
    float savedNear;
    float savedFar;
    GetCameraNearFar(g_spCamera, &savedNear, &savedFar);
    SceneModelPtr spCamera = new SceneModel("wed_cam.kfm", 0, g_spSetRoot, 0, 0, 0, 0, MODEL_WHITE, 0, 0,
                                            0, 0);
    PushSceneCamera(spCamera, "Camera All");
    SetCameraNearFar(g_spCamera, WEDDING_NEAR_PLANE, CUTSCENE_FAR_PLANE);
    spCamera->GetRoot();
    AttachEffectToDummies(spBackground, "fx_fountain_splashes", spSplashes, 100, -1);
    spBackground->SetLitNode(g_spActorRoot);
    int captionMs = 0;
    if (g_strBuffer[0] != '\0') {
        captionMs = CUTSCENE_CAPTION_DELAY_MS - (int)(g_currentScaledInputLogTimeSecs * -1000.0f);
    }
#ifdef PIRATES_MODERN
    PadLegendScope legend("<A> Skip");
#endif
    StartPreparedMusic();
    for (int animation = WEDDING_ANIM_FIRST; animation < WEDDING_ANIM_END; animation++) {
#ifdef PIRATES_MODERN
        // Exact ms into the animations: whole ones held the pose above 1000 frames a second.
        double timeMs = 0.0;
#else
        int timeMs = 0;
#endif
        int durationMs = (int)(spCamera->GetAnimationDuration(animation) * 1000.0f);
#ifdef PIRATES_MODERN
        double startMs = g_currentScaledInputLogTimeMs;
#else
        int startMs = (int)(g_currentScaledInputLogTimeSecs * 1000.0f);
#endif
        if (durationMs >= 0) {
            do {
                if (CutsceneSkipKey(GetRawInput(NULL))) {
                    if (g_bMusicPlaying) {
                        ReleaseSound2D(&g_musicSound);
                        g_bMusicPlaying = false;
                    }
                    g_bWeddingMusicPlaying = 0;
                    g_bLeavePortMusicArmed = 1;
                    animation = WEDDING_ANIM_END;
                    break;
                }
                spBackground->Draw(0, 0, 0, MakeEulerRotation(0.0f, 0.0f, 0.0f), 100, 0, timeMs);
                player->Draw(0, 0, 0, MakeEulerRotation(0.0f, 0.0f, 0.0f), 100, animation, timeMs);
                bride->Draw(0, 0, 0, MakeEulerRotation(0.0f, 0.0f, 0.0f), 100, animation, timeMs);
                spAbbot->Draw(0, 0, 0, MakeEulerRotation(0.0f, 0.0f, 0.0f), 100, animation, timeMs);
                spPetals->Draw(0, 0, 0, MakeEulerRotation(0.0f, 0.0f, 0.0f), 100, animation, timeMs);
                PoseSceneCamera(spCamera, animation, timeMs);
                DrawLetterbox(spLetterbox);
                if (captionMs != 0 && captionMs <= (int)(g_currentScaledInputLogTimeSecs * 1000.0f)) {
                    g_hudTextSize = 100;
                    DrawLetterboxCaption(g_strBuffer);
                }
                RenderFrame(false, 0.0f, NULL);
                // The modern build paces frames at the present (render/FramePacing.h).
#ifndef PIRATES_MODERN
                Sleep(5);
#endif
#ifdef PIRATES_MODERN
                timeMs = g_currentScaledInputLogTimeMs - startMs;
#else
                timeMs = -startMs - (int)(g_currentScaledInputLogTimeSecs * -1000.0f);
#endif
            } while (timeMs <= durationMs);
        }
    }
    if (createdModels) {
        delete player;
        delete bride;
    }
    spBackground->ClearLitNode(g_spActorRoot);
    RemoveEffectFromDummies(spBackground, "fx_fountain_splashes", spSplashes);
    PopCamera();
    SetCameraNearFar(g_spCamera, savedNear, savedFar);
    spSplashes = NULL;
    spPetals = NULL;
    spAbbot = NULL;
    spBackground = NULL;
    spCamera = NULL;
    if (wasPaused) {
        g_gameFlags |= GF_Paused;
    }
    PopScreenState();
    PopWorldLights();
    g_bUpdateEffects = 1;
}

void PlayLostCityScene(SceneModel* player)
{
    if (g_bQuitting) {
        return;
    }
    QueueStopAllMusic(1.0f);
    PrepareMusic(S2D_Generic_FindLostCity, -1, -1, -1);
    WaitCursor waitCursor;
    bool wasPaused = (g_gameFlags & GF_Paused) != 0;
    g_gameFlags &= ~GF_Paused;
    PushScreenState(SCREEN_ID_CUTSCENE);
    bool createdPlayer = false;
    PushWorldLightsOff();
    SceneModelPtr spLetterbox = CreateLetterbox();
    if (player == NULL) {
        createdPlayer = true;
        player = LoadCharacterModel(g_spActorRoot, "pc_lost_city.kfm", 0, 0, 0, 0, MODEL_WHITE, 0, 0, 0, 0,
                                    0);
    }
    SceneModel* firstMate = new SceneModel("firstmate_lost_city.kfm", SMF_BACKGROUND, g_spActorRoot, 0, 0, 0, 0,
                                           MODEL_WHITE, 0, 0, 0, 0);
    SceneModel* crewman0 = CreateCrewmanModel(CREWMAN_LOST_CITY, 0, CREWMAN_NO_SEED, NULL, NULL, NULL, -1,
                                              g_spActorRoot);
    SceneModel* crewman1 = CreateCrewmanModel(CREWMAN_LOST_CITY, 1, CREWMAN_NO_SEED, NULL, NULL, NULL, -1,
                                              g_spActorRoot);
    SceneModel* city = new SceneModel("lost_city.nif", SMF_BACKGROUND, g_spSetRoot, 0, 0, 0, 0,
                                      MODEL_WHITE, 0, 0, 0, 0);
    SceneModel* camera = new SceneModel("cam_lost_city.kfm", SMF_BACKGROUND, g_spSetRoot, 0, 0, 0, 0,
                                        MODEL_WHITE, 0, 0, 0, 0);
    PushSceneCamera(camera, "Camera All");
#ifdef PIRATES_MODERN
    // Widescreen: the sky is a painted 4:3 backdrop plane (lt_background.dds); wider, the bare background shows beside
    // it. Shown at 4:3 with black beside, as the paintings. Vanilla has a 4:3 screen.
    SetSceneAspectCap(g_cameraDepth, STANDARD_ASPECT);
#endif
    SetCameraNearFar(g_spCamera, LOST_CITY_NEAR_PLANE, CUTSCENE_FAR_PLANE);
    city->SetLitNode(g_spActorRoot);
    int captionMs = 0;
    if (g_strBuffer[0] != '\0') {
        captionMs = CUTSCENE_CAPTION_DELAY_MS - (int)(g_currentScaledInputLogTimeSecs * -1000.0f);
    }
    camera->GetRoot();
    city->GetRoot()->Update(0.0f, true);
    NiPoint3 shadowPoint;
    shadowPoint = GetNodePosition(city, "shadow_01");
    city->m_shadowPoint = shadowPoint;
    player->m_shadowPoint = shadowPoint;
    firstMate->m_shadowPoint = shadowPoint;
    crewman0->m_shadowPoint = shadowPoint;
    crewman1->m_shadowPoint = shadowPoint;
#ifdef PIRATES_MODERN
    PadLegendScope legend("<A> Skip");
#endif
    StartPreparedMusic();
    for (int animation = LOST_CITY_ANIM_FIRST; animation < LOST_CITY_ANIM_END; animation++) {
#ifdef PIRATES_MODERN
        // Exact ms into the animations: whole ones held the pose above 1000 frames a second.
        double timeMs = 0.0;
#else
        int timeMs = 0;
#endif
        int durationMs = (int)(camera->GetAnimationDuration(animation) * 1000.0f);
#ifdef PIRATES_MODERN
        double startMs = g_currentScaledInputLogTimeMs;
#else
        int startMs = (int)(g_currentScaledInputLogTimeSecs * 1000.0f);
#endif
        if (durationMs > 0) {
            do {
                if (CutsceneSkipKey(GetRawInput(NULL))) {
                    if (g_bMusicPlaying) {
                        ReleaseSound2D(&g_musicSound);
                        g_bMusicPlaying = false;
                    }
                    animation = LOST_CITY_ANIM_END;
                    break;
                }
                city->Draw(0, 0, 0, MakeEulerRotation(0.0f, 0.0f, 0.0f), 100, 0, timeMs);
                player->Draw(0, 0, 0, MakeEulerRotation(0.0f, 0.0f, 0.0f), 100, animation, timeMs);
                firstMate->Draw(0, 0, 0, MakeEulerRotation(0.0f, 0.0f, 0.0f), 100, animation, timeMs);
                crewman0->Draw(0, 0, 0, MakeEulerRotation(0.0f, 0.0f, 0.0f), 100, animation, timeMs);
                crewman1->Draw(0, 0, 0, MakeEulerRotation(0.0f, 0.0f, 0.0f), 100, animation, timeMs);
                PoseSceneCamera(camera, animation, timeMs);
                DrawLetterbox(spLetterbox);
                if (captionMs != 0 && captionMs <= (int)(g_currentScaledInputLogTimeSecs * 1000.0f)) {
                    DrawLetterboxCaption(g_strBuffer);
                }
                RenderFrame(false, 0.0f, NULL);
                // The modern build paces frames at the present (render/FramePacing.h).
#ifndef PIRATES_MODERN
                Sleep(5);
#endif
#ifdef PIRATES_MODERN
                timeMs = g_currentScaledInputLogTimeMs - startMs;
#else
                timeMs = -startMs - (int)(g_currentScaledInputLogTimeSecs * -1000.0f);
#endif
            } while (timeMs < durationMs);
        }
    }
    if (wasPaused) {
        g_gameFlags |= GF_Paused;
    }
    PopScreenState();
    PopWorldLights();
    g_bUpdateEffects = 1;
    city->ClearLitNode(g_spActorRoot);
    PopCamera();
    delete camera;
    delete city;
    delete firstMate;
    delete crewman0;
    delete crewman1;
    if (createdPlayer) {
        delete player;
    }
}
