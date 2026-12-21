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

#include "NiVisController.h"
#include <NiAVObject.h>
#include "NiBoolInterpolator.h"
#include "NiBoolData.h"

NiImplementRTTI(NiVisController, NiBoolInterpController);

//---------------------------------------------------------------------------
NiVisController::NiVisController() 
{
}
//---------------------------------------------------------------------------
bool NiVisController::InterpTargetIsCorrectType(NiObjectNET* pkTarget) const
{
    return (NiIsKindOf(NiAVObject, pkTarget));
}
//---------------------------------------------------------------------------
void NiVisController::GetTargetBoolValue(bool& bValue)
{
    bValue = !((NiAVObject*) m_pTarget)->GetAppCulled();
}
//---------------------------------------------------------------------------
void NiVisController::Update(float fTime)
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
        bool bValue;
        if (m_spInterpolator->Update(m_fScaledTime, m_pTarget, bValue))
            ((NiAVObject*)m_pTarget)->SetAppCulled(!bValue);
    }
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// Cloning
//---------------------------------------------------------------------------
NiObject* NiVisController::CreateClone(NiCloningProcess& kCloning)
{
    NiVisController* pkClone = new NiVisController;
    CopyMembers(pkClone, kCloning);
    return pkClone;
}
//---------------------------------------------------------------------------
void NiVisController::CopyMembers(NiVisController* pDest,
    NiCloningProcess& kCloning)
{
    NiBoolInterpController::CopyMembers(pDest, kCloning);
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// Streaming
//---------------------------------------------------------------------------
NiObject* NiVisController::CreateObject()
{
    return new NiVisController;
}
//---------------------------------------------------------------------------
void NiVisController::LoadBinary(NiStream& kStream)
{
    NiBoolInterpController::LoadBinary(kStream);

    if (kStream.GetFileVersion() < NiStream::GetVersion(10, 1, 0, 104))
    {
        kStream.ReadLinkID();   // m_spVisData
    }
}
//---------------------------------------------------------------------------
void NiVisController::LinkObject(NiStream& kStream)
{
    NiBoolInterpController::LinkObject(kStream);

    if (kStream.GetFileVersion() < NiStream::GetVersion(10, 1, 0, 104))
    {
        NiBoolData* pkBoolData = (NiBoolData*) kStream.GetObjectFromLinkID();
        m_spInterpolator = new NiBoolInterpolator(pkBoolData);
        m_spInterpolator->Collapse();
    }
}
//---------------------------------------------------------------------------
bool NiVisController::RegisterStreamables(NiStream& kStream)
{
    return NiBoolInterpController::RegisterStreamables(kStream);
}
//---------------------------------------------------------------------------
void NiVisController::SaveBinary(NiStream& kStream)
{
    NiBoolInterpController::SaveBinary(kStream);
}
//---------------------------------------------------------------------------
bool NiVisController::IsEqual(NiObject* pkObject)
{
    return NiBoolInterpController::IsEqual(pkObject);
}
//---------------------------------------------------------------------------
void NiVisController::GetViewerStrings(NiTArray<char*>* pkStrings)
{
    NiBoolInterpController::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiVisController::m_RTTI.GetName()));
}
//---------------------------------------------------------------------------
