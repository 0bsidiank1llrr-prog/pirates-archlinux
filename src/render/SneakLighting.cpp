#include "render/SneakLighting.h"

#include <math.h>
#include <string.h>

#include <NiD3DShaderFactory.h>
#include <NiGeometry.h>
#include <NiNode.h>
#include <NiShaderFactory.h>
#include <NiTexturingProperty.h>

#include "render/FShadowManager.h"
#include "render/FrameRender.h"
#include "render/Renderer.h"
#include "render/SceneGraph.h"
#include "render/SceneModel.h"
#include "render/SceneModelSetup.h"

SneakShadows* g_pSneakShadows;

// How far past a model's bound a lantern lights it.
#define SNEAK_LIGHT_REACH 3000.0f
// The lanterns' lights are tilted down 15 degrees (in radians).
#define SNEAK_LANTERN_TILT (-0.2617994f)
// The lanterns' attenuation map: shader map 1 of the town's textured objects, on their second texture coordinates.
#define SNEAK_ATTENUATION_MAP 1
#define SNEAK_ATTENUATION_UV_SET 1

bool AttachSneakShader(const char* shaderName, unsigned int implementation, NiAVObject* object) {
    bool result = true;
    const char* name = object->GetName();
    if (name != NULL) {
        if (object->GetAppCulled() || _stricmp(name, "window") == 0 || _strnicmp(name, "glow", 4) == 0 ||
            _strnicmp(name, "plane", 4) == 0 || _stricmp(name, "Object02") == 0) {
            return true;
        }
    }
    if (object->GetProperty(NiProperty::TEXTURING) != NULL) {
        NiTexturingProperty* texturing =
            static_cast<NiTexturingProperty*>(object->GetProperty(NiProperty::TEXTURING));
        if (texturing->GetShaderMapCount() < SNEAK_ATTENUATION_MAP + 1) {
            NiTexture* attenuation = LoadTexture("AttenuationXY.dds", NULL);
            texturing->SetShaderMap(SNEAK_ATTENUATION_MAP,
                                    new NiTexturingProperty::ShaderMap(attenuation, SNEAK_ATTENUATION_UV_SET,
                                                                       NiTexturingProperty::CLAMP_S_CLAMP_T,
                                                                       NiTexturingProperty::FILTER_BILERP, 0));
        }
    }
    if (NiIsKindOf(NiGeometry, object)) {
        NiShaderFactory::AttachShader(static_cast<NiGeometry*>(object), shaderName, implementation);
        return result;
    }
    if (NiIsKindOf(NiNode, object)) {
        NiNode* node = static_cast<NiNode*>(object);
        for (unsigned int i = 0; i < node->GetArrayCount(); i++) {
            NiAVObject* child = node->GetAt(i);
            if (child != NULL) {
                result = AttachSneakShader(shaderName, implementation, child) && result;
            }
        }
    }
    return result;
}

const char* SneakLightShaderName(unsigned int lights) {
    switch (lights) {
        case 0:
        case 1:
            return "TownSneakOneLight";
        case 2:
            return "TownSneakTwoLight";
        case 3:
            return "TownSneakThreeLight";
        case 4:
            return "TownSneakFourLight";
        case 5:
            return "TownSneakFiveLight";
        case 6:
            return "TownSneakSixLight";
        case 7:
            return "TownSneakSevenLight";
        default:
            return "TownSneakEightLight";
    }
}

SneakShadows::SneakShadows() {
    m_lightRange = 1.0f / SNEAK_LIGHT_REACH;
    m_lightReachSquared = SNEAK_LIGHT_REACH * SNEAK_LIGHT_REACH;
    for (unsigned int i = 0; i < SNEAK_LIGHT_COUNT; i++) {
        m_lightPos[i] = NiPoint3(0.0f, 0.0f, 100.0f);
        m_lightRot[i].MakeIdentity();
    }
    m_dirLight = NiPoint3(10000000.0f, -5000000.0f, -10000000.0f);
    m_backgroundColor = NiPoint3(0.0f, 0.0f, 1.0f);
    m_bEnabled = false;
    m_bShadersLoaded = false;
    LoadGroundFog();
}

SneakShadows::~SneakShadows() {
    m_shaders.RemoveAll();
    ClearFrameLists();
}

