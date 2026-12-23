#include "render/TimedEffects.h"

#include <stdlib.h>
#include <string.h>

#include "audio/AudioManager.h"
#include "audio/GameAudio.h"
#include "game/GameGlobals.h"
#include "game/GameState.h"
#include "game/ShipSpawn.h"
#include "render/EngineExtras.h"
#include "render/FrameRender.h"
#include "render/Renderer.h"
#include "render/SceneModelSetup.h"
#include "render/Widescreen.h"

TimedEffectList g_timedEffects;
ScreenFlash* g_pScreenFlash;

// A start age for a state without an end, so that effects of the same model do not play in step.
static inline float RandomTimedEffectAgeMs() {
    return (rand() % 1000) * 10.0f;
}

// Drops the first state; the next starts from age 0.
static inline void PopTimedEffectState(TimedEffect* effect) {
    memmove(&effect->states[0], &effect->states[1], (TIMED_EFFECT_STATE_CAPACITY - 1) * sizeof(int));
    memmove(&effect->stateDurationsMs[0], &effect->stateDurationsMs[1], (TIMED_EFFECT_STATE_CAPACITY - 1) * sizeof(float));
    effect->ageMs = 0.0f;
    effect->stateCount--;
}

// ---- The timed effects

void QueueTimedEffectState(TimedEffect* effect, int state, int durationMs) {
    int slot = effect->stateCount;
#ifdef PIRATES_BUGFIX
    // With no state queued the original reads stateDurationsMs[-1] (states[2] as a float).
    if (slot > 0 && effect->stateDurationsMs[slot - 1] == -1.0f) {
#else
    if (effect->stateDurationsMs[slot - 1] == -1.0f) {
#endif
        slot--;
    }
    if (slot == TIMED_EFFECT_STATE_CAPACITY) {
        if (effect->stateCount != 0) {
            PopTimedEffectState(effect);
        }
        slot = effect->stateCount - 1;
    }
    if (slot < TIMED_EFFECT_STATE_CAPACITY) {
        effect->stateDurationsMs[slot] = (float)durationMs;
        effect->states[slot] = state;
        effect->stateCount = slot + 1;
        if (slot == 0) {
            if (durationMs == -1) {
                effect->ageMs = RandomTimedEffectAgeMs();
            } else {
                effect->ageMs = 0.0f;
            }
        }
    }
}

void RemoveTimedEffectsOfModel(TimedEffectList* list, SceneModel* model, NiAVObject* attachedTo) {
    if (!list->effects.IsEmpty()) {
        NiTListIterator pos = list->effects.GetHeadPos();
        while (pos != NULL) {
            TimedEffect* effect = list->effects.GetNext(pos);
            if (effect->model == model && (attachedTo == NULL || attachedTo == effect->attachedTo)) {
                RemoveTimedEffect(list, effect);
                g_bUpdateEffects = 1;
            }
        }
    }
}

void RemoveTimedEffectsAttachedTo(TimedEffectList* list, NiAVObject* attachedTo) {
    if (attachedTo != NULL && !list->effects.IsEmpty()) {
        NiTListIterator pos = list->effects.GetHeadPos();
        while (pos != NULL) {
            TimedEffect* effect = list->effects.GetNext(pos);
            if (attachedTo == effect->attachedTo) {
                RemoveTimedEffect(list, effect);
                g_bUpdateEffects = 1;
            }
        }
    }
}

TimedEffect* FindTimedEffect(TimedEffectList* list, SceneModel* model, NiAVObject* attachedTo) {
    if (!list->effects.IsEmpty()) {
        NiTListIterator pos = list->effects.GetHeadPos();
        while (pos != NULL) {
            TimedEffect* effect = list->effects.GetNext(pos);
            if (effect->model == model && (attachedTo == NULL || attachedTo == effect->attachedTo)) {
                return effect;
            }
        }
    }
    return NULL;
}

void ClearTimedEffects(TimedEffectList* list) {
    while (!list->effects.IsEmpty()) {
        RemoveTimedEffect(list, list->effects.GetHead());
    }
    list->effects.RemoveAll();
    g_bUpdateEffects = 1;
}

TimedEffect* AddTimedEffect(TimedEffectList* list, SceneModel* model, NiAVObject* attachedTo, int x, int y, int z,
                            int angleX, int angleY, int angleZ, int size, int durationMs, int ratePercent,
                            int soundId) {
    TimedEffect* effect = new TimedEffect;
    if (effect != NULL) {
        effect->model = model;
        effect->placed = NULL;
        effect->attachedTo = attachedTo;
        effect->x = x;
        effect->y = y;
        effect->z = z;
        effect->angleX = angleX;
        effect->angleY = angleY;
        effect->angleZ = angleZ;
        effect->size = size;
        effect->ageMs = 0.0f;
        effect->rate = ratePercent * 0.01f;
        effect->flags = 0;
        effect->sound = NULL;
        effect->soundId = soundId;
        effect->bSoundStarted = false;
        effect->stateCount = 1;
        effect->states[0] = -1;
        effect->stateDurationsMs[0] = (float)durationMs;
        if (durationMs == -1) {
            effect->ageMs = RandomTimedEffectAgeMs();
        }
        list->effects.AddTail(effect);
    }
    return effect;
}

TimedEffect* AddTimedEffect(TimedEffectList* list, SceneModel* model, int x, int y, int z, int angleX, int angleY,
                            int angleZ, int size, int durationMs, int ratePercent, int soundId) {
    return AddTimedEffect(list, model, NULL, x, y, z, angleX, angleY, angleZ, size, durationMs, ratePercent, soundId);
}

void RemoveTimedEffect(TimedEffectList* list, TimedEffect* effect) {
    if (effect == NULL) {
        return;
    }
    if (effect->bSoundStarted && effect->soundId != -1) {
        if (effect->sound != NULL) {
            ReleaseSound3D(&effect->sound);
        }
        effect->soundId = -1;
        effect->bSoundStarted = false;
        // The release is queued with the handle's address, which dies with the effect.
        while (g_audioManager.m_queue.Pending() != 0) {
            Sleep(1);
        }
    }
    list->effects.Remove(effect);
    effect->model->m_pLitNode = NULL;
    delete effect;
}

void AnimateTimedEffects(TimedEffectList* list) {
    if (list->effects.IsEmpty()) {
        return;
    }
    NiTListIterator pos = list->effects.GetHeadPos();
    while (pos != NULL) {
        TimedEffect* effect = list->effects.GetNext(pos);
        if (effect->attachedTo != NULL) {
            NiAVObject* root = effect->placed->GetRoot();
            NiAVObject* parent = effect->attachedTo;
            root->SetTranslate(root->GetTranslate() * parent->GetWorldRotate() + parent->GetWorldTranslate());
            root->SetRotate(root->GetRotate() * parent->GetWorldRotate());
            UpdateDownwardPassVisible(root, effect->ageMs * 0.001f, true);
        } else {
            UpdateDownwardPassVisible(effect->placed->GetRoot(), effect->ageMs * 0.001f, true);
        }
    }
}

void UpdateTimedEffects(TimedEffectList* list, float dt) {
    float listDt = dt;
    int overrideMs = list->overrideMs;
    if (overrideMs != -1) {
        list->overrideMs = -1;
        listDt = overrideMs * 0.001f;
    }
    if (list->effects.IsEmpty()) {
        return;
    }
    NiTListIterator pos = list->effects.GetHeadPos();
    while (pos != NULL) {
        TimedEffect* effect = list->effects.GetNext(pos);
        effect->ageMs += ((effect->flags & TEF_FrameTime) ? dt : listDt) * effect->rate * 1000.0f;
        if (effect->stateDurationsMs[0] != -1.0f && effect->ageMs > effect->stateDurationsMs[0]) {
            if (effect->stateCount == 0) {
                RemoveTimedEffect(list, effect);
                continue;
            }
            PopTimedEffectState(effect);
        }
        int timeMs = (int)effect->ageMs;
        SceneModel* placed;
        if (effect->model == NULL) {
            placed = NULL;
        } else {
            effect->model->m_bLightsScene = true;
            placed = DrawModelAt(effect->model, effect->x, effect->y, effect->z, effect->angleX, effect->angleY,
                                  effect->angleZ, effect->states[0], timeMs, effect->size);
        }
        effect->placed = placed;
        placed->m_flags &= ~SMF_NEEDS_UPDATE;
        if (!effect->bSoundStarted) {
            if (effect->soundId != -1) {
                QueuePlaySound3D(effect->soundId, effect->model->GetRoot()->GetWorldTranslate(), -1, -1, -1, -1,
                          &effect->sound, -1.0f, -1);
                effect->bSoundStarted = true;
            }
        } else {
            g_audioManager.SetSound3DPosition(true, effect->soundId, &effect->sound,
                                              effect->model->GetRoot()->GetWorldTranslate());
        }
    }
}

// ---- The screen flash

#ifdef PIRATES_MODERN
// A scene fade is armed (ArmSceneFade) for the next StartScreenFlash.
static bool s_bSceneFadeArmed;
// A scene fade's capture was just made: its first update adds no time. A scene is built or torn down between the
// capture and the next frame, and that frame's time (often longer than the whole fade) would end the fade before it
// was ever drawn.
static bool s_bSceneFadeFirstFrame;

// StartScreenFlash's capture, made when no flash runs (CaptureSceneFade's too).
static void MakeScreenFlashCapture(ScreenFlash* flash) {
    flash->capture = new RenderTexture;
    // Modern resolutions: captured at the back buffer's size (vanilla: 1024 x 1024), so the frame fades out as sharp
    // as it was shown; at vanilla's size if that target cannot be made (a capture without a texture would fade from
    // white).
    unsigned int captureWidth;
    unsigned int captureHeight;
    GetFrameCaptureSize(&captureWidth, &captureHeight);
    // Widescreen: with the frame's black bars, as it was presented.
    flash->capture->Create(DrawSceneWithAspectBars, captureWidth, captureHeight);
    if (flash->capture->GetTexture() == NULL) {
        flash->capture->Create(DrawSceneWithAspectBars, SCREEN_FLASH_CAPTURE_SIZE, SCREEN_FLASH_CAPTURE_SIZE);
    }
    // No HUD quads (quad0 / quad1 stay NULL): DrawScreenFlashOverlay draws the capture over the finished frame.
}

// UpdateScreenFlash's fading alpha (0..255) for this frame's DrawScreenFlashOverlay; -1 when it draws nothing.
static int s_screenFlashOverlayAlpha = -1;

void DrawScreenFlashOverlay() {
    int alpha = s_screenFlashOverlayAlpha;
    s_screenFlashOverlayAlpha = -1;
    ScreenFlash* flash = g_pScreenFlash;
    LPDIRECT3DDEVICE9 device = GetD3DDevice();
    if (alpha < 0 || flash == NULL || flash->capture == NULL || flash->capture->GetTexture() == NULL ||
        device == NULL) {
        return;
    }
    LPDIRECT3DSURFACE9 surface = GetRenderedTextureSurface(flash->capture->GetTexture());
    LPDIRECT3DSURFACE9 target = NULL;
    if (surface == NULL || FAILED(device->GetRenderTarget(0, &target)) || target == NULL) {
        return;
    }
    D3DSURFACE_DESC targetDesc;
    D3DSURFACE_DESC captureDesc;
    HRESULT described = target->GetDesc(&targetDesc);
    target->Release();
    LPDIRECT3DTEXTURE9 texture = NULL;
    if (FAILED(described) || FAILED(surface->GetDesc(&captureDesc)) ||
        FAILED(surface->GetContainer(IID_IDirect3DTexture9, (void**)&texture)) || texture == NULL) {
        return;
    }
    IDirect3DStateBlock9* saved = NULL;
    if (FAILED(device->CreateStateBlock(D3DSBT_ALL, &saved)) || FAILED(device->BeginScene())) {
        if (saved != NULL) {
            saved->Release();
        }
        texture->Release();
        return;
    }
    // Pixel centres on texel centres (Direct3D 9's half-pixel offset): a capture of the screen's size lands 1:1,
    // sampled POINT; a smaller one (vanilla's 1024 x 1024, a power-of-two target) is the whole frame, stretched.
    bool exact = captureDesc.Width == targetDesc.Width && captureDesc.Height == targetDesc.Height;
    struct Vertex {
        float x, y, z, rhw;
        DWORD colour;
        float u, v;
    };
    float right = (float)targetDesc.Width - 0.5f;
    float bottom = (float)targetDesc.Height - 0.5f;
    DWORD black = (DWORD)alpha << 24;
    DWORD white = black | 0xffffff;
    Vertex quad[2][4] = {
        {{-0.5f, -0.5f, 0.0f, 1.0f, black, 0.0f, 0.0f}, {right, -0.5f, 0.0f, 1.0f, black, 1.0f, 0.0f},
         {-0.5f, bottom, 0.0f, 1.0f, black, 0.0f, 1.0f}, {right, bottom, 0.0f, 1.0f, black, 1.0f, 1.0f}},
        {{-0.5f, -0.5f, 0.0f, 1.0f, white, 0.0f, 0.0f}, {right, -0.5f, 0.0f, 1.0f, white, 1.0f, 0.0f},
         {-0.5f, bottom, 0.0f, 1.0f, white, 0.0f, 1.0f}, {right, bottom, 0.0f, 1.0f, white, 1.0f, 1.0f}},
    };
    D3DVIEWPORT9 viewport = {0, 0, targetDesc.Width, targetDesc.Height, 0.0f, 1.0f};
    device->SetViewport(&viewport);
    device->SetVertexShader(NULL);
    device->SetPixelShader(NULL);
    device->SetFVF(D3DFVF_XYZRHW | D3DFVF_DIFFUSE | D3DFVF_TEX1);
    device->SetRenderState(D3DRS_ZENABLE, D3DZB_FALSE);
    device->SetRenderState(D3DRS_ZWRITEENABLE, FALSE);
    device->SetRenderState(D3DRS_STENCILENABLE, FALSE);
    device->SetRenderState(D3DRS_SCISSORTESTENABLE, FALSE);
    device->SetRenderState(D3DRS_CULLMODE, D3DCULL_NONE);
    device->SetRenderState(D3DRS_FILLMODE, D3DFILL_SOLID);
    device->SetRenderState(D3DRS_LIGHTING, FALSE);
    device->SetRenderState(D3DRS_FOGENABLE, FALSE);
    device->SetRenderState(D3DRS_ALPHATESTENABLE, FALSE);
    device->SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
    device->SetRenderState(D3DRS_SEPARATEALPHABLENDENABLE, FALSE);
    device->SetRenderState(D3DRS_BLENDOP, D3DBLENDOP_ADD);
    device->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
    device->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
    device->SetRenderState(D3DRS_COLORWRITEENABLE, 0xf);
    device->SetRenderState(D3DRS_SRGBWRITEENABLE, FALSE);
    device->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG2);
    device->SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
    device->SetTextureStageState(0, D3DTSS_TEXCOORDINDEX, 0);
    device->SetTextureStageState(0, D3DTSS_TEXTURETRANSFORMFLAGS, D3DTTFF_DISABLE);
    device->SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_DISABLE);
    device->SetTextureStageState(1, D3DTSS_ALPHAOP, D3DTOP_DISABLE);
    D3DTEXTUREFILTERTYPE filter = exact ? D3DTEXF_POINT : D3DTEXF_LINEAR;
    device->SetSamplerState(0, D3DSAMP_MINFILTER, filter);
    device->SetSamplerState(0, D3DSAMP_MAGFILTER, filter);
    device->SetSamplerState(0, D3DSAMP_MIPFILTER, D3DTEXF_NONE);
    device->SetSamplerState(0, D3DSAMP_ADDRESSU, D3DTADDRESS_CLAMP);
    device->SetSamplerState(0, D3DSAMP_ADDRESSV, D3DTADDRESS_CLAMP);
    device->SetSamplerState(0, D3DSAMP_SRGBTEXTURE, FALSE);
    // As vanilla's two quads: the plain one black, then the capture white (its texture unchanged), both at the
    // fading alpha.
    device->SetTexture(0, NULL);
    device->SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG2);
    device->SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
    device->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP, 2, quad[0], sizeof(Vertex));
    device->SetTexture(0, texture);
    device->SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
    device->SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
    device->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP, 2, quad[1], sizeof(Vertex));
    device->EndScene();
    saved->Apply();
    saved->Release();
    texture->Release();
}
#endif

