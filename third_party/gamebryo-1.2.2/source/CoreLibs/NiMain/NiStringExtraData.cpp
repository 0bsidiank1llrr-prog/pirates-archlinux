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

#include "NiStringExtraData.h"

NiImplementRTTI(NiStringExtraData,NiExtraData);

//---------------------------------------------------------------------------
NiStringExtraData::NiStringExtraData (const char* pString)
{
    m_pString = NULL;
    SetValue(pString);
}
//---------------------------------------------------------------------------
void NiStringExtraData::SetValue(const char* pString)
{
    delete[] m_pString;

    if ( pString )
    {
        m_pString = new char[strlen(pString)+1];
        assert(m_pString);
        strcpy(m_pString, pString);
    }
    else
    {
        m_pString = 0;
    }
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// cloning
//---------------------------------------------------------------------------
NiObject* NiStringExtraData::CreateClone (
    NiCloningProcess& kCloning)
{
    NiStringExtraData* pExtra = new NiStringExtraData;
    CopyMembers(pExtra, kCloning);
    return pExtra;
}
//---------------------------------------------------------------------------
void NiStringExtraData::CopyMembers (NiStringExtraData* pDest,
    NiCloningProcess& kCloning)
{
    NiExtraData::CopyMembers(pDest, kCloning);

    if ( m_pString )
    {
        pDest->m_pString = new char[strlen(m_pString)+1];
        strcpy(pDest->m_pString,m_pString);
    }
    else
    {
        pDest->m_pString = 0;
    }
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// streaming
//---------------------------------------------------------------------------
NiObject* NiStringExtraData::CreateObject()
{
    return new NiStringExtraData;
}
//---------------------------------------------------------------------------
void NiStringExtraData::LoadBinary (NiStream& stream)
{
    NiExtraData::LoadBinary(stream);
    stream.LoadCString(m_pString);
}
//---------------------------------------------------------------------------
void NiStringExtraData::LinkObject (NiStream& stream)
{
    NiExtraData::LinkObject(stream);
}
//---------------------------------------------------------------------------
bool NiStringExtraData::RegisterStreamables (NiStream& stream)
{
    return NiExtraData::RegisterStreamables(stream);
}
//---------------------------------------------------------------------------
void NiStringExtraData::SaveBinary (NiStream& stream)
{
    NiExtraData::SaveBinary(stream);
    stream.SaveCString(m_pString);
}
//---------------------------------------------------------------------------
bool NiStringExtraData::IsEqual (NiObject* pObject)
{
    if ( !pObject )
        return false;

    NiStringExtraData* pExtra = (NiStringExtraData*) pObject;

    if ( (m_pString && !pExtra->m_pString)
    ||   (!m_pString && pExtra->m_pString) )
    {
        return false;
    }

    if ( m_pString )
    {
        if ( strcmp(m_pString,pExtra->m_pString) != 0 )
            return false;
    }

    return true;
}
//---------------------------------------------------------------------------
void NiStringExtraData::GetViewerStrings (NiTArray<char*>* pStrings)
{
    NiExtraData::GetViewerStrings(pStrings);

    pStrings->Add(NiGetViewerString(NiStringExtraData::m_RTTI.GetName()));

    pStrings->Add(NiGetViewerString("m_pString",m_pString));
}
//---------------------------------------------------------------------------
