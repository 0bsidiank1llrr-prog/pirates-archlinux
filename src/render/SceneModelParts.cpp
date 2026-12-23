// SceneModel's members that work on the loaded model's parts: its lights, layers, particles, quads and attachments.
#include "render/SceneModel.h"

#include <ctype.h>
#include <stdio.h>
#include <string.h>

#include <NiAlphaProperty.h>
#include <NiBillboardNode.h>
#include <NiBound.h>
#include <NiGeometry.h>
#include <NiLight.h>
#include <NiMaterialProperty.h>
#include <NiOldParticle.h>
#include <NiParticle.h>
#include <NiStringExtraData.h>
#include <NiTextureTransform.h>
#include <NiTexturingProperty.h>
#include <NiTriStrips.h>
#include <NiTriStripsData.h>
#include <NiZBufferProperty.h>

#include "core/Angles.h"
#include "core/Remarks.h"
#include "game/GameGlobals.h"
#include "render/FTrail.h"
#include "render/HudDraw.h"
#include "render/InterfaceTexture.h"
#include "render/TimedEffects.h"
#include "terrain/LandscapeConfig.h"

// DrawProjected's plane: 9 x 9 vertices in its strips' order, each (column + 1, row) in heightmap samples from the
// sample the model stands on.
static const int PROJECTED_PLANE_VERTICES = 9 * 9;
static const signed char s_projectedPlaneGrid[PROJECTED_PLANE_VERTICES][2] = {
    {5, -5}, {5, -4}, {4, -5}, {4, -4}, {3, -5}, {3, -4}, {2, -5}, {2, -4}, {1, -5}, {1, -4}, {0, -5}, {0, -4},
    {-1, -5}, {-1, -4}, {-2, -5}, {-2, -4}, {-3, -5}, {-3, -4}, {5, -3}, {4, -3}, {3, -3}, {2, -3}, {1, -3},
    {0, -3}, {-1, -3}, {-2, -3}, {-3, -3}, {5, -2}, {4, -2}, {3, -2}, {2, -2}, {1, -2}, {0, -2}, {-1, -2},
    {-2, -2}, {-3, -2}, {5, -1}, {4, -1}, {3, -1}, {2, -1}, {1, -1}, {0, -1}, {-1, -1}, {-2, -1}, {-3, -1},
    {5, 0}, {4, 0}, {3, 0}, {2, 0}, {1, 0}, {0, 0}, {-1, 0}, {-2, 0}, {-3, 0}, {5, 1}, {4, 1}, {3, 1}, {2, 1},
    {1, 1}, {0, 1}, {-1, 1}, {-2, 1}, {-3, 1}, {5, 2}, {4, 2}, {3, 2}, {2, 2}, {1, 2}, {0, 2}, {-1, 2}, {-2, 2},
    {-3, 2}, {-3, 3}, {-2, 3}, {-1, 3}, {0, 3}, {1, 3}, {2, 3}, {3, 3}, {4, 3}, {5, 3},
};
// The texture width assumed when DrawProjected keeps the plane's texture.
static const int PROJECTED_TEXTURE_WIDTH = 512;
// The texture spans five heightmap samples.
static const float PROJECTED_TEXTURE_PER_SAMPLE = 0.2f;
// The plane's bound, in heightmap rows.
static const float PROJECTED_BOUND_RADIUS = 6.0f;
// The texture's scale (smaller draws it larger): PROJECTED_SCALE_MAX at size 0, down by PROJECTED_SCALE_RANGE over
// 100 percent, at least PROJECTED_SCALE_MIN.
static const float PROJECTED_SCALE_MAX = 2.35f;
static const float PROJECTED_SCALE_RANGE = 1.35f;
static const float PROJECTED_SCALE_MIN = 1.0f;
// The model's height over the ground's reference (the plane's vertices are at the terrain's height below it).
static const float PROJECTED_MODEL_Z = 30.0f;