void StartScreenFlash(ScreenFlash* flash, float duration) {
    flash->duration = duration;
    flash->elapsed = 0.0f;
    if (flash->capture == NULL) {
#ifdef PIRATES_MODERN
        MakeScreenFlashCapture(flash);
#else
        flash->capture = new RenderTexture;
        flash->capture->Create(DrawScene, SCREEN_FLASH_CAPTURE_SIZE, SCREEN_FLASH_CAPTURE_SIZE);
        flash->quad0 = new SceneModel(NULL, SMF_NONE, g_spInterfaceRoot, 0, 0, g_interfaceWidth, g_interfaceHeight, 0x80ffffff,
                                      0, 0, 0, 0);
        SetQuadTexture(flash->quad0, flash->capture->GetTexture());
        flash->quad1 = new SceneModel(NULL, SMF_NONE, g_spInterfaceRoot, 0, 0, g_interfaceWidth, g_interfaceHeight, 0x80ffffff,
                                      0, 0, 0, 0);
#endif
    }
    PushScreenState(g_screenId | SCREEN_DRAW_BACKDROP);
    flash->capture->Render(0.0f);
    PopScreenState();
#ifdef PIRATES_MODERN
    s_bSceneFadeFirstFrame = s_bSceneFadeArmed;
    s_bSceneFadeArmed = false;
#endif
}

