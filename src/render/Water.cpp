#include "render/Water.h"

#include <d3dx9math.h>
#include <math.h>
#include <string.h>

#include <NiD3DShaderFactory.h>
#include <NiDX9SystemDesc.h>
#include <NiShaderFactory.h>
#include <NiZBufferProperty.h>

#include "core/Angles.h"
#include "game/GameGlobals.h"
#include "game/ShipSpawn.h"
#include "render/EngineExtras.h"
#include "render/FEntity.h"
#include "render/FrameRender.h"
#include "render/SceneGraph.h"
#include "render/Sky.h"
#include "render/Widescreen.h"
#include "terrain/LandscapeConfig.h"

Water* g_pWater;

// World units a side of one tile at scale 1.
#define WATER_TILE_SIZE 100000.0f
// How far the basin sits under the surface.
#define WATER_BASIN_DEPTH 161.0f
// Water.nif's tiles sit this far over the surface.
#define SIMPLE_WATER_LIFT 3.2618f
// A binary angle (a full turn is 2^32) in radians.
#define BINARY_ANGLE_TO_RADIANS (2.0 * 3.14159265358979323846 / 4294967296.0)
// "f4Depths" while the reflection is drawn.
static float s_reflectionDepths[4] = {-100000.0f, 1000.0f, -10000.0f, 1000.0f};
// The renderer's background colour when the reflection is done.
static const float s_skyBackgroundRed = 0.36862746f;
static const float s_skyBackgroundGreen = 0.6431373f;
static const float s_skyBackgroundBlue = 0.8862745f;

Water::Water() {
    m_spReflectiveWater = NULL;
    m_spUnused04 = NULL;
    m_spReflectionCamera = NULL;
    m_spReflectionTexture = NULL;
    m_spStencil = NULL;
    m_spCamera = NULL;
    m_spReflectedScene = NULL;
    m_spRoot = NULL;
    m_center = NiPoint3(0.0f, 0.0f, 0.0f);
    m_bShown = false;
    m_pReflectedSky = NULL;
    m_spSimpleWater = NULL;
    m_spUnused18 = NULL;
    m_scale = 100;
    m_height = 0.0f;
    m_spBasin = NULL;
    m_bRotated = false;
    for (int i = 0; i < WATER_TILE_COUNT; i++) {
        m_spReflectiveTiles[i] = NULL;
    }
}

Water::~Water() {
    Release();
}

void Water::AddReflectedObject(NiAVObjectPtr object) {
    if (m_spReflectedScene == NULL) {
        m_spReflectedScene = new NiNode;
    }
    m_spReflectedScene->AttachChild(object, true);
}

void Water::RemoveReflectedObject(NiAVObjectPtr object) {
    if (m_spReflectedScene != NULL) {
        m_spReflectedScene->DetachChild(object);
    }
}

void Water::Init(NiCameraPtr camera, NiNodePtr litNode, NiNodePtr sceneRoot) {
    m_spCamera = camera;
    m_spLitNode = litNode;
    m_spSceneRoot = sceneRoot;
    CreateSimpleWater(NULL);
    m_spRoot = new NiNode;
    if (m_spReflectedScene == NULL) {
        m_spReflectedScene = new NiNode;
    }
    m_detail = -1;
    CreateReflectiveWater();
    CreateBasin();
    m_spSceneRoot->AttachChild(m_spBasin, true);
    m_spBasin->UpdateEffects();
    m_spBasin->UpdateProperties();
    m_pReflectedSky = new SkyBox("SkyBoxMidDayREF_FLAT.nif", m_spCamera, 0.9f, 0.0f, false);
    m_pReflectedSky->m_pEntity->SetPosition(0.0f, 0.0f, m_height + 350.0f);
    m_pReflectedSky->m_pEntity->Update(0.0f);
    m_spStencil = new NiStencilProperty;
    m_spStencil->SetDrawMode(NiStencilProperty::DRAW_CCW);
    SetDetail(0);
    SetWaterTexScale(1.0f);
    m_spSceneRoot->UpdateEffects();
    m_spSceneRoot->UpdateProperties();
}

