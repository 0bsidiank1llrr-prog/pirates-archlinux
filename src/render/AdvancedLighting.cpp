#include "render/AdvancedLighting.h"

#include <NiAlphaProperty.h>
#include <NiCamera.h>
#include <NiNode.h>
#include <NiTriStrips.h>

#include "core/IniFile.h"
#include "game/GameGlobals.h"
#include "game/GameState.h"
#include "render/FShadowManager.h"
#include "render/FrameRender.h"
#include "render/HudDraw.h"
#include "render/Renderer.h"
#ifdef PIRATES_MODERN
#include "render/Widescreen.h"
#endif

AdvancedLighting* g_pAdvancedLighting;

// The render textures' size; the quads draw all of it over the whole interface.
#define ADVANCED_LIGHTING_TEXTURE_SIZE 512
// The list array's first size and growth.
#define REFLECTIVE_LIST_SLOTS 8
// White at an alpha: the blur passes' quads.
#define GLOW_QUAD_COLOUR(alpha) ((unsigned int)(alpha) << 24 | 0xffffff)

// Makes the quad add its texture to what is behind it (source alpha, destination one) and brings it up to date.
static inline void PrepareAdditiveQuad(NiTriStrips* quad) {
    NiAlphaProperty* alpha = (NiAlphaProperty*)quad->GetProperty(NiProperty::ALPHA);
    alpha->SetSrcBlendMode(NiAlphaProperty::ALPHA_SRCALPHA);
    alpha->SetDestBlendMode(NiAlphaProperty::ALPHA_ONE);
    quad->UpdateProperties();
    quad->Update(0.0f, false);
}

// A quad of the whole texture over the interface, moved by offset pixels and grown by offset each way.
static inline NiTriStrips* AdvancedLightingQuad(NiTexture* texture, int offset, unsigned int colour) {
#ifdef PIRATES_MODERN
    // Widescreen: the render textures hold the whole (Hor+) screen, so the quads cover the whole screen, not the 4:3
    // interface inside it. Over the interface only, the glow was the wide view squeezed into the 4:3 box (a shifted,
    // shrunk second image: the "ghosts") and the darkening stopped at the box's edges (a seam).
    int screenX;
    int screenY;
    int screenWidth;
    int screenHeight;
    GetHudScreenRect(&screenX, &screenY, &screenWidth, &screenHeight);
    return DrawHudQuad(texture, 0, 0, ADVANCED_LIGHTING_TEXTURE_SIZE, ADVANCED_LIGHTING_TEXTURE_SIZE, screenX + offset,
                       screenY + offset, screenWidth + offset, screenHeight + offset, colour, 0);
#else
    return DrawHudQuad(texture, 0, 0, ADVANCED_LIGHTING_TEXTURE_SIZE, ADVANCED_LIGHTING_TEXTURE_SIZE, offset, offset,
                    g_interfaceWidth + offset, g_interfaceHeight + offset, colour, 0);
#endif
}

AdvancedLighting::~AdvancedLighting() {
    if (m_pWorld != NULL) {
        delete m_pWorld;
        m_pWorld = NULL;
    }
    if (m_pBlur != NULL) {
        delete m_pBlur;
        m_pBlur = NULL;
    }
    if (m_pReflectiveLists != NULL) {
        delete m_pReflectiveLists;
        m_pReflectiveLists = NULL;
    }
}

void AdvancedLighting::Init() {
    m_pWorld = new RenderTexture;
    m_pBlur = new RenderTexture;
    m_pWorld->Create(DrawScene, ADVANCED_LIGHTING_TEXTURE_SIZE, ADVANCED_LIGHTING_TEXTURE_SIZE);
    m_pBlur->Create(DrawWorldBlur, ADVANCED_LIGHTING_TEXTURE_SIZE, ADVANCED_LIGHTING_TEXTURE_SIZE);
    m_pReflectiveLists = new NiTArray<NiTArray<NiAVObject*>*>(REFLECTIVE_LIST_SLOTS, REFLECTIVE_LIST_SLOTS);
    LoadSettings("Data\\AdvancedLighting.ini", "GLOBAL");
}