void UpdateScreenFlash(ScreenFlash* flash, float dt) {
    if (flash->capture == NULL || flash->paused) {
        return;
    }
#ifdef PIRATES_MODERN
    if (s_bSceneFadeFirstFrame) {
        s_bSceneFadeFirstFrame = false;
        dt = 0.0f;
    }
#endif
    flash->elapsed += dt;
    if (flash->elapsed < flash->duration) {
#ifdef PIRATES_MODERN
        // Drawn by DrawScreenFlashOverlay over the whole finished frame. Vanilla's quads are HUD models: on a wide
        // or odd screen their rectangle (whole interface units) is not the screen's, so the frame faded out a pixel
        // off and resampled, and the widgets (drawn after the HUD) showed through the fade at full strength.
        s_screenFlashOverlayAlpha = (int)((1.0f - flash->elapsed / flash->duration) * 255.0f);
#else
        // The capture's quad is white (its texture unchanged), the plain one black: both at the fading alpha.
        unsigned int alpha = (int)((1.0f - flash->elapsed / flash->duration) * 255.0f) << 24;
        SetQuadColour(flash->quad0, alpha | 0xffffff);
        SetQuadColour(flash->quad1, alpha);
        DrawHudModelAt(flash->quad1, 0, 0, 100);
        DrawHudModelAt(flash->quad0, 0, 0, 100);
#endif
        return;
    }
    delete flash->capture;
    flash->capture = NULL;
    if (flash->quad0 != NULL) {
        delete flash->quad0;
        flash->quad0 = NULL;
    }
#ifdef PIRATES_BUGFIX
    // The black quad was never freed; the next StartScreenFlash made another over it.
    if (flash->quad1 != NULL) {
        delete flash->quad1;
        flash->quad1 = NULL;
    }
#endif
}

