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
#include "NiAnimationPCH.h"

#include "NiQuaternionInterpController.h"
#include "NiBlendQuaternionInterpolator.h"
#include "NiQuaternionInterpolator.h"
#include <NiQuaternion.h>

NiImplementRTTI(NiQuaternionInterpController, NiSingleInterpController);

//---------------------------------------------------------------------------
NiQuaternionInterpController::NiQuaternionInterpController()
{
}
//---------------------------------------------------------------------------
NiInterpolator* NiQuaternionInterpController::CreatePoseInterpolator(
    unsigned short usIndex)
{
    assert(usIndex == 0);
    NiQuaternion kValue;
    GetTargetQuaternionValue(kValue);
    return new NiQuaternionInterpolator(kValue);
}
//---------------------------------------------------------------------------
void NiQuaternionInterpController::SynchronizePoseInterpolator(NiInterpolator* 
    pkInterp, unsigned short usIndex)
{
    NiQuaternionInterpolator* pkQuaternionInterp = 
        NiDynamicCast(NiQuaternionInterpolator, pkInterp);

    assert(usIndex == 0);
    assert(pkQuaternionInterp);
    NiQuaternion kValue;
    GetTargetQuaternionValue(kValue);
    pkQuaternionInterp->SetPoseValue(kValue);
}   
//---------------------------------------------------------------------------
NiBlendInterpolator* NiQuaternionInterpController::CreateBlendInterpolator(
    unsigned short usIndex, bool bManagerControlled, bool bAccumulateAnimations,
    float fWeightThreshold, unsigned char ucArraySize) const
{
    assert(usIndex == 0);
    return new NiBlendQuaternionInterpolator(bManagerControlled,
        fWeightThreshold, ucArraySize);
}
//---------------------------------------------------------------------------
bool NiQuaternionInterpController::InterpolatorIsCorrectType(
    NiInterpolator* pkInterpolator, unsigned short usIndex) const
{
    assert(usIndex == 0);
    return pkInterpolator->IsQuaternionValueSupported();
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// Cloning
//---------------------------------------------------------------------------
void NiQuaternionInterpController::CopyMembers(
    NiQuaternionInterpController* pkDest, NiCloningProcess& kCloning)
{
    NiSingleInterpController::CopyMembers(pkDest, kCloning);
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// Streaming
//---------------------------------------------------------------------------
void NiQuaternionInterpController::LoadBinary(NiStream& kStream)
{
    NiSingleInterpController::LoadBinary(kStream);

    if (kStream.GetFileVersion() < NiStream::GetVersion(10, 1, 0, 104))
    {
        return;
    }
}
//---------------------------------------------------------------------------
void NiQuaternionInterpController::LinkObject(NiStream& kStream)
{
    NiSingleInterpController::LinkObject(kStream);

    if (kStream.GetFileVersion() < NiStream::GetVersion(10, 1, 0, 104))
    {
        return;
    }
}
//---------------------------------------------------------------------------
bool NiQuaternionInterpController::RegisterStreamables(NiStream& kStream)
{
    return NiSingleInterpController::RegisterStreamables(kStream);
}
//---------------------------------------------------------------------------
void NiQuaternionInterpController::SaveBinary(NiStream& kStream)
{
    NiSingleInterpController::SaveBinary(kStream);
}
//---------------------------------------------------------------------------
bool NiQuaternionInterpController::IsEqual(NiObject* pkObject)
{
    return NiSingleInterpController::IsEqual(pkObject);
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// Viewer strings
//---------------------------------------------------------------------------
void NiQuaternionInterpController::GetViewerStrings(
    NiTArray<char*>* pkStrings)
{
    NiSingleInterpController::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiQuaternionInterpController::m_RTTI
        .GetName()));
}
//---------------------------------------------------------------------------
