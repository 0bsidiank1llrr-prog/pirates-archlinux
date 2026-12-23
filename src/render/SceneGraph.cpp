#include "render/SceneGraph.h"

#include <float.h>
#include <stdlib.h>
#include <string.h>

#include <NiPSysEmitter.h>
#include <NiPSysEmitterCtlr.h>
#include <NiParticleSystem.h>
#include <NiShader.h>
#include <NiShaderFactory.h>
#include <NiTextureEffect.h>
#include <NiTexturingProperty.h>
#include <NiTriStripsData.h>

#include "render/EngineExtras.h"
#include "render/Renderer.h"

NiObject* FindObjectOfType(NiObject* root, const NiRTTI* type) {
    if (root->IsKindOf(type)) {
        return root;
    }
    NiObject* found = NULL;
    if (NiIsKindOf(NiAVObject, root)) {
        NiAVObject* object = NiDynamicCast(NiAVObject, root);
        NiTListIterator pos = object->GetPropertyList().GetHeadPos();
        while (pos != NULL) {
            found = FindObjectOfType(object->GetPropertyList().GetNext(pos), type);
            if (found != NULL) {
                return found;
            }
        }
    }
    if (NiIsKindOf(NiObjectNET, root)) {
        NiObjectNET* object = NiDynamicCast(NiObjectNET, root);
        for (NiTimeController* controller = object->GetControllers(); controller != NULL;
             controller = controller->GetNext()) {
            found = FindObjectOfType(controller, type);
            if (found != NULL) {
                return found;
            }
        }
    }
    if (NiIsKindOf(NiNode, root)) {
        NiNode* node = NiDynamicCast(NiNode, root);
        NiTListIterator pos = node->GetEffectList().GetHeadPos();
        while (pos != NULL) {
            found = FindObjectOfType(node->GetEffectList().GetNext(pos), type);
            if (found != NULL) {
                return found;
            }
        }
        for (unsigned int i = 0; i < node->GetArrayCount(); i++) {
            NiAVObject* child = node->GetAt(i);
            if (child != NULL) {
                found = FindObjectOfType(child, type);
                if (found != NULL) {
                    return found;
                }
            }
        }
    }
    return found;
}

bool AttachShaderTree(const char* shaderName, unsigned int implementation, NiAVObject* object) {
    bool result = true;
    if (object == NULL) {
        return result;
    }
    if (NiIsKindOf(NiGeometry, object)) {
        return NiShaderFactory::AttachShader(NiStaticCast(NiGeometry, object), shaderName, implementation);
    }
    if (NiIsKindOf(NiNode, object)) {
        NiNode* node = NiStaticCast(NiNode, object);
        for (unsigned int i = 0; i < node->GetArrayCount(); i++) {
            NiAVObject* child = node->GetAt(i);
            if (child != NULL) {
                result = AttachShaderTree(shaderName, implementation, child) && result;
            }
        }
    }
    return result;
}

bool DetachShaderTree(const char* shaderName, unsigned int implementation, NiAVObject* object) {
    bool result = true;
    if (object == NULL) {
        return result;
    }
    if (NiIsKindOf(NiGeometry, object)) {
        NiGeometry* geometry = NiDynamicCast(NiGeometry, object);
        NiShader* shader = geometry->GetShader();
        if (shader != NULL && strcmp(shader->GetName(), shaderName) == 0 &&
            shader->GetImplementation() == implementation) {
            return NiShaderFactory::DetachShader(geometry);
        }
        return result;
    }
    if (NiIsKindOf(NiNode, object)) {
        NiNode* node = NiStaticCast(NiNode, object);
        for (unsigned int i = 0; i < node->GetArrayCount(); i++) {
            NiAVObject* child = node->GetAt(i);
            if (child != NULL) {
                result = DetachShaderTree(shaderName, implementation, child) && result;
            }
        }
    }
    return result;
}

