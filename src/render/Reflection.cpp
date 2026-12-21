#include "render/Reflection.h"

#include <NiD3DShaderFactory.h>
#include <NiShaderFactory.h>
#include <NiStencilProperty.h>
#include <NiTexturingProperty.h>

#include "game/GameGlobals.h"
#include "game/ShipSpawn.h"
#include "render/GameCamera.h"
#include "render/Renderer.h"
#include "render/Widescreen.h"

void Reflection::Release() {
    m_spTexture = NULL;
    m_spCamera = NULL;
    m_spScene = NULL;
}

void Reflection::Init(NiAVObject* surface, NiCamera* camera) {
    m_pSurface = surface;
    SetUpSurface(surface);
    m_pCamera = camera;
    m_spScene = new NiNode;
    CreateCamera();
}

void Reflection::CreateCamera() {
    m_spCamera = new GameCamera(45.0f);
    m_spCamera->SetRenderer(g_spRenderer);
    m_spCamera->SetTranslate(m_pCamera->GetTranslate());
    m_spCamera->SetRotate(m_pCamera->GetRotate());
    SetCameraNearFar(m_spCamera, 10.0f, 100000.0f);
    AnimateCamera(m_spCamera, 0.0f);
}

void Reflection::Render(NiAVObject* reflected) {
    m_pReflected = reflected;
    g_spRenderer->SetRenderTarget(m_spTexture);
    g_spRenderer->SetBackgroundColor(NiColor(0.0f, 0.0f, 0.0f));
    m_spCamera->Clear(NiRenderer::CLEAR_BACKBUFFER | NiRenderer::CLEAR_ZBUFFER);
    m_pCamera = g_spCamera;
    m_spCamera->SetTranslate(m_pCamera->GetWorldTranslate());
    m_spCamera->SetRotate(m_pCamera->GetWorldRotate());
#ifdef PIRATES_MODERN
    // Widescreen: the world camera's aspect, the screen's, so the reflection lines up with the scene; vanilla passes
    // 16:9 or 4:3 by g_bWidescreen, which nothing sets.
    SetCameraFov(m_spCamera, GetCameraFov(m_pCamera), GetScreenAspect());
#else
    SetCameraFov(m_spCamera, GetCameraFov(m_pCamera), g_bWidescreen ? WIDESCREEN_ASPECT : STANDARD_ASPECT);
#endif
    AnimateCamera(m_spCamera, 0.0f);
    MirrorScene();
    m_spCamera->SetScene(m_spScene);
    m_spCamera->Click();
    m_spCamera->SwapBuffers();
    m_spCamera->SetScene(NULL);
    g_spRenderer->SetRenderTarget(NULL);
    g_spRenderer->SetBackgroundColor(NiColor(94 / 255.0f, 164 / 255.0f, 226 / 255.0f));
    MirrorScene();
    NiShaderFactory::GetInstance();
    D3DXMATRIX reflect;
    GetReflectionMatrix(&reflect);
    NiD3DShaderFactory::UpdateGlobalShaderConstant("mtxReflect", sizeof(reflect), &reflect);
}

// The texture is made again after evicting the managed resources when the first try fails (no video memory).
static NiRenderedTexturePtr CreateReflectionTexture() {
    NiTexture::FormatPrefs prefs;
    prefs.m_eMipMapped = NiTexture::FormatPrefs::MIP_DEFAULT;
    prefs.m_eAlphaFmt = NiTexture::FormatPrefs::NONE;
    prefs.m_ePixelLayout = NiTexture::FormatPrefs::HIGH_COLOR_16;
    NiRenderedTexturePtr spTexture =
        NiRenderedTexture::Create(REFLECTION_TEXTURE_SIZE, REFLECTION_TEXTURE_SIZE, g_spRenderer, prefs);
    if (spTexture == NULL) {
        GetD3DDevice()->EvictManagedResources();
        spTexture = NiRenderedTexture::Create(REFLECTION_TEXTURE_SIZE, REFLECTION_TEXTURE_SIZE, g_spRenderer, prefs);
    }
    return spTexture;
}

void Reflection::SetUpSurface(NiAVObject* surface) {
    NiTexturingProperty* texturing = (NiTexturingProperty*)surface->GetProperty(NiProperty::TEXTURING);
    m_spTexture = CreateReflectionTexture();
    texturing->SetShaderMap(0, new NiTexturingProperty::ShaderMap(m_spTexture, 0));
    NiShaderFactory::AttachShader(NiStaticCast(NiGeometry, surface), "TDanceReflections_11", 0);
}

void Reflection::MirrorScene() {
    for (unsigned int i = 0; i < m_spScene->GetArrayCount(); i++) {
        NiAVObjectPtr spChild = m_spScene->GetAt(i);
        if (spChild != NULL) {
            NiNodePtr spNode = NiDynamicCast(NiNode, spChild);
            if (spNode != NULL) {
                for (unsigned int j = 0; j < spNode->GetArrayCount(); j++) {
                    NiAVObjectPtr spObject = spNode->GetAt(j);
                    if (spObject != NULL) {
                        NiMatrix3 rotate = spObject->GetRotate();
                        rotate.SetEntry(2, 2, rotate.GetEntry(2, 2) * -1.0f);
                        spObject->SetRotate(rotate);
                        spObject->Update(0.0f, false);
                        FlipCulling(spObject);
                    }
                }
            }
        }
    }
}

void Reflection::FlipCulling(NiAVObject* object) {
    NiStencilProperty* stencil = (NiStencilProperty*)object->GetProperty(NiProperty::STENCIL);
    if (object == NULL) {
        return;
    }
    if (NiIsKindOf(NiGeometry, object)) {
        if (stencil != NULL) {
            if (stencil->GetDrawMode() != NiStencilProperty::DRAW_BOTH) {
                stencil->SetDrawMode(stencil->GetDrawMode() == NiStencilProperty::DRAW_CCW ? NiStencilProperty::DRAW_CW
                                                                                         : NiStencilProperty::DRAW_CCW);
            }
        } else {
            stencil = new NiStencilProperty;
            stencil->SetDrawMode(NiStencilProperty::DRAW_CW);
            object->AttachProperty(stencil);
            object->UpdateProperties();
        }
    }
    NiNode* node = NiDynamicCast(NiNode, object);
    if (node != NULL) {
        for (unsigned int i = 0; i < node->GetArrayCount(); i++) {
            NiAVObject* child = node->GetAt(i);
            if (child != NULL) {
                FlipCulling(child);
            }
        }
    }
}

void Reflection::GetReflectionMatrix(D3DXMATRIX* matrix) {
    D3DXMATRIX toTexture(0.5f, 0.0f, 0.0f, 0.0f,
                         0.0f, -0.5f, 0.0f, 0.0f,
                         0.0f, 0.0f, 0.0f, 0.0f,
                         0.5f, 0.5f, 0.0f, 1.0f);
    NiFrustum frustum;
    D3DXMATRIX projection;
    GetCameraProjectionMatrix(m_spCamera, &projection);
    frustum = m_spCamera->GetViewFrustum();
    float scale = 1.0f / frustum.m_fNear;
    projection._11 *= scale;
    projection._22 *= scale;
    projection._43 *= scale;
    D3DXMATRIX view;
    GetCameraViewMatrix(m_spCamera, &view);
    NiMatrix3 rotate = m_pReflected->GetRotate();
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
    D3DXMATRIX product = world * view * projection * toTexture;
    D3DXMatrixTranspose(matrix, &product);
}
