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

#include "NiIntegerExtraData.h"

NiImplementRTTI(NiIntegerExtraData,NiExtraData);

//---------------------------------------------------------------------------
// cloning
//---------------------------------------------------------------------------
NiObject* NiIntegerExtraData::CreateClone (
    NiCloningProcess& kCloning)
{
    NiIntegerExtraData* pExtra = new NiIntegerExtraData;
    CopyMembers(pExtra, kCloning);
    return pExtra;
}
//---------------------------------------------------------------------------
void NiIntegerExtraData::CopyMembers (NiIntegerExtraData* pDest,
    NiCloningProcess& kCloning)
{
    NiExtraData::CopyMembers(pDest, kCloning);

    pDest->m_iValue = m_iValue;
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// streaming
//---------------------------------------------------------------------------
NiObject* NiIntegerExtraData::CreateObject()
{
    return new NiIntegerExtraData;
}
//---------------------------------------------------------------------------
void NiIntegerExtraData::LoadBinary (NiStream& kStream)
{
    NiExtraData::LoadBinary(kStream);
    NiStreamLoadBinary(kStream, m_iValue);
}
//---------------------------------------------------------------------------
void NiIntegerExtraData::LinkObject (NiStream& kStream)
{
    NiExtraData::LinkObject(kStream);
}
//---------------------------------------------------------------------------
bool NiIntegerExtraData::RegisterStreamables (NiStream& kStream)
{
    return NiExtraData::RegisterStreamables(kStream);
}
//---------------------------------------------------------------------------
void NiIntegerExtraData::SaveBinary (NiStream& kStream)
{
    NiExtraData::SaveBinary(kStream);
    NiStreamSaveBinary(kStream, m_iValue);
}
//---------------------------------------------------------------------------
bool NiIntegerExtraData::IsEqual (NiObject* pObject)
{
    if (!pObject)
    {
        return false;
    }

    NiIntegerExtraData* pExtra = (NiIntegerExtraData*) pObject;

    if (m_iValue != pExtra->m_iValue)
    {
        return false;
    }

    return true;
}
//---------------------------------------------------------------------------
void NiIntegerExtraData::GetViewerStrings (NiTArray<char*>* pStrings)
{
    NiExtraData::GetViewerStrings(pStrings);

    pStrings->Add(NiGetViewerString(NiIntegerExtraData::m_RTTI.GetName()));

    pStrings->Add(NiGetViewerString("m_iValue", m_iValue));
}
//---------------------------------------------------------------------------