void Water::Release() {
    m_spRoot->DetachChild(m_spSimpleWater);
    m_spSceneRoot->DetachChild(m_spBasin);
    for (int i = 0; i < WATER_TILE_COUNT; i++) {
        m_spReflectiveTiles[i] = NULL;
    }
    m_spBasin = NULL;
    m_spRoot = NULL;
    m_spSimpleWater = NULL;
    m_spUnused18 = NULL;
    m_spReflectedScene = NULL;
    m_spReflectionCamera = NULL;
    m_spReflectionTexture = NULL;
    m_spStencil = NULL;
    m_spCamera = NULL;
    m_spLitNode = NULL;
    m_spSceneRoot = NULL;
    m_spUnused04 = NULL;
    if (m_pReflectedSky != NULL) {
        delete m_pReflectedSky;
        m_pReflectedSky = NULL;
    }
    m_spReflectiveWater = NULL;
}

void Water::Show() {
    if (m_bShown) {
        return;
    }
    m_bShown = true;
    m_spLitNode->AttachChild(m_spRoot, true);
    m_spSceneRoot->AttachChild(m_spBasin, true);
    m_spBasin->UpdateProperties();
    m_spBasin->UpdateEffects();
    m_spRoot->UpdateProperties();
    m_spRoot->UpdateEffects();
}

void Water::Hide() {
    if (!m_bShown) {
        return;
    }
    m_bShown = false;
    m_spLitNode->DetachChild(m_spRoot);
    m_spSceneRoot->DetachChild(m_spBasin);
}

void Water::Update(float time, LandscapeManager* landscape) {
    NiPoint3 center = GetCameraSeaPoint(m_spCamera);

    // The reflected sky box shows the sky dome's current texture.
    if (g_pSkyDome != NULL) {
        NiNode* skyRoot = g_pSkyDome->GetRoot();
        NiTexturingProperty* sky = static_cast<NiTexturingProperty*>(
            skyRoot->GetObjectByName("Cylinder01:1")->GetProperty(NiProperty::TEXTURING));
        if (sky != NULL && m_pReflectedSky->m_pEntity != NULL) {
            NiGeometry* reflected = static_cast<NiGeometry*>(
                FindObjectOfType(m_pReflectedSky->m_pEntity->GetRoot(), &NiGeometry::m_RTTI));
            if (reflected != NULL && reflected->GetProperty(NiProperty::TEXTURING) != NULL) {
                static_cast<NiTexturingProperty*>(reflected->GetProperty(NiProperty::TEXTURING))
                    ->SetBaseTexture(sky->GetBaseTexture());
            }
        }
    }

    for (int i = 0; i < WATER_SPARKLE_COUNT; i++) {
        if (g_pLandscapeManager->m_worldDetail > 4) {
            m_sparkles[i].Update(time);
        } else {
            m_sparkles[i].SetActive(false);
        }
    }

    bool rotated = m_bRotated;
    if (m_rotation[0] == 0 && m_rotation[1] == 0 && m_rotation[2] == 0) {
        m_bRotated = false;
    }
    if (m_bRotated) {
        center.x = 0.0f;
        center.y = 0.0f;
        center.z = m_height;
    } else {
        float tileSize = m_scale * 0.01f * m_spRoot->GetScale() * WATER_TILE_SIZE;
        center.x -= fmod(center.x, tileSize);
        center.y -= fmod(center.y, tileSize);
        center.z = m_height;
    }

    if (m_detail == 0) {
        m_spRoot->Update(time);
        if (center.x != m_center.x || center.y != m_center.y || center.z != m_center.z) {
            m_center = center;
            m_spSimpleWater->SetTranslate(center);
            m_spSimpleWater->SetScale((float)fabs(m_scale * 0.01f));
            m_spSimpleWater->UpdateEffects();
            center.z -= WATER_BASIN_DEPTH;
            m_spBasin->SetTranslate(center);
            m_spBasin->SetScale((float)fabs(m_scale * 0.01f));
        }
        if (rotated) {
            NiMatrix3 rotation = MakeEulerRotation((float)(m_rotation[0] * BINARY_ANGLE_TO_RADIANS),
                (float)(m_rotation[1] * BINARY_ANGLE_TO_RADIANS), (float)(m_rotation[2] * BINARY_ANGLE_TO_RADIANS));
            m_spRoot->SetRotate(rotation);
            m_spBasin->SetRotate(rotation);
        }
        m_spSimpleWater->Update(time);
        m_spBasin->Update(time);
        return;
    }

    if (center.x != m_center.x || center.y != m_center.y || center.z != m_center.z) {
        m_center = center;
        m_spReflectiveWater->SetTranslate(center);
        m_spReflectiveWater->SetScale((float)fabs(m_scale * 0.01f));
        m_spReflectiveWater->UpdateEffects();
        center.z -= WATER_BASIN_DEPTH;
        m_spBasin->SetTranslate(center);
        m_spBasin->SetScale((float)fabs(m_scale * 0.01f));
    }
    if (rotated) {
        NiMatrix3 rotation = MakeEulerRotation((float)(m_rotation[0] * BINARY_ANGLE_TO_RADIANS),
            (float)(m_rotation[1] * BINARY_ANGLE_TO_RADIANS), (float)(m_rotation[2] * BINARY_ANGLE_TO_RADIANS));
        m_spRoot->SetRotate(rotation);
        m_spBasin->SetRotate(rotation);
    }
    m_spRoot->Update(time);
    m_spBasin->Update(time);
    if (m_detail >= 2) {
        RenderReflection();
    }
    if (g_screenId & SCREEN_DRAW_WATER) {
        UpdateReflectionConstants();
    }
}

