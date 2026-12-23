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

#include "NiNode.h"
#include "NiTriBasedGeom.h"

NiImplementRTTI(NiTriBasedGeom, NiGeometry);

#ifdef NIPROFILE
unsigned int NiTriBasedGeom::ms_uiObjectsDrawn = 0;
unsigned int NiTriBasedGeom::ms_uiTrianglesDrawn = 0;
unsigned int NiTriBasedGeom::ms_uiVerticesDrawn = 0;
#endif

//---------------------------------------------------------------------------
NiTriBasedGeom::NiTriBasedGeom(NiTriBasedGeomData* pkModelData)
    : NiGeometry(pkModelData)
{
    /* */   
}
//---------------------------------------------------------------------------
NiTriBasedGeom::NiTriBasedGeom()
{
    /* */
}
//---------------------------------------------------------------------------
NiTriBasedGeom::~NiTriBasedGeom()
{
    /* */
}
//---------------------------------------------------------------------------
void NiTriBasedGeom::SetModelData(NiGeometryData* pkModelData)
{
    NiGeometry::SetModelData(pkModelData);
}
//---------------------------------------------------------------------------
#ifdef NIPROFILE
void NiTriBasedGeom::ClearStatistics()
{
    ms_uiObjectsDrawn = 0;
    ms_uiTrianglesDrawn = 0;
    ms_uiVerticesDrawn = 0;
}
//---------------------------------------------------------------------------
void NiTriBasedGeom::GetStatistics(unsigned int& uiObjectsDrawn, 
    unsigned int& uiTrianglesDrawn, unsigned int& uiVerticesDrawn)
{
    uiObjectsDrawn = ms_uiObjectsDrawn;
    uiTrianglesDrawn = ms_uiTrianglesDrawn;
    uiVerticesDrawn = ms_uiVerticesDrawn;
}
#endif
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// cloning
//---------------------------------------------------------------------------
void NiTriBasedGeom::CopyMembers(NiTriBasedGeom* pkDest,
    NiCloningProcess& kCloning)
{
    NiGeometry::CopyMembers(pkDest, kCloning);
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// streaming
//---------------------------------------------------------------------------
void NiTriBasedGeom::LoadBinary(NiStream& kStream)
{
    NiGeometry::LoadBinary(kStream);
}
//---------------------------------------------------------------------------
void NiTriBasedGeom::LinkObject(NiStream& kStream)
{
    NiGeometry::LinkObject(kStream);
}
//---------------------------------------------------------------------------
bool NiTriBasedGeom::RegisterStreamables(NiStream& kStream)
{
    return NiGeometry::RegisterStreamables(kStream);
}
//---------------------------------------------------------------------------
void NiTriBasedGeom::SaveBinary(NiStream& kStream)
{
    NiGeometry::SaveBinary(kStream);
}
//---------------------------------------------------------------------------
bool NiTriBasedGeom::IsEqual(NiObject* pkObject)
{
    return NiGeometry::IsEqual(pkObject);
}
//---------------------------------------------------------------------------
void NiTriBasedGeom::GetViewerStrings(NiTArray<char*>* pkStrings)
{
    NiGeometry::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiTriBasedGeom::m_RTTI.GetName()));
}
//---------------------------------------------------------------------------
