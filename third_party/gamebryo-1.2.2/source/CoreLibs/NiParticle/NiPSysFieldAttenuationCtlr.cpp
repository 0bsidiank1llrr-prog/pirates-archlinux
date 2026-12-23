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

#include "NiPSysFieldAttenuationCtlr.h"
#include "NiPSysFieldModifier.h"

NiImplementRTTI(NiPSysFieldAttenuationCtlr, NiPSysModifierFloatCtlr);

//---------------------------------------------------------------------------
NiPSysFieldAttenuationCtlr::NiPSysFieldAttenuationCtlr(
    const char* pcModifierName) : NiPSysModifierFloatCtlr(pcModifierName)
{
}
//---------------------------------------------------------------------------
NiPSysFieldAttenuationCtlr::NiPSysFieldAttenuationCtlr() 
{
}
//---------------------------------------------------------------------------
bool NiPSysFieldAttenuationCtlr::InterpTargetIsCorrectType(
    NiObjectNET* pkTarget) const
{
    if (!NiPSysModifierCtlr::InterpTargetIsCorrectType(pkTarget))
    {
        return false;
    }

    NiPSysModifier* pkModifier = ((NiParticleSystem*) pkTarget)
        ->GetModifierByName(m_pcModifierName);
    assert(pkModifier);

    return NiIsKindOf(NiPSysFieldModifier, pkModifier);
}
//---------------------------------------------------------------------------
void NiPSysFieldAttenuationCtlr::GetTargetFloatValue(float& fValue)
{
    fValue = ((NiPSysFieldModifier*) m_pkModifier)->GetAttenuation();
}
//---------------------------------------------------------------------------
void NiPSysFieldAttenuationCtlr::SetTargetFloatValue(float fValue)
{
    ((NiPSysFieldModifier*) m_pkModifier)->SetAttenuation(fValue);
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// Cloning
//---------------------------------------------------------------------------
NiObject* NiPSysFieldAttenuationCtlr::CreateClone(NiCloningProcess& kCloning)
{
    NiPSysFieldAttenuationCtlr* pkClone = new NiPSysFieldAttenuationCtlr;
    CopyMembers(pkClone, kCloning);
    return pkClone;
}
//---------------------------------------------------------------------------
void NiPSysFieldAttenuationCtlr::CopyMembers(NiPSysFieldAttenuationCtlr* pkDest,
    NiCloningProcess& kCloning)
{
    NiPSysModifierFloatCtlr::CopyMembers(pkDest, kCloning);
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// Streaming
//---------------------------------------------------------------------------
NiObject* NiPSysFieldAttenuationCtlr::CreateObject()
{
    return new NiPSysFieldAttenuationCtlr;
}
//---------------------------------------------------------------------------
void NiPSysFieldAttenuationCtlr::LoadBinary(NiStream& kStream)
{
    NiPSysModifierFloatCtlr::LoadBinary(kStream);
}
//---------------------------------------------------------------------------
void NiPSysFieldAttenuationCtlr::LinkObject(NiStream& kStream)
{
    NiPSysModifierFloatCtlr::LinkObject(kStream);
}
//---------------------------------------------------------------------------
bool NiPSysFieldAttenuationCtlr::RegisterStreamables(NiStream& kStream)
{
    return NiPSysModifierFloatCtlr::RegisterStreamables(kStream);
}
//---------------------------------------------------------------------------
void NiPSysFieldAttenuationCtlr::SaveBinary(NiStream& kStream)
{
    NiPSysModifierFloatCtlr::SaveBinary(kStream);
}
//---------------------------------------------------------------------------
bool NiPSysFieldAttenuationCtlr::IsEqual(NiObject* pkObject)
{
    return NiPSysModifierFloatCtlr::IsEqual(pkObject);
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// Viewer Strings
//---------------------------------------------------------------------------
void NiPSysFieldAttenuationCtlr::GetViewerStrings(NiTArray<char*>* pkStrings)
{
    NiPSysModifierFloatCtlr::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiPSysFieldAttenuationCtlr::m_RTTI
        .GetName()));
}
//---------------------------------------------------------------------------