void Water::MirrorReflectedScene(bool mirror) {
    float scale = -0.5f;
    if (!mirror) {
        scale = -2.0f;
    }
    for (unsigned int i = 0; i < m_spReflectedScene->GetArrayCount(); i++) {
        NiAVObjectPtr spChild = m_spReflectedScene->GetAt(i);
        if (spChild == NULL) {
            continue;
        }
        NiNodePtr spNode = NiDynamicCast(NiNode, spChild);
        if (spNode == NULL) {
            continue;
        }
        for (unsigned int j = 0; j < spNode->GetArrayCount(); j++) {
            NiAVObjectPtr spObject = spNode->GetAt(j);
            if (spObject == NULL) {
                continue;
            }
            NiMatrix3 rotate = spObject->GetRotate();
#ifdef PIRATES_BUGFIX
            // The whole height row: a model's height in the world comes from all three of its axes once it heels or
            // pitches (a ship at sea), and the original scaled only the vertical axis's share, so a rocking ship's
            // mirror image was sheared rather than mirrored, and swept across the reflection as it rocked (the deep
            // sea's tint flickering at the nearest zooms, where the flagship fills the view).
            for (int column = 0; column < 3; column++) {
                rotate.SetEntry(2, column, rotate.GetEntry(2, column) * scale);
            }
#else
            rotate.SetEntry(2, 2, rotate.GetEntry(2, 2) * scale);
#endif
            spObject->SetRotate(rotate);
            UpdateDownwardPassVisible(spObject, 0.0f, false);
        }
        spNode->UpdateUpwardPass();
    }
}

