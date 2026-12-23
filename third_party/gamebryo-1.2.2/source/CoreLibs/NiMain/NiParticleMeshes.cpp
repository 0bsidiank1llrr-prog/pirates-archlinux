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

#include "NiCamera.h"
#include "NiParticleMeshes.h"
#include "NiProfile.h"

NiImplementRTTI(NiParticleMeshes, NiParticles);

//---------------------------------------------------------------------------
NiParticleMeshes::NiParticleMeshes(unsigned short usVertices, 
    NiPoint3* pVertex, NiPoint3* pNormal, NiColorA* pColor,
    NiQuaternion* pkRots) 
    : 
    NiParticles(new NiParticleMeshesData(usVertices, pVertex, 
        pNormal, pColor, pkRots))
{
    m_bUpdateControllers = true;
}
//---------------------------------------------------------------------------
NiParticleMeshes::NiParticleMeshes(NiParticleMeshesData* pModelData)
    : NiParticles(pModelData)
{
    m_bUpdateControllers = true;
}
//---------------------------------------------------------------------------
NiParticleMeshes::NiParticleMeshes()
{
    // called by NiParticleMeshes::CreateObject
    m_bUpdateControllers = true;
}
//---------------------------------------------------------------------------
void NiParticleMeshes::UpdateWorldData()
{
    NiParticles::UpdateWorldData();

    NiParticleMeshesData* pkData = 
        NiSmartPointerCast(NiParticleMeshesData,m_spModelData);
    assert (pkData);

    NiNode* pkParticlesContainer = pkData->GetContainerNode();

    pkData->UpdateParticles();
    
    pkParticlesContainer->SetRotate(GetWorldRotate());
    pkParticlesContainer->SetTranslate(GetWorldTranslate());
    pkParticlesContainer->SetScale(GetWorldScale());

    pkParticlesContainer->UpdateDownwardPass(m_fTime, false);

    if (pkData->GetNeedPropertyEffectUpdate())
    {
        UpdateProperties();
        UpdateEffects();

        pkData->SetNeedPropertyEffectUpdate(false);
    }
}
//---------------------------------------------------------------------------
void NiParticleMeshes::UpdateDownwardPass(float fTime,
    bool bUpdateControllers)
{
    // NOTE: When changing UpdateDownwardPass, UpdateSelectedDownwardPass,
    // or UpdateRigidDownwardPass, remember to make equivalent changes
    // the all of these functions.

    NIPROFILE_EVAL(m_kUpdateDownTime.Start());
    NIPROFILE_EVAL(m_kUpdateDownTimeNoChildren.Start());
    // NIPROFILE: don't increment m_uiUpdateDownCalls because we're calling 
    // parent UpdateDownwardPass

    m_fTime = fTime;
    m_bUpdateControllers = bUpdateControllers;
    NiParticles::UpdateDownwardPass(fTime, bUpdateControllers);

    NIPROFILE_EVAL(m_kUpdateDownTime.Stop());
    NIPROFILE_EVAL(m_kUpdateDownTimeNoChildren.Stop());
}
//---------------------------------------------------------------------------
void NiParticleMeshes::UpdateSelectedDownwardPass(float fTime)
{
    // NOTE: When changing UpdateDownwardPass, UpdateSelectedDownwardPass,
    // or UpdateRigidDownwardPass, remember to make equivalent changes
    // the all of these functions.

    NIPROFILE_EVAL(m_kUpdateDownTime.Start());
    NIPROFILE_EVAL(m_kUpdateDownTimeNoChildren.Start());
    // NIPROFILE: don't increment m_uiUpdateDownCalls because we're calling 
    // parent UpdateDownwardPass

    m_fTime = fTime;

    NiParticles::UpdateSelectedDownwardPass(fTime);

    NIPROFILE_EVAL(m_kUpdateDownTime.Stop());
    NIPROFILE_EVAL(m_kUpdateDownTimeNoChildren.Stop());
}
//---------------------------------------------------------------------------
void NiParticleMeshes::UpdateRigidDownwardPass(float fTime)
{
    // NOTE: When changing UpdateDownwardPass, UpdateSelectedDownwardPass,
    // or UpdateRigidDownwardPass, remember to make equivalent changes
    // the all of these functions.

    NIPROFILE_EVAL(m_kUpdateDownTime.Start());
    NIPROFILE_EVAL(m_kUpdateDownTimeNoChildren.Start());
    // NIPROFILE: don't increment m_uiUpdateDownCalls because we're calling 
    // parent UpdateDownwardPass

    m_fTime = fTime;

    NiParticles::UpdateRigidDownwardPass(fTime);

    NIPROFILE_EVAL(m_kUpdateDownTime.Stop());
    NIPROFILE_EVAL(m_kUpdateDownTimeNoChildren.Stop());
}
//---------------------------------------------------------------------------
void NiParticleMeshes::SetSelectiveUpdateFlags(bool& bSelectiveUpdate, 
     bool bSelectiveUpdateTransforms, bool& bRigid)
{
    NiGeometry::SetSelectiveUpdateFlags(bSelectiveUpdate, 
        true, bRigid);

    NiNode* pkParticlesContainer = 
        (NiSmartPointerCast(NiParticleMeshesData,m_spModelData))->
        GetContainerNode();

    pkParticlesContainer->SetSelectiveUpdateFlags(bSelectiveUpdate, 
        true, bRigid);

    bRigid = false;
    pkParticlesContainer->SetSelectiveUpdateRigid(bRigid);
}
//---------------------------------------------------------------------------
void NiParticleMeshes::UpdatePropertiesDownward(NiPropertyState* pkParentState)
{
    NiParticles::UpdatePropertiesDownward(pkParentState);

    NiNode* pkParticlesContainer = 
        (NiSmartPointerCast(NiParticleMeshesData,m_spModelData))->
        GetContainerNode();

    pkParticlesContainer->UpdatePropertiesDownward(m_spPropertyState);
}
//---------------------------------------------------------------------------
void NiParticleMeshes::UpdateEffectsDownward(
    NiDynamicEffectState* pkParentState)
{
    NiParticles::UpdateEffectsDownward(pkParentState);

    NiNode* pkParticlesContainer = 
        (NiSmartPointerCast(NiParticleMeshesData,m_spModelData))->
        GetContainerNode();

    pkParticlesContainer->UpdateEffectsDownward(m_spEffectState);
}
//---------------------------------------------------------------------------
void NiParticleMeshes::Display(NiCamera* pkCamera)
{
    NiNode* pkParticlesContainer = 
        (NiSmartPointerCast(NiParticleMeshesData,m_spModelData))->
        GetContainerNode();
    pkParticlesContainer->Display(pkCamera);
}
//---------------------------------------------------------------------------
void NiParticleMeshes::PurgeRendererData(NiRenderer* pkRenderer)
{
    NiParticles::PurgeRendererData(pkRenderer);

    NiParticleMeshesData* pkPMData = 
        NiSmartPointerCast(NiParticleMeshesData, m_spModelData);

    if (pkPMData && pkPMData->GetContainerNode())
        pkPMData->GetContainerNode()->PurgeRendererData(pkRenderer);
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// cloning
//---------------------------------------------------------------------------
NiObject* NiParticleMeshes::CreateClone(
    NiCloningProcess& kCloning)
{
    NiParticleMeshes* pkParticles = new NiParticleMeshes;
    CopyMembers(pkParticles, kCloning);
    return pkParticles;
}
//---------------------------------------------------------------------------
void NiParticleMeshes::CopyMembers(NiParticleMeshes* pkDest,
    NiCloningProcess& kCloning)
{
    NiParticles::CopyMembers(pkDest, kCloning);
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// streaming
//---------------------------------------------------------------------------
NiObject* NiParticleMeshes::CreateObject()
{
    return new NiParticleMeshes;
}
//---------------------------------------------------------------------------
void NiParticleMeshes::LoadBinary(NiStream& kStream)
{
    NiParticles::LoadBinary(kStream);
}
//---------------------------------------------------------------------------
void NiParticleMeshes::LinkObject(NiStream& kStream)
{
    NiParticles::LinkObject(kStream);
}
//---------------------------------------------------------------------------
bool NiParticleMeshes::RegisterStreamables(NiStream& kStream)
{
    return NiParticles::RegisterStreamables(kStream);
}
//---------------------------------------------------------------------------
void NiParticleMeshes::SaveBinary(NiStream& kStream)
{
    NiParticles::SaveBinary(kStream);
}
//---------------------------------------------------------------------------
bool NiParticleMeshes::IsEqual(NiObject* pkObject)
{
    return NiParticles::IsEqual(pkObject);
}
//---------------------------------------------------------------------------
void NiParticleMeshes::GetViewerStrings(NiTArray<char*>* pkStrings)
{
    NiParticles::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiParticles::m_RTTI.GetName()));
}
//---------------------------------------------------------------------------
