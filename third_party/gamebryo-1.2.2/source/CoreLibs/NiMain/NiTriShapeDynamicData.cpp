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

#include "NiTriShapeDynamicData.h"

NiImplementRTTI(NiTriShapeDynamicData,NiTriShapeData);

//---------------------------------------------------------------------------
NiTriShapeDynamicData::NiTriShapeDynamicData (unsigned short usVertices,
    NiPoint3* pkVertex, NiPoint3* pkNormal, NiColorA* pkColor, 
    NiPoint2* pkTexture, unsigned short usNumTextureSets, 
    DataFlags eNBTMethod, unsigned short usTriangles, 
    unsigned short* pusTriList, unsigned short usActiveVertices,
    unsigned short usActiveTriangles) : 
    NiTriShapeData(usActiveVertices, pkVertex, pkNormal, pkColor, pkTexture, 
        usNumTextureSets, eNBTMethod, usActiveTriangles, pusTriList)
{   
    //  For NiClod, NiClodSkin, and NiTerrain, we pass the 
    // NiTriShapeData constructor 0 vertices and triangles so that it
    // doesn't try computing the bounding sphere on uninitialized data.  
    // After the constructor is called, we reset m_usVertices
    // and m_usTriangles to their maximum count.  This will be used
    // by AppendTextureSets in determining how many texture coordinates 
    // to allocate, and GetTextureSet(i) to return a pointer to the ith
    // texture set (used by the renderer).
    //  The active triangle and vertex counts are used by the renderer
    // during packing via calling the virtual functions
    // GetActiveVertexCount() and GetActiveTriangleCount().

    m_usActiveVertices = usActiveVertices;
    m_usActiveTriangles = usActiveTriangles;
    m_usVertices = usVertices;
    m_usTriangles = usTriangles;
    m_uiTriListLength = 3*m_usTriangles;

}
//---------------------------------------------------------------------------
NiTriShapeDynamicData::NiTriShapeDynamicData()
{
    m_usActiveVertices = 0;
    m_usActiveTriangles = 0;
}
//---------------------------------------------------------------------------
unsigned short NiTriShapeDynamicData::GetActiveVertexCount() const
{
    return m_usActiveVertices;
}
//---------------------------------------------------------------------------
unsigned short NiTriShapeDynamicData::GetActiveTriangleCount () const
{
    return m_usActiveTriangles;
}
//---------------------------------------------------------------------------
void NiTriShapeDynamicData::GetStripData(unsigned short& usStrips,
    const unsigned short*& pusStripLengths,
    const unsigned short*& pusTriList,
    unsigned int& uiStripLengthSum) const
{
    usStrips = m_usActiveTriangles;
    pusStripLengths = NULL;
    pusTriList = m_pusTriList;
    uiStripLengthSum = 3 * m_usActiveTriangles;
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// streaming
//---------------------------------------------------------------------------
NiObject* NiTriShapeDynamicData::CreateObject()
{
    return new NiTriShapeDynamicData;
}
//---------------------------------------------------------------------------
void NiTriShapeDynamicData::LoadBinary(NiStream& kStream)
{
    NiTriShapeData::LoadBinary(kStream);

    NiStreamLoadBinary(kStream, m_usActiveVertices);
    NiStreamLoadBinary(kStream, m_usActiveTriangles);
}
//---------------------------------------------------------------------------
void NiTriShapeDynamicData::LinkObject(NiStream& kStream)
{
    NiTriShapeData::LinkObject(kStream);
}
//---------------------------------------------------------------------------
bool NiTriShapeDynamicData::RegisterStreamables(NiStream& kStream)
{
    return NiTriShapeData::RegisterStreamables(kStream);
}
//---------------------------------------------------------------------------
void NiTriShapeDynamicData::SaveBinary(NiStream& kStream)
{
    NiTriShapeData::SaveBinary(kStream);

    NiStreamSaveBinary(kStream, m_usActiveVertices);
    NiStreamSaveBinary(kStream, m_usActiveTriangles);
}
//---------------------------------------------------------------------------
bool NiTriShapeDynamicData::IsEqual(NiObject* pkObject)
{
    if (!NiTriShapeData::IsEqual(pkObject))
        return false;

    NiTriShapeDynamicData* pkData = (NiTriShapeDynamicData*) pkObject;

    if (m_usActiveVertices != pkData->m_usActiveVertices ||
        m_usActiveTriangles != pkData->m_usActiveTriangles)
    {
        return false;
    }

    return true;
}
//---------------------------------------------------------------------------
void NiTriShapeDynamicData::GetViewerStrings(NiTArray<char*>* pkStrings)
{
    NiTriShapeData::GetViewerStrings(pkStrings);

    pkStrings->Add(
        NiGetViewerString(NiTriShapeDynamicData::m_RTTI.GetName()));

    pkStrings->Add(
        NiGetViewerString("m_usActiveVertices",m_usActiveVertices));
    pkStrings->Add(
        NiGetViewerString("m_usActiveTriangles",m_usActiveTriangles));
}
//---------------------------------------------------------------------------