void SetPropertyTree(NiAVObject* object, NiProperty* property, const NiRTTI* type, bool replaceExisting,
    bool addMissing) {
    if (object != NULL && NiIsKindOf(NiNode, object)) {
        NiNode* node = NiStaticCast(NiNode, object);
        for (unsigned int i = 0; i < node->GetArrayCount(); i++) {
            NiAVObject* child = node->GetAt(i);
            if (child != NULL) {
                SetPropertyTree(child, property, type, replaceExisting, true);
            }
        }
    }
    if (!object->IsKindOf(type)) {
        return;
    }
    if (replaceExisting) {
        if (object->GetProperty(property->Type()) != NULL || addMissing) {
            object->RemoveProperty(property->Type());
            object->AttachProperty(property);
        }
    } else if (object->GetProperty(property->Type()) == NULL && addMissing) {
        object->AttachProperty(property);
    }
}

float GetLatestKeyTime(NiAVObject* object) {
    float latest = -FLT_MAX;
    if (object != NULL && NiIsKindOf(NiNode, object)) {
        NiNode* node = NiDynamicCast(NiNode, object);
        for (unsigned int i = 0; i < node->GetArrayCount(); i++) {
            NiAVObject* child = node->GetAt(i);
            if (child != NULL) {
                float time = GetLatestKeyTime(child);
                if (time > latest) {
                    latest = time;
                }
            }
        }
    }
    NiTListIterator pos = object->GetPropertyList().GetHeadPos();
    while (pos != NULL) {
        NiProperty* property = object->GetPropertyList().GetNext(pos);
        for (NiTimeController* controller = property->GetControllers(); controller != NULL;
             controller = controller->GetNext()) {
            if (controller->GetEndKeyTime() > latest) {
                latest = controller->GetEndKeyTime();
            }
        }
    }
    for (NiTimeController* controller = object->GetControllers(); controller != NULL;
         controller = controller->GetNext()) {
        if (controller->GetEndKeyTime() > latest) {
            latest = controller->GetEndKeyTime();
        }
    }
    return latest;
}

void PrecacheGeometryTree(NiAVObject* object, NiGeometryData::Consistency consistency, int compressFlags,
    int keepFlags, void* extraData, unsigned int bonesPerPartition, unsigned int bonesPerVertex) {
    if (object == NULL) {
        return;
    }
    if (NiIsKindOf(NiNode, object)) {
        NiNode* node = NiDynamicCast(NiNode, object);
        for (unsigned int i = 0; i < node->GetArrayCount(); i++) {
            NiAVObject* child = node->GetAt(i);
            if (child != NULL) {
                PrecacheGeometryTree(child, consistency, compressFlags, keepFlags, extraData, bonesPerPartition,
                    bonesPerVertex);
            }
        }
    }
    if (NiIsKindOf(NiGeometry, object)) {
        NiGeometry* geometry = NiStaticCast(NiGeometry, object);
        NiGeometryData* data = geometry->GetModelData();
        data->SetConsistency(consistency);
        if (compressFlags != -1) {
            data->SetCompressFlags(compressFlags);
        }
        if (keepFlags != -1) {
            data->SetKeepFlags(keepFlags);
        }
        g_spRenderer->PrecacheGeometry(geometry, 0, extraData, bonesPerPartition, bonesPerVertex);
    }
}