SceneModel* SceneModel::DrawQuad(int x0, int y0, int z0, int x1, int y1, int z1, int x2, int y2, int z2, int x3,
                                 int y3, int z3, int u0, int v0, int u1, int v1, int u2, int v2, int u3, int v3,
                                 unsigned int colour0, unsigned int colour1, unsigned int colour2,
                                 unsigned int colour3) {
    SceneModel* instance = GetFreeInstance(true);
    if (instance != this) {
        return instance->DrawQuad(x0, y0, z0, x1, y1, z1, x2, y2, z2, x3, y3, z3, u0, v0, u1, v1, u2, v2, u3, v3,
                                  colour0, colour1, colour2, colour3);
    }
    Attach(100);
    NiTriStrips* quad = NiDynamicCast(NiTriStrips, m_pRoot->GetAt(0));
    NiGeometryData* data = quad->GetModelData();
    NiColorA* colours = data->GetColors();
    NiPoint3* vertices = data->GetVertices();
    NiPoint2* uvs = data->GetTextures();
    // The strip's vertex order is corner 1, 0, 2, 3.
    colours[1] = ArgbToColor(colour0);
    colours[0] = ArgbToColor(colour1);
    colours[2] = ArgbToColor(colour2);
    colours[3] = ArgbToColor(colour3);
    vertices[1] = NiPoint3((float)x0, (float)y0, (float)z0);
    vertices[0] = NiPoint3((float)x1, (float)y1, (float)z1);
    vertices[2] = NiPoint3((float)x2, (float)y2, (float)z2);
    vertices[3] = NiPoint3((float)x3, (float)y3, (float)z3);
    uvs[1].x = u0 * 0.001f;
    uvs[1].y = 1.0f - v0 * 0.001f;
    uvs[0].x = u1 * 0.001f;
    uvs[0].y = 1.0f - v1 * 0.001f;
    uvs[2].x = u2 * 0.001f;
    uvs[2].y = 1.0f - v2 * 0.001f;
    uvs[3].x = u3 * 0.001f;
    uvs[3].y = 1.0f - v3 * 0.001f;
    NiBound bound;
    bound.ComputeFromData(4, vertices);
    quad->GetModelData()->SetBound(bound);
    quad->GetModelData()->MarkAsChanged(NiGeometryData::VERTEX_MASK | NiGeometryData::COLOR_MASK |
                                        NiGeometryData::TEXTURE_MASK);
    m_flags |= SMF_NEEDS_UPDATE;
    m_bDrawn = true;
    return this;
}

void SceneModel::SetLightSet(int set) {
    m_flags |= SMF_LIGHT_SET;
    m_lightSet = set;
    if (m_pLoading != NULL && GetCurrentThreadId() == g_mainThreadId) {
        return;
    }
    char name[32];
    sprintf(name, "set%02d", set);
    for (unsigned int i = 0; i < m_pLights->GetSize(); i++) {
        NiDynamicEffect* light = m_pLights->GetAt(i);
        if (light == NULL) {
            continue;
        }
        bool on = true;
        if (set != 0) {
            const char* sets = NULL;
            NiStringExtraData* extra = NiDynamicCast(NiStringExtraData, light->GetExtraData("UserPropBuffer"));
            if (extra != NULL) {
                sets = strstr(extra->GetValue(), "set");
            }
            if (sets == NULL && light->GetParent() != NULL) {
                extra = NiDynamicCast(NiStringExtraData, light->GetParent()->GetExtraData("UserPropBuffer"));
                if (extra != NULL) {
                    sets = strstr(extra->GetValue(), "set");
                }
            }
            // A light that names no set is in every set.
            if (sets != NULL) {
                on = false;
                for (; sets != NULL; sets = strstr(sets + 1, name)) {
                    if (strncmp(sets, name, 5) == 0) {
                        on = true;
                        break;
                    }
                }
            }
        }
        light->SetSwitch(on);
    }
    g_bUpdateEffects = 1;
}

void SceneModel::SetLitNode(NiNode* node) {
    m_flags |= SMF_LIT_NODE;
    m_pLitNode = node;
    if (m_pLoading != NULL && GetCurrentThreadId() == g_mainThreadId) {
        return;
    }
    for (unsigned int i = 0; i < m_pLights->GetSize(); i++) {
        NiDynamicEffect* light = m_pLights->GetAt(i);
        if (light != NULL) {
            light->AttachAffectedNode(node);
        }
    }
    g_bUpdateEffects = 1;
}

void SceneModel::ClearLitNode(NiNode* node) {
    m_pLitNode = NULL;
    for (unsigned int i = 0; i < m_pLights->GetSize(); i++) {
        NiDynamicEffect* light = m_pLights->GetAt(i);
        if (light != NULL) {
            light->DetachAffectedNode(node);
        }
    }
    g_bUpdateEffects = 1;
}

static bool PartLayerIsDigit(int c) {
    return c >= -128 && c < 256 && isdigit((unsigned char)c) != 0;
}

