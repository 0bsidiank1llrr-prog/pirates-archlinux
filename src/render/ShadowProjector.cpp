#include "render/ShadowProjector.h"

#include <NiMaterialProperty.h>
#include <NiShadeProperty.h>
#include <NiTexturingProperty.h>
#include <NiVertexColorProperty.h>

// The shadow texture's size in pixels.
static const unsigned int s_shadowTextureSize = 256;
#define SHADOW_CAMERA_NEAR 100.0f
#define SHADOW_CAMERA_FAR 10000.0f
// How far from the model's centre the camera stands, back along the light.
#define SHADOW_CAMERA_DISTANCE 5000.0f
// The camera's view is the model's bound and this much more.
#define SHADOW_FRAME_MARGIN 1.05f
// The projection maps the model's bound into the texture with this much room: the diameter and 5%.
#define SHADOW_PROJECTION_DIAMETERS 2.1f
#define SHADOW_GREY 0.75f

ShadowProjector::ShadowProjector()
{
    m_spTexture = NULL;
    m_spCamera = NULL;
    m_spEffect = NULL;
    m_spAccumulator = NULL;
    m_pNode = NULL;
}

void ShadowProjector::Init()
{
    m_spCamera = new NiCamera;
    NiFrustum frustum = m_spCamera->GetViewFrustum();
    frustum.m_fNear = SHADOW_CAMERA_NEAR;
    frustum.m_fFar = SHADOW_CAMERA_FAR;
    m_spCamera->SetViewFrustum(frustum);
    NiTexture::FormatPrefs prefs;
    prefs.m_ePixelLayout = NiTexture::FormatPrefs::TRUE_COLOR_32;
    m_spTexture = NiRenderedTexture::Create(s_shadowTextureSize, s_shadowTextureSize, g_spRenderer, prefs);
    m_spCamera->SetRenderer(g_spRenderer);
    m_spEffect = new NiTextureEffect;
    m_spEffect->SetEffectTexture(m_spTexture);
    m_spEffect->SetTextureFilter(NiTexturingProperty::FILTER_BILERP);
    m_spEffect->SetTextureClamp(NiTexturingProperty::CLAMP_S_CLAMP_T);
    m_spEffect->SetTextureType(NiTextureEffect::PROJECTED_SHADOW);
    m_spEffect->SetTextureCoordGen(NiTextureEffect::WORLD_PARALLEL);
    m_spAccumulator = new FPropertyOverrideAccumulator;

    NiVertexColorPropertyPtr spVertexColor = new NiVertexColorProperty;
    spVertexColor->SetSourceMode(NiVertexColorProperty::SOURCE_IGNORE);
    spVertexColor->SetLightingMode(NiVertexColorProperty::LIGHTING_E);
    m_spAccumulator->AddProperty(spVertexColor);
    NiMaterialPropertyPtr spMaterial = new NiMaterialProperty;
    spMaterial->SetEmittance(NiColor(SHADOW_GREY, SHADOW_GREY, SHADOW_GREY));
    spMaterial->SetAlpha(1.0f);
    m_spAccumulator->AddProperty(spMaterial);
    m_spAccumulator->AddProperty(new NiTexturingProperty);
    NiShadeProperty* shade = new NiShadeProperty;
    shade->SetSmooth(false);
    m_spAccumulator->AddProperty(shade);

    Render();
}

void ShadowProjector::UpdateProjection()
{
    float scale = 1.0f / (m_pRoot->GetWorldBound().GetRadius() * SHADOW_PROJECTION_DIAMETERS);
    NiPoint3 down = -m_spCamera->GetWorldUpVector();
    NiPoint3 row0 = m_spCamera->GetWorldRightVector() * scale;
    NiPoint3 row1 = down * scale;
    NiMatrix3 projection;
    projection.SetRow(0, row0);
    projection.SetRow(1, row1);
    projection.SetRow(2, NiPoint3::ZERO);
    const NiPoint3& eye = m_spCamera->GetWorldTranslate();
    m_spEffect->SetModelProjectionMatrix(projection);
    m_spEffect->SetModelProjectionTranslation(NiPoint3(-(row0 * eye - 0.5f), -(row1 * eye - 0.5f), 0.0f));
    m_spEffect->Update(0.0f);
}

void ShadowProjector::AimCamera()
{
    NiPoint3 offset = m_direction * SHADOW_CAMERA_DISTANCE;
    NiPoint3 center = m_pRoot->GetWorldBound().GetCenter();
    m_spCamera->SetTranslate(center - offset);
    m_spCamera->Update(0.0f);
    float x2 = m_direction.x * m_direction.x;
    float y2 = m_direction.y * m_direction.y;
    float z2 = m_direction.z * m_direction.z;
    // Up is the axis the light runs least along.
    if (x2 < y2) {
        if (z2 < x2) {
            m_spCamera->LookAtWorldPoint(center, NiPoint3::UNIT_Z);
        } else {
            m_spCamera->LookAtWorldPoint(center, NiPoint3::UNIT_X);
        }
    } else if (z2 < y2) {
        m_spCamera->LookAtWorldPoint(center, NiPoint3::UNIT_Z);
    } else {
        m_spCamera->LookAtWorldPoint(center, NiPoint3::UNIT_Y);
    }
    m_spCamera->Update(0.0f);
    NiPoint3 toCenter = center - m_spCamera->GetWorldTranslate();
    float halfSize = m_pRoot->GetWorldBound().GetRadius() / toCenter.Length() * SHADOW_FRAME_MARGIN;
    NiFrustum frustum = m_spCamera->GetViewFrustum();
    frustum.m_fLeft = -halfSize;
    frustum.m_fRight = halfSize;
    frustum.m_fTop = halfSize;
    frustum.m_fBottom = -halfSize;
    m_spCamera->SetViewFrustum(frustum);
}

void ShadowProjector::Update()
{
    AimCamera();
    Render();
    UpdateProjection();
}

void DetachDynamicEffects(NiAVObject* object)
{
    if (object == NULL || !NiIsKindOf(NiNode, object)) {
        return;
    }
    NiNode* node = NiStaticCast(NiNode, object);
    node->DetachAllEffects();
    for (unsigned int i = 0; i < node->GetArrayCount(); i++) {
        NiAVObject* child = node->GetAt(i);
        if (child != NULL && NiIsKindOf(NiDynamicEffect, child)) {
            node->DetachChild(child);
        }
    }
}
