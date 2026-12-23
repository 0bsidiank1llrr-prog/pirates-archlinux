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

#include "NiProfile.h"
#include "NiTriStrips.h"
#include "NiCamera.h"

NiImplementRTTI(NiTriStrips,NiTriBasedGeom);

//---------------------------------------------------------------------------
NiTriStrips::NiTriStrips(unsigned short usVertices, NiPoint3* pkVertex,
    NiPoint3* pkNormal, NiColorA* pkColor, NiPoint2* pkTexture, 
    unsigned short usNumTextureSets, NiGeometryData::DataFlags eNBTMethod,
    unsigned short usTriangles, unsigned short usStrips, 
    unsigned short* pusStripLengths, unsigned short* pusStripLists) :
    NiTriBasedGeom(new NiTriStripsData(usVertices, pkVertex,
        pkNormal, pkColor, pkTexture, usNumTextureSets, 
        eNBTMethod, usTriangles, usStrips, pusStripLengths, pusStripLists))
{
}
//---------------------------------------------------------------------------
NiTriStrips::NiTriStrips (NiTriStripsData* pkModelData) :
    NiTriBasedGeom(pkModelData)
{
}
//---------------------------------------------------------------------------
NiTriStrips::NiTriStrips()
{
    // called by NiTriStrips::CreateObject
}
//---------------------------------------------------------------------------
void NiTriStrips::GetModelTriangle(unsigned short usTriangle, 
    NiPoint3*& pkP0, NiPoint3*& pkP1, NiPoint3*& pkP2)
{
    NiTriStripsData* pkModelData = 
        NiSmartPointerCast(NiTriStripsData, m_spModelData);
    assert(usTriangle < pkModelData->GetTriangleCount() );
    NiPoint3* pkVertex = pkModelData->GetVertices();

    unsigned short i0, i1, i2;
    GetTriangleIndices(usTriangle, i0, i1, i2);
    pkP0 = &pkVertex[i0];
    pkP1 = &pkVertex[i1];
    pkP2 = &pkVertex[i2];
}
//---------------------------------------------------------------------------
void NiTriStrips::RenderImmediate(NiRenderer* pkRenderer)
{
    NiGeometry::RenderImmediate(pkRenderer);

    pkRenderer->RenderTristrips(this);

    // statistics
    NIPROFILE_EVAL(ms_uiObjectsDrawn++);
    NIPROFILE_EVAL(ms_uiTrianglesDrawn += GetTriangleCount());
#ifdef PS2
    NIPROFILE_EVAL(ms_uiVerticesDrawn += NiSmartPointerCast(
        NiTriStripsData, m_spModelData)->GetStripLengthSum());
#else
    NIPROFILE_EVAL(ms_uiVerticesDrawn += GetVertexCount());
#endif
}

//---------------------------------------------------------------------------
             
//---------------------------------------------------------------------------
// cloning
//---------------------------------------------------------------------------
NiObject* NiTriStrips::CreateClone(
    NiCloningProcess& kCloning)
{
    NiTriStrips* pkStrips = new NiTriStrips;
    assert(pkStrips);
    CopyMembers(pkStrips, kCloning);
    return pkStrips;
}
//---------------------------------------------------------------------------
void NiTriStrips::CopyMembers (NiTriStrips* pkDest,
    NiCloningProcess& kCloning)
{
    NiTriBasedGeom::CopyMembers(pkDest, kCloning);
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// kStreaming
//---------------------------------------------------------------------------
NiObject* NiTriStrips::CreateObject()
{
    return new NiTriStrips;
}
//---------------------------------------------------------------------------
void NiTriStrips::LoadBinary(NiStream& kStream)
{
    NiTriBasedGeom::LoadBinary(kStream);
}
//---------------------------------------------------------------------------
void NiTriStrips::LinkObject(NiStream& kStream)
{
    NiTriBasedGeom::LinkObject(kStream);
}
//---------------------------------------------------------------------------
bool NiTriStrips::RegisterStreamables(NiStream& kStream)
{
    return NiTriBasedGeom::RegisterStreamables(kStream);
}
//---------------------------------------------------------------------------
void NiTriStrips::SaveBinary(NiStream& kStream)
{
    NiTriBasedGeom::SaveBinary(kStream);
}
//---------------------------------------------------------------------------
bool NiTriStrips::IsEqual(NiObject* pObject)
{
    return NiTriBasedGeom::IsEqual(pObject);
}
//---------------------------------------------------------------------------
void NiTriStrips::GetViewerStrings(NiTArray<char*>* pkStrings)
{
    NiTriBasedGeom::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiTriStrips::m_RTTI.GetName()));
}
//---------------------------------------------------------------------------
