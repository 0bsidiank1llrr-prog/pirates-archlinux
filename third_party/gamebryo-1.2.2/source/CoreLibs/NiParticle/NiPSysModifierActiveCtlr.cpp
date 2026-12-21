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

#include "NiPSysModifierActiveCtlr.h"

NiImplementRTTI(NiPSysModifierActiveCtlr, NiPSysModifierBoolCtlr);

//---------------------------------------------------------------------------
NiPSysModifierActiveCtlr::NiPSysModifierActiveCtlr(const char* pcModifierName)
    : NiPSysModifierBoolCtlr(pcModifierName)
{
}
//---------------------------------------------------------------------------
NiPSysModifierActiveCtlr::NiPSysModifierActiveCtlr()
{
}
//---------------------------------------------------------------------------
bool NiPSysModifierActiveCtlr::InterpTargetIsCorrectType(NiObjectNET* 
    pkTarget) const
{
    if (!NiPSysModifierCtlr::InterpTargetIsCorrectType(pkTarget))
    {
        return false;
    }

    NiPSysModifier* pkModifier = ((NiParticleSystem*) pkTarget)
        ->GetModifierByName(m_pcModifierName);

    if (pkModifier)
        return true;
    else
        return false;
}
//---------------------------------------------------------------------------
void NiPSysModifierActiveCtlr::GetTargetBoolValue(bool& bValue)
{
    assert(m_pkModifier);
    bValue = m_pkModifier->GetActive();
}
//---------------------------------------------------------------------------
void NiPSysModifierActiveCtlr::SetTargetBoolValue(bool bValue)
{
    assert(m_pkModifier);
    if (m_pkModifier->GetActive() != bValue)
    {
        m_pkModifier->SetActive(bValue);
    }
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// Cloning
//---------------------------------------------------------------------------
NiObject* NiPSysModifierActiveCtlr::CreateClone(NiCloningProcess& kCloning)
{
    NiPSysModifierActiveCtlr* pkClone = new NiPSysModifierActiveCtlr;
    CopyMembers(pkClone, kCloning);
    return pkClone;
}
//---------------------------------------------------------------------------
void NiPSysModifierActiveCtlr::CopyMembers(NiPSysModifierActiveCtlr* pkDest,
    NiCloningProcess& kCloning)
{
    NiPSysModifierBoolCtlr::CopyMembers(pkDest, kCloning);
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// Streaming
//---------------------------------------------------------------------------
NiObject* NiPSysModifierActiveCtlr::CreateObject()
{
    return new NiPSysModifierActiveCtlr;
}
//---------------------------------------------------------------------------
void NiPSysModifierActiveCtlr::LoadBinary(NiStream& kStream)
{
    NiPSysModifierBoolCtlr::LoadBinary(kStream);
}
//---------------------------------------------------------------------------
void NiPSysModifierActiveCtlr::LinkObject(NiStream& kStream)
{
    NiPSysModifierBoolCtlr::LinkObject(kStream);
}
//---------------------------------------------------------------------------
bool NiPSysModifierActiveCtlr::RegisterStreamables(NiStream& kStream)
{
    return NiPSysModifierBoolCtlr::RegisterStreamables(kStream);
}
//---------------------------------------------------------------------------
void NiPSysModifierActiveCtlr::SaveBinary(NiStream& kStream)
{
    NiPSysModifierBoolCtlr::SaveBinary(kStream);
}
//---------------------------------------------------------------------------
bool NiPSysModifierActiveCtlr::IsEqual(NiObject* pkObject)
{
    return NiPSysModifierBoolCtlr::IsEqual(pkObject);
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// Viewer Strings
//---------------------------------------------------------------------------
void NiPSysModifierActiveCtlr::GetViewerStrings(NiTArray<char*>* pkStrings)
{
    NiPSysModifierBoolCtlr::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiPSysModifierActiveCtlr::m_RTTI
        .GetName()));
}
//---------------------------------------------------------------------------
