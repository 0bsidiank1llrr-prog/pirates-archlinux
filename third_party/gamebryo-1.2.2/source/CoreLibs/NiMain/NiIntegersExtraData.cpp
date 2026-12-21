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

#include "NiIntegersExtraData.h"

NiImplementRTTI(NiIntegersExtraData, NiExtraData);

//---------------------------------------------------------------------------
NiIntegersExtraData::NiIntegersExtraData(const unsigned int uiSize,
                                         const int* piValue)
{
    m_piValue = NULL;
    SetArray(uiSize, piValue);
}
//---------------------------------------------------------------------------
void NiIntegersExtraData::SetArray(const unsigned int uiSize,
                                   const int* piValue)
{
    delete[] m_piValue;

    if (piValue && (uiSize > 0))
    {
        m_uiSize = uiSize;

        m_piValue = new int[uiSize];

        assert(m_piValue);

        for (unsigned int i=0; i < uiSize; i++)
        {
            m_piValue[i] = piValue[i];
        }
    }
    else
    {
        m_uiSize = 0;
        m_piValue = NULL;
    }
}
//---------------------------------------------------------------------------

// Set a specific entry in the array to a new value.  Note that this member
//    function does not grow the array (to avoid memory fragmentation issues).

bool NiIntegersExtraData::SetValue(const unsigned int uiIndex,
                                   int iValue)
{
    if ((uiIndex >= 0) && (uiIndex < m_uiSize))
    {
        m_piValue[uiIndex] = iValue;
        return true;
    }

    return false;
}
//---------------------------------------------------------------------------
int NiIntegersExtraData::GetValue(const unsigned int uiIndex) const
{
    if ((uiIndex >= 0) && (uiIndex < m_uiSize))
    {
        return (m_piValue[uiIndex]);
    }
    else
    {
        return (0);
    }
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// cloning
//---------------------------------------------------------------------------
NiObject* NiIntegersExtraData::CreateClone (
    NiCloningProcess& kCloning)
{
    NiIntegersExtraData* pkExtra = new NiIntegersExtraData;
    CopyMembers(pkExtra, kCloning);
    return pkExtra;
}
//---------------------------------------------------------------------------
void NiIntegersExtraData::CopyMembers (NiIntegersExtraData* pDest,
    NiCloningProcess& kCloning)
{
    NiExtraData::CopyMembers(pDest, kCloning);

    if (m_piValue && (m_uiSize > 0))
    {
        pDest->m_uiSize = m_uiSize;

        pDest->m_piValue = new int[m_uiSize];

        assert(pDest->m_piValue);

        for (unsigned int i=0; i < m_uiSize; i++)
        {
            pDest->m_piValue[i] = m_piValue[i];
        }
    }
    else
    {
        pDest->m_piValue = NULL;
        pDest->m_uiSize = 0;
    }
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// streaming
//---------------------------------------------------------------------------
NiObject* NiIntegersExtraData::CreateObject()
{
    return new NiIntegersExtraData;
}
//---------------------------------------------------------------------------
void NiIntegersExtraData::LoadBinary (NiStream& kStream)
{
    NiExtraData::LoadBinary(kStream);

    NiStreamLoadBinary(kStream, m_uiSize);
    if (m_uiSize > 0)
    {
        m_piValue = new int[m_uiSize];
        NiStreamLoadBinary(kStream, m_piValue, m_uiSize);
    }
    else
    {
        m_piValue = NULL;
    }
}
//---------------------------------------------------------------------------
void NiIntegersExtraData::LinkObject (NiStream& kStream)
{
    NiExtraData::LinkObject(kStream);
}
//---------------------------------------------------------------------------
bool NiIntegersExtraData::RegisterStreamables (NiStream& kStream)
{
    return NiExtraData::RegisterStreamables(kStream);
}
//---------------------------------------------------------------------------
void NiIntegersExtraData::SaveBinary (NiStream& kStream)
{
    NiExtraData::SaveBinary(kStream);

    NiStreamSaveBinary(kStream, m_uiSize);
    NiStreamSaveBinary(kStream, m_piValue, m_uiSize);
}
//---------------------------------------------------------------------------
bool NiIntegersExtraData::IsEqual(NiObject* pObject)
{
    if (!pObject)
    {
        return false;
    }

    NiIntegersExtraData* pExtra = (NiIntegersExtraData*)(pObject);

    if (m_uiSize != pExtra->m_uiSize)
    {
        return false;
    }

    if ((m_piValue && !pExtra->m_piValue)
     || (!m_piValue && pExtra->m_piValue))
    {
        return false;
    }

    if (m_piValue)
    {
        for (unsigned int i=0; i < m_uiSize; i++)
        {
            if (m_piValue[i] != pExtra->m_piValue[i])
            {
                return false;
            }
        }
    }

    return true;
}
//---------------------------------------------------------------------------
void NiIntegersExtraData::GetViewerStrings (NiTArray<char*>* pStrings)
{
    NiExtraData::GetViewerStrings(pStrings);

    pStrings->Add(NiGetViewerString(NiIntegersExtraData::m_RTTI.GetName()));

    pStrings->Add(NiGetViewerString("m_uiSize", m_uiSize));

    for (unsigned int i=0; i < m_uiSize; i++)
    {
        pStrings->Add(NiGetViewerString("m_piValue[i]", m_piValue[i]));
    }
}
//---------------------------------------------------------------------------
