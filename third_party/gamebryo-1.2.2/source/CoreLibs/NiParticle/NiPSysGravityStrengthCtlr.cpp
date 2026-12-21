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

#include "NiPSysGravityStrengthCtlr.h"
#include "NiPSysGravityModifier.h"

NiImplementRTTI(NiPSysGravityStrengthCtlr, NiPSysModifierFloatCtlr);

//---------------------------------------------------------------------------
NiPSysGravityStrengthCtlr::NiPSysGravityStrengthCtlr(
    const char* pcModifierName) : NiPSysModifierFloatCtlr(pcModifierName)
{
}
//---------------------------------------------------------------------------
NiPSysGravityStrengthCtlr::NiPSysGravityStrengthCtlr() 
{
}
//---------------------------------------------------------------------------
bool NiPSysGravityStrengthCtlr::InterpTargetIsCorrectType(
    NiObjectNET* pkTarget) const
{
    if (!NiPSysModifierCtlr::InterpTargetIsCorrectType(pkTarget))
    {
        return false;
    }

    NiPSysModifier* pkModifier = ((NiParticleSystem*) pkTarget)
        ->GetModifierByName(m_pcModifierName);
    assert(pkModifier);

    return NiIsKindOf(NiPSysGravityModifier, pkModifier);
}
//---------------------------------------------------------------------------
void NiPSysGravityStrengthCtlr::GetTargetFloatValue(float& fValue)
{
    fValue = ((NiPSysGravityModifier*) m_pkModifier)->GetStrength();
}
//---------------------------------------------------------------------------
void NiPSysGravityStrengthCtlr::SetTargetFloatValue(float fValue)
{
    ((NiPSysGravityModifier*) m_pkModifier)->SetStrength(fValue);
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// Cloning
//---------------------------------------------------------------------------
NiObject* NiPSysGravityStrengthCtlr::CreateClone(NiCloningProcess& kCloning)
{
    NiPSysGravityStrengthCtlr* pkClone = new NiPSysGravityStrengthCtlr;
    CopyMembers(pkClone, kCloning);
    return pkClone;
}
//---------------------------------------------------------------------------
void NiPSysGravityStrengthCtlr::CopyMembers(NiPSysGravityStrengthCtlr* pkDest,
    NiCloningProcess& kCloning)
{
    NiPSysModifierFloatCtlr::CopyMembers(pkDest, kCloning);
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// Streaming
//---------------------------------------------------------------------------
NiObject* NiPSysGravityStrengthCtlr::CreateObject()
{
    return new NiPSysGravityStrengthCtlr;
}
//---------------------------------------------------------------------------
void NiPSysGravityStrengthCtlr::LoadBinary(NiStream& kStream)
{
    NiPSysModifierFloatCtlr::LoadBinary(kStream);
}
//---------------------------------------------------------------------------
void NiPSysGravityStrengthCtlr::LinkObject(NiStream& kStream)
{
    NiPSysModifierFloatCtlr::LinkObject(kStream);
}
//---------------------------------------------------------------------------
bool NiPSysGravityStrengthCtlr::RegisterStreamables(NiStream& kStream)
{
    return NiPSysModifierFloatCtlr::RegisterStreamables(kStream);
}
//---------------------------------------------------------------------------
void NiPSysGravityStrengthCtlr::SaveBinary(NiStream& kStream)
{
    NiPSysModifierFloatCtlr::SaveBinary(kStream);
}
//---------------------------------------------------------------------------
bool NiPSysGravityStrengthCtlr::IsEqual(NiObject* pkObject)
{
    return NiPSysModifierFloatCtlr::IsEqual(pkObject);
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// Viewer Strings
//---------------------------------------------------------------------------
void NiPSysGravityStrengthCtlr::GetViewerStrings(NiTArray<char*>* pkStrings)
{
    NiPSysModifierFloatCtlr::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiPSysGravityStrengthCtlr::m_RTTI
        .GetName()));
}
//---------------------------------------------------------------------------