void SneakShadows::LoadGroundFog() {
    m_spFog[0] = LoadNif("fx_groundfog01.nif");
    for (unsigned int i = 1; i < SNEAK_FOG_COUNT; i++) {
        m_spFog[i] = static_cast<NiAVObject*>(m_spFog[0]->Clone());
    }
    m_fogLength = GetLatestKeyTime(m_spFog[0]);
    for (unsigned int i = 0; i < SNEAK_FOG_COUNT; i++) {
        m_spFog[i]->UpdateEffects();
        m_spFog[i]->UpdateProperties();
        m_spFog[i]->Update(0.0f, true);
        m_fogTimes[i] = i * m_fogLength * (1.0f / SNEAK_FOG_COUNT);
    }
}

void SneakShadows::SetLightLevels(float intensityMod, float redGreenMod, float ambient) {
    m_intensityMod[1] = intensityMod;
    m_redGreenMod[0] = redGreenMod;
    m_redGreenMod[1] = redGreenMod;
    m_intensityMod[0] = 0.0f;
    m_intensityMod[2] = 0.0f;
    m_intensityMod[3] = 0.0f;
    m_redGreenMod[2] = 0.0f;
    m_redGreenMod[3] = 0.0f;
    m_ambient[0] = 0.0f;
    m_ambient[1] = ambient;
    m_ambient[2] = 0.0f;
    m_ambient[3] = 0.0f;
}

void SneakShadows::SetLightConstants(unsigned int slot, unsigned int light) {
    NiD3DShaderFactory* shaders = static_cast<NiD3DShaderFactory*>(NiShaderFactory::GetInstance());
    switch (slot) {
        case 0:
            shaders->UpdateGlobalShaderConstant("f3LightPos1", sizeof(NiPoint3), &m_lightPos[light]);
            shaders->UpdateGlobalShaderConstant("mtxLightRot1", sizeof(NiMatrix3), &m_lightRot[light]);
            break;
        case 1:
            shaders->UpdateGlobalShaderConstant("f3LightPos2", sizeof(NiPoint3), &m_lightPos[light]);
            shaders->UpdateGlobalShaderConstant("mtxLightRot2", sizeof(NiMatrix3), &m_lightRot[light]);
            break;
        case 2:
            shaders->UpdateGlobalShaderConstant("f3LightPos3", sizeof(NiPoint3), &m_lightPos[light]);
            shaders->UpdateGlobalShaderConstant("mtxLightRot3", sizeof(NiMatrix3), &m_lightRot[light]);
            break;
        case 3:
            shaders->UpdateGlobalShaderConstant("f3LightPos4", sizeof(NiPoint3), &m_lightPos[light]);
            shaders->UpdateGlobalShaderConstant("mtxLightRot4", sizeof(NiMatrix3), &m_lightRot[light]);
            break;
        case 4:
            shaders->UpdateGlobalShaderConstant("f3LightPos5", sizeof(NiPoint3), &m_lightPos[light]);
            shaders->UpdateGlobalShaderConstant("mtxLightRot5", sizeof(NiMatrix3), &m_lightRot[light]);
            break;
        case 5:
            shaders->UpdateGlobalShaderConstant("f3LightPos6", sizeof(NiPoint3), &m_lightPos[light]);
            shaders->UpdateGlobalShaderConstant("mtxLightRot6", sizeof(NiMatrix3), &m_lightRot[light]);
            break;
        case 6:
            shaders->UpdateGlobalShaderConstant("f3LightPos7", sizeof(NiPoint3), &m_lightPos[light]);
            shaders->UpdateGlobalShaderConstant("mtxLightRot7", sizeof(NiMatrix3), &m_lightRot[light]);
            break;
        case 7:
            shaders->UpdateGlobalShaderConstant("f3LightPos8", sizeof(NiPoint3), &m_lightPos[light]);
            shaders->UpdateGlobalShaderConstant("mtxLightRot8", sizeof(NiMatrix3), &m_lightRot[light]);
            break;
    }
}

void SneakShadows::UpdateLanterns() {
    for (unsigned int i = 0; i < m_guards.GetEffectiveSize(); i++) {
        SceneModel* guard = m_guards.GetAt(i);
        if (i >= SNEAK_LIGHT_COUNT) {
            continue;
        }
        m_lightPos[i] = guard->GetRoot()->GetObjectByName("object0")->GetWorldTranslate();
        NiPoint3 offset = m_lightPos[i] - guard->GetRoot()->GetWorldTranslate();
        SetModelLightDirection(guard, -offset);
        NiPoint3 direction(offset.x, offset.y, 0.0f);
        direction.Unitize();
        NiPoint3 up(0.0f, 0.0f, 1.0f);
        m_lightRot[i].SetCol(0, direction.Cross(up));
        m_lightRot[i].SetCol(1, direction);
        m_lightRot[i].SetCol(2, up);
        NiMatrix3 tilt;
        tilt.MakeZRotation(SNEAK_LANTERN_TILT);
        m_lightRot[i] = (tilt * m_lightRot[i]).Transpose();
    }
}

