// NUMERICAL DESIGN LIMITED PROPRIETARY INFORMATION
//
// This software is supplied under the terms of a license agreement or
// nondisclosure agreement with Numerical Design Limited and may not 
// be copied or disclosed except in accordance with the terms of that 
// agreement.
//
//      Copyright (c) 1996-2005 Numerical Design Limited.
//      All Rights Reserved.
//
// Numerical Design Limited, Chapel Hill, North Carolina 27514
// http://www.ndl.com

// Precompiled Header
#include "NiMainPCH.h"

#include "NiScreenSpaceCamera.h"
#include "NiBackToFrontAccumulator.h"
#include "NiBool.h"
#include "NiPoint2.h"
#include "NiZBufferProperty.h"

NiImplementRTTI(NiScreenSpaceCamera,NiCamera);

//---------------------------------------------------------------------------
NiScreenSpaceCamera::NiScreenSpaceCamera()
{
    // Create new node to hold all NiScreenGeometry objects
    m_spScene = new NiNode();
    
    NiZBufferProperty* pkZBuffer = new NiZBufferProperty;
    pkZBuffer->SetZBufferTest(false);
    pkZBuffer->SetZBufferWrite(false);
    m_spScene->AttachProperty(pkZBuffer);

    m_spScene->SetTranslate(0.0f, 0.0f, 1.0f);//near plane

    m_spScene->UpdateProperties();
    m_spScene->UpdateEffects();

    // view frustum
    m_kViewFrustum.m_bOrtho = true;

    UpdateWorldData();   
    UpdateWorldBound();  
    
    m_spBackToFrontAccumulator = new NiBackToFrontAccumulator;
}
//---------------------------------------------------------------------------
NiScreenSpaceCamera::~NiScreenSpaceCamera()
{
}
//---------------------------------------------------------------------------
void NiScreenSpaceCamera::UpdateWorldData()
{
    NiAVObject::UpdateWorldData();

    // update camera direction, up, and right
    // Note that this is not the conventional frame of reference!
    m_kWorld.m_Rotate.GetCol(0, m_kWorldRight);
    m_kWorld.m_Rotate.GetCol(1, m_kWorldUp);
    m_kWorld.m_Rotate.GetCol(2, m_kWorldDir);

    // Reverse up and down!
    m_kWorldUp = -m_kWorldUp;

    // update the camera clipping planes
    // This shouldn't be done until after UpdateRenderTargetBounds has run
    SetCullingPlanes(m_kViewFrustum);

    // compute world to camera matrix
    WorldToCameraMatrix();
}
//---------------------------------------------------------------------------
void NiScreenSpaceCamera::Click()
{
    if (!m_spRenderer)
        return;

    m_spRenderer->SetCameraData(m_kWorld.m_Translate, m_kWorldDir, 
        m_kWorldUp, m_kWorldRight, m_kViewFrustum, m_kPort);

    m_spRenderer->BeginPaint();
    
    DrawScreenGeometry();
    DrawScreenPolys();
    DrawScreenTextures();
    
    m_spRenderer->EndPaint();
}
//---------------------------------------------------------------------------
void NiScreenSpaceCamera::DetachScreenGeometry(NiAVObject* pkScreenObject)
{
    m_spScene->DetachChild(pkScreenObject);
}
//---------------------------------------------------------------------------
void NiScreenSpaceCamera::DrawScreenGeometry()
{
    // Begin using ScreenGeometry sorter
    NiAccumulatorPtr spOriginalSorter = m_spRenderer->GetSorter();
    m_spRenderer->SetSorter(m_spBackToFrontAccumulator);
    m_spBackToFrontAccumulator->StartAccumulating(this);

    if (m_spScene && m_spScene->IsVisualObject())
    {   
        m_spRenderer->SetCameraData(m_kWorld.m_Translate, m_kWorldDir, 
            m_kWorldUp, m_kWorldRight, m_kViewFrustum, m_kPort);

        // Store the current sorter
        NiAccumulatorPtr spOriginalSorter = m_spRenderer->GetSorter();
        m_spRenderer->SetSorter(m_spBackToFrontAccumulator);

        m_spScene->CullShow(this);

        // were all planes reenabled?
        assert(m_uiActivePlaneFlags == ALL_PLANES_FLAG);

        // If there was an active sorter during the rendering pass, close it
        m_spBackToFrontAccumulator->FinishAccumulating();
    }

    // restore the original sorter (in case we NULLed it out)
    m_spRenderer->SetSorter(spOriginalSorter);
}
//---------------------------------------------------------------------------
void NiScreenSpaceCamera::UpdateRenderTargetBounds()
{
    // Set up projection from backbuffer width and height
    float fWidth = (float)m_spRenderer->GetBackbufferWidth();
    float fHeight = (float)m_spRenderer->GetBackbufferHeight();

    m_kViewFrustum.m_fLeft = 0.5f;
    m_kViewFrustum.m_fRight = fWidth + 0.5f;
    m_kViewFrustum.m_fTop = fHeight - 0.5f;
    m_kViewFrustum.m_fBottom = -0.5f;
    m_kViewFrustum.m_fNear = 1.0f;
    m_kViewFrustum.m_fFar = m_kViewFrustum.m_fNear * ms_fMaxFarNearRatio;
    m_kViewFrustum.m_bOrtho = true;

    m_spScene->SetTranslate(0.0f, -fHeight, m_kViewFrustum.m_fNear);
    // Scene needs to be updated after this!

    SetCullingPlanes(m_kViewFrustum);
}
//---------------------------------------------------------------------------
void NiScreenSpaceCamera::PurgeRendererData(NiRenderer* pkRenderer)
{
    NiCamera::PurgeRendererData(pkRenderer);

    // Handle scene, which will contain NiScreenGeometry objects.
    m_spScene->PurgeRendererData(pkRenderer);
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// cloning
//---------------------------------------------------------------------------
NiObject* NiScreenSpaceCamera::CreateClone(
    NiCloningProcess& kCloning)
{
    NiScreenSpaceCamera* pkCamera = new NiScreenSpaceCamera;
    assert(pkCamera);
    CopyMembers(pkCamera, kCloning);
    return pkCamera;
}
//---------------------------------------------------------------------------
void NiScreenSpaceCamera::CopyMembers(NiScreenSpaceCamera* pkDest,
    NiCloningProcess& kCloning)
{
    NiCamera::CopyMembers(pkDest, kCloning);

    // Clone NiScreenGeometry scene
    if (m_spScene)
        pkDest->m_spScene = (NiNode*)m_spScene->CreateClone(kCloning);
}
//---------------------------------------------------------------------------
void NiScreenSpaceCamera::ProcessClone(NiCloningProcess& kCloning)
{
    NiCamera::ProcessClone(kCloning);

    if (m_spScene)
    {
        m_spScene->ProcessClone(kCloning);
    }
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// streaming
//---------------------------------------------------------------------------
NiObject* NiScreenSpaceCamera::CreateObject()
{
    return new NiScreenSpaceCamera;
}
//---------------------------------------------------------------------------
void NiScreenSpaceCamera::LoadBinary(NiStream& kStream)
{
    NiCamera::LoadBinary(kStream);
}
//---------------------------------------------------------------------------
void NiScreenSpaceCamera::LinkObject(NiStream& kStream)
{
    NiCamera::LinkObject(kStream);
}
//---------------------------------------------------------------------------
bool NiScreenSpaceCamera::RegisterStreamables(NiStream& kStream)
{
    if (!NiCamera::RegisterStreamables(kStream))
        return false;

    return true;
}
//---------------------------------------------------------------------------
void NiScreenSpaceCamera::SaveBinary(NiStream& kStream)
{
    NiCamera::SaveBinary(kStream);
}
//---------------------------------------------------------------------------
bool NiScreenSpaceCamera::IsEqual(NiObject* pkObject)
{
    if (!NiCamera::IsEqual(pkObject))
        return false;

    return true;
}
//---------------------------------------------------------------------------
void NiScreenSpaceCamera::GetViewerStrings(NiTArray<char*>* pkStrings)
{
    NiCamera::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiScreenSpaceCamera::m_RTTI.GetName()));
}
//---------------------------------------------------------------------------