NiTriStrips* MergeTriStrips(NiTriStrips* first, NiTriStrips* second) {
    BakeWorldTransform(first, true);
    BakeWorldTransform(second, true);
    NiTriStripsData* firstData = NiStaticCast(NiTriStripsData, first->GetModelData());
    NiTriStripsData* secondData = NiStaticCast(NiTriStripsData, second->GetModelData());
    // One strip each: a strip of t triangles has t + 2 indices; two indices join the strips.
    unsigned short triangles = secondData->GetTriangleCount() + firstData->GetTriangleCount() + 4;
    unsigned short vertices = secondData->GetVertexCount() + firstData->GetVertexCount();
    unsigned short indexCount = (secondData->GetStripCount() + firstData->GetStripCount()) * 2 + 2 +
        secondData->GetTriangleCount() + firstData->GetTriangleCount();
    unsigned short secondStart = (firstData->GetStripCount() + 1) * 2 + firstData->GetTriangleCount();
    NiPoint3* positions = new NiPoint3[vertices];
    NiPoint3* normals = new NiPoint3[vertices];
    NiPoint2* textures = new NiPoint2[vertices];
    unsigned short* stripList = new unsigned short[indexCount];
    NiColorA* colors = new NiColorA[vertices];
    unsigned short* stripLengths = new unsigned short[1];
    unsigned short firstVertices = firstData->GetVertexCount();
    memcpy(positions, firstData->GetVertices(), firstData->GetVertexCount() * sizeof(NiPoint3));
    memcpy(positions + firstData->GetVertexCount(), secondData->GetVertices(),
        secondData->GetVertexCount() * sizeof(NiPoint3));
    memcpy(normals, firstData->GetNormals(), firstData->GetVertexCount() * sizeof(NiPoint3));
    memcpy(normals + firstData->GetVertexCount(), secondData->GetNormals(),
        secondData->GetVertexCount() * sizeof(NiPoint3));
    memcpy(textures, firstData->GetTextureSet(0), firstData->GetVertexCount() * sizeof(NiPoint2));
    memcpy(textures + firstData->GetVertexCount(), secondData->GetTextureSet(0),
        secondData->GetVertexCount() * sizeof(NiPoint2));
    memcpy(colors, firstData->GetColors(), firstData->GetVertexCount() * sizeof(NiColorA));
    memcpy(colors + firstData->GetVertexCount(), secondData->GetColors(),
        secondData->GetVertexCount() * sizeof(NiColorA));
    memcpy(stripList, firstData->GetStripLists(), (secondStart - 2) * sizeof(unsigned short));
    const unsigned short* secondStrip = secondData->GetStripLists();
    for (int i = 0; i < indexCount - secondStart; i++) {
        stripList[secondStart + i] = secondStrip[i] + firstVertices;
    }
    stripLengths[0] = indexCount;
    stripList[secondStart - 2] = stripList[secondStart - 3];
    stripList[secondStart - 1] = stripList[secondStart];
    return new NiTriStrips(vertices, positions, normals, colors, textures, 1, NiGeometryData::NBT_METHOD_NONE,
        triangles, 1, stripLengths, stripList);
}

NiTriBasedGeom* BakeWorldTransform(NiTriBasedGeom* geometry, bool inPlace) {
    NiTransform world = geometry->GetWorldTransform();
    NiPoint3* vertices;
    NiPoint3* normals;
    if (inPlace) {
        vertices = geometry->GetModelData()->GetVertices();
        normals = geometry->GetModelData()->GetNormals();
    } else {
        NiObjectPtr copy = geometry->CreateDeepCopy();
        geometry = NiDynamicCast(NiTriBasedGeom, copy);
        geometry->IncRefCount();
        vertices = geometry->GetModelData()->GetVertices();
        normals = geometry->GetModelData()->GetNormals();
    }
    for (unsigned int i = 0; i < geometry->GetModelData()->GetVertexCount(); i++) {
        vertices[i] = world.m_Translate + world.m_fScale * (world.m_Rotate * vertices[i]);
        normals[i] = world.m_Rotate * normals[i];
    }
    geometry->GetModelData()->SetConsistency(NiGeometryData::MUTABLE);
    geometry->GetModelData()->MarkAsChanged(NiGeometryData::VERTEX_MASK | NiGeometryData::NORMAL_MASK);
    geometry->GetModelData()->SetConsistency(NiGeometryData::STATIC);
    return geometry;
}

void DetachObjectsNamed(NiAVObject* object, const char* prefix, size_t length) {
    if (object != NULL && NiIsKindOf(NiNode, object)) {
        NiNode* node = NiDynamicCast(NiNode, object);
        for (int i = node->GetArrayCount() - 1; i >= 0; i--) {
            NiAVObject* child = node->GetAt(i);
            if (child != NULL) {
                DetachObjectsNamed(child, prefix, length);
            }
        }
    }
    if (object->GetName() != NULL && _strnicmp(object->GetName(), prefix, length) == 0 &&
        object->GetParent() != NULL) {
        object->GetParent()->DetachChild(object);
    }
}

void SetVisibleByName(NiAVObject* object, const char* prefix, size_t length, bool visible) {
    if (object != NULL && NiIsKindOf(NiNode, object)) {
        NiNode* node = NiDynamicCast(NiNode, object);
        for (int i = node->GetArrayCount() - 1; i >= 0; i--) {
            NiAVObject* child = node->GetAt(i);
            if (child != NULL) {
                SetVisibleByName(child, prefix, length, visible);
            }
        }
    }
    if (object->GetName() != NULL && _strnicmp(object->GetName(), prefix, length) == 0 &&
        object->GetParent() != NULL) {
        object->SetAppCulled(!visible);
    }
}

