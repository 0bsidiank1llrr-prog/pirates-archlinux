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

#include "NiBinaryExtraData.h"

NiImplementRTTI(NiBinaryExtraData,NiExtraData);


//---------------------------------------------------------------------------
// cloning
//---------------------------------------------------------------------------
NiObject* NiBinaryExtraData::CreateClone (
    NiCloningProcess& kCloning)
{
    NiBinaryExtraData* pExtra = new NiBinaryExtraData;
    CopyMembers(pExtra, kCloning);
    return pExtra;
}
//---------------------------------------------------------------------------
void NiBinaryExtraData::CopyMembers (NiBinaryExtraData* pDest,
    NiCloningProcess& kCloning)
{
    NiExtraData::CopyMembers(pDest, kCloning);

    if (m_uiSize > 0)
    {
        pDest->m_pcBinaryData = new char[m_uiSize];
        memcpy(pDest->m_pcBinaryData, m_pcBinaryData,
                m_uiSize * sizeof(char));
        pDest->m_uiSize = m_uiSize;
    }
    else
    {
        pDest->m_uiSize = 0;
        pDest->m_pcBinaryData = NULL;
    }
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// streaming
//---------------------------------------------------------------------------
NiObject* NiBinaryExtraData::CreateObject()
{
    return new NiBinaryExtraData;
}
//---------------------------------------------------------------------------
void NiBinaryExtraData::LoadBinary (NiStream& kStream)
{
    NiExtraData::LoadBinary(kStream);
    NiStreamLoadBinary(kStream, m_uiSize);
    if (m_uiSize > 0)
    {
        m_pcBinaryData = new char[m_uiSize];
        assert(m_pcBinaryData);
        NiStreamLoadBinary(kStream, m_pcBinaryData, m_uiSize);
    }
}
//---------------------------------------------------------------------------
void NiBinaryExtraData::LinkObject (NiStream& kStream)
{
    NiExtraData::LinkObject(kStream);
}
//---------------------------------------------------------------------------
bool NiBinaryExtraData::RegisterStreamables (NiStream& kStream)
{
    return NiExtraData::RegisterStreamables(kStream);
}
//---------------------------------------------------------------------------
void NiBinaryExtraData::SaveBinary (NiStream& kStream)
{
    NiExtraData::SaveBinary(kStream);
    NiStreamSaveBinary(kStream, m_uiSize);
    if (m_uiSize > 0)
    {
        NiStreamSaveBinary(kStream, m_pcBinaryData, m_uiSize);
    }
}
//---------------------------------------------------------------------------
bool NiBinaryExtraData::IsEqual (NiObject* pObject)
{
    if ( !pObject )
        return false;

    NiBinaryExtraData* pExtra = (NiBinaryExtraData*) pObject;

    if (m_uiSize != pExtra->m_uiSize)
    {
        return false;
    }

    if (memcmp(m_pcBinaryData, pExtra->m_pcBinaryData, m_uiSize) != 0)
    {
        return false;
    }

    return true;
}
//---------------------------------------------------------------------------
void NiBinaryExtraData::GetViewerStrings (NiTArray<char*>* pStrings)
{
    NiExtraData::GetViewerStrings(pStrings);

    pStrings->Add(NiGetViewerString(NiBinaryExtraData::m_RTTI.GetName()));

    pStrings->Add(NiGetViewerString("m_uiSize", m_uiSize));
}
//---------------------------------------------------------------------------
