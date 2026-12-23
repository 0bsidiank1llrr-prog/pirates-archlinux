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

#include "NiTransformController.h"
#include <NiAVObject.h>
#include "NiBlendTransformInterpolator.h"
#include "NiBlendAccumTransformInterpolator.h"
#include "NiTransformData.h"
#include "NiTransformInterpolator.h"

NiImplementRTTI(NiTransformController, NiSingleInterpController);

//---------------------------------------------------------------------------
NiTransformController::NiTransformController() 
{
}
//---------------------------------------------------------------------------
NiInterpolator* NiTransformController::CreatePoseInterpolator(
    unsigned short usIndex)
{
    assert(usIndex == 0);
    NiAVObject* pkTarget = (NiAVObject*) m_pTarget;
    NiQuaternion kRotate;
    pkTarget->GetRotate(kRotate);
    NiQuatTransform kTransform(pkTarget->GetTranslate(), kRotate,
        pkTarget->GetScale());
    return new NiTransformInterpolator(kTransform);
}
//---------------------------------------------------------------------------
void NiTransformController::SynchronizePoseInterpolator(NiInterpolator* 
    pkInterp, unsigned short usIndex)
{
    NiTransformInterpolator* pkTransformInterp = 
        NiDynamicCast(NiTransformInterpolator, pkInterp);

    assert(usIndex == 0);
    assert(pkTransformInterp);
    NiAVObject* pkTarget = (NiAVObject*) m_pTarget;
    NiQuaternion kRotate;
    pkTarget->GetRotate(kRotate);
    NiQuatTransform kTransform(pkTarget->GetTranslate(), kRotate,
        pkTarget->GetScale());
    pkTransformInterp->SetPoseValue(kTransform);
}   
//---------------------------------------------------------------------------
NiBlendInterpolator* NiTransformController::CreateBlendInterpolator(
    unsigned short usIndex, bool bManagerControlled, bool bAccumulateAnimations,
    float fWeightThreshold, unsigned char ucArraySize) const
{
    assert(usIndex == 0);
    if (bAccumulateAnimations)
    {
        return new NiBlendAccumTransformInterpolator(bManagerControlled, 
            fWeightThreshold, ucArraySize);
    }
    else
    {
        return new NiBlendTransformInterpolator(bManagerControlled, 
            fWeightThreshold, ucArraySize);
    }
}
//---------------------------------------------------------------------------
void NiTransformController::Update(float fTime)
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
        NiQuatTransform kTransform;
        if (m_spInterpolator->Update(m_fScaledTime, m_pTarget, kTransform))
        {
            NiAVObject* pkTarget = (NiAVObject*) m_pTarget;
            if (kTransform.IsTranslateValid())
            {
                pkTarget->SetTranslate(kTransform.GetTranslate());
            }
            if (kTransform.IsRotateValid())
            {
                pkTarget->SetRotate(kTransform.GetRotate());
            }
            if (kTransform.IsScaleValid())
            {
                pkTarget->SetScale(kTransform.GetScale());
            }
        }   
    }
}
//---------------------------------------------------------------------------
bool NiTransformController::InterpTargetIsCorrectType(NiObjectNET* pkTarget)
    const
{
    return NiIsKindOf(NiAVObject, pkTarget);
}
//---------------------------------------------------------------------------
bool NiTransformController::InterpolatorIsCorrectType(
    NiInterpolator* pkInterpolator, unsigned short usIndex) const
{
    assert(usIndex == 0);
    return pkInterpolator->IsTransformValueSupported();
}
//---------------------------------------------------------------------------
bool NiTransformController::IsTransformController() const
{
    return true;
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// Cloning
//---------------------------------------------------------------------------
NiObject* NiTransformController::CreateClone(NiCloningProcess& kCloning)
{
    NiTransformController* pkClone = new NiTransformController;
    CopyMembers(pkClone, kCloning);
    return pkClone;
}
//---------------------------------------------------------------------------
void NiTransformController::CopyMembers(NiTransformController* pkDest,
    NiCloningProcess& kCloning)
{
    NiSingleInterpController::CopyMembers(pkDest, kCloning);
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// Streaming
//---------------------------------------------------------------------------
NiObject* NiTransformController::CreateObject()
{
    return new NiTransformController;
}
//---------------------------------------------------------------------------
void NiTransformController::LoadBinary(NiStream& kStream)
{
    NiSingleInterpController::LoadBinary(kStream);

    // This code will replace the streaming code for NiKeyframeController.
    if (kStream.GetFileVersion() < NiStream::GetVersion(10, 1, 0, 104))
    {
        kStream.ReadLinkID();   // m_spKeyframeData
    }
}
//---------------------------------------------------------------------------
void NiTransformController::LinkObject(NiStream& kStream)
{
    NiSingleInterpController::LinkObject(kStream);

    // This code will replace the streaming code for NiKeyframeController.
    if (kStream.GetFileVersion() < NiStream::GetVersion(10, 1, 0, 104))
    {
        // link the shared data
        NiTransformData* pkKeyframeData = 
            (NiTransformData*) kStream.GetObjectFromLinkID();
        m_spInterpolator = new NiTransformInterpolator(pkKeyframeData);
        m_spInterpolator->Collapse();
    }
}
//---------------------------------------------------------------------------
bool NiTransformController::RegisterStreamables(NiStream& kStream)
{
    return NiSingleInterpController::RegisterStreamables(kStream);
}
//---------------------------------------------------------------------------
void NiTransformController::SaveBinary(NiStream& kStream)
{
    NiSingleInterpController::SaveBinary(kStream);
}
//---------------------------------------------------------------------------
bool NiTransformController::IsEqual(NiObject* pkObject)
{
    if (!NiSingleInterpController::IsEqual(pkObject))
        return false;

    return true;
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// Viewer strings
//---------------------------------------------------------------------------
void NiTransformController::GetViewerStrings(NiTArray<char*>* pkStrings)
{
    NiSingleInterpController::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiTransformController::m_RTTI
        .GetName()));
}
//---------------------------------------------------------------------------
