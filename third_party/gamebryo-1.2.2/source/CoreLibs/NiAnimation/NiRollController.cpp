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

#include <NiAVObject.h>
#include "NiFloatData.h"
#include "NiRollController.h"

NiImplementRTTI(NiRollController,NiFloatController);

//---------------------------------------------------------------------------
void NiRollController::Update (float fTime)
{
    if ( !m_pTarget || DontDoUpdate(fTime) )
        return;

    unsigned int uiNumKeys;
    unsigned char ucSize;
    NiFloatKey::KeyType eType;
    NiFloatKey* pkKeys = GetAnim(uiNumKeys,eType,ucSize);

    float fRoll = NiFloatKey::GenInterp(m_fScaledTime,pkKeys,eType,uiNumKeys,
        m_uiLastIdx, ucSize);

    NiMatrix3 rot = ((NiAVObject*)m_pTarget)->GetRotate();
    NiMatrix3 roll;
    roll.MakeZRotation(-fRoll);
    rot = rot*roll;
    ((NiAVObject*)m_pTarget)->SetRotate(rot);
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// cloning
//---------------------------------------------------------------------------
NiObject* NiRollController::CreateClone (
    NiCloningProcess& kCloning)
{
    NiRollController* pCtrl = new NiRollController;
    CopyMembers(pCtrl, kCloning);
    return pCtrl;
}
//---------------------------------------------------------------------------
void NiRollController::CopyMembers (NiRollController* pDest,
    NiCloningProcess& kCloning)
{
    NiFloatController::CopyMembers(pDest, kCloning);
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// streaming
//---------------------------------------------------------------------------
NiObject* NiRollController::CreateObject()
{
    return new NiRollController;
}
//---------------------------------------------------------------------------
void NiRollController::LoadBinary (NiStream& stream)
{
    NiFloatController::LoadBinary(stream);
}
//---------------------------------------------------------------------------
void NiRollController::LinkObject (NiStream& stream)
{
    NiFloatController::LinkObject(stream);
}
//---------------------------------------------------------------------------
bool NiRollController::RegisterStreamables (NiStream& stream)
{
    return NiFloatController::RegisterStreamables(stream);
}
//---------------------------------------------------------------------------
void NiRollController::SaveBinary (NiStream& stream)
{
    NiFloatController::SaveBinary(stream);
}
//---------------------------------------------------------------------------
bool NiRollController::IsEqual (NiObject* pObject)
{
    return NiFloatController::IsEqual(pObject);
}
//---------------------------------------------------------------------------
void NiRollController::GetViewerStrings (NiTArray<char*>* pStrings)
{
    NiTimeController::GetViewerStrings(pStrings);

    pStrings->Add(NiGetViewerString(NiRollController::m_RTTI.GetName()));
}
//---------------------------------------------------------------------------
