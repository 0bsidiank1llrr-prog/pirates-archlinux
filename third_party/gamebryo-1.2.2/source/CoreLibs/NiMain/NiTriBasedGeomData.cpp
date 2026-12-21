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

#include "NiTriBasedGeomData.h"

NiImplementRTTI(NiTriBasedGeomData,NiGeometryData);

//---------------------------------------------------------------------------
NiTriBasedGeomData::NiTriBasedGeomData(unsigned short usVertices,
    NiPoint3* pkVertex, NiPoint3* pkNormal, NiColorA* pkColor,
    NiPoint2* pkTexture, unsigned short usNumTextureSets, 
    DataFlags eNBTMethod, unsigned short usTriangles) :
    NiGeometryData(usVertices, pkVertex, pkNormal, pkColor, pkTexture,
        usNumTextureSets, eNBTMethod)
{
    m_usTriangles = usTriangles;
}
//---------------------------------------------------------------------------
NiTriBasedGeomData::NiTriBasedGeomData()
{
    m_usTriangles = 0;
}
//---------------------------------------------------------------------------
NiTriBasedGeomData::~NiTriBasedGeomData()
{
}
//---------------------------------------------------------------------------
void NiTriBasedGeomData::GetTriangleIndices(unsigned short /*i*/,
    unsigned short& /*i0*/, unsigned short& /*i1*/,
    unsigned short& /*i2*/) const
{
    assert(0);
}
//---------------------------------------------------------------------------
void NiTriBasedGeomData::GetStripData(unsigned short& usStrips,
    const unsigned short*& pusStripLengths,
    const unsigned short*& pusTriList,
    unsigned int& uiStripLengthSum) const
{
    assert(0);
}

//---------------------------------------------------------------------------
// streaming
//---------------------------------------------------------------------------
void NiTriBasedGeomData::LoadBinary(NiStream& kStream)
{
    NiGeometryData::LoadBinary(kStream);

    NiStreamLoadBinary(kStream, m_usTriangles);
}
//---------------------------------------------------------------------------
void NiTriBasedGeomData::LinkObject(NiStream& kStream)
{
    NiGeometryData::LinkObject(kStream);
}
//---------------------------------------------------------------------------
bool NiTriBasedGeomData::RegisterStreamables(NiStream& kStream)
{
    return NiGeometryData::RegisterStreamables(kStream);
}
//---------------------------------------------------------------------------
void NiTriBasedGeomData::SaveBinary(NiStream& kStream)
{
    NiGeometryData::SaveBinary(kStream);

    NiStreamSaveBinary(kStream, m_usTriangles);
}
//---------------------------------------------------------------------------
bool NiTriBasedGeomData::IsEqual(NiObject* pkObject)
{
    if (!NiGeometryData::IsEqual(pkObject))
        return false;

    NiTriBasedGeomData* pkData = (NiTriBasedGeomData*)pkObject;

    if (m_usTriangles != pkData->m_usTriangles)
    {
        return false;
    }

    return true;
}
//---------------------------------------------------------------------------
void NiTriBasedGeomData::GetViewerStrings(NiTArray<char*>* pkStrings)
{
    NiGeometryData::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiTriBasedGeomData::m_RTTI.GetName()));

    pkStrings->Add(NiGetViewerString("m_usTriangles",m_usTriangles));
}
//---------------------------------------------------------------------------
