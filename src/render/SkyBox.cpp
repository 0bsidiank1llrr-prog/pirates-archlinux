#include "render/SkyBox.h"

#include <math.h>

#include <NiZBufferProperty.h>

#include "render/FEntity.h"

// The field of view of a sky box's camera, in degrees.
static const float s_skyBoxFieldOfView = 45.0f;

SkyBox::SkyBox(const char* path, NiCamera* viewCamera, float scale, float height, bool fixedHeight) {
    m_pViewCamera = viewCamera;
    m_pEntity = new FEntity;
    m_pEntity->Load(path, false, false);
    m_spCamera = new GameCamera(s_skyBoxFieldOfView);
    m_scale = scale;
    m_bFixedHeight = fixedHeight;
    if (fixedHeight) {
        m_height = height;
        m_pEntity->SetPosition(0.0f, 0.0f, height);
        m_pEntity->Update(0.0f);
    }
    m_spCamera->AttachScene(m_pEntity->GetRoot());
    NiZBufferProperty* zBuffer =
        NiStaticCast(NiZBufferProperty, m_pEntity->GetRoot()->GetProperty(NiProperty::ZBUFFER));
    zBuffer->SetZBufferWrite(false);
    m_pEntity->GetRoot()->SetScale((float)fabs((double)(viewCamera->GetViewFrustum().m_fFar * m_scale)));
    m_pEntity->GetRoot()->UpdateEffects();
    m_pEntity->GetRoot()->UpdateProperties();
    m_pEntity->GetRoot()->Update(0.0f, true);
    m_spCamera->SetViewFrustum(viewCamera->GetViewFrustum());
    m_spCamera->Animate(1.0f);
}

SkyBox::~SkyBox() {
    m_spCamera = NULL;
    if (m_pEntity->GetRoot()->GetParent() != NULL) {
        m_pEntity->GetRoot()->GetParent()->DetachChild(m_pEntity->GetRoot());
    }
    if (m_pEntity != NULL) {
        delete m_pEntity;
        m_pEntity = NULL;
    }
}

void SkyBox::SetModel(const char* path, float scale) {
    if (m_pEntity == NULL || path == NULL) {
        return;
    }
    m_pEntity->Load(path, false, false);
    m_spCamera->AttachScene(m_pEntity->GetRoot());
    NiZBufferProperty* zBuffer =
        NiStaticCast(NiZBufferProperty, m_pEntity->GetRoot()->GetProperty(NiProperty::ZBUFFER));
    zBuffer->SetZBufferWrite(false);
    m_pEntity->GetRoot()->UpdateEffects();
    m_pEntity->GetRoot()->UpdateProperties();
    m_scale = scale;
}

void SkyBox::Render() {
    m_spCamera->SetViewFrustum(m_pViewCamera->GetViewFrustum());
    m_pEntity->GetRoot()->SetScale((float)fabs((double)(m_pViewCamera->GetViewFrustum().m_fFar * m_scale)));
    m_pEntity->GetRoot()->Update(0.0f, true);
    m_spCamera->SetRotate(m_pViewCamera->GetWorldRotate());
    if (m_bFixedHeight) {
        m_spCamera->SetTranslate(NiPoint3(0.0f, 0.0f, m_height));
    } else {
        m_spCamera->SetTranslate(NiPoint3(0.0f, 0.0f, m_pViewCamera->GetTranslate().z));
    }
    m_spCamera->Animate(0.0f);
    m_spCamera->Click();
}
