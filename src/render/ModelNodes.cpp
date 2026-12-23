#include "render/ModelNodes.h"

#include <stdio.h>
#include <windows.h>

#include <NiNode.h>
#include <NiTexturingProperty.h>

#include "game/GameGlobals.h"
#include "render/HudDraw.h"
#include "render/Renderer.h"
#include "render/SceneGraph.h"
#include "render/SceneModel.h"
#include "render/TimedEffects.h"

void PlayEffectAtNode(SceneModel* model, const char* nodeName, SceneModel* effect, int durationMs, int size,
                      int ratePercent) {
    if (effect == NULL || nodeName == NULL) {
        return;
    }
    NiAVObject* node = model->GetRoot()->GetObjectByName(nodeName);
    if (node == NULL) {
        return;
    }
    NiPoint3 position = node->GetWorldTranslate();
    NiMatrix3 rotation = node->GetWorldRotate();
    float angleZ;
    float angleX;
    float angleY;
    rotation.ToEulerAnglesZXY(angleZ, angleX, angleY);
    // The effect takes binary angles and gets the radians cast to int: it is never turned. Kept, not fixed: the effects
    // were made for that, and their dummies are turned (the duel's window break 180 degrees, axes swapped).
    AddTimedEffect(&g_timedEffects, effect, NULL, (int)position.x, (int)position.y, (int)position.z, (int)angleZ,
                   (int)angleX, (int)angleY, size, durationMs, ratePercent, -1);
}

void AttachEffectToNode(SceneModel* model, const char* nodeName, SceneModel* effect, int durationMs, int size,
                        int ratePercent) {
    if (effect == NULL || nodeName == NULL) {
        return;
    }
    NiAVObject* node = model->GetRoot()->GetObjectByName(nodeName);
    if (node == NULL || !NiIsKindOf(NiNode, node)) {
        return;
    }
    AddTimedEffect(&g_timedEffects, effect, node, 0, 0, 0, 0, 0, 0, size, durationMs, ratePercent, -1);
}

bool AttachNifAtNode(SceneModel* model, const char* nodeName, const char* path, bool replace) {
    NiAVObject* node = model->GetRoot()->GetObjectByName(nodeName);
    if (node != NULL) {
        NiNode* loaded = LoadNif(path);
        if (loaded != NULL) {
            return AttachAtNode(node, model, loaded, replace);
        }
    }
    return false;
}

bool AttachAtNode(NiAVObject* object, SceneModel* model, NiAVObject* child, bool replace) {
    if (object == NULL) {
        return false;
    }
    NiNode* node = NiDynamicCast(NiNode, object);
    if (node == NULL) {
        return false;
    }
    if (replace) {
        model->EmptyNode(node);
    }
    node->AttachChild(child, true);
    if (g_bIsSlowMachine) {
        StripEnvironmentMaps(node);
        DetachEnvironmentMaps(node);
        if (NiIsKindOf(NiNode, node)) {
            NiNode* parent = NiDynamicCast(NiNode, node);
            for (int i = (int)parent->GetArrayCount() - 1; i >= 0; i--) {
                NiAVObject* attached = parent->GetAt(i);
                if (attached != NULL) {
                    RemoveTextureMap(attached, TM_GLOSS);
                }
            }
        }
        NiTexturingProperty* property = (NiTexturingProperty*)node->GetProperty(NiProperty::TEXTURING);
        if (property != NULL) {
            property->SetGlossMap(NULL);
        }
    }
    model->FindShadowCasters(child);
    model->SetUpTrail(child);
    model->RebindAnimations();
    return true;
}

NiPoint3 GetNodePosition(SceneModel* model, const char* nodeName) {
    while (model->GetRoot() == NULL) {
        Sleep(10);
    }
    NiAVObject* node = model->GetRoot()->GetObjectByName(nodeName);
    if (node != NULL) {
        return node->GetWorldTranslate();
    }
    return NiPoint3::ZERO;
}

void AttachEffectToDummies(SceneModel* model, const char* dummyName, SceneModel* effect, int size, int soundId) {
    if (effect == NULL || dummyName == NULL) {
        return;
    }
    bool more = true;
    for (int i = 1; more && i < 100; i++) {
        char name[128];
        sprintf(name, "dummy_%s_%02d", dummyName, i);
        NiAVObject* node = model->GetRoot()->GetObjectByName(name);
        if (node != NULL && NiIsKindOf(NiNode, node)) {
            TimedEffect* timed = AddTimedEffect(&g_timedEffects, effect, node, 0, 0, 0, 0, 0, 0, size, -1, 100,
                                                soundId);
            if (timed != NULL) {
                timed->flags |= TEF_FrameTime;
            }
        } else {
            more = false;
        }
    }
}

void RemoveEffectFromDummies(SceneModel* model, const char* dummyName, SceneModel* effect) {
    if (effect == NULL || dummyName == NULL) {
        return;
    }
    bool more = true;
    for (int i = 1; more && i < 100; i++) {
        char name[128];
        sprintf(name, "dummy_%s_%02d", dummyName, i);
        NiAVObject* node = model->GetRoot()->GetObjectByName(name);
        if (node != NULL && NiIsKindOf(NiNode, node)) {
            RemoveTimedEffectsOfModel(&g_timedEffects, effect, node);
        } else {
            more = false;
        }
    }
}

TimedEffect* FindDummyEffect(const char* dummyName, int index, SceneModel* effect, SceneModel* model) {
    if (effect == NULL || dummyName == NULL) {
        return NULL;
    }
    char name[128];
    sprintf(name, "dummy_%s_%02d", dummyName, index);
    NiAVObject* node = model->GetRoot()->GetObjectByName(name);
    if (node != NULL && NiIsKindOf(NiNode, node)) {
        return FindTimedEffect(&g_timedEffects, effect, node);
    }
    return NULL;
}

void SetDummyEffectsState(SceneModel* model, const char* dummyName, SceneModel* effect, int state) {
    if (effect == NULL || dummyName == NULL) {
        return;
    }
    bool more = true;
    for (int i = 1; more && i < 100; i++) {
        char name[128];
        sprintf(name, "dummy_%s_%02d", dummyName, i);
        NiAVObject* node = model->GetRoot()->GetObjectByName(name);
        if (node != NULL && NiIsKindOf(NiNode, node)) {
            TimedEffect* timed = FindTimedEffect(&g_timedEffects, effect, node);
            if (timed != NULL) {
                QueueTimedEffectState(timed, state, -1);
            }
        } else {
            more = false;
        }
    }
}
