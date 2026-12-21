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

#include "NiStringsExtraData.h"

NiImplementRTTI(NiStringsExtraData,NiExtraData);

//---------------------------------------------------------------------------
NiStringsExtraData::NiStringsExtraData(const unsigned int uiSize,
                                       const char** ppcValue)
{
    m_ppcValue = NULL;
    m_uiSize = 0;
    SetArray(uiSize, ppcValue);
}
//---------------------------------------------------------------------------
void NiStringsExtraData::SetArray(const unsigned int uiSize,
                                  const char** ppcValue)
{
    for (unsigned int i=0; i < m_uiSize; i++)
    {
        delete[] m_ppcValue[i];
    }
    delete[] m_ppcValue;

    if (ppcValue && (uiSize > 0))
    {
        m_uiSize = uiSize;

        m_ppcValue = new char*[uiSize];

        assert(m_ppcValue);

        for (unsigned int i=0; i < uiSize; i++)
        {
            if (ppcValue[i])
            {
                m_ppcValue[i] = new char[strlen(ppcValue[i])+1];
                assert(m_ppcValue[i]);
                strcpy(m_ppcValue[i], ppcValue[i]);
            }
            else
            {
                m_ppcValue[i] = NULL;
            }
        }
    }
    else
    {
        m_uiSize = 0;
        m_ppcValue = NULL;
    }
}
//---------------------------------------------------------------------------

// Set a specific entry in the array to a new value.  Note that this member
//    function does not grow the array (to avoid memory fragmentation issues).

bool NiStringsExtraData::SetValue(const unsigned int uiIndex,
                                  char* pcValue)
{
    if ((uiIndex >= 0) && (uiIndex < m_uiSize))
    {
        if (m_ppcValue[uiIndex])   // First, blow away any existing string.
        {
            delete[] m_ppcValue[uiIndex];
            m_ppcValue[uiIndex] = NULL;
        }

        if (pcValue && (strlen(pcValue) > 0)) // Then, set the string, if any.
        {
            m_ppcValue[uiIndex] = new char[strlen(pcValue)+1];
            strcpy(m_ppcValue[uiIndex], pcValue);
        }

        return true;
    }

    return false;
}
//---------------------------------------------------------------------------
char* NiStringsExtraData::GetValue(const unsigned int uiIndex) const
{
    if ((uiIndex >= 0) && (uiIndex < m_uiSize))
    {
        return (m_ppcValue[uiIndex]);
    }
    else
    {
        return NULL;
    }
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// cloning
//---------------------------------------------------------------------------
NiObject* NiStringsExtraData::CreateClone (
    NiCloningProcess& kCloning)
{
    NiStringsExtraData* pExtra = new NiStringsExtraData;
    CopyMembers(pExtra, kCloning);
    return pExtra;
}
//---------------------------------------------------------------------------
void NiStringsExtraData::CopyMembers (NiStringsExtraData* pDest,
    NiCloningProcess& kCloning)
{
    NiExtraData::CopyMembers(pDest, kCloning);

    if (m_ppcValue && (m_uiSize > 0))
    {
        pDest->m_uiSize = m_uiSize;

        pDest->m_ppcValue = new char*[m_uiSize];

        assert(pDest->m_ppcValue);

        for (unsigned int i=0; i < m_uiSize; i++)
        {
            if (m_ppcValue[i])
            {
                pDest->m_ppcValue[i] = new char[strlen(m_ppcValue[i])+1];
                strcpy(pDest->m_ppcValue[i], m_ppcValue[i]);
            }
            else
            {
                pDest->m_ppcValue[i] = NULL;
            }
        }
    }
    else
    {
        pDest->m_ppcValue = NULL;
        pDest->m_uiSize = 0;
    }
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// streaming
//---------------------------------------------------------------------------
NiObject* NiStringsExtraData::CreateObject()
{
    return new NiStringsExtraData;
}
//---------------------------------------------------------------------------
void NiStringsExtraData::LoadBinary (NiStream& kStream)
{
    NiExtraData::LoadBinary(kStream);

    NiStreamLoadBinary(kStream, m_uiSize);

    if (m_uiSize > 0)
    {
        m_ppcValue = new char*[m_uiSize];
        for (unsigned int i=0; i < m_uiSize; i++)
        {
            m_ppcValue[i] = 0;
            kStream.LoadCString(m_ppcValue[i]);
        }
    }
    else
    {
        m_ppcValue = NULL;
    }
}
//---------------------------------------------------------------------------
void NiStringsExtraData::LinkObject (NiStream& kStream)
{
    NiExtraData::LinkObject(kStream);
}
//---------------------------------------------------------------------------
bool NiStringsExtraData::RegisterStreamables (NiStream& kStream)
{
    return NiExtraData::RegisterStreamables(kStream);
}
//---------------------------------------------------------------------------
void NiStringsExtraData::SaveBinary (NiStream& kStream)
{
    NiExtraData::SaveBinary(kStream);

    NiStreamSaveBinary(kStream, m_uiSize);

    for (unsigned int i=0; i < m_uiSize; i++)
    {
        kStream.SaveCString(m_ppcValue[i]);
    }
}
//---------------------------------------------------------------------------
bool NiStringsExtraData::IsEqual (NiObject* pObject)
{
    if (!pObject)
    {
        return false;
    }

    NiStringsExtraData* pExtra = (NiStringsExtraData*) pObject;

    if (m_uiSize != pExtra->m_uiSize)
    {
        return false;
    }

    if ((m_ppcValue && !pExtra->m_ppcValue)
     || (!m_ppcValue && pExtra->m_ppcValue))
    {
        return false;
    }

    if (m_ppcValue)
    {
        for (unsigned int i=0; i < m_uiSize; i++)
        {
            if ((m_ppcValue[i] && !pExtra->m_ppcValue[i])
             || (!m_ppcValue[i] && pExtra->m_ppcValue[i]))
            {
                return false;
            }

            if (m_ppcValue[i])
            {
                if (strcmp(m_ppcValue[i], pExtra->m_ppcValue[i]) != 0)
                {
                    return false;
                }
            }
        }
    }

    return true;
}
//---------------------------------------------------------------------------
void NiStringsExtraData::GetViewerStrings (NiTArray<char*>* pStrings)
{
    NiExtraData::GetViewerStrings(pStrings);

    pStrings->Add(NiGetViewerString(NiStringsExtraData::m_RTTI.GetName()));

    pStrings->Add(NiGetViewerString("m_uiSize", m_uiSize));

    for (unsigned int i=0; i < m_uiSize; i++)
    {
        pStrings->Add(NiGetViewerString("m_ppcValue[i]", m_ppcValue[i]));
    }
}
//---------------------------------------------------------------------------
