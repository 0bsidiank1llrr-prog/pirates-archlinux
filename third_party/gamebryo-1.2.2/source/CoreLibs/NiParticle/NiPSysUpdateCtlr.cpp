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

#include "NiPSysUpdateCtlr.h"

NiImplementRTTI(NiPSysUpdateCtlr, NiTimeController);

//---------------------------------------------------------------------------
NiPSysUpdateCtlr::NiPSysUpdateCtlr()
{
    m_fLoKeyTime = m_fHiKeyTime = 0.0f;
}
//---------------------------------------------------------------------------
void NiPSysUpdateCtlr::Update(float fTime)
{
    m_fLoKeyTime = -NI_INFINITY;
    m_fHiKeyTime = NI_INFINITY;
    SetCycleType(CLAMP);
    bool bDontDoUpdate = DontDoUpdate(fTime);
    m_fLoKeyTime = m_fHiKeyTime = 0.0f;

    if (!m_pTarget || bDontDoUpdate)
    {
        return;
    }

    // Updpate particle system.
    ((NiParticleSystem*) m_pTarget)->UpdateSystem(m_fScaledTime);
}
//---------------------------------------------------------------------------
void NiPSysUpdateCtlr::SetTarget(NiObjectNET* pkTarget)
{
    NiTimeController::SetTarget(pkTarget);

    if (m_pTarget)
    {
        // Ensure that this controller is the last one in m_pTarget's
        // controller list. NiTimeController::SetTarget ensures that this is
        // the first controller in the list.
        NiTimeController* pkCtlr = m_pTarget->GetControllers();
        assert(pkCtlr);
        while (pkCtlr->GetNext())
        {
            pkCtlr = pkCtlr->GetNext();
        }
        if (pkCtlr != this)
        {
            pkCtlr->SetNext(this);
            m_pTarget->SetControllers(m_spNext);
            m_spNext = NULL;
        }
    }
}
//---------------------------------------------------------------------------
bool NiPSysUpdateCtlr::TargetIsRequiredType() const
{
    return NiIsKindOf(NiParticleSystem, m_pTarget);
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// Cloning
//---------------------------------------------------------------------------
NiObject* NiPSysUpdateCtlr::CreateClone(NiCloningProcess& kCloning)
{
    NiPSysUpdateCtlr* pkClone = new NiPSysUpdateCtlr;
    CopyMembers(pkClone, kCloning);
    return pkClone;
}
//---------------------------------------------------------------------------
void NiPSysUpdateCtlr::CopyMembers(NiPSysUpdateCtlr* pkDest,
    NiCloningProcess& kCloning)
{
    NiTimeController::CopyMembers(pkDest, kCloning);
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// Streaming
//---------------------------------------------------------------------------
NiObject* NiPSysUpdateCtlr::CreateObject()
{
    return new NiPSysUpdateCtlr;
}
//---------------------------------------------------------------------------
void NiPSysUpdateCtlr::LoadBinary(NiStream& kStream)
{
    NiTimeController::LoadBinary(kStream);
}
//---------------------------------------------------------------------------
void NiPSysUpdateCtlr::LinkObject(NiStream& kStream)
{
    NiTimeController::LinkObject(kStream);
}
//---------------------------------------------------------------------------
bool NiPSysUpdateCtlr::RegisterStreamables(NiStream& kStream)
{
    return NiTimeController::RegisterStreamables(kStream);
}
//---------------------------------------------------------------------------
void NiPSysUpdateCtlr::SaveBinary(NiStream& kStream)
{
    NiTimeController::SaveBinary(kStream);
}
//---------------------------------------------------------------------------
bool NiPSysUpdateCtlr::IsEqual(NiObject* pkObject)
{
    return NiTimeController::IsEqual(pkObject);
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// Viewer strings
//---------------------------------------------------------------------------
void NiPSysUpdateCtlr::GetViewerStrings(NiTArray<char*>* pkStrings)
{
    NiTimeController::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiPSysUpdateCtlr::m_RTTI.GetName()));
}
//---------------------------------------------------------------------------
