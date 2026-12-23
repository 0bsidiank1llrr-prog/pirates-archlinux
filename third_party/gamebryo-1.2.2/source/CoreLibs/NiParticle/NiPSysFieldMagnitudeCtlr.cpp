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

#include "NiPSysFieldMagnitudeCtlr.h"
#include "NiPSysFieldModifier.h"

NiImplementRTTI(NiPSysFieldMagnitudeCtlr, NiPSysModifierFloatCtlr);

//---------------------------------------------------------------------------
NiPSysFieldMagnitudeCtlr::NiPSysFieldMagnitudeCtlr(
    const char* pcModifierName) : NiPSysModifierFloatCtlr(pcModifierName)
{
}
//---------------------------------------------------------------------------
NiPSysFieldMagnitudeCtlr::NiPSysFieldMagnitudeCtlr() 
{
}
//---------------------------------------------------------------------------
bool NiPSysFieldMagnitudeCtlr::InterpTargetIsCorrectType(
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
void NiPSysFieldMagnitudeCtlr::GetTargetFloatValue(float& fValue)
{
    fValue = ((NiPSysFieldModifier*) m_pkModifier)->GetMagnitude();
}
//---------------------------------------------------------------------------
void NiPSysFieldMagnitudeCtlr::SetTargetFloatValue(float fValue)
{
    ((NiPSysFieldModifier*) m_pkModifier)->SetMagnitude(fValue);
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// Cloning
//---------------------------------------------------------------------------
NiObject* NiPSysFieldMagnitudeCtlr::CreateClone(NiCloningProcess& kCloning)
{
    NiPSysFieldMagnitudeCtlr* pkClone = new NiPSysFieldMagnitudeCtlr;
    CopyMembers(pkClone, kCloning);
    return pkClone;
}
//---------------------------------------------------------------------------
void NiPSysFieldMagnitudeCtlr::CopyMembers(NiPSysFieldMagnitudeCtlr* pkDest,
    NiCloningProcess& kCloning)
{
    NiPSysModifierFloatCtlr::CopyMembers(pkDest, kCloning);
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// Streaming
//---------------------------------------------------------------------------
NiObject* NiPSysFieldMagnitudeCtlr::CreateObject()
{
    return new NiPSysFieldMagnitudeCtlr;
}
//---------------------------------------------------------------------------
void NiPSysFieldMagnitudeCtlr::LoadBinary(NiStream& kStream)
{
    NiPSysModifierFloatCtlr::LoadBinary(kStream);
}
//---------------------------------------------------------------------------
void NiPSysFieldMagnitudeCtlr::LinkObject(NiStream& kStream)
{
    NiPSysModifierFloatCtlr::LinkObject(kStream);
}
//---------------------------------------------------------------------------
bool NiPSysFieldMagnitudeCtlr::RegisterStreamables(NiStream& kStream)
{
    return NiPSysModifierFloatCtlr::RegisterStreamables(kStream);
}
//---------------------------------------------------------------------------
void NiPSysFieldMagnitudeCtlr::SaveBinary(NiStream& kStream)
{
    NiPSysModifierFloatCtlr::SaveBinary(kStream);
}
//---------------------------------------------------------------------------
bool NiPSysFieldMagnitudeCtlr::IsEqual(NiObject* pkObject)
{
    return NiPSysModifierFloatCtlr::IsEqual(pkObject);
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// Viewer Strings
//---------------------------------------------------------------------------
void NiPSysFieldMagnitudeCtlr::GetViewerStrings(NiTArray<char*>* pkStrings)
{
    NiPSysModifierFloatCtlr::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiPSysFieldMagnitudeCtlr::m_RTTI
        .GetName()));
}
//---------------------------------------------------------------------------