// The layer "L:<digit>" in the object's "UserPropBuffer" gives (L:0 is 1 unless the object is a hull or rudder, L:1
// is 2), -1 for none.
static __declspec(noinline) int GetPartLayer(NiAVObject* object) {
    int layer = -1;
    NiExtraData* extra = object->GetExtraData("UserPropBuffer");
    if (extra == NULL) {
        return layer;
    }
    NiStringExtraData* properties = NiDynamicCast(NiStringExtraData, extra);
    const char* value = properties->GetValue();
    OutputObject3DRemarksF(RL_Detail, "%s / %s / %s", object->GetName(), properties->GetName(), value);
    const char* p = strstr(value, "L:");
    if (p != NULL && PartLayerIsDigit(p[2])) {
        layer = p[2] - '0';
        if (layer == 0) {
            if (strstr(object->GetName(), "hull") == NULL && strstr(object->GetName(), "rudder") == NULL) {
                return 1;
            }
        } else if (layer == 1) {
            layer = 2;
        }
    }
    return layer;
}

void SceneModel::MergeParts(int keep) {
    if (m_pLowDetail != NULL) {
        m_pLowDetail->MergeParts(keep);
    }
    for (int list = 0; list < SCENE_MODEL_PART_LISTS; list++) {
        if (list == keep) {
            continue;
        }
#ifdef PIRATES_BUGFIX
        // RemoveAtAndFill moves the last part into the slot just emptied: advancing past it left every other part
        // where it was.
        while (m_parts[list]->GetSize() != 0) {
            NiAVObject* part = m_parts[list]->RemoveAtAndFill(0);
            if (part != NULL) {
                m_parts[keep]->AddFirstEmpty(part);
            }
        }
#else
        for (unsigned int i = 0; i < m_parts[list]->GetSize(); i++) {
            NiAVObject* part = m_parts[list]->RemoveAtAndFill(i);
            if (part != NULL) {
                m_parts[keep]->AddFirstEmpty(part);
            }
        }
#endif
    }
}

void SceneModel::SortParts(NiAVObject* object) {
    if (object == NULL) {
        return;
    }
    if (NiIsKindOf(NiGeometry, object) && MatchName(object->GetName(), "sail*")) {
        if (m_pSails == NULL) {
            m_pSails = new NiTArray<NiAVObject*>(8, 8);
        }
        m_pSails->AddFirstEmpty(object);
    }
    if (NiIsKindOf(NiBillboardNode, object) || NiIsKindOf(NiGeometry, object)) {
        int layer = GetPartLayer(object);
        if (layer == -1) {
            if (NiIsKindOf(NiGeometry, object)) {
                layer = GetPartLayer(object->GetParent());
            }
            if (layer == -1) {
                layer = 1;
            }
        }
#ifdef PIRATES_BUGFIX
        // "L:4" .. "L:9" would index past the four part lists.
        if (layer >= SCENE_MODEL_PART_LISTS) {
            layer = 1;
        }
#endif
        OutputObject3DRemarksF(RL_Detail, "%s is in layer %d", object->GetName(), layer);
        m_parts[layer]->Add(object);
        return;
    }
    if (NiIsKindOf(NiNode, object)) {
        NiNode* node = (NiNode*)object;
        for (unsigned int i = 0; i < node->GetArrayCount(); i++) {
            NiAVObject* child = node->GetAt(i);
            if (child != NULL) {
                SortParts(child);
            }
        }
    }
}

void SceneModel::CollectLights(NiAVObject* object) {
    if (!NiIsKindOf(NiNode, object)) {
        return;
    }
    NiNode* node = (NiNode*)object;
    const NiDynamicEffectList& effects = node->GetEffectList();
    NiTListIterator pos = effects.GetHeadPos();
    while (pos != NULL) {
        NiDynamicEffect* effect = effects.GetNext(pos);
        if (effect != NULL && NiIsKindOf(NiLight, effect)) {
            m_pLights->Add(effect);
        }
    }
    for (unsigned int i = 0; i < node->GetArrayCount(); i++) {
        NiAVObject* child = node->GetAt(i);
        if (child != NULL) {
            CollectLights(child);
        }
    }
}

void SceneModel::SetUpdateCulled(bool on) {
    if (m_pLowDetail != NULL) {
        m_pLowDetail->SetUpdateCulled(on);
    }
    if (on) {
        m_flags |= SMF_UPDATE_CULLED;
    } else {
        m_flags &= ~SMF_UPDATE_CULLED;
    }
}