unsigned int SneakShadows::SetModelLights(SceneModel* model) {
    NiBound bound = model->GetRoot()->GetWorldBound();
    unsigned int count = m_guards.GetEffectiveSize();
    unsigned int lights = 0;
    for (unsigned int i = 0; i < count; i++) {
        if (i >= SNEAK_LIGHT_COUNT) {
            break;
        }
        const NiPoint3& center = bound.GetCenter();
        if (pow(center.x - m_lightPos[i].x, 2) + pow(center.y - m_lightPos[i].y, 2) <=
            pow(bound.GetRadius() + SNEAK_LIGHT_REACH, 2)) {
            SetLightConstants(lights, i);
            lights++;
        }
    }
    return lights;
}

void SneakShadows::SetShaderConstants() {
    if (!m_bEnabled) {
        return;
    }
    UpdateLanterns();
    NiD3DShaderFactory* shaders = static_cast<NiD3DShaderFactory*>(NiShaderFactory::GetInstance());
    shaders->UpdateGlobalShaderConstant("fIntensityMod", sizeof(m_intensityMod), m_intensityMod);
    shaders->UpdateGlobalShaderConstant("fRedGreenMod", sizeof(m_redGreenMod), m_redGreenMod);
    shaders->UpdateGlobalShaderConstant("fAmbient", sizeof(m_ambient), m_ambient);
    shaders->UpdateGlobalShaderConstant("f3DirLight", sizeof(m_dirLight), &m_dirLight);
    shaders->UpdateGlobalShaderConstant("f3BackgroundColor", sizeof(m_backgroundColor), &m_backgroundColor);
    shaders->UpdateGlobalShaderConstant("f3ViewPos", sizeof(NiPoint3),
                                        const_cast<NiPoint3*>(&g_spCamera->GetTranslate()));
    shaders->UpdateGlobalShaderConstant("fLightRange", sizeof(m_lightRange), &m_lightRange);
    shaders->UpdateGlobalShaderConstant("f3LightPos1", sizeof(NiPoint3), &m_lightPos[0]);
    shaders->UpdateGlobalShaderConstant("f3LightPos2", sizeof(NiPoint3), &m_lightPos[1]);
    shaders->UpdateGlobalShaderConstant("f3LightPos3", sizeof(NiPoint3), &m_lightPos[2]);
    shaders->UpdateGlobalShaderConstant("f3LightPos4", sizeof(NiPoint3), &m_lightPos[3]);
    shaders->UpdateGlobalShaderConstant("f3LightPos5", sizeof(NiPoint3), &m_lightPos[4]);
    shaders->UpdateGlobalShaderConstant("f3LightPos6", sizeof(NiPoint3), &m_lightPos[5]);
    shaders->UpdateGlobalShaderConstant("f3LightPos7", sizeof(NiPoint3), &m_lightPos[6]);
    shaders->UpdateGlobalShaderConstant("f3LightPos8", sizeof(NiPoint3), &m_lightPos[7]);
    shaders->UpdateGlobalShaderConstant("mtxLightRot1", sizeof(NiMatrix3), &m_lightRot[0]);
    shaders->UpdateGlobalShaderConstant("mtxLightRot2", sizeof(NiMatrix3), &m_lightRot[1]);
    shaders->UpdateGlobalShaderConstant("mtxLightRot3", sizeof(NiMatrix3), &m_lightRot[2]);
    shaders->UpdateGlobalShaderConstant("mtxLightRot4", sizeof(NiMatrix3), &m_lightRot[3]);
    shaders->UpdateGlobalShaderConstant("mtxLightRot5", sizeof(NiMatrix3), &m_lightRot[4]);
    shaders->UpdateGlobalShaderConstant("mtxLightRot6", sizeof(NiMatrix3), &m_lightRot[5]);
    shaders->UpdateGlobalShaderConstant("mtxLightRot7", sizeof(NiMatrix3), &m_lightRot[6]);
    shaders->UpdateGlobalShaderConstant("mtxLightRot8", sizeof(NiMatrix3), &m_lightRot[7]);
}