void AdvancedLighting::RenderWorldGlow() {
    NiColorA shadowColor = g_pShadowManager->m_shadowColor;
    g_pShadowManager->SetShadowColor(NiColorA(0.0f, 0.0f, 0.0f, m_shadowDarkness));
    m_pWorld->m_draw = DrawScene;
    m_pBlur->m_draw = DrawWorldBlur;
    PushScreenState(g_screenId);
    m_pWorld->Render((float)g_elapsedScaledInputLogTimeSecs);
    BlurRenderedTexture(m_pWorld->GetTexture(), 1);
    NiTriStrips* darken = AdvancedLightingQuad(NULL, 0, (int)(m_darkAmount * 255.0f) << 24);
    darken->UpdateProperties();
    darken->Update(0.0f, false);
    NiTriStrips* glow = AdvancedLightingQuad(m_pWorld->GetTexture(), 0, GLOW_QUAD_COLOUR((int)(m_addAmount * 255.0f)));
    PrepareAdditiveQuad(glow);
    PopScreenState();
    g_pShadowManager->SetShadowColor(shadowColor);
}

void AdvancedLighting::LoadSettings(const char* path, const char* group) {
    IniFile ini;
    ini.Load(path);
    ini.SetGroup(group);
    ini.GetFloat("DarkAmount", &m_darkAmount);
    ini.GetFloat("AddAmount", &m_addAmount);
    ini.GetFloat("ShadowDarkness", &m_shadowDarkness);
}

void AdvancedLighting::RenderReflectiveGlow() {
    m_pWorld->m_draw = DrawReflectiveLists;
    m_pBlur->m_draw = DrawReflectiveBlur;
    PushScreenState(g_screenId);
    m_pWorld->Render((float)g_elapsedScaledInputLogTimeSecs);
    BlurRenderedTexture(m_pWorld->GetTexture(), 1);
    m_pBlur->Render((float)g_elapsedScaledInputLogTimeSecs);
    BlurRenderedTexture(m_pBlur->GetTexture(), 1);
    NiTriStrips* glow = AdvancedLightingQuad(m_pBlur->GetTexture(), 0, GLOW_QUAD_COLOUR(0x40));
    PrepareAdditiveQuad(glow);
    PopScreenState();
    m_pReflectiveLists->RemoveAll();
}

void AdvancedLighting::RemoveReflectiveList(NiTArray<NiAVObject*>* list) {
    unsigned int index;
    for (index = 0; index < m_pReflectiveLists->GetAllocatedSize(); index++) {
        if (m_pReflectiveLists->GetAt(index) == list) {
            break;
        }
    }
    if (index == m_pReflectiveLists->GetAllocatedSize()) {
        index = (unsigned int)-1;
    }
    if (index != (unsigned int)-1) {
        m_pReflectiveLists->RemoveAtAndFill(index);
    }
}

// The passes below draw into the current render target through the interface camera, on black.

void AdvancedLighting::DrawWorldBlur() {
    NiColor background = g_backgroundColor;
    SetBackgroundColor(NiColor(0.0f, 0.0f, 0.0f));
    g_spCamera->Clear(NiRenderer::CLEAR_BACKBUFFER | NiRenderer::CLEAR_STENCIL | NiRenderer::CLEAR_ZBUFFER);
    g_spRenderer->SetCameraData(g_spInterfaceCamera->GetWorldLocation(), g_spInterfaceCamera->GetWorldDirection(),
                                g_spInterfaceCamera->GetWorldUpVector(), g_spInterfaceCamera->GetWorldRightVector(),
                                g_spInterfaceCamera->GetViewFrustum(), g_spInterfaceCamera->GetViewPort());
    g_spRenderer->BeginPaint();
    g_spRenderer->GetSorter()->StartAccumulating(g_spInterfaceCamera);
    NiTriStrips* right = AdvancedLightingQuad(g_pAdvancedLighting->m_pWorld->GetTexture(), 1, GLOW_QUAD_COLOUR(0x40));
    PrepareAdditiveQuad(right);
    right->CullShow(g_spInterfaceCamera);
    NiTriStrips* left = AdvancedLightingQuad(g_pAdvancedLighting->m_pWorld->GetTexture(), -1, GLOW_QUAD_COLOUR(0x40));
    PrepareAdditiveQuad(left);
#ifdef PIRATES_BUGFIX
    // The second and third quads were set up and drawn through the first one's variable: the first was drawn three
    // times, the other two never.
    left->CullShow(g_spInterfaceCamera);
#else
    right->CullShow(g_spInterfaceCamera);
#endif
    NiTriStrips* centre = AdvancedLightingQuad(g_pAdvancedLighting->m_pWorld->GetTexture(), 0, GLOW_QUAD_COLOUR(0x80));
#ifdef PIRATES_BUGFIX
    PrepareAdditiveQuad(centre);
    centre->CullShow(g_spInterfaceCamera);
#else
    PrepareAdditiveQuad(left);
    right->CullShow(g_spInterfaceCamera);
#endif
    g_spRenderer->GetSorter()->FinishAccumulating();
    g_spRenderer->EndPaint();
    SetBackgroundColor(background);
    static_cast<NiNode*>(g_spInterfaceRoot->GetAt(0))->DetachChild(right);
    static_cast<NiNode*>(g_spInterfaceRoot->GetAt(0))->DetachChild(left);
    static_cast<NiNode*>(g_spInterfaceRoot->GetAt(0))->DetachChild(centre);
}