void ShowNumberedNodes(NiAVObject* object, const char* prefix, size_t length, int first, int last) {
    if (strncmp(object->GetName(), prefix, length) == 0) {
        int number = atoi(object->GetName() + length);
        if (number >= first && number <= last) {
            object->SetAppCulled(false);
        } else {
            object->SetAppCulled(true);
        }
    }
    if (NiIsKindOf(NiNode, object)) {
        NiNode* node = NiStaticCast(NiNode, object);
        for (unsigned int i = 0; i < node->GetArrayCount(); i++) {
            NiAVObject* child = node->GetAt(i);
            if (child != NULL) {
                ShowNumberedNodes(child, prefix, length, first, last);
            }
        }
    }
}

void DetachEnvironmentMaps(NiAVObject* object) {
    if (object == NULL || !NiIsKindOf(NiNode, object)) {
        return;
    }
    NiNode* node = NiDynamicCast(NiNode, object);
    NiTListIterator pos = node->GetEffectList().GetHeadPos();
    while (pos != NULL) {
        NiDynamicEffect* effect = node->GetEffectList().GetNext(pos);
        if (effect != NULL && NiIsKindOf(NiTextureEffect, effect) &&
            NiStaticCast(NiTextureEffect, effect)->GetTextureType() == NiTextureEffect::ENVIRONMENT_MAP) {
            effect->DetachAllAffectedNodes();
            effect->GetParent()->DetachChild(effect);
        }
    }
    for (int i = node->GetArrayCount() - 1; i >= 0; i--) {
        NiAVObject* child = node->GetAt(i);
        if (child != NULL) {
            DetachEnvironmentMaps(child);
        }
    }
}

void RemoveTextureMap(NiAVObject* object, int map) {
    if (object != NULL && NiIsKindOf(NiNode, object)) {
        NiNode* node = NiDynamicCast(NiNode, object);
        for (int i = node->GetArrayCount() - 1; i >= 0; i--) {
            NiAVObject* child = node->GetAt(i);
            if (child != NULL) {
                RemoveTextureMap(child, map);
            }
        }
    }
    NiTexturingProperty* texturing =
        NiStaticCast(NiTexturingProperty, object->GetProperty(NiProperty::TEXTURING));
    if (texturing == NULL) {
        return;
    }
    if (map == TM_BASE) {
        texturing->SetBaseMap(NULL);
    } else if (map == TM_DARK) {
        texturing->SetDarkMap(NULL);
    } else if (map == TM_DETAIL) {
        texturing->SetDetailMap(NULL);
    } else if (map == TM_GLOSS) {
        texturing->SetGlossMap(NULL);
    } else if (map == TM_GLOW) {
        texturing->SetGlowMap(NULL);
    } else if (map == TM_DECAL) {
        texturing->SetDecalMap(0, NULL);
    } else if (map == TM_SHADER) {
        texturing->SetShaderMap(0, NULL);
    }
}

void StripTangentSpace(NiAVObject* object) {
    if (object == NULL) {
        return;
    }
    if (NiIsKindOf(NiNode, object)) {
        NiNode* node = NiDynamicCast(NiNode, object);
        for (int i = node->GetArrayCount() - 1; i >= 0; i--) {
            NiAVObject* child = node->GetAt(i);
            if (child != NULL) {
                StripTangentSpace(child);
            }
        }
    }
    if (!NiIsKindOf(NiGeometry, object)) {
        return;
    }
    NiGeometryData* data = NiStaticCast(NiGeometry, object)->GetModelData();
    if (data->GetNormals() == NULL ||
        data->GetNormalBinormalTangentMethod() != NiGeometryData::NBT_METHOD_ATI) {
        return;
    }
    unsigned short vertexCount = data->GetVertexCount();
    NiPoint3* normals = new NiPoint3[vertexCount];
    memcpy(normals, data->GetNormals(), data->GetVertexCount() * sizeof(NiPoint3));
    data->Replace(data->GetVertexCount(), data->GetVertices(), normals, data->GetColors(), data->GetTextures(),
                  data->GetTextureSets(), NiGeometryData::NBT_METHOD_NONE);
}

// ---- Scene functors