bool SneakShadows::AttachShaderTree(const char* shaderName, NiAVObject* object) {
    bool attached = false;
    if (object == NULL) {
        return false;
    }
    if (NiIsKindOf(NiGeometry, object)) {
        attached = true;
        NiGeometry* geometry = static_cast<NiGeometry*>(object);
        NiShaderFactory::AttachShader(geometry, shaderName, NiShader::DEFAULT_IMPLEMENTATION);
        NiShaderPtr spShader = geometry->GetShader();
        m_shaders.AddHead(spShader);
        return attached;
    }
    if (NiIsKindOf(NiNode, object)) {
        NiNode* node = static_cast<NiNode*>(object);
        for (unsigned int i = 0; i < node->GetArrayCount(); i++) {
            if (attached) {
                break;
            }
            NiAVObject* child = node->GetAt(i);
            if (child != NULL) {
                attached = AttachShaderTree(shaderName, child);
            }
        }
    }
    return attached;
}

void SneakShadows::AddStaticModel(SceneModel* model) {
    if (!m_bEnabled) {
        StripTangentSpace(model->GetRoot());
        NiAVObject* root = model->GetRoot();
        if (root != NULL && NiIsKindOf(NiNode, root)) {
            NiNode* node = NiDynamicCast(NiNode, root);
            for (int i = (int)node->GetArrayCount() - 1; i >= 0; i--) {
                NiAVObject* child = node->GetAt(i);
                if (child != NULL) {
                    RemoveTextureMap(child, TM_SHADER);
                }
            }
        }
        NiTexturingProperty* texturing = static_cast<NiTexturingProperty*>(root->GetProperty(NiProperty::TEXTURING));
        if (texturing != NULL) {
            texturing->SetShaderMap(0, NULL);
        }
        return;
    }
    if (!m_bShadersLoaded) {
        AttachShaderTree("TownSneakZPass", model->GetRoot());
        AttachShaderTree("TownSneakOneLight", model->GetRoot());
        AttachShaderTree("TownSneakTwoLight", model->GetRoot());
        AttachShaderTree("TownSneakThreeLight", model->GetRoot());
        AttachShaderTree("TownSneakFourLight", model->GetRoot());
        AttachShaderTree("TownSneakFiveLight", model->GetRoot());
        AttachShaderTree("TownSneakSixLight", model->GetRoot());
        AttachShaderTree("TownSneakSevenLight", model->GetRoot());
        AttachShaderTree("TownSneakEightLight", model->GetRoot());
        m_bShadersLoaded = true;
    }
    AttachSneakShader("TownSneakZPass", NiShader::DEFAULT_IMPLEMENTATION, model->GetRoot());
    PrecacheGeometryTree(model->GetRoot(), NiGeometryData::STATIC, -1, -1, NULL, 0, 0);
    g_spRenderer->PerformPrecache();
    SetModelLightDirection(model, NiPoint3(1.0f, 1.0f, -1.0f));
}

void SneakShadows::Render() {
    if (!m_bEnabled) {
        return;
    }
    SetShaderConstants();
    RenderDepthPass();
    if (g_screenId & SCREEN_DRAW_SHADOWS) {
        NiAccumulator* sorter = g_spRenderer->GetSorter();
        sorter->StartAccumulating(g_spCamera);
        g_pShadowManager->Render(true);
        sorter->FinishAccumulating();
    }
    RenderLitPass();
}

void SneakShadows::RenderDepthPass() {
    if (!m_bEnabled) {
        return;
    }
    NiAccumulator* sorter = g_spRenderer->GetSorter();
    for (unsigned int i = 0; i < m_buildings.GetEffectiveSize(); i++) {
        AttachSneakShader("TownSneakZPass", NiShader::DEFAULT_IMPLEMENTATION, m_buildings.GetAt(i)->GetRoot());
        NiAVObject* object = m_buildings.GetAt(i)->GetRoot()->GetObjectByName("window");
        if (object != NULL) {
            object->SetAppCulled(true);
        }
        object = m_buildings.GetAt(i)->GetRoot()->GetObjectByName("Object02");
        if (object != NULL) {
            object->SetAppCulled(true);
        }
        object = m_buildings.GetAt(i)->GetRoot()->GetObjectByName("glow");
        if (object != NULL) {
            object->SetAppCulled(true);
        }
        m_buildings.GetAt(i)->GetRoot()->CullShow(g_spCamera);
    }
    sorter->FinishAccumulating();
    sorter->StartAccumulating(g_spCamera);
    for (unsigned int i = 0; i < m_props.GetEffectiveSize(); i++) {
        AttachSneakShader("TownSneakZPass", NiShader::DEFAULT_IMPLEMENTATION, m_props.GetAt(i)->GetRoot());
        m_props.GetAt(i)->GetRoot()->CullShow(g_spCamera);
    }
    sorter->FinishAccumulating();
    if (m_pGround != NULL) {
        sorter->StartAccumulating(g_spCamera);
        AttachSneakShader("TownSneakZPass", NiShader::DEFAULT_IMPLEMENTATION, m_pGround->GetRoot());
        m_pGround->GetRoot()->CullShow(g_spCamera);
        sorter->FinishAccumulating();
    }
}

