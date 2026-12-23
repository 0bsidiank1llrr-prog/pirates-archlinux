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

#include "NiPSysModifierFloatCtlr.h"
#include <NiFloatInterpolator.h>
#include <NiBlendFloatInterpolator.h>
#include <NiFloatData.h>
#include <NiFloatInterpolator.h>

NiImplementRTTI(NiPSysModifierFloatCtlr, NiPSysModifierCtlr);

//---------------------------------------------------------------------------
NiPSysModifierFloatCtlr::NiPSysModifierFloatCtlr(const char* pcModifierName)
    : NiPSysModifierCtlr(pcModifierName)
{
}
//---------------------------------------------------------------------------
NiPSysModifierFloatCtlr::NiPSysModifierFloatCtlr()
{
}
//---------------------------------------------------------------------------
NiInterpolator* NiPSysModifierFloatCtlr::CreatePoseInterpolator(
    unsigned short usIndex)
{
    assert(usIndex == 0);
    float fValue;
    GetTargetFloatValue(fValue);
    return new NiFloatInterpolator(fValue);
}
//---------------------------------------------------------------------------
void NiPSysModifierFloatCtlr::SynchronizePoseInterpolator(NiInterpolator* 
    pkInterp, unsigned short usIndex)
{
    NiFloatInterpolator* pkFloatInterp = 
        NiDynamicCast(NiFloatInterpolator, pkInterp);

    assert(usIndex == 0);
    assert(pkFloatInterp);
    float fValue;
    GetTargetFloatValue(fValue);
    pkFloatInterp->SetPoseValue(fValue);
}
//---------------------------------------------------------------------------
NiBlendInterpolator* NiPSysModifierFloatCtlr::CreateBlendInterpolator(
    unsigned short usIndex, bool bManagerControlled, bool bAccumulateAnimations,
    float fWeightThreshold, unsigned char ucArraySize) const
{
    assert(usIndex == 0);
    return new NiBlendFloatInterpolator(bManagerControlled, fWeightThreshold,
        ucArraySize);
}
//---------------------------------------------------------------------------
void NiPSysModifierFloatCtlr::Update(float fTime)
{
    if (GetManagerControlled())
    {
        m_fScaledTime = INVALID_TIME;
    }
    else if (DontDoUpdate(fTime) &&
        (!m_spInterpolator || !m_spInterpolator->AlwaysUpdate()))
    {
        return;
    }

    if (m_spInterpolator)
    {
        float fValue;
        if (m_spInterpolator->Update(m_fScaledTime, m_pTarget, fValue))
        {
            SetTargetFloatValue(fValue);
        }
    }
}
//---------------------------------------------------------------------------
bool NiPSysModifierFloatCtlr::InterpolatorIsCorrectType(
    NiInterpolator* pkInterpolator, unsigned short usIndex) const
{
    assert(usIndex == 0);
    return pkInterpolator->IsFloatValueSupported();
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// Cloning
//---------------------------------------------------------------------------
void NiPSysModifierFloatCtlr::CopyMembers(NiPSysModifierFloatCtlr* pkDest,
    NiCloningProcess& kCloning)
{
    NiPSysModifierCtlr::CopyMembers(pkDest, kCloning);
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// Streaming
//---------------------------------------------------------------------------
void NiPSysModifierFloatCtlr::LoadBinary(NiStream& kStream)
{
    NiPSysModifierCtlr::LoadBinary(kStream);

    if (kStream.GetFileVersion() < NiStream::GetVersion(10, 1, 0, 104))
    {
        kStream.ReadLinkID();   // m_spData
    }
}
//---------------------------------------------------------------------------
void NiPSysModifierFloatCtlr::LinkObject(NiStream& kStream)
{
    NiPSysModifierCtlr::LinkObject(kStream);

    if (kStream.GetFileVersion() < NiStream::GetVersion(10, 1, 0, 104))
    {
        NiFloatData* pkFloatData = (NiFloatData*)
            kStream.GetObjectFromLinkID();
        m_spInterpolator = new NiFloatInterpolator(pkFloatData);
    }
}
//---------------------------------------------------------------------------
bool NiPSysModifierFloatCtlr::RegisterStreamables(NiStream& kStream)
{
    return NiPSysModifierCtlr::RegisterStreamables(kStream);
}
//---------------------------------------------------------------------------
void NiPSysModifierFloatCtlr::SaveBinary(NiStream& kStream)
{
    NiPSysModifierCtlr::SaveBinary(kStream);
}
//---------------------------------------------------------------------------
bool NiPSysModifierFloatCtlr::IsEqual(NiObject* pkObject)
{
    return NiPSysModifierCtlr::IsEqual(pkObject);
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// Viewer strings
//---------------------------------------------------------------------------
void NiPSysModifierFloatCtlr::GetViewerStrings(NiTArray<char*>* pkStrings)
{
    NiPSysModifierCtlr::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiPSysModifierFloatCtlr::m_RTTI
        .GetName()));
}
//---------------------------------------------------------------------------
