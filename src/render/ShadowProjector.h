#ifndef RENDER_SHADOWPROJECTOR_H
#define RENDER_SHADOWPROJECTOR_H

#include <NiAccumulator.h>
#include <NiCamera.h>
#include <NiNode.h>
#include <NiPoint3.h>
#include <NiProperty.h>
#include <NiRenderedTexture.h>
#include <NiTPointerList.h>
#include <NiTextureEffect.h>

#include "render/FPropertyOverrideAccumulator.h"
#include "render/Renderer.h"

// A scene model's shadow (SceneModel::m_pShadowProjector, 0x24 bytes): its camera looks at the model from far along
// m_direction and draws it (in the projector's override properties: flat, light grey, untextured) into a 256 x 256
// texture, which the texture effect projects onto what m_pNode lights.
class ShadowProjector {
public:
    ShadowProjector();

    // Makes the camera, the texture, the effect and the accumulator, and draws once.
    void Init();
    // Aims the camera, draws the model into the texture and moves the projection.
    void Update();
    // The camera on the line through the model's centre along m_direction, framing its bound.
    void AimCamera();
    // The effect's projection from the camera's frame (the model's bound fills the texture).
    void UpdateProjection();

    // Draws the model into the texture (inline at both uses in the original).
    __forceinline void Render() {
        g_spRenderer->SetRenderTarget(m_spTexture);
        g_spRenderer->SetBackgroundColor(NiColor(1.0f, 1.0f, 1.0f));
        m_spCamera->Clear(NiRenderer::CLEAR_BACKBUFFER | NiRenderer::CLEAR_ZBUFFER);
        NiAccumulator* sorter = g_spRenderer->GetSorter();
        g_spRenderer->SetSorter(m_spAccumulator);
        m_spCamera->Click();
        g_spRenderer->SetSorter(sorter);
        g_spRenderer->SetRenderTarget(NULL);
    }

    NiCameraPtr m_spCamera;
    NiRenderedTexturePtr m_spTexture;
    NiTextureEffectPtr m_spEffect;
    FPropertyOverrideAccumulatorPtr m_spAccumulator;
    NiNode* m_pRoot;                   // the model, which the camera frames
    NiPoint3 m_direction;              // of the light; unit length
    NiNode* m_pNode;                   // the node the effect is attached to
};

// Takes the dynamic effects off a node: its effect list, and its children that are effects.
void DetachDynamicEffects(NiAVObject* object);

#endif
