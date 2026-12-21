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

#include "NiInterpolator.h"
#include <NiQuaternion.h>
#include <NiPoint3.h>
#include <NiColor.h>
#include "NiQuatTransform.h"

NiImplementRTTI(NiInterpolator, NiObject);

const NiBool NiInterpolator::INVALID_BOOL = NiBool(2);
const float NiInterpolator::INVALID_FLOAT = -FLT_MAX;
const NiQuaternion NiInterpolator::INVALID_QUATERNION = NiQuaternion(
    -FLT_MAX, -FLT_MAX, -FLT_MAX, -FLT_MAX);
const NiPoint3 NiInterpolator::INVALID_POINT3 = NiPoint3(-FLT_MAX,
    -FLT_MAX, -FLT_MAX);
const NiColorA NiInterpolator::INVALID_COLORA = NiColorA(-FLT_MAX,
    -FLT_MAX, -FLT_MAX, -FLT_MAX);

//---------------------------------------------------------------------------
NiInterpolator::NiInterpolator() : m_fLastTime(-NI_INFINITY)
{
}
//---------------------------------------------------------------------------
NiInterpolator::~NiInterpolator()
{
}
//---------------------------------------------------------------------------
bool NiInterpolator::Update(float fTime, NiObjectNET* pkInterpTarget, 
    bool& bValue) 
{
    assert(!"Bool values are not supported by this interpolator!");
    return false;
}
//---------------------------------------------------------------------------
bool NiInterpolator::Update(float fTime, NiObjectNET* pkInterpTarget,
    float& fValue) 
{
    assert(!"Float values are not supported by this interpolator!");
    return false;
}
//---------------------------------------------------------------------------
bool NiInterpolator::Update(float fTime, NiObjectNET* pkInterpTarget,
    NiQuaternion& kValue) 
{
    assert(!"Quaternion values are not supported by this interpolator!");
    return false;
}
//---------------------------------------------------------------------------
bool NiInterpolator::Update(float fTime, NiObjectNET* pkInterpTarget,
    NiPoint3& kValue) 
{
    assert(!"Point3 values are not supported by this interpolator!");
    return false;
}
//---------------------------------------------------------------------------
bool NiInterpolator::Update(float fTime, NiObjectNET* pkInterpTarget,
    NiColorA& kValue) 
{
    assert(!"ColorA values are not supported by this interpolator!");
    return false;
}
//---------------------------------------------------------------------------
bool NiInterpolator::Update(float fTime, NiObjectNET* pkInterpTarget, 
    NiQuatTransform& kValue) 
{
    assert(!"Transform values are not supported by this interpolator!");
    return false;
}
//---------------------------------------------------------------------------
bool NiInterpolator::IsBoolValueSupported() const
{
    return false;
}
//---------------------------------------------------------------------------
bool NiInterpolator::IsFloatValueSupported() const
{
    return false;
}
//---------------------------------------------------------------------------
bool NiInterpolator::IsQuaternionValueSupported() const
{
    return false;
}
//---------------------------------------------------------------------------
bool NiInterpolator::IsPoint3ValueSupported() const
{
    return false;
}
//---------------------------------------------------------------------------
bool NiInterpolator::IsColorAValueSupported() const
{
    return false;
}
//---------------------------------------------------------------------------
bool NiInterpolator::IsTransformValueSupported() const
{
    return false;
}
//---------------------------------------------------------------------------
void NiInterpolator::Collapse()
{
}
//---------------------------------------------------------------------------
void NiInterpolator::GetActiveTimeRange(float& fBeginKeyTime,
    float& fEndKeyTime) const
{
    fBeginKeyTime = 0.0f;
    fEndKeyTime = 0.0f;
}
//---------------------------------------------------------------------------
void NiInterpolator::GuaranteeTimeRange(float fStartTime, 
    float fEndTime)
{
}
//---------------------------------------------------------------------------
bool NiInterpolator::ResolveDependencies(NiAVObjectPalette* pkPalette)
{
    return true;
}
//---------------------------------------------------------------------------
bool NiInterpolator::SetUpDependencies()
{
    return true;
}
//---------------------------------------------------------------------------
NiInterpolator* NiInterpolator::GetSequenceInterpolator(float fStartTime,
    float fEndTime)
{
    NiInterpolator* pkInterp = (NiInterpolator*) Clone();
    assert(pkInterp);
    bool bSetup = pkInterp->SetUpDependencies();
    assert(bSetup);
    return pkInterp;
}
//---------------------------------------------------------------------------
bool NiInterpolator::AlwaysUpdate() const
{
    return false;
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// Cloning
//---------------------------------------------------------------------------
void NiInterpolator::CopyMembers(NiInterpolator* pkDest,
    NiCloningProcess& kCloning)
{
    NiObject::CopyMembers(pkDest, kCloning);
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// Streaming
//---------------------------------------------------------------------------
void NiInterpolator::LoadBinary(NiStream& kStream)
{
    NiObject::LoadBinary(kStream);
}
//---------------------------------------------------------------------------
void NiInterpolator::LinkObject(NiStream& kStream)
{
    NiObject::LinkObject(kStream);
}
//---------------------------------------------------------------------------
bool NiInterpolator::RegisterStreamables(NiStream& kStream)
{
    return NiObject::RegisterStreamables(kStream);
}
//---------------------------------------------------------------------------
void NiInterpolator::SaveBinary(NiStream& kStream)
{
    NiObject::SaveBinary(kStream);
}
//---------------------------------------------------------------------------
bool NiInterpolator::IsEqual(NiObject* pkObject)
{
    return NiObject::IsEqual(pkObject);
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// Viewer strings
//---------------------------------------------------------------------------
void NiInterpolator::GetViewerStrings(NiTArray<char*>* pkStrings)
{
    NiObject::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiInterpolator::m_RTTI.GetName()));
}
//---------------------------------------------------------------------------