void SceneModel::SetLocalParticles(NiAVObject* object) {
    if (object == NULL) {
        return;
    }
    if (NiIsKindOf(NiParticleSystem, object)) {
        ((NiParticleSystem*)object)->SetWorldSpace(false);
        return;
    }
    if (NiIsKindOf(NiNode, object)) {
        NiNode* node = (NiNode*)object;
        for (unsigned int i = 0; i < node->GetArrayCount(); i++) {
            NiAVObject* child = node->GetAt(i);
            if (child != NULL) {
                SetLocalParticles(child);
            }
        }
    }
}

void SceneModel::SetLocalParticles() {
    m_flags |= SMF_LOCAL_PARTICLES;
    if (m_pLoading != NULL && GetCurrentThreadId() == g_mainThreadId) {
        return;
    }
    if (m_pLowDetail != NULL) {
        m_pLowDetail->SetLocalParticles();
    }
    SetLocalParticles(m_pRoot);
}

void SceneModel::SetZBuffer(bool test, bool write) {
    if (m_pLoading != NULL && GetCurrentThreadId() == g_mainThreadId) {
        return;
    }
    NiZBufferProperty* zbuffer = (NiZBufferProperty*)m_pRoot->GetProperty(NiProperty::ZBUFFER);
    if (zbuffer == NULL) {
        zbuffer = new NiZBufferProperty;
        m_pRoot->AttachProperty(zbuffer);
        m_pRoot->UpdateProperties();
    }
    zbuffer->SetZBufferTest(test);
    zbuffer->SetZBufferWrite(write);
}

void SceneModel::ResetParticles(NiAVObject* object) {
    m_flags |= SMF_RESET_PARTICLES;
    if (m_pLoading != NULL && GetCurrentThreadId() == g_mainThreadId) {
        return;
    }
    if (object == NULL) {
        if (m_pLowDetail != NULL) {
            m_pLowDetail->ResetParticles(NULL);
        }
        object = m_pRoot;
    }
    for (NiTimeController* controller = object->GetControllers(); controller != NULL;
         controller = controller->GetNext()) {
        if (NiIsKindOf(NiParticleSystemController, controller)) {
            ((NiParticleSystemController*)controller)->SetResetParticleSystem(true);
        }
    }
    if (NiIsKindOf(NiNode, object)) {
        NiNode* node = (NiNode*)object;
        for (unsigned int i = 0; i < node->GetArrayCount(); i++) {
            NiAVObject* child = node->GetAt(i);
            if (child != NULL) {
                ResetParticles(child);
            }
        }
    }
}

void SceneModel::RebindAnimations() {
    if (m_pAnimationRoot == NULL || m_pAnimations == NULL) {
        return;
    }
    NiTMapIterator pos = m_pAnimations->GetFirstPos();
    while (pos != NULL) {
        unsigned int id;
        SceneModelAnimationPtr spAnimation = NULL;
        m_pAnimations->GetNext(pos, id, spAnimation);
        if (spAnimation->m_pTargets != NULL && spAnimation->m_pTargetNames != NULL) {
            delete spAnimation->m_pTargets;
            spAnimation->m_pTargets = NULL;
            spAnimation->FindTargets();
        }
    }
}

void SceneModel::EmptyNode(NiNode* node) {
    unsigned int i = node->GetArrayCount();
    while (i != 0) {
        i--;
        NiAVObjectPtr spChild = node->DetachChildAt(i);
        NiNode* childNode = NiDynamicCast(NiNode, spChild);
        RemoveTimedEffectsAttachedTo(&g_timedEffects, childNode);
        RemoveTrail(childNode);
        if (spChild != NULL) {
            if (NiIsKindOf(NiGeometry, spChild)) {
                RemoveShadow(spChild);
            } else if (NiIsKindOf(NiNode, spChild)) {
                EmptyNode((NiNode*)(NiAVObject*)spChild);
            }
        }
    }
}