void Water::RenderReflection() {
    unsigned int depthsSize = 0;
    void* depths = NULL;
    NiD3DShaderFactory::RetrieveGlobalShaderConstant("f4Depths", depthsSize, depths);
    char* savedDepths = new char[depthsSize];
    memcpy(savedDepths, depths, depthsSize);
    NiD3DShaderFactory::UpdateGlobalShaderConstant("f4Depths", sizeof(s_reflectionDepths), s_reflectionDepths);

    // Lit as the scene is, with the first light turned over.
    NiRenderer* renderer = g_spRenderer;
    g_pSceneLight->AttachAffectedNode(m_spReflectedScene);
    g_pAmbientLight->AttachAffectedNode(m_spReflectedScene);
    NiMatrix3 lightRotate = g_pSceneLight->GetRotate();
    float angleX;
    float angleY;
    float angleZ;
    lightRotate.ToEulerAnglesXYZ(angleX, angleY, angleZ);
    NiMatrix3 flipped;
    flipped.FromEulerAnglesXYZ(angleX - D3DX_PI, angleY, angleZ);
    g_pSceneLight->SetRotate(flipped);
    g_pSceneLight->Update(0.0f, false);

    renderer->SetBackgroundColor(NiColorA(0.0f, 0.0f, 0.0f, 1.0f));
    renderer->SetRenderTarget(m_spReflectionTexture);
    m_spReflectionCamera->Clear(NiRenderer::CLEAR_BACKBUFFER | NiRenderer::CLEAR_ZBUFFER);
    m_spReflectionCamera->SetTranslate(m_spCamera->GetTranslate());
    m_spReflectionCamera->SetRotate(m_spCamera->GetRotate());
    float fov = GetCameraFov(m_spCamera);
#ifdef PIRATES_MODERN
    // Widescreen: the world camera's aspect, the screen's, so the reflection lines up with the sea; vanilla passes
    // 16:9 or 4:3 by g_bWidescreen, which nothing sets.
    SetCameraFov(m_spReflectionCamera, fov, GetScreenAspect());
#else
    SetCameraFov(m_spReflectionCamera, fov, g_bWidescreen ? WIDESCREEN_ASPECT : STANDARD_ASPECT);
#endif
    m_spReflectionCamera->Animate(0.0f);
    m_pReflectedSky->Render();
    MirrorReflectedScene(true);
    m_spReflectedScene->UpdateEffects();
    m_spReflectedScene->UpdateProperties();
    m_spReflectionCamera->SetScene(m_spReflectedScene);
    m_spReflectionCamera->Click();
    m_spReflectionCamera->SwapBuffers();
    m_spReflectionCamera->SetScene(NULL);
    renderer->SetRenderTarget(NULL);
    renderer->SetBackgroundColor(NiColor(s_skyBackgroundRed, s_skyBackgroundGreen, s_skyBackgroundBlue));

    g_pSceneLight->DetachAffectedNode(m_spReflectedScene);
    g_pAmbientLight->DetachAffectedNode(m_spReflectedScene);
    g_pSceneLight->SetRotate(lightRotate);
    g_pSceneLight->Update(0.0f, false);
    MirrorReflectedScene(false);
    m_spReflectedScene->UpdateEffects();
    m_spReflectedScene->UpdateProperties();
    NiD3DShaderFactory::UpdateGlobalShaderConstant("f4Depths", depthsSize, savedDepths);
    if (savedDepths != NULL) {
#ifdef PIRATES_BUGFIX
        // Allocated with new[].
        delete[] savedDepths;
#else
        delete savedDepths;
#endif
    }
}

NiRenderedTexture* Water::GetReflectionTexture() {
    if (m_spReflectionTexture != NULL) {
        return m_spReflectionTexture;
    }
    NiTexture::FormatPrefs prefs;
    prefs.m_ePixelLayout = NiTexture::FormatPrefs::HIGH_COLOR_16;
    prefs.m_eAlphaFmt = NiTexture::FormatPrefs::NONE;
    m_spReflectionTexture = NiRenderedTexture::Create(512, 512, g_spRenderer, prefs);
    if (m_spReflectionTexture == NULL) {
        // Out of video memory: make room and try once more.
        GetD3DDevice()->EvictManagedResources();
        m_spReflectionTexture = NiRenderedTexture::Create(512, 512, g_spRenderer, prefs);
    }
    return m_spReflectionTexture;
}