#ifdef PIRATES_MODERN
// ---- Scene fades (user, 2026-11-13: "Add them anyway yes")

bool g_bSceneFades = true;
unsigned int g_sceneFadeCaptures;

bool CanStartSceneFade() {
    // Never over the original's own fades: one running, one the next frame starts, or a leader scene's. Nor once the
    // window is closing: a screen left by the quit is torn down under the capture's draw (a crash, leaving the merchant).
    return g_bSceneFades && !g_bQuitting && g_pScreenFlash != NULL && g_pScreenFlash->capture == NULL && g_pendingScreenFlash <= 0.0f &&
           g_leaderSceneFlash == 0.0f;
}

void CaptureSceneFade() {
    if (!CanStartSceneFade()) {
        return;
    }
    ScreenFlash* flash = g_pScreenFlash;
    MakeScreenFlashCapture(flash);
    flash->duration = SCENE_FADE_SECONDS;
    flash->elapsed = 0.0f;
    if (flash->capture->GetTexture() == NULL) {
        // No target to draw into: the cut, as the original.
        flash->elapsed = flash->duration;
        UpdateScreenFlash(flash, 0.0f);
        return;
    }
    // The last frame drawn once more into the capture, as StartScreenFlash draws the frame just presented.
    flash->capture->m_draw = DrawLastFrame;
    PushScreenState(g_screenId | SCREEN_DRAW_BACKDROP);
    flash->capture->Render(0.0f);
    PopScreenState();
    flash->capture->m_draw = DrawSceneWithAspectBars;
    s_bSceneFadeFirstFrame = true;
    g_sceneFadeCaptures++;
}

void ArmSceneFade() {
    g_pendingScreenFlash = SCENE_FADE_SECONDS;
    s_bSceneFadeArmed = true;
}
#endif