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
#include "NiParticlePCH.h"

#include "NiParticleSystem.h"
#include <NiCloningProcess.h>
#include "NiPSysModifierCtlr.h"
#include <NiNode.h>
#include <NiVersion.h>

//---------------------------------------------------------------------------
// The following copyright notice may not be removed.
static char NDLCopyRight[] NI_UNUSED = 
    "Copyright 2005 Numerical Design, Ltd.";
//---------------------------------------------------------------------------
static char acGamebryoVersion[] NI_UNUSED = 
    GAMEBRYO_MODULE_VERSION_STRING(NiParticle);
//---------------------------------------------------------------------------

NiImplementRTTI(NiParticleSystem, NiParticles);

//---------------------------------------------------------------------------
NiParticleSystem::NiParticleSystem(unsigned short usMaxNumParticles,
    NiPoint3* pkPositions, NiColorA* pkColors, NiQuaternion* pkRotations,
    NiParticleInfo* pkParticleInfo, bool bWorldSpace) :
    NiParticles(new NiPSysData(usMaxNumParticles, pkPositions, pkColors,
    pkRotations, pkParticleInfo)), m_bWorldSpace(bWorldSpace),
    m_fLastTime(-NI_INFINITY), m_bResetSystem(false)
{
}
//---------------------------------------------------------------------------
NiParticleSystem::NiParticleSystem(NiPSysData* pkData,
    bool bWorldSpace) : NiParticles(pkData), m_bWorldSpace(bWorldSpace),
    m_fLastTime(-NI_INFINITY), m_bResetSystem(false)
{
}
//---------------------------------------------------------------------------
NiParticleSystem::NiParticleSystem() : m_bWorldSpace(true),
    m_fLastTime(-NI_INFINITY), m_bResetSystem(false)
{
}
//---------------------------------------------------------------------------
void NiParticleSystem::SetModelData(NiGeometryData* pkModelData)
{
    // The model data must be of type NiPSysData.
    assert(NiIsKindOf(NiPSysData, pkModelData));
    NiParticles::SetModelData(pkModelData);
}
//---------------------------------------------------------------------------
void NiParticleSystem::UpdateSystem(float fTime)
{
    // Get particle data.
    NiPSysData* pkData = NiSmartPointerCast(NiPSysData, m_spModelData);

    // Actually add any particles that were created by modifiers last frame.
    pkData->ResolveAddedParticles();

    // Reset particle system if the last time is greater than the current
    // time.
    if (m_bResetSystem || m_fLastTime > fTime)
    {
        PerformSystemReset();
        m_bResetSystem = false;
    }

    // Initialize the last time.
    if (m_fLastTime == -NI_INFINITY)
    {
        m_fLastTime = fTime;
    }

    // Update modifiers.
    NiTListIterator kIter = m_kModifierList.GetHeadPos();
    while (kIter)
    {
        NiPSysModifier* pkModifier = m_kModifierList.GetNext(kIter);
        pkModifier->UpdateModifier(fTime, pkData);
    }

    // Mark geometry as changed.
    pkData->MarkAsChanged(NiGeometryData::VERTEX_MASK |
        NiGeometryData::NORMAL_MASK | NiGeometryData::COLOR_MASK);

    m_fLastTime = fTime;
}
//---------------------------------------------------------------------------
void NiParticleSystem::PerformSystemReset()
{
    // Remove all particles in system and reset the last time.
    NiPSysData* pkData = NiSmartPointerCast(NiPSysData, m_spModelData);
    pkData->ClearAllParticles();
    m_fLastTime = -NI_INFINITY;

    // Notify modifiers of reset.
    NiTListIterator kIter = m_kModifierList.GetHeadPos();
    while (kIter)
    {
        NiPSysModifier* pkModifier = m_kModifierList.GetNext(kIter);
        pkModifier->HandleReset();
    }

    // Notify modifier controllers of reset.
    NiTimeController* pkCtlr = m_spControllers;
    while (pkCtlr)
    {
        NiPSysModifierCtlr* pkModifierCtlr = NiDynamicCast(NiPSysModifierCtlr,
            pkCtlr);
        if (pkModifierCtlr)
        {
            pkModifierCtlr->HandleReset();
        }

        pkCtlr = pkCtlr->GetNext();
    }
}
//---------------------------------------------------------------------------
void NiParticleSystem::AddModifier(NiPSysModifier* pkModifier)
{
    assert(pkModifier && pkModifier->GetName());

    // Insert the modifier into the list in the proper order.
    bool bInserted = false;
    NiTListIterator kIter = m_kModifierList.GetHeadPos();
    if (!kIter)
    {
        m_kModifierList.AddHead(pkModifier);
        bInserted = true;
    }
    while (kIter)
    {
        NiPSysModifier* pkCurModifier = m_kModifierList.Get(kIter);
        if (pkCurModifier->GetOrder() > pkModifier->GetOrder())
        {
            m_kModifierList.InsertBefore(kIter, pkModifier);
            bInserted = true;
            break;
        }
        kIter = m_kModifierList.GetNextPos(kIter);
    }
    if (!bInserted)
    {
        m_kModifierList.AddTail(pkModifier);
    }

    // Add name to map.
    m_kNameToModifierMap.SetAt(pkModifier->GetName(), pkModifier);

    // Set target of modifier.
    pkModifier->SetSystemPointer(this);
}
//---------------------------------------------------------------------------
void NiParticleSystem::InitializeNewParticle(unsigned short usNewParticle)
{
    // Get the data object.
    assert(NiIsKindOf(NiPSysData, m_spModelData));
    NiPSysData* pkData = NiSmartPointerCast(NiPSysData, m_spModelData);

    // Initialize new particle with modifiers.
    NiTListIterator kIter = m_kModifierList.GetHeadPos();
    while (kIter)
    {
        NiPSysModifier* pkModifier = m_kModifierList.GetNext(kIter);
        pkModifier->Initialize(pkData, usNewParticle);
    }
}
//---------------------------------------------------------------------------
void NiParticleSystem::UpdateDownwardPass(float fTime,
    bool bUpdateControllers)
{
    UpdateWorldData();

    NiParticles::UpdateDownwardPass(fTime, bUpdateControllers);
}
//---------------------------------------------------------------------------
void NiParticleSystem::UpdateSelectedDownwardPass(float fTime)
{
    if (GetSelectiveUpdateTransforms())
    {
        UpdateWorldData();
    }

    NiParticles::UpdateSelectedDownwardPass(fTime);
}
//---------------------------------------------------------------------------
void NiParticleSystem::UpdateRigidDownwardPass(float fTime)
{
    if (GetSelectiveUpdateTransforms())
    {
        UpdateWorldData();
    }

    NiParticles::UpdateRigidDownwardPass(fTime);
}
//---------------------------------------------------------------------------
void NiParticleSystem::UpdateWorldData()
{
    NiParticles::UpdateWorldData();

    if (m_bWorldSpace)
    {
        m_kWorld.m_Translate = NiPoint3::ZERO;
        m_kWorld.m_Rotate = NiMatrix3::IDENTITY;
    }
}
//---------------------------------------------------------------------------
void NiParticleSystem::UpdateWorldBound()
{
    NiParticles::UpdateWorldBound();

    if (m_bWorldSpace)
    {
        m_kWorldBound = m_spModelData->GetBound();
        m_kWorldBound.SetCenterAndRadius(m_kWorld.m_fScale *
            m_kWorldBound.GetCenter(), m_kWorld.m_fScale *
            m_kWorldBound.GetRadius());
    }
}
//---------------------------------------------------------------------------
void NiParticleSystem::SetSelectiveUpdateFlags(bool& bSelectiveUpdate, 
    bool bSelectiveUpdateTransforms, bool& bRigid)
{
    bSelectiveUpdate = true;
    bSelectiveUpdateTransforms = true;
    bRigid = false;
    SetSelectiveUpdate(bSelectiveUpdate);
    SetSelectiveUpdateTransforms(bSelectiveUpdateTransforms);
    SetSelectiveUpdatePropertyControllers(true);
    SetSelectiveUpdateRigid(bRigid);
}
//---------------------------------------------------------------------------
void NiParticleSystem::FindMinBeginKeyTimeRecursive(NiAVObject* pkObject,
    float& fMinTime)
{
    if (NiIsKindOf(NiParticleSystem, pkObject))
    {
        NiTimeController* pkCtlr = pkObject->GetControllers();
        while(pkCtlr)
        {
            if (NiIsKindOf(NiPSysModifierCtlr, pkCtlr) &&
                pkCtlr->GetBeginKeyTime() < fMinTime)
            {
                fMinTime = pkCtlr->GetBeginKeyTime();
            }

            pkCtlr = pkCtlr->GetNext();
        }
    }
    else if (NiIsKindOf(NiNode, pkObject))
    {
        NiNode* pkNode = (NiNode*) pkObject;
        for (unsigned int ui = 0; ui < pkNode->GetArrayCount(); ui++)
        {
            NiAVObject* pkChild = pkNode->GetAt(ui);
            if (pkChild)
            {
                FindMinBeginKeyTimeRecursive(pkChild, fMinTime);
            }
        }
    }
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// Cloning
//---------------------------------------------------------------------------
NiObject* NiParticleSystem::CreateClone(NiCloningProcess& kCloning)
{
    NiParticleSystem* pkClone = new NiParticleSystem;
    CopyMembers(pkClone, kCloning);
    return pkClone;
}
//---------------------------------------------------------------------------
void NiParticleSystem::CopyMembers(NiParticleSystem* pkDest,
    NiCloningProcess& kCloning)
{
    NiParticles::CopyMembers(pkDest, kCloning);

    pkDest->m_bWorldSpace = m_bWorldSpace;

    NiTListIterator kIter = m_kModifierList.GetHeadPos();
    while (kIter)
    {
        NiPSysModifier* pkModifier = m_kModifierList.GetNext(kIter);
        pkDest->m_kModifierList.AddTail((NiPSysModifier*)
            pkModifier->CreateClone(kCloning));
    }

    pkDest->m_fLastTime = m_fLastTime;

    pkDest->m_spModelData = (NiPSysData*) m_spModelData->CreateClone(
        kCloning);
}
//---------------------------------------------------------------------------
void NiParticleSystem::ProcessClone(NiCloningProcess& kCloning)
{
    NiParticles::ProcessClone(kCloning);

    NiObject* pkClone;
    bool bCloned = kCloning.m_pkCloneMap->GetAt(this, pkClone);
    assert(bCloned);
    NiParticleSystem* pkDest = (NiParticleSystem*) pkClone;

    NiTMapIterator kMapIter = m_kNameToModifierMap.GetFirstPos();
    while (kMapIter)
    {
        const char* pcName;
        NiPSysModifier* pkModifier;
        m_kNameToModifierMap.GetNext(kMapIter, pcName, pkModifier);

        bCloned = kCloning.m_pkCloneMap->GetAt(pkModifier, pkClone);
        assert(bCloned);

        pkDest->m_kNameToModifierMap.SetAt(pcName,
            (NiPSysModifier*) pkClone);
    }

    NiTListIterator kListIter = m_kModifierList.GetHeadPos();
    while (kListIter)
    {
        NiPSysModifier* pkModifier = m_kModifierList.GetNext(kListIter);
        pkModifier->ProcessClone(kCloning);
    }

    m_spModelData->ProcessClone(kCloning);
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// Streaming
//---------------------------------------------------------------------------
NiObject* NiParticleSystem::CreateObject()
{
    return new NiParticleSystem;
}
//---------------------------------------------------------------------------
void NiParticleSystem::LoadBinary(NiStream& kStream)
{
    NiParticles::LoadBinary(kStream);

    NiBool bWorldSpace;
    NiStreamLoadBinary(kStream, bWorldSpace);
    m_bWorldSpace = (bWorldSpace != 0);

    kStream.ReadMultipleLinkIDs();  // m_kModifierList
}
//---------------------------------------------------------------------------
void NiParticleSystem::LinkObject(NiStream& kStream)
{
    NiParticles::LinkObject(kStream);

    unsigned int uiNumModifiers = kStream.GetNumberOfLinkIDs();
    for (unsigned int ui = 0; ui < uiNumModifiers; ui++)
    {
        NiPSysModifier* pkModifier = (NiPSysModifier*)
            kStream.GetObjectFromLinkID();
        AddModifier(pkModifier);
    }
}
//---------------------------------------------------------------------------
bool NiParticleSystem::RegisterStreamables(NiStream& kStream)
{
    if (!NiParticles::RegisterStreamables(kStream))
    {
        return false;
    }

    NiTListIterator kIter = m_kModifierList.GetHeadPos();
    while (kIter)
    {
        NiPSysModifier* pkModifier = m_kModifierList.GetNext(kIter);
        pkModifier->RegisterStreamables(kStream);
    }

    return true;
}
//---------------------------------------------------------------------------
void NiParticleSystem::SaveBinary(NiStream& kStream)
{
    NiParticles::SaveBinary(kStream);

    NiBool bWorldSpace = m_bWorldSpace;
    NiStreamSaveBinary(kStream, bWorldSpace);

    NiStreamSaveBinary(kStream, m_kModifierList.GetSize());
    NiTListIterator kIter = m_kModifierList.GetHeadPos();
    while (kIter)
    {
        NiPSysModifier* pkModifier = m_kModifierList.GetNext(kIter);
        kStream.SaveLinkID(pkModifier);
    }
}
//---------------------------------------------------------------------------
bool NiParticleSystem::IsEqual(NiObject* pkObject)
{
    if (!NiParticles::IsEqual(pkObject))
    {
        return false;
    }

    NiParticleSystem* pkDest = (NiParticleSystem*) pkObject;

    if (m_bWorldSpace != pkDest->m_bWorldSpace)
    {
        return false;
    }

    NiTListIterator kListIter = m_kModifierList.GetHeadPos();
    while (kListIter)
    {
        NiPSysModifier* pkModifier = m_kModifierList.GetNext(kListIter);
        NiPSysModifier* pkDestModifier = pkDest->GetModifierByName(
            pkModifier->GetName());
        if (!pkModifier->IsEqual(pkDestModifier))
        {
            return false;
        }
    }

    NiTMapIterator kMapIter = m_kNameToModifierMap.GetFirstPos();
    while (kMapIter)
    {
        const char* pcName;
        NiPSysModifier* pkModifier;
        m_kNameToModifierMap.GetNext(kMapIter, pcName, pkModifier);

        NiPSysModifier* pkDestModifier;
        bool bFound = pkDest->m_kNameToModifierMap.GetAt(pcName,
            pkDestModifier);
        if (!bFound || !pkModifier->IsEqual(pkDestModifier))
        {
            return false;
        }
    }

    return true;
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// Viewer strings
//---------------------------------------------------------------------------
void NiParticleSystem::GetViewerStrings(NiTArray<char*>* pkStrings)
{
    NiParticles::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiParticleSystem::m_RTTI.GetName()));
    pkStrings->Add(NiGetViewerString("World Space", m_bWorldSpace));

    NiTListIterator kIter = m_kModifierList.GetHeadPos();
    while (kIter)
    {
        NiPSysModifier* pkModifier = m_kModifierList.GetNext(kIter);
        pkModifier->GetViewerStrings(pkStrings);
    }
}
//---------------------------------------------------------------------------
