#ifndef RENDER_TIMEDEFFECTS_H
#define RENDER_TIMEDEFFECTS_H

#include <NiAVObject.h>
#include <NiTPointerList.h>

#include "game/GameGlobals.h"
#include "game/GameTypes.h"
#include "render/FShadowManager.h"
#include "render/SceneModel.h"

class Sound3D;

enum {
    TIMED_EFFECT_STATE_CAPACITY = 3,
};

enum eTimedEffectFlags {
    TEF_FrameTime = 0x1,  // ages with the frame's time even when the list's time is overridden
};

// A scene model played at a place for a time (0x5c bytes). Its animation states are a queue: the first plays until
// its duration ends, then the next. The model is placed and drawn each frame by UpdateTimedEffects; its sound, if it
// has one, follows it.
struct TimedEffect {
    SceneModel* model;
    SceneModel* placed;      // what drawing the model returned this frame
    NiAVObject* attachedTo;  // NULL, or the node the effect moves with (AnimateTimedEffects)
    int x;
    int y;
    int z;
    int angleX;
    int angleY;
    int angleZ;
    int size;                // percent
    float ageMs;             // into the first state
    float rate;              // 1 = real time
    unsigned int flags;      // eTimedEffectFlags
    Sound3D* sound;
    int soundId;             // -1 for none
    bool bSoundStarted;
    int stateCount;
    int states[TIMED_EFFECT_STATE_CAPACITY];              // the animation played; -1 the model's own
    float stateDurationsMs[TIMED_EFFECT_STATE_CAPACITY];  // -1 for no end
};

// The scene's timed effects, plus a time in ms the next update uses instead of the frame's (-1 for none).
struct TimedEffectList {
    TimedEffectList() : overrideMs(-1) {
    }

    NiTPointerList<TimedEffect*> effects;
    int overrideMs;
};

extern TimedEffectList g_timedEffects;

// Queues an animation state to play for durationMs (-1: until another is queued, starting at a random age). A state
// without an end that was queued last is replaced.
void QueueTimedEffectState(TimedEffect* effect, int state, int durationMs);
// Removes the effects of the model (only those attached to the node, unless it is NULL).
void RemoveTimedEffectsOfModel(TimedEffectList* list, SceneModel* model, NiAVObject* attachedTo);
// Removes the effects attached to the node (none for NULL).
void RemoveTimedEffectsAttachedTo(TimedEffectList* list, NiAVObject* attachedTo);
// The first effect of the model (attached to the node, unless it is NULL), or NULL.
TimedEffect* FindTimedEffect(TimedEffectList* list, SceneModel* model, NiAVObject* attachedTo);
// Removes every effect.
void ClearTimedEffects(TimedEffectList* list);
// A new effect playing the model's own animation for durationMs (-1: no end, from a random age), at ratePercent
// of real time, with the sound soundId (-1 for none). The list owns it.
TimedEffect* AddTimedEffect(TimedEffectList* list, SceneModel* model, NiAVObject* attachedTo, int x, int y, int z,
                            int angleX, int angleY, int angleZ, int size, int durationMs, int ratePercent,
                            int soundId);
// The same, attached to nothing.
TimedEffect* AddTimedEffect(TimedEffectList* list, SceneModel* model, int x, int y, int z, int angleX, int angleY,
                            int angleZ, int size, int durationMs, int ratePercent, int soundId);