void AdvancedLighting::DrawReflectiveBlur() {
    NiColor background = g_backgroundColor;
    SetBackgroundColor(NiColor(0.0f, 0.0f, 0.0f));
    g_spCamera->Clear(NiRenderer::CLEAR_BACKBUFFER | NiRenderer::CLEAR_STENCIL | NiRenderer::CLEAR_ZBUFFER);
    g_spRenderer->SetCameraData(g_spInterfaceCamera->GetWorldLocation(), g_spInterfaceCamera->GetWorldDirection(),
                                g_spInterfaceCamera->GetWorldUpVector(), g_spInterfaceCamera->GetWorldRightVector(),
                                g_spInterfaceCamera->GetViewFrustum(), g_spInterfaceCamera->GetViewPort());
    g_spRenderer->BeginPaint();
    g_spRenderer->GetSorter()->StartAccumulating(g_spInterfaceCamera);
    NiTriStrips* right = AdvancedLightingQuad(g_pAdvancedLighting->m_pWorld->GetTexture(), 2, GLOW_QUAD_COLOUR(0x60));
    PrepareAdditiveQuad(right);
    NiTriStrips* left = AdvancedLightingQuad(g_pAdvancedLighting->m_pWorld->GetTexture(), -2, GLOW_QUAD_COLOUR(0x60));
    PrepareAdditiveQuad(left);
    NiTriStrips* centre = AdvancedLightingQuad(g_pAdvancedLighting->m_pWorld->GetTexture(), 0, GLOW_QUAD_COLOUR(0x80));
    PrepareAdditiveQuad(centre);
    centre->CullShow(g_spInterfaceCamera);
    left->CullShow(g_spInterfaceCamera);
    right->CullShow(g_spInterfaceCamera);
    g_spRenderer->GetSorter()->FinishAccumulating();
    g_spRenderer->EndPaint();
    SetBackgroundColor(background);
    static_cast<NiNode*>(g_spInterfaceRoot->GetAt(0))->DetachChild(right);
    static_cast<NiNode*>(g_spInterfaceRoot->GetAt(0))->DetachChild(left);
    static_cast<NiNode*>(g_spInterfaceRoot->GetAt(0))->DetachChild(centre);
}

void AdvancedLighting::DrawReflectiveLists() {
    NiColor background = g_backgroundColor;
    SetBackgroundColor(NiColor(0.0f, 0.0f, 0.0f));
    g_spCamera->Clear(NiRenderer::CLEAR_BACKBUFFER | NiRenderer::CLEAR_STENCIL | NiRenderer::CLEAR_ZBUFFER);
    g_spRenderer->SetCameraData(g_spCamera->GetWorldLocation(), g_spCamera->GetWorldDirection(),
                                g_spCamera->GetWorldUpVector(), g_spCamera->GetWorldRightVector(),
                                g_spCamera->GetViewFrustum(), g_spCamera->GetViewPort());
    g_spRenderer->BeginPaint();
    NiAccumulatorPtr spSorter = g_spRenderer->GetSorter();
    NiTArray<NiTArray<NiAVObject*>*>* lists = g_pAdvancedLighting->m_pReflectiveLists;
    for (unsigned int i = 0; i < lists->GetEffectiveSize(); i++) {
        spSorter->StartAccumulating(g_spCamera);
        for (unsigned int j = 0; j < lists->GetAt(i)->GetEffectiveSize(); j++) {
            NiAVObject* object = lists->GetAt(i)->GetAt(j);
            if (!object->GetAppCulled()) {
                object->Display(g_spCamera);
            }
        }
        spSorter->FinishAccumulating();
    }
    g_spCamera->SetScene(g_spSceneRoot);
    g_spRenderer->EndPaint();
    SetBackgroundColor(background);
}
