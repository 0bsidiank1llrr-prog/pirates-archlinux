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

#include "NiTriStripsData.h"
#include "NiBool.h"

NiImplementRTTI(NiTriStripsData,NiTriBasedGeomData);

unsigned short NiTriStripsData::ms_usPickID = ~0;
unsigned short NiTriStripsData::ms_usPrevQuery = ~0;
unsigned short NiTriStripsData::ms_usStrip;
unsigned short NiTriStripsData::ms_usI;
const unsigned short* NiTriStripsData::ms_pusStripList;

//---------------------------------------------------------------------------
NiTriStripsData::NiTriStripsData(unsigned short usVertices, 
    NiPoint3* pkVertex, NiPoint3* pkNormal, NiColorA* pkColor, 
    NiPoint2* pkTexture, unsigned short usNumTextureSets, 
    DataFlags eNBTMethod, unsigned short usTriangles, 
    unsigned short usStrips, unsigned short* pusStripLengths, 
    unsigned short* pusStripLists) :
    NiTriBasedGeomData(usVertices, pkVertex, pkNormal, pkColor, pkTexture, 
        usNumTextureSets, eNBTMethod, usTriangles)
{
#ifdef _DEBUG
    unsigned short usTriangleCount = 0;
    unsigned int i;

    for (i = 0; i < usStrips; i++)
    {
        usTriangleCount += pusStripLengths[i] - 2;
    }
    assert(usTriangleCount == usTriangles);
#endif

    m_usStrips = usStrips;
    m_pusStripLengths = pusStripLengths;
    m_pusStripLists = pusStripLists;
}
//---------------------------------------------------------------------------
NiTriStripsData::NiTriStripsData()
{
    m_usStrips = 0;
    m_pusStripLengths = NULL;
    m_pusStripLists = NULL;
}
//---------------------------------------------------------------------------
NiTriStripsData::~NiTriStripsData()
{
    if (GetGroup())
    {
        GetGroup()->DecRefCount();
        GetGroup()->DecRefCount();
    }
    else
    {
        delete[] m_pusStripLengths;
        delete[] m_pusStripLists;
    }
}
//---------------------------------------------------------------------------
void NiTriStripsData::Replace(unsigned short usStrips, 
    unsigned short* pusStripLengths, unsigned short* pusStripLists)
{
    if (GetGroup())
    {
        assert (pusStripLengths == 0 && pusStripLists == 0);
        if (pusStripLengths != m_pusStripLengths)
            GetGroup()->DecRefCount();
        if (pusStripLists != m_pusStripLists)
            GetGroup()->DecRefCount();
    }
    else
    {
        if (pusStripLengths != m_pusStripLengths)
            delete [] m_pusStripLengths;
        if (pusStripLists != m_pusStripLists)
            delete [] m_pusStripLists;
    }

    m_usStrips = usStrips;
    m_pusStripLengths = pusStripLengths;
    m_pusStripLists = pusStripLists;
}
//---------------------------------------------------------------------------
void NiTriStripsData::GetTriangleIndices(unsigned short i,
    unsigned short& i0, unsigned short& i1, unsigned short& i2) const
{
    // NiTriStripsData cannot calculate the indices of a random triangle in 
    // O(1) time. O(m_usStrips) time is required. This function caches 
    // information about the previous query such that if the triangles are
    // accessed sequentially, the access time for every query will be O(1).

    assert(i < m_usTriangles);

    // return indices of triangle i

    if (ms_usPickID == m_usID && ms_usPrevQuery + 1 == i)
    {
        ms_usI++;
    }
    else
    {
        ms_usPickID = m_usID;
        ms_usStrip = 0;
        ms_pusStripList = m_pusStripLists;
        ms_usI = i;
    }

    unsigned short usTriangles;

    while (ms_usI >= (usTriangles = m_pusStripLengths[ms_usStrip] - 2))
    {
        ms_usI -= usTriangles;
        ms_pusStripList += m_pusStripLengths[ms_usStrip++];
    }

    if (ms_usI & 1)
    {
        i0 = ms_pusStripList[ms_usI + 1];
        i1 = ms_pusStripList[ms_usI];
    }
    else
    {
        i0 = ms_pusStripList[ms_usI];
        i1 = ms_pusStripList[ms_usI + 1];
    }

    i2 = ms_pusStripList[ms_usI + 2];
    ms_usPrevQuery = i;
}
//---------------------------------------------------------------------------
void NiTriStripsData::GetStripData(unsigned short& usStrips,
    const unsigned short*& pusStripLengths,
    const unsigned short*& pusTriList,
    unsigned int& uiStripLengthSum) const
{
    usStrips = m_usStrips;
    pusStripLengths = m_pusStripLengths;
    pusTriList = m_pusStripLists;
    uiStripLengthSum = GetStripLengthSum();
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// streaming
//---------------------------------------------------------------------------
NiObject* NiTriStripsData::CreateObject()
{
    return new NiTriStripsData;
}
//---------------------------------------------------------------------------
void NiTriStripsData::LoadBinary(NiStream& kStream)
{
    NiTriBasedGeomData::LoadBinary(kStream);

    NiStreamLoadBinary(kStream, m_usStrips);
    if (m_usStrips > 0)
    {
        if (GetGroup())
        {
            m_pusStripLengths = (unsigned short*) GetGroup()->
                Allocate(m_usStrips * sizeof(unsigned short));
        }
        else
        {
            m_pusStripLengths = new unsigned short[m_usStrips];
        }
        assert(m_pusStripLengths != NULL);

        NiStreamLoadBinary(kStream, m_pusStripLengths, m_usStrips);

        NiBool bHasList;

        if (kStream.GetFileVersion() >= NiStream::GetVersion(10, 0, 1, 17))
        {
            NiStreamLoadBinary(kStream, bHasList);
        }
        else
        {
            bHasList = true;
        }

        if (bHasList)
        {
            unsigned int uiStripLengthSum = GetStripLengthSum();

            if (GetGroup())
            {
                m_pusStripLists = (unsigned short*) GetGroup()->
                    Allocate(uiStripLengthSum * sizeof(unsigned short));
            }
            else
            {
                m_pusStripLists = new unsigned short[uiStripLengthSum];
            }
            assert(m_pusStripLists != NULL);
            
            NiStreamLoadBinary(kStream, m_pusStripLists, uiStripLengthSum);
        }
    }
}
//---------------------------------------------------------------------------
void NiTriStripsData::LinkObject(NiStream& kStream)
{
    NiTriBasedGeomData::LinkObject(kStream);
}
//---------------------------------------------------------------------------
bool NiTriStripsData::RegisterStreamables(NiStream& kStream)
{
    return NiTriBasedGeomData::RegisterStreamables(kStream);
}
//---------------------------------------------------------------------------
void NiTriStripsData::SaveBinary(NiStream& kStream)
{
    NiTriBasedGeomData::SaveBinary(kStream);

    NiStreamSaveBinary(kStream, m_usStrips);
    if (m_usStrips > 0)
    {
        NiStreamSaveBinary(kStream, m_pusStripLengths, m_usStrips);

        NiBool bHasList = (m_pusStripLists != NULL);
        NiStreamSaveBinary(kStream, bHasList);

        if (bHasList)
        {
            NiStreamSaveBinary(kStream, m_pusStripLists, GetStripLengthSum());
        }
    }
}
//---------------------------------------------------------------------------
bool NiTriStripsData::IsEqual(NiObject* pkObject)
{
    if (!NiTriBasedGeomData::IsEqual(pkObject))
        return false;

    NiTriStripsData* pkData = (NiTriStripsData*)pkObject;

    if (m_usStrips != pkData->m_usStrips)
    {
        return false;
    }

    unsigned int i, uiStripLengthSum;

    for (i = 0; i < m_usStrips; i++)
    {
        if (m_pusStripLengths[i] != pkData->m_pusStripLengths[i])
        {
            return false;
        }
    }

    uiStripLengthSum = GetStripLengthSum();

    for (i = 0; i < uiStripLengthSum; i++)
    {
        if (m_pusStripLists[i] != pkData->m_pusStripLists[i])
        {
            return false;
        }
    }

    return true;
}
//---------------------------------------------------------------------------
void NiTriStripsData::GetViewerStrings(NiTArray<char*>* pkStrings)
{
    NiTriBasedGeomData::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiTriStripsData::m_RTTI.GetName()));

    pkStrings->Add(NiGetViewerString("m_usStrips",m_usStrips));
    pkStrings->Add(NiGetViewerString("m_pusStripLengths",m_pusStripLengths));
    pkStrings->Add(NiGetViewerString("m_pusStripLists",m_pusStripLists));
}
//---------------------------------------------------------------------------
unsigned int NiTriStripsData::GetBlockAllocationSize() const
{
    unsigned int uiSize = (m_usStrips + GetStripLengthSum()) * 
        sizeof(unsigned short);

    return NiTriBasedGeomData::GetBlockAllocationSize() + uiSize;
}
//---------------------------------------------------------------------------