void TraverseScene(NiObject* object, SceneFunctor* functor, unsigned int flags, int order) {
    if (!functor->Enter(object)) {
        return;
    }
    if (order == ST_VISIT_BEFORE_CHILDREN) {
        functor->Visit(object);
    }
    if (object != NULL && NiIsKindOf(NiNode, object)) {
        NiNode* node = NiDynamicCast(NiNode, object);
        for (unsigned int i = 0; i < node->GetArrayCount(); i++) {
            NiAVObject* child = node->GetAt(i);
            if (child != NULL) {
                TraverseScene(child, functor, flags, order);
            }
        }
    }
    if ((flags & STF_PROPERTIES) && object != NULL && NiIsKindOf(NiAVObject, object)) {
        NiPropertyList& properties = NiDynamicCast(NiAVObject, object)->GetPropertyList();
        NiTListIterator pos = properties.GetHeadPos();
        while (pos != NULL) {
            functor->Visit(properties.GetNext(pos));
        }
    }
    if ((flags & STF_EFFECTS) && object != NULL && NiIsKindOf(NiNode, object)) {
        const NiDynamicEffectList& effects = NiDynamicCast(NiNode, object)->GetEffectList();
        NiTListIterator pos = effects.GetHeadPos();
        while (pos != NULL) {
            functor->Visit(effects.GetNext(pos));
        }
    }
    if ((flags & STF_CONTROLLERS) && object != NULL && NiIsKindOf(NiObjectNET, object)) {
        for (NiTimeController* controller = NiDynamicCast(NiObjectNET, object)->GetControllers(); controller != NULL;
             controller = controller->GetNext()) {
            functor->Visit(controller);
        }
    }
    if (order == ST_VISIT_AFTER_CHILDREN) {
        functor->Visit(object);
    }
}

void MoveUpFunctor::Visit(NiObject* object) {
    if (object == NULL || !NiIsKindOf(NiAVObject, object) || !object->IsKindOf(m_pType)) {
        return;
    }
    bool moved;
    if (m_kMoved.GetAt(object, moved)) {
        return;
    }
    NiAVObject* moving = NiDynamicCast(NiAVObject, object);
    NiNode* parent = moving->GetParent();
    if (parent == NULL) {
        return;
    }
    NiNode* target = parent;
    for (unsigned int level = m_levels; level != 0; level--) {
        if (target->GetParent() != NULL) {
            target = target->GetParent();
        } else if (m_bStopAtRoot) {
            return;
        }
    }
    target->AttachChild(moving, false);
    if (m_bMoveProperties) {
        NiTListIterator pos = parent->GetPropertyList().GetHeadPos();
        while (pos != NULL) {
            NiProperty* property = parent->GetPropertyList().GetNext(pos);
            if (property != NULL) {
                target->RemoveProperty(property->Type());
                target->AttachProperty(property);
            }
        }
    }
    m_kMoved.SetAt(object, true);
}

void ParticleSystemFunctor::Visit(NiObject* object) {
    if (object == NULL || !NiIsKindOf(NiParticleSystem, object)) {
        return;
    }
    NiParticleSystem* system = NiDynamicCast(NiParticleSystem, object);
    if (m_bSetWorldSpace) {
        system->SetWorldSpace(m_bWorldSpace);
    }
    if (m_bReset) {
        system->ResetParticleSystem();
    }
    if (m_bRunUp) {
        float time = FLT_MAX;
        NiParticleSystemAccess::FindMinBeginKeyTime(system, time);
        if (time < m_runUpEnd) {
            do {
                system->Update(time, true);
                time += m_runUpStep;
            } while (time < m_runUpEnd);
        }
    }
    if (m_bRemoveEmitters) {
        for (unsigned int i = 0; i < system->GetModifierCount(); i++) {
            NiPSysModifier* modifier = system->GetModifierAt(i);
            if (modifier != NULL && NiIsKindOf(NiPSysEmitter, modifier)) {
                system->RemoveModifier(system->GetModifierAt(i));
                i--;
            }
        }
        NiTimeController* controller = system->GetControllers();
        while (controller != NULL) {
            NiTimeController* next = controller->GetNext();
            if (NiIsKindOf(NiPSysEmitterCtlr, controller)) {
                system->RemoveController(controller);
            }
            controller = next;
        }
    }
}
