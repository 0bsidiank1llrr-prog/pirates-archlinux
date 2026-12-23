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

#include "NiPSysResetOnLoopCtlr.h"
#include "NiParticleSystem.h"

NiImplementRTTI(NiPSysResetOnLoopCtlr, NiTimeController);

//---------------------------------------------------------------------------
NiPSysResetOnLoopCtlr::NiPSysResetOnLoopCtlr() :
    m_fLastScaledTime(-NI_INFINITY)
{
}
//---------------------------------------------------------------------------
void NiPSysResetOnLoopCtlr::Update(float fTime)
{
    SetCycleType(LOOP);

    if (!m_pTarget || DontDoUpdate(fTime))
    {
        return;
    }

    if (m_fLastScaledTime == -NI_INFINITY)
    {
        m_fLastScaledTime = m_fScaledTime;
    }

    if (m_fLastScaledTime > m_fScaledTime)
    {
        // Controller has looped, so reset particle system.
        ((NiParticleSystem*) m_pTarget)->ResetParticleSystem();
    }

    m_fLastScaledTime = m_fScaledTime;
}
//---------------------------------------------------------------------------
bool NiPSysResetOnLoopCtlr::TargetIsRequiredType() const
{
    return NiIsKindOf(NiParticleSystem, m_pTarget);
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// Cloning
//---------------------------------------------------------------------------
NiObject* NiPSysResetOnLoopCtlr::CreateClone(NiCloningProcess& kCloning)
{
    NiPSysResetOnLoopCtlr* pkClone = new NiPSysResetOnLoopCtlr;
    CopyMembers(pkClone, kCloning);
    return pkClone;
}
//---------------------------------------------------------------------------
void NiPSysResetOnLoopCtlr::CopyMembers(NiPSysResetOnLoopCtlr* pkDest,
    NiCloningProcess& kCloning)
{
    NiTimeController::CopyMembers(pkDest, kCloning);
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// Streaming
//---------------------------------------------------------------------------
NiObject* NiPSysResetOnLoopCtlr::CreateObject()
{
    return new NiPSysResetOnLoopCtlr;
}
//---------------------------------------------------------------------------
void NiPSysResetOnLoopCtlr::LoadBinary(NiStream& kStream)
{
    NiTimeController::LoadBinary(kStream);
}
//---------------------------------------------------------------------------
void NiPSysResetOnLoopCtlr::LinkObject(NiStream& kStream)
{
    NiTimeController::LinkObject(kStream);
}
//---------------------------------------------------------------------------
bool NiPSysResetOnLoopCtlr::RegisterStreamables(NiStream& kStream)
{
    return NiTimeController::RegisterStreamables(kStream);
}
//---------------------------------------------------------------------------
void NiPSysResetOnLoopCtlr::SaveBinary(NiStream& kStream)
{
    NiTimeController::SaveBinary(kStream);
}
//---------------------------------------------------------------------------
bool NiPSysResetOnLoopCtlr::IsEqual(NiObject* pkObject)
{
    return NiTimeController::IsEqual(pkObject);
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// Viewer strings
//---------------------------------------------------------------------------
void NiPSysResetOnLoopCtlr::GetViewerStrings(NiTArray<char*>* pkStrings)
{
    NiTimeController::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiPSysResetOnLoopCtlr::m_RTTI
        .GetName()));
}
//---------------------------------------------------------------------------
