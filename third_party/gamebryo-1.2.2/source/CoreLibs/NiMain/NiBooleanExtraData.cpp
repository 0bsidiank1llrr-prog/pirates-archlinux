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

#include "NiBooleanExtraData.h"
#include "NiBool.h"

NiImplementRTTI(NiBooleanExtraData,NiExtraData);


//---------------------------------------------------------------------------
// cloning
//---------------------------------------------------------------------------
NiObject* NiBooleanExtraData::CreateClone (
    NiCloningProcess& kCloning)
{
    NiBooleanExtraData* pExtra = new NiBooleanExtraData;
    CopyMembers(pExtra, kCloning);
    return pExtra;
}
//---------------------------------------------------------------------------
void NiBooleanExtraData::CopyMembers (NiBooleanExtraData* pDest,
    NiCloningProcess& kCloning)
{
    NiExtraData::CopyMembers(pDest, kCloning);

    pDest->m_bValue = m_bValue;
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// streaming
//---------------------------------------------------------------------------
NiObject* NiBooleanExtraData::CreateObject()
{
    return new NiBooleanExtraData;
}
//---------------------------------------------------------------------------
void NiBooleanExtraData::LoadBinary (NiStream& kStream)
{
    NiExtraData::LoadBinary(kStream);
    NiBool bValue;
    NiStreamLoadBinary(kStream, bValue);
    m_bValue = bValue ? true : false;
}
//---------------------------------------------------------------------------
void NiBooleanExtraData::LinkObject (NiStream& kStream)
{
    NiExtraData::LinkObject(kStream);
}
//---------------------------------------------------------------------------
bool NiBooleanExtraData::RegisterStreamables (NiStream& kStream)
{
    return NiExtraData::RegisterStreamables(kStream);
}
//---------------------------------------------------------------------------
void NiBooleanExtraData::SaveBinary (NiStream& kStream)
{
    NiExtraData::SaveBinary(kStream);
    NiBool bValue = m_bValue;
    NiStreamSaveBinary(kStream, bValue);
}
//---------------------------------------------------------------------------
bool NiBooleanExtraData::IsEqual (NiObject* pObject)
{
    if ( !pObject )
        return false;

    NiBooleanExtraData* pExtra = (NiBooleanExtraData*) pObject;

    if (m_bValue != pExtra->m_bValue)
    {
        return false;
    }

    return true;
}
//---------------------------------------------------------------------------
void NiBooleanExtraData::GetViewerStrings (NiTArray<char*>* pStrings)
{
    NiExtraData::GetViewerStrings(pStrings);

    pStrings->Add(NiGetViewerString(NiBooleanExtraData::m_RTTI.GetName()));

    pStrings->Add(NiGetViewerString("m_bValue", m_bValue));
}
//---------------------------------------------------------------------------