void Water::CreateReflectionCamera() {
    if (m_spReflectionCamera == NULL) {
        m_spReflectionCamera = new GameCamera(45.0f);
        m_spReflectionCamera->SetRenderer(g_spRenderer);
    }
    m_spReflectionCamera->SetTranslate(m_spCamera->GetTranslate());
    m_spReflectionCamera->SetRotate(m_spCamera->GetRotate());
    SetCameraNearFar(m_spReflectionCamera, 10.0f, 100000.0f);
    m_spReflectionCamera->Animate(0.0f);
}

void Water::UpdateReflectionConstants() {
    NiShaderFactory::GetInstance();
    NiPoint3 eye = m_spCamera->GetTranslate();
    float bumpOffset = -50.0f / eye.z;
    D3DXMATRIX reflect;
    GetReflectionMatrix(&reflect);
    NiD3DShaderFactory::UpdateGlobalShaderConstant("mtxReflect", sizeof(reflect), &reflect);
    NiD3DShaderFactory::UpdateGlobalShaderConstant("fBumpOffset", sizeof(bumpOffset), &bumpOffset);
}

// The reflection camera's view of the water, mapped to the reflection texture's coordinates.
void Water::GetReflectionMatrix(D3DXMATRIX* matrix) {
    D3DXMATRIX toTexture(0.5f, 0.0f, 0.0f, 0.0f,
                         0.0f, -0.5f, 0.0f, 0.0f,
                         0.0f, 0.0f, 0.0f, 0.0f,
                         0.5f, 0.5f, 0.0f, 1.0f);
    D3DXMATRIX projection;
    GetCameraProjectionMatrix(m_spReflectionCamera, &projection);
    projection._11 *= 0.1f;
    projection._22 *= 0.1f;
    projection._43 *= 0.1f;
    D3DXMATRIX view;
    GetCameraViewMatrix(m_spReflectionCamera, &view);
    NiMatrix3 rotate = m_spReflectiveWater->GetRotate();
    D3DXMATRIX world;
    D3DXMatrixTranslation(&world, 0.0f, 0.0f, 0.0f);
    world._11 = rotate.GetEntry(0, 0);
    world._12 = rotate.GetEntry(0, 1);
    world._13 = rotate.GetEntry(0, 2);
    world._21 = rotate.GetEntry(1, 0);
    world._22 = rotate.GetEntry(1, 1);
    world._23 = rotate.GetEntry(1, 2);
    world._31 = rotate.GetEntry(2, 0);
    world._32 = rotate.GetEntry(2, 1);
    world._33 = rotate.GetEntry(2, 2);
    *matrix = world * view * projection * toTexture;
}

void Water::CreateBasin() {
    m_spBasin = new NiNode;
    m_spSceneRoot->AttachChild(m_spBasin, true);
    NiZBufferPropertyPtr spZBuffer = new NiZBufferProperty;
    spZBuffer->SetZBufferTest(false);
    spZBuffer->SetZBufferWrite(false);
    NiNodePtr spModel = LoadNif("WaterBasin.nif");
    for (int x = -1; x <= 1; x++) {
        for (int y = -1; y <= 1; y++) {
            NiAVObject* tile = static_cast<NiAVObject*>(spModel->Clone());
            tile->SetTranslate(x * WATER_TILE_SIZE, y * WATER_TILE_SIZE, 0.0f);
            NiZBufferProperty* zBuffer = static_cast<NiZBufferProperty*>(tile->GetProperty(NiProperty::ZBUFFER));
            if (zBuffer != NULL) {
                zBuffer->SetZBufferTest(false);
                zBuffer->SetZBufferWrite(false);
            } else {
                tile->AttachProperty(spZBuffer);
            }
            m_spBasin->AttachChild(tile, true);
        }
    }
    m_spBasin->UpdateProperties();
    m_spBasin->UpdateEffects();
}