void SneakShadows::RenderLitPass() {
    if (!m_bEnabled) {
        return;
    }
    NiAccumulator* sorter = g_spRenderer->GetSorter();
    if (m_pPlayer != NULL) {
        sorter->StartAccumulating(g_spCamera);
        m_pPlayer->GetRoot()->CullShow(g_spCamera);
        sorter->FinishAccumulating();
    }
    sorter->StartAccumulating(g_spCamera);
    for (unsigned int i = 0; i < m_guards.GetEffectiveSize(); i++) {
        m_guards.GetAt(i)->GetRoot()->CullShow(g_spCamera);
    }
    sorter->FinishAccumulating();
    if (m_pGround != NULL) {
        sorter->StartAccumulating(g_spCamera);
        unsigned int lights = SetModelLights(m_pGround);
        AttachSneakShader(SneakLightShaderName(lights), NiShader::DEFAULT_IMPLEMENTATION, m_pGround->GetRoot());
        m_pGround->GetRoot()->CullShow(g_spCamera);
        sorter->FinishAccumulating();
    }
    // A building's glows are drawn on their own first, by the fixed pipeline; the depth pass culled them.
    for (unsigned int i = 0; i < m_buildings.GetEffectiveSize(); i++) {
        sorter->StartAccumulating(g_spCamera);
        NiAVObject* glow = m_buildings.GetAt(i)->GetRoot()->GetObjectByName("glow");
        if (glow != NULL) {
            glow->Update(0.0f, false);
            glow->Display(g_spCamera);
            sorter->FinishAccumulating();
            sorter->StartAccumulating(g_spCamera);
        }
        unsigned int lights = SetModelLights(m_buildings.GetAt(i));
        AttachSneakShader(SneakLightShaderName(lights), NiShader::DEFAULT_IMPLEMENTATION,
                          m_buildings.GetAt(i)->GetRoot());
        NiAVObject* object = m_buildings.GetAt(i)->GetRoot()->GetObjectByName("window");
        if (object != NULL) {
            object->SetAppCulled(false);
        }
        object = m_buildings.GetAt(i)->GetRoot()->GetObjectByName("Object02");
        if (object != NULL) {
            object->SetAppCulled(false);
        }
        m_buildings.GetAt(i)->GetRoot()->CullShow(g_spCamera);
        sorter->FinishAccumulating();
    }
    for (unsigned int i = 0; i < m_props.GetEffectiveSize(); i++) {
        sorter->StartAccumulating(g_spCamera);
        unsigned int lights = SetModelLights(m_props.GetAt(i));
        AttachSneakShader(SneakLightShaderName(lights), NiShader::DEFAULT_IMPLEMENTATION, m_props.GetAt(i)->GetRoot());
        m_props.GetAt(i)->GetRoot()->CullShow(g_spCamera);
        sorter->FinishAccumulating();
    }
    sorter->StartAccumulating(g_spCamera);
    for (unsigned int i = 0; i < m_crew.GetEffectiveSize(); i++) {
        m_crew.GetAt(i)->GetRoot()->CullShow(g_spCamera);
    }
    sorter->FinishAccumulating();
    sorter->StartAccumulating(g_spCamera);
    g_spActorRoot->CullShow(g_spCamera);
    sorter->FinishAccumulating();
}

void SneakShadows::ClearFrameLists() {
    if (!m_bEnabled) {
        return;
    }
    m_guards.RemoveAll();
    m_buildings.RemoveAll();
    m_props.RemoveAll();
    m_crew.RemoveAll();
    m_pPlayer = NULL;
    m_pGround = NULL;
}

void SneakShadows::Enable(bool on) {
    unsigned int vertexShaderVersion = 0;
    unsigned int pixelShaderVersion = 0;
    GetSupportedShaderVersions(&vertexShaderVersion, &pixelShaderVersion);
    if (pixelShaderVersion == 0 || g_bIsSlowMachine) {
        m_bEnabled = false;
        return;
    }
    m_bEnabled = on;
}