SceneModel* SceneModel::DrawProjected(int x, int y, int heading, int size, const char* texture, bool force) {
    SceneModel* model = this;
    while (model != NULL && model->GetRoot() != NULL) {
        SceneModel* next = model->GetFreeInstance(true);
        if (next != model) {
            force = false;
            model = next;
            continue;
        }
        model->Attach(100);
        if (!force && model->m_bProjected && x == model->m_projectedX && y == model->m_projectedY) {
            model->m_bDrawn = true;
            return model;
        }
        model->m_projectedY = y;
        model->m_bProjected = true;
        model->m_projectedX = x;
        NiAVObjectPtr spPlane = model->GetRoot()->GetObjectByName("ProjectedPlane");
        if (spPlane == NULL) {
            return NULL;
        }
        NiTriStripsPtr spStrips = NiDynamicCast(NiTriStrips, spPlane);
        if (spStrips == NULL) {
            return NULL;
        }
        NiTriStripsDataPtr spData;
        {
            NiGeometryDataPtr spModelData = spStrips->GetModelData();
            spData = NiDynamicCast(NiTriStripsData, spModelData);
        }
        if (spData == NULL) {
            return NULL;
        }
        int textureWidth = PROJECTED_TEXTURE_WIDTH;
        if (texture != NULL) {
            int textureHeight = 0;
            textureWidth = 0;
            NiTexturePtr spTexture = LoadInterfaceTexture(texture, 0, 0, &textureWidth, &textureHeight);
            NiTexturingProperty* texturing = (NiTexturingProperty*)spStrips->GetProperty(NiProperty::TEXTURING);
            if (texturing != NULL) {
                texturing->SetBaseTexture(spTexture);
            }
        }

        // The model stands on the heightmap sample at or below (x, y) of the first terrain there.
        LandscapeManager* landscape = g_pLandscapeManager;
        int index = landscape->FindTerrainAt(0, x, y);
#ifdef PIRATES_BUGFIX
        // -1 off every terrain: m_terrains[-1] is read
        if (index < 0) {
            model->m_bProjected = false;
            return NULL;
        }
#endif
        Terrain& terrain = landscape->m_terrains[index];
        const TerrainConfig& config = landscape->m_configs[index];
        float worldX = (float)x;
        int column = (int)((worldX / landscape->m_worldDivisorX - config.xPos) / terrain.m_scaleX);
        float sampleX = column * terrain.m_scaleX + config.xPos;
        float worldY = (float)y;
        int row = (int)((worldY / landscape->m_worldDivisorY - config.yPos) / terrain.m_scaleY);
        float sampleY = row * terrain.m_scaleY + config.yPos;
        float sampleWidth = terrain.m_scaleX;
        float sampleHeight = terrain.m_scaleY;
        float modelX = sampleX * landscape->m_worldDivisorX;
        float modelY = sampleY * landscape->m_worldDivisorY;
        NiPoint3 current = model->GetRoot()->GetTranslate();
        if (current.x != modelX || current.y != modelY) {
            NiPoint3* vertices = spData->GetVertices();
            NiPoint3 ground(0.0f, 0.0f, 0.0f);
            for (int i = 0; i < PROJECTED_PLANE_VERTICES; i++) {
                float dx = (s_projectedPlaneGrid[i][0] - 1) * sampleWidth;
                float dy = s_projectedPlaneGrid[i][1] * sampleHeight;
                ground.x = dx + sampleX;
                ground.y = dy + sampleY;
                float z = terrain.GetHeight(ground, NULL) - landscape->m_waterLevel * config.scaleZ;
                vertices[i] = NiPoint3(dx, dy, z);
            }
            spData->MarkAsChanged(NiGeometryData::VERTEX_MASK);
            NiBound bound;
            bound.SetCenter(NiPoint3(0.0f, 0.0f, 0.0f));
            bound.SetRadius(sampleHeight * PROJECTED_BOUND_RADIUS);
            spData->SetBound(bound);
        }

        NiTexturingProperty* texturing = (NiTexturingProperty*)spStrips->GetProperty(NiProperty::TEXTURING);
        if (texturing != NULL) {
            NiTextureTransform* transform = texturing->GetBaseTextureTransform();
            if (transform == NULL) {
                transform = new NiTextureTransform(NiPoint2(0.0f, 0.0f), 0.0f, NiPoint2(1.0f, 1.0f),
                                                   NiPoint2(0.5f, 0.5f), NiTextureTransform::MAX_TRANSFORM);
                texturing->SetBaseTextureTransform(transform);
            }
            // Half an eighth of the texture off the middle.
            float offset = (float)textureWidth * 0.125f * 0.5f / (float)textureWidth;
            transform->SetCenter(NiPoint2(0.5f + offset, 0.5f - offset));
            // The texture follows (x, y) within the sample the plane stands on.
            transform->SetTranslate(NiPoint2((worldX - modelX) / sampleWidth * PROJECTED_TEXTURE_PER_SAMPLE,
                                             (worldY - modelY) / sampleHeight * PROJECTED_TEXTURE_PER_SAMPLE));
            transform->SetRotate(HeadingToRadians(heading));
            float scale = PROJECTED_SCALE_MAX - (float)size * 0.01f * PROJECTED_SCALE_RANGE;
            if (scale > PROJECTED_SCALE_MAX) {
                scale = PROJECTED_SCALE_MAX;
            } else if (scale < PROJECTED_SCALE_MIN) {
                scale = PROJECTED_SCALE_MIN;
            }
            transform->SetScale(NiPoint2(scale, scale));
            spStrips->UpdateProperties();
        }
        model->GetRoot()->SetTranslate(NiPoint3(modelX, modelY, PROJECTED_MODEL_Z));
        model->m_flags |= SMF_NEEDS_UPDATE;
        model->m_bDrawn = true;
        return model;
    }
    return NULL;
}