// Gives the geometry the shader, unless it has it already.
static void SetGeometryShader(NiGeometry* geometry, const char* shaderName) {
    if (geometry->GetShader() != NULL && strcmp(geometry->GetShader()->GetName(), shaderName) == 0) {
        return;
    }
    geometry->PurgeRendererData(g_spRenderer);
    NiShaderFactory::AttachShader(geometry, shaderName, 0);
}

void Water::CreateReflectiveWater() {
    m_spReflectiveWater = new NiNode;
    NiNodePtr spModel = LoadNif("ReflectiveWater.nif");
    m_spSparkleSurface = LoadNif("sparkle_surface.nif");
    spModel->AttachChild(m_spSparkleSurface, true);
    NiShaderFactory::AttachShader(static_cast<NiGeometry*>(m_spSparkleSurface->GetObjectByName("Plane01")),
        "TOceanWaterSparkle_11", 0);
    NiTexturingProperty* texturing =
        static_cast<NiTexturingProperty*>(spModel->GetObjectByName("Top")->GetProperty(NiProperty::TEXTURING));
    texturing->SetShaderMap(0, new NiTexturingProperty::ShaderMap(GetReflectionTexture(), 0));
    for (int i = 0; i < WATER_TILE_COUNT; i++) {
        m_spReflectiveTiles[i] = static_cast<NiNode*>(spModel->Clone());
        int x = (unsigned int)i / WATER_TILE_ROW - 1;
        int y = (unsigned int)i % WATER_TILE_ROW - 1;
        m_spReflectiveTiles[i]->SetTranslate(x * WATER_TILE_SIZE, y * WATER_TILE_SIZE, 0.0f);
        m_spReflectiveWater->AttachChild(m_spReflectiveTiles[i], true);
    }
    m_spReflectiveWater->Update(0.0f);
    m_spReflectiveWater->UpdateProperties();
    m_spReflectiveWater->UpdateEffects();
    m_center = NiPoint3(-1.0f, -1.0f, -1.0f);
    CreateReflectionCamera();
}

void Water::SetReflectiveShaders(int detail) {
    const D3DADAPTER_IDENTIFIER9& adapter = g_spRenderer->GetAdapterDesc()->GetAdapterIdentifier();
    for (int i = 0; i < WATER_TILE_COUNT; i++) {
        NiGeometry* top = static_cast<NiGeometry*>(m_spReflectiveTiles[i]->GetObjectByName("Top"));
        if (top == NULL) {
            continue;
        }
        const char* shader;
        // The GeForce3 family (device ids 0x200..0x203).
        if (adapter.VendorId == 0x10de && adapter.DeviceId >= 0x200 && adapter.DeviceId <= 0x203) {
            shader = "TOceanWaterEMBM_GF3_11";
        } else if (detail > 1) {
            shader = "TOceanWaterEMBM_11";
        } else {
            shader = "TOceanWaterEMBM_XB";
        }
        SetGeometryShader(top, shader);
    }
}

void Water::CreateSimpleWater(NiNodePtr model) {
    if (model == NULL) {
        model = LoadNif("Water.nif");
    }
    if (m_spSimpleWater == NULL) {
        m_spSimpleWater = new NiNode;
    }
    for (unsigned int i = 0; i < m_spSimpleWater->GetArrayCount(); i++) {
        NiAVObjectPtr spChild = m_spSimpleWater->GetAt(i);
        if (spChild != NULL) {
            m_spSimpleWater->DetachChild(spChild);
        }
    }
    for (int x = -1; x <= 1; x++) {
        for (int y = -1; y <= 1; y++) {
            NiAVObject* tile = static_cast<NiAVObject*>(model->Clone());
            tile->SetTranslate(x * WATER_TILE_SIZE, y * WATER_TILE_SIZE, SIMPLE_WATER_LIFT);
            m_spSimpleWater->AttachChild(tile, true);
        }
    }
    m_spSimpleWater->Update(0.0f);
    m_spSimpleWater->UpdateEffects();
    m_spSimpleWater->UpdateProperties();
    m_center = NiPoint3(-1.0f, -1.0f, -1.0f);
}

