#include "dance/DanceSupport.h"

#include <windows.h>

#include <NiMain.h>

#include "audio/AudioControl.h"
#include "audio/AudioScripts.h"
#include "audio/GameAudio.h"
#include "core/Angles.h"
#include "game/GameGlobals.h"
#include "game/ShipSpawn.h"
#include "input/Input.h"
#include "render/FrameRender.h"
#include "render/HudDraw.h"
#include "render/Reflection.h"
#include "render/Renderer.h"
#include "render/SceneLighting.h"
#include "render/SceneModel.h"
#include "render/Sky.h"
#ifdef PIRATES_MODERN
#include "ui/PadLegend.h"
#include "ui/PadSkip.h"
#endif

bool PlayDanceCamera(int animation, SceneModel* player, SceneModel* daughter, SceneModel* ballroom,
                     Reflection* floorReflection)
{
    SceneModelPtr spCamera;
    bool completed = true;
    if (animation < DANCE_CAMERA_OUTRO_FAILED) {
        spCamera = new SceneModel(g_spCutsceneRoot, "dance_intro_camera.kfm", 0, 0, 0, 0, -1, 0, 0, 0, 0, 0);
    } else {
        spCamera = new SceneModel(g_spCutsceneRoot, "dance_outro_camera.kfm", 0, 0, 0, 0, -1, 0, 0, 0, 0, 0);
    }
#ifdef PIRATES_BUGFIX
    // Without the camera model nothing was pushed to pop, and the loop below would read the null model.
    if (spCamera == NULL) {
        return false;
    }
    PushModelCamera(spCamera, "Camera01");
#else
    if (spCamera != NULL) {
        PushModelCamera(spCamera, "Camera01");
    } else {
        PopCamera();
    }
#endif
    SetCameraNearFar(g_spCamera, 1.0f, 50000.0f);
    SceneModelPtr spLetterbox = CreateLetterbox();
    QueueStopAllMusic(1.0f);
    switch (animation) {
        case DANCE_CAMERA_INTRO:
            PrepareMusic(S2D_Dance_Tuning, -1, -1, -1);
            StartPreparedMusic();
            break;
        case DANCE_CAMERA_OUTRO_FAILED:
            PrepareMusic(S2D_Dance_DanceOutroPoor, -1, -1, -1);
            StartPreparedMusic();
            break;
        case DANCE_CAMERA_OUTRO:
            PrepareMusic(S2D_Dance_DanceOutroFair, -1, -1, -1);
            StartPreparedMusic();
            break;
        case DANCE_CAMERA_OUTRO_BEST:
            PrepareMusic(S2D_Dance_DanceOutroGood, -1, -1, -1);
            StartPreparedMusic();
            break;
    }
#ifdef PIRATES_MODERN
    PadLegendScope legend("<A> Skip");
#endif
    int last = animation + 1;
    for (int i = animation; i < last; ++i) {
#ifdef PIRATES_MODERN
        // Exact ms into the camera's animation: whole ones held the pose above 1000 frames a second.
        double timeMs = 0.0;
        int duration = (int)(spCamera->GetAnimationDuration(i) * 1000.0f);
        double start = g_currentScaledInputLogTimeMs;
#else
        int timeMs = 0;
        int duration = (int)(spCamera->GetAnimationDuration(i) * 1000.0f);
        int start = (int)(g_currentScaledInputLogTimeSecs * 1000.0f);
#endif
        if (duration > 0) {
            do {
                int key = GetRawInput(NULL);
#ifdef PIRATES_MODERN
                if (key == VK_ESCAPE || key == VK_SPACE || key == VK_RETURN || g_clickButton != 0 || g_bQuitting
                    || IsPadSkipKey(key)) {
#else
                if (key == VK_ESCAPE || key == VK_SPACE || key == VK_RETURN || g_clickButton != 0 || g_bQuitting) {
#endif
                    if (g_bMusicPlaying) {
                        ReleaseSound2D(&g_musicSound);
                        g_bMusicPlaying = false;
                    }
                    completed = false;
                    i = last;
                    break;
                }
                ballroom->Draw(0, 0, 0, MakeEulerRotation(0.0f, 0.0f, 0.0f), 100, i, timeMs);
                if (player->GetAnimation(i) != NULL) {
                    player->Draw(0, 0, 0, MakeEulerRotation(0.0f, 0.0f, 0.0f), 100, i, timeMs);
                }
                if (daughter->GetAnimation(i) != NULL) {
                    daughter->Draw(0, 0, 0, MakeEulerRotation(0.0f, 0.0f, 0.0f), 100, i, timeMs);
                }
                spCamera->Draw(0, 0, 0, MakeEulerRotation(0.0f, 0.0f, 0.0f), 100, -1, 0);
                spCamera->SetAnimationTime(i, timeMs);
                spCamera->Animate();
                spCamera->m_bDrawn = false;
                unsigned int vertexShader;
                unsigned int pixelShader;
                GetSupportedShaderVersions(&vertexShader, &pixelShader);
                if (pixelShader > 10) {
                    floorReflection->m_spScene->AttachChild(g_spActorRoot, true);
#ifdef PIRATES_MODERN
                    // The transforms only, not the controllers (as scene/TownInterior.cpp's study): set to
                    // time 0, the dancers showed it on frames sharing a millisecond with the last (none at 10 ms).
                    floorReflection->m_spScene->Update(0.0f, false);
#else
                    floorReflection->m_spScene->Update(0.0f, true);
#endif
                    floorReflection->m_spScene->AttachChild(g_spSetRoot, true);
#ifdef PIRATES_MODERN
                    floorReflection->m_spScene->Update(0.0f, false);
#else
                    floorReflection->m_spScene->Update(0.0f, true);
#endif
                    NiAVObject* floorShader = g_spSetRoot->GetObjectByName("f_br_floor_shader");
                    floorShader->SetAppCulled(true);
                    floorReflection->Render(ballroom->GetRoot());
                    floorShader->SetAppCulled(false);
                    floorReflection->m_spScene->DetachChild(g_spActorRoot);
#ifdef PIRATES_MODERN
                    floorReflection->m_spScene->Update(0.0f, false);
#else
                    floorReflection->m_spScene->Update(0.0f, true);
#endif
                    floorReflection->m_spScene->DetachChild(g_spSetRoot);
#ifdef PIRATES_MODERN
                    floorReflection->m_spScene->Update(0.0f, false);
#else
                    floorReflection->m_spScene->Update(0.0f, true);
#endif
                    g_spSceneRoot->AttachChild(g_spActorRoot, true);
                    g_spSceneRoot->AttachChild(g_spSetRoot, true);
                    g_spSceneRoot->UpdateEffects();
                }
                DrawLetterbox(spLetterbox);
                RenderFrame(false, 0.0f, NULL);
                // The camera runs on the clock; the modern build paces frames with vertical sync and the frame-rate
                // limit (render/FramePacing.h), and Sleep(5) could take up to the system timer's 15.6 ms.
#ifndef PIRATES_MODERN
                Sleep(5);
#endif
#ifdef PIRATES_MODERN
                timeMs = g_currentScaledInputLogTimeMs - start;
#else
                timeMs = -start - (int)(g_currentScaledInputLogTimeSecs * -1000.0f);
#endif
            } while (timeMs < duration);
        }
    }
    PopCamera();
    return completed;
}
