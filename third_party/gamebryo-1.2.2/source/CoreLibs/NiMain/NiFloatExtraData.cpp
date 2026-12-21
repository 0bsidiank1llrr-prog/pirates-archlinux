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
#include "NiMainPCH.h"

#include "NiFloatExtraData.h"

NiImplementRTTI(NiFloatExtraData,NiExtraData);


//---------------------------------------------------------------------------
// cloning
//---------------------------------------------------------------------------
NiObject* NiFloatExtraData::CreateClone (
    NiCloningProcess& kCloning)
{
    NiFloatExtraData* pExtra = new NiFloatExtraData;
    CopyMembers(pExtra, kCloning);
    return pExtra;
}
//---------------------------------------------------------------------------
void NiFloatExtraData::CopyMembers (NiFloatExtraData* pDest,
    NiCloningProcess& kCloning)
{
    NiExtraData::CopyMembers(pDest, kCloning);

    pDest->m_fValue = m_fValue;
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// streaming
//---------------------------------------------------------------------------
NiObject* NiFloatExtraData::CreateObject()
{
    return new NiFloatExtraData;
}
//---------------------------------------------------------------------------
void NiFloatExtraData::LoadBinary (NiStream& kStream)
{
    NiExtraData::LoadBinary(kStream);
    NiStreamLoadBinary(kStream, m_fValue);
}
//---------------------------------------------------------------------------
void NiFloatExtraData::LinkObject (NiStream& kStream)
{
    NiExtraData::LinkObject(kStream);
}
//---------------------------------------------------------------------------
bool NiFloatExtraData::RegisterStreamables (NiStream& kStream)
{
    return NiExtraData::RegisterStreamables(kStream);
}
//---------------------------------------------------------------------------
void NiFloatExtraData::SaveBinary (NiStream& kStream)
{
    NiExtraData::SaveBinary(kStream);
    NiStreamSaveBinary(kStream, m_fValue);
}
//---------------------------------------------------------------------------
bool NiFloatExtraData::IsEqual (NiObject* pObject)
{
    if (!pObject)
        return false;

    NiFloatExtraData* pExtra = (NiFloatExtraData*) pObject;

    if (m_fValue != pExtra->m_fValue)
    {
        return false;
    }

    return true;
}
//---------------------------------------------------------------------------
void NiFloatExtraData::GetViewerStrings (NiTArray<char*>* pStrings)
{
    NiExtraData::GetViewerStrings(pStrings);

    pStrings->Add(NiGetViewerString(NiFloatExtraData::m_RTTI.GetName()));

    pStrings->Add(NiGetViewerString("m_fValue", m_fValue));
}
//---------------------------------------------------------------------------