void SceneModel::SetMaterialAlpha(NiAVObject* object, float alpha, bool blendGeometry) {
    if (object == NULL) {
        return;
    }
    if (NiIsKindOf(NiGeometry, object)) {
        NiMaterialProperty* material = (NiMaterialProperty*)object->GetProperty(NiProperty::MATERIAL);
        if (material != NULL) {
            material->SetAlpha(alpha);
        }
        if (blendGeometry) {
            NiAlphaProperty* alphaProperty = (NiAlphaProperty*)object->GetProperty(NiProperty::ALPHA);
            if (alphaProperty != NULL) {
                alphaProperty->SetAlphaBlending(true);
                alphaProperty->SetSrcBlendMode(NiAlphaProperty::ALPHA_SRCALPHA);
                alphaProperty->SetDestBlendMode(NiAlphaProperty::ALPHA_INVSRCALPHA);
            }
        }
    }
    if (NiIsKindOf(NiNode, object)) {
        NiNode* node = (NiNode*)object;
        for (unsigned int i = 0; i < node->GetArrayCount(); i++) {
            NiAVObject* child = node->GetAt(i);
            if (child != NULL) {
                SetMaterialAlpha(child, alpha, blendGeometry);
            }
        }
    }
}

void SceneModel::SetOpacity(int percent, bool blendGeometry) {
    if (m_pLowDetail != NULL) {
        m_pLowDetail->SetOpacity(percent, false);
    }
    float opacity = percent * 0.01f;
    if (opacity < 0.0f) {
        opacity = 0.0f;
#ifdef PIRATES_BUGFIX
    // The percentage is already scaled to 0..1: the original clamps it at 100.
    } else if (opacity > 1.0f) {
        opacity = 1.0f;
#else
    } else if (opacity > 100.0f) {
        opacity = 100.0f;
#endif
    }
    if (opacity == m_opacity) {
        return;
    }
    m_opacity = opacity;
    SetMaterialAlpha(GetRoot(), opacity, blendGeometry);
    if (opacity == 1.0f) {
        NiAlphaProperty* alpha = (NiAlphaProperty*)GetRoot()->GetProperty(NiProperty::ALPHA);
        if (alpha != NULL) {
            GetRoot()->DetachProperty(alpha);
            GetRoot()->UpdateProperties();
            return;
        }
    } else {
        NiAlphaProperty* alpha = (NiAlphaProperty*)GetRoot()->GetProperty(NiProperty::ALPHA);
        if (alpha == NULL) {
            alpha = new NiAlphaProperty;
            alpha->SetAlphaBlending(true);
            alpha->SetSrcBlendMode(NiAlphaProperty::ALPHA_SRCALPHA);
            alpha->SetDestBlendMode(NiAlphaProperty::ALPHA_INVSRCALPHA);
            alpha->SetAlphaTesting(true);
            alpha->SetTestMode(NiAlphaProperty::TEST_ALWAYS);
            GetRoot()->AttachProperty(alpha);
            GetRoot()->UpdateProperties();
            return;
        }
        alpha->SetAlphaBlending(true);
        alpha->SetSrcBlendMode(NiAlphaProperty::ALPHA_SRCALPHA);
        alpha->SetDestBlendMode(NiAlphaProperty::ALPHA_INVSRCALPHA);
    }
    GetRoot()->UpdateProperties();
}

void SceneModelLoad::DiscardModel() {
    if (m_pModel != NULL) {
        delete m_pModel;
        m_pModel = NULL;
    }
}

SceneModelLoad::~SceneModelLoad() {
    InterlockedDecrement(&g_sceneModelLoadCount);
    OutputObject3DRemarksF(RL_Detail, "Num Background Loaded Objects Remaining = %u", g_sceneModelLoadCount);
}