void Water::SetShipBattle(bool shipBattle) {
    for (int i = 0; i < WATER_SPARKLE_COUNT; i++) {
        WaterSparkle& sparkle = m_sparkles[i];
        sparkle.m_bShipBattle = shipBattle;
        sparkle.m_battleScale = shipBattle ? g_sparkleBattleScale : 1.0f;
        if (sparkle.m_spSwirl != NULL) {
            if (!shipBattle) {
                sparkle.m_spSwirl->SetAppCulled(false);
            } else if (g_bSwirlDisableShipBattle) {
                sparkle.m_spSwirl->SetAppCulled(true);
            }
        }
    }
}

void Water::SetDetail(int detail) {
    if (detail > 3) {
        detail = 0;
    }
    unsigned int vertexShaderVersion;
    unsigned int pixelShaderVersion;
    GetSupportedShaderVersions(&vertexShaderVersion, &pixelShaderVersion);
    if (pixelShaderVersion < 11) {
        detail = 0;
    }
    if (detail != m_detail) {
        if (detail == 0) {
            m_spRoot->DetachChild(m_spReflectiveWater);
            m_spRoot->AttachChild(m_spSimpleWater, true);
            m_spRoot->UpdateEffects();
            m_spRoot->UpdateProperties();
            m_center = NiPoint3(-1.0f, -1.0f, -1.0f);
            m_detail = detail;
            return;
        }
        if (m_detail == 0) {
            m_spRoot->DetachChild(m_spSimpleWater);
            m_spRoot->AttachChild(m_spReflectiveWater, true);
            m_center = NiPoint3(-1.0f, -1.0f, -1.0f);
        }
        if (detail > 0) {
            SetReflectiveShaders(detail);
            m_spReflectiveWater->UpdateProperties();
            m_spReflectiveWater->UpdateEffects();
        }
    }
    m_detail = detail;
}

void SetWaterTexScale(float scale) {
    NiD3DShaderFactory::UpdateGlobalShaderConstant("fWaterTexScale", sizeof(scale), &scale);
}

float GetWaterTexScale() {
    unsigned int size;
    void* data;
    if (NiD3DShaderFactory::RetrieveGlobalShaderConstant("fWaterTexScale", size, data)) {
        return *static_cast<float*>(data);
    }
    return 0.0f;
}

void Water::SetHeight(int height) {
    float z = (float)height;
    if (z == m_height) {
        return;
    }
    m_height = z;
    const NiPoint3& translate = m_spRoot->GetTranslate();
    m_spRoot->SetTranslate(translate.x, translate.y, z);
    m_spRoot->Update(0.0f, false);
}

void Water::SetRotation(int angleX, int angleY, int angleZ) {
    m_rotation[0] = angleX;
    m_rotation[1] = angleY;
    m_rotation[2] = angleZ;
    if (angleX != 0 || angleY != 0 || angleZ != 0) {
        m_bRotated = true;
        return;
    }
    if (m_spBasin != NULL) {
        m_spBasin->SetRotate(NiMatrix3::IDENTITY);
    }
    if (m_detail == 0) {
        m_spSimpleWater->SetRotate(NiMatrix3::IDENTITY);
    } else {
        m_spRoot->SetRotate(NiMatrix3::IDENTITY);
    }
}

NiCameraPtr Water::SetCamera(NiCameraPtr camera) {
    NiCameraPtr previous = m_spCamera;
    m_spCamera = camera;
    return previous;
}
