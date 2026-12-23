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

#include "NiPSysAirFieldInheritVelocityCtlr.h"
#include "NiPSysAirFieldModifier.h"
#include "NiPSysFieldModifier.h"

NiImplementRTTI(NiPSysAirFieldInheritVelocityCtlr, NiPSysModifierFloatCtlr);

//---------------------------------------------------------------------------
NiPSysAirFieldInheritVelocityCtlr::NiPSysAirFieldInheritVelocityCtlr(
    const char* pcModifierName) : NiPSysModifierFloatCtlr(pcModifierName)
{
}
//---------------------------------------------------------------------------
NiPSysAirFieldInheritVelocityCtlr::NiPSysAirFieldInheritVelocityCtlr() 
{
}
//---------------------------------------------------------------------------
bool NiPSysAirFieldInheritVelocityCtlr::InterpTargetIsCorrectType(
    NiObjectNET* pkTarget) const
{
    if (!NiPSysModifierCtlr::InterpTargetIsCorrectType(pkTarget))
    {
        return false;
    }

    NiPSysModifier* pkModifier = ((NiParticleSystem*) pkTarget)
        ->GetModifierByName(m_pcModifierName);
    assert(pkModifier);

    return NiIsKindOf(NiPSysAirFieldModifier, pkModifier);
}
//---------------------------------------------------------------------------
void NiPSysAirFieldInheritVelocityCtlr::GetTargetFloatValue(float& fValue)
{
    fValue = ((NiPSysAirFieldModifier*) m_pkModifier)->GetInheritVelocity();
}
//---------------------------------------------------------------------------
void NiPSysAirFieldInheritVelocityCtlr::SetTargetFloatValue(float fValue)
{
    ((NiPSysAirFieldModifier*) m_pkModifier)->SetInheritVelocity(fValue);
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// Cloning
//---------------------------------------------------------------------------
NiObject* NiPSysAirFieldInheritVelocityCtlr::CreateClone(NiCloningProcess& kCloning)
{
    NiPSysAirFieldInheritVelocityCtlr* pkClone = new NiPSysAirFieldInheritVelocityCtlr;
    CopyMembers(pkClone, kCloning);
    return pkClone;
}
//---------------------------------------------------------------------------
void NiPSysAirFieldInheritVelocityCtlr::CopyMembers(NiPSysAirFieldInheritVelocityCtlr* pkDest,
    NiCloningProcess& kCloning)
{
    NiPSysModifierFloatCtlr::CopyMembers(pkDest, kCloning);
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// Streaming
//---------------------------------------------------------------------------
NiObject* NiPSysAirFieldInheritVelocityCtlr::CreateObject()
{
    return new NiPSysAirFieldInheritVelocityCtlr;
}
//---------------------------------------------------------------------------
void NiPSysAirFieldInheritVelocityCtlr::LoadBinary(NiStream& kStream)
{
    NiPSysModifierFloatCtlr::LoadBinary(kStream);
}
//---------------------------------------------------------------------------
void NiPSysAirFieldInheritVelocityCtlr::LinkObject(NiStream& kStream)
{
    NiPSysModifierFloatCtlr::LinkObject(kStream);
}
//---------------------------------------------------------------------------
bool NiPSysAirFieldInheritVelocityCtlr::RegisterStreamables(NiStream& kStream)
{
    return NiPSysModifierFloatCtlr::RegisterStreamables(kStream);
}
//---------------------------------------------------------------------------
void NiPSysAirFieldInheritVelocityCtlr::SaveBinary(NiStream& kStream)
{
    NiPSysModifierFloatCtlr::SaveBinary(kStream);
}
//---------------------------------------------------------------------------
bool NiPSysAirFieldInheritVelocityCtlr::IsEqual(NiObject* pkObject)
{
    return NiPSysModifierFloatCtlr::IsEqual(pkObject);
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// Viewer Strings
//---------------------------------------------------------------------------
void NiPSysAirFieldInheritVelocityCtlr::GetViewerStrings(NiTArray<char*>* pkStrings)
{
    NiPSysModifierFloatCtlr::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiPSysAirFieldInheritVelocityCtlr::m_RTTI
        .GetName()));
}
//---------------------------------------------------------------------------