// Releases the effect's sound (waiting until the audio thread has taken every queued command), unlinks and deletes
// the effect.
void RemoveTimedEffect(TimedEffectList* list, TimedEffect* effect);
// Removes every effect of g_timedEffects that plays the model. Inline in the original (SceneModel::Unload, the end
// of the tavern scene).
__forceinline void RemoveTimedEffectsPlaying(SceneModel* model)
{
    if (!g_timedEffects.effects.IsEmpty()) {
        NiTListIterator pos = g_timedEffects.effects.GetHeadPos();
        while (pos != NULL) {
            TimedEffect* effect = g_timedEffects.effects.GetNext(pos);
            if (effect->model == model) {
                RemoveTimedEffect(&g_timedEffects, effect);
                g_bUpdateEffects = 1;
            }
        }
    }
}
// Moves the attached effects with their nodes and runs the scene update on every effect's model.
void AnimateTimedEffects(TimedEffectList* list);
// Ages the effects by dt (seconds, or the list's override) times their rate and draws them; one past its state's
// duration goes to its next state, or is removed when it has none. Starts and moves the effects' sounds.
void UpdateTimedEffects(TimedEffectList* list, float dt);

enum {
    SCREEN_FLASH_CAPTURE_SIZE = 0x400,
};

// The full-screen transition: the scene captured into a texture and shown on an interface quad, over a black quad,
// both fading out. One object, made by InitEngine (g_pScreenFlash) and deleted by ShutdownEngine.
struct ScreenFlash {
    ScreenFlash() : duration(0), elapsed(0), paused(false), capture(NULL), quad0(NULL), quad1(NULL) {
    }
    ~ScreenFlash() {
        if (capture != NULL) {
            delete capture;
            capture = NULL;
        }
        if (quad0 != NULL) {
            delete quad0;
            quad0 = NULL;
        }
        if (quad1 != NULL) {
            delete quad1;
            quad1 = NULL;
        }
    }

    // The flash's length and the time it has run, in the units UpdateScreenFlash is given. (The names are an
    // earlier reading; menu/PauseMenu.cpp uses them: rename to duration / elapsed with it.)
    float duration;
    float elapsed;
    bool paused;               // holds the flash where it is
    RenderTexture* capture;   // NULL while no flash runs
    SceneModel* quad0;        // shows the capture
    SceneModel* quad1;        // plain black
};
extern ScreenFlash* g_pScreenFlash;

// Captures the scene now and starts the flash.
void StartScreenFlash(ScreenFlash* flash, float duration);
// Advances and draws the flash; at its end the capture and the quads are freed.
void UpdateScreenFlash(ScreenFlash* flash, float dt);
#ifdef PIRATES_MODERN
// The flash UpdateScreenFlash advanced this frame, drawn over the finished frame (after the widgets and the aspect
// bars, before the present) straight with Direct3D: the black, then the capture pixel for pixel, at the fading alpha.
// Nothing when no flash is drawn this frame.
void DrawScreenFlashOverlay();
#endif

#ifdef PIRATES_MODERN
// Scene fades (user, 2026-11-13, docs/features/DECISIONS.md): the screen flash's cross-fade, for 0.25 s, where the
// original cuts between town scenes (the card and the tavern, merchant, shipwright, both ways). One capture per fade,
// nothing on other frames. Config.ini [Modern] SceneFades (1 on, 0 the original's cuts).
extern bool g_bSceneFades;
// Scene fades' captures made (one per fade; a test counter).
extern unsigned int g_sceneFadeCaptures;
// A quarter of the original's sea -> town card fade (user, 2026-11-13: "Make them really quick").
const float SCENE_FADE_SECONDS = 0.25f;
// Whether a scene fade may start: scene fades on, and no flash of the original's running or about to start
// (g_pendingScreenFlash > 0, g_leaderSceneFlash).
bool CanStartSceneFade();
// Leaving a scene, after its last frame and before it is torn down: that frame is drawn once more into the screen
// flash's capture (FrameRender's DrawLastFrame) and the cross-fade starts over whatever is drawn next. Going into
// a scene the caller arms the original's way instead (ArmSceneFade) and draws one more frame of the outgoing screen.
// Reads no random numbers and changes no game state; nothing when CanStartSceneFade says no.
void CaptureSceneFade();
// Going into a scene: the next frame presented starts a scene fade from itself (g_pendingScreenFlash). The caller has
// checked CanStartSceneFade.
void ArmSceneFade();
#endif

#endif
