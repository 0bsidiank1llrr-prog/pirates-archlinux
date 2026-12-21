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

#include "NiCamera.h"
#include "NiProfile.h"
#include "NiTriShape.h"

NiImplementRTTI(NiTriShape,NiTriBasedGeom);

//---------------------------------------------------------------------------
NiTriShape::NiTriShape(unsigned short usVertices, NiPoint3* pkVertex,
    NiPoint3* pkNormal, NiColorA* pkColor, NiPoint2* pkTexture, 
    unsigned short usNumTextureSets, NiGeometryData::DataFlags eNBTMethod,
    unsigned short usTriangles, unsigned short* pusTriList) :
    NiTriBasedGeom(new NiTriShapeData(usVertices, pkVertex, pkNormal,
        pkColor, pkTexture, usNumTextureSets, eNBTMethod, usTriangles, 
        pusTriList))
{
}
//---------------------------------------------------------------------------
NiTriShape::NiTriShape(NiTriShapeData* pkModelData) :
    NiTriBasedGeom(pkModelData)
{
}
//---------------------------------------------------------------------------
NiTriShape::NiTriShape ()
{
    // called by NiTriShape::CreateObject
}
//---------------------------------------------------------------------------
void NiTriShape::GetModelTriangle(unsigned short usTriangle,
    NiPoint3*& pkP0, NiPoint3*& pkP1, NiPoint3*& pkP2)
{
    NiTriShapeData* pkModelData = 
        NiSmartPointerCast(NiTriShapeData, m_spModelData);
    assert(usTriangle < pkModelData->GetTriangleCount());
    NiPoint3* pkVertex = pkModelData->GetVertices();
    unsigned short* pusTriList = pkModelData->GetTriList();

    unsigned short usStart = 3*usTriangle;
    pkP0 = &pkVertex[pusTriList[usStart++]];
    pkP1 = &pkVertex[pusTriList[usStart++]];
    pkP2 = &pkVertex[pusTriList[usStart]];
}
//---------------------------------------------------------------------------
void NiTriShape::RenderImmediate(NiRenderer* pkRenderer)
{
    NiGeometry::RenderImmediate(pkRenderer);

    pkRenderer->RenderShape(this);

    // statistics
    NIPROFILE_EVAL(ms_uiObjectsDrawn++);
    NIPROFILE_EVAL(ms_uiTrianglesDrawn += GetActiveTriangleCount());
#ifdef PS2
    NIPROFILE_EVAL(ms_uiVerticesDrawn += 3 * GetActiveTriangleCount());
#else
    NIPROFILE_EVAL(ms_uiVerticesDrawn += GetActiveVertexCount());
#endif
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// cloning
//---------------------------------------------------------------------------
NiObject* NiTriShape::CreateClone(
    NiCloningProcess& kCloning)
{
    NiTriShape* pkShape = new NiTriShape;
    assert(pkShape);
    CopyMembers(pkShape, kCloning);
    return pkShape;
}
//---------------------------------------------------------------------------
void NiTriShape::CopyMembers(NiTriShape* pkDest,
    NiCloningProcess& kCloning)
{
    NiTriBasedGeom::CopyMembers(pkDest, kCloning);
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// streaming
//---------------------------------------------------------------------------
NiObject* NiTriShape::CreateObject()
{
    return new NiTriShape;
}
//---------------------------------------------------------------------------
void NiTriShape::LoadBinary(NiStream& kStream)
{
    NiTriBasedGeom::LoadBinary(kStream);
}
//---------------------------------------------------------------------------
void NiTriShape::LinkObject(NiStream& kStream)
{
    NiTriBasedGeom::LinkObject(kStream);
}
//---------------------------------------------------------------------------
bool NiTriShape::RegisterStreamables(NiStream& kStream)
{
    return NiTriBasedGeom::RegisterStreamables(kStream);
}
//---------------------------------------------------------------------------
void NiTriShape::SaveBinary(NiStream& kStream)
{
    NiTriBasedGeom::SaveBinary(kStream);
}
//---------------------------------------------------------------------------
bool NiTriShape::IsEqual(NiObject* pkObject)
{
    return NiTriBasedGeom::IsEqual(pkObject);
}
//---------------------------------------------------------------------------
void NiTriShape::GetViewerStrings (NiTArray<char*>* pkStrings)
{
    NiTriBasedGeom::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiTriShape::m_RTTI.GetName()));
}
//---------------------------------------------------------------------------
