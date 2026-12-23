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

#include "NiRenderer.h"
#include "NiScreenGeometry.h"

NiImplementRTTI(NiScreenGeometry,NiTriShape);

//---------------------------------------------------------------------------
NiScreenGeometry::NiScreenGeometry(NiScreenGeometryData* pkModelData) :
    NiTriShape(pkModelData)
{ /* */ }
//---------------------------------------------------------------------------
NiScreenGeometry::NiScreenGeometry()
{
    // called by NiScreenGeometry::CreateObject
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// cloning
//---------------------------------------------------------------------------
NiObject* NiScreenGeometry::CreateClone(
    NiCloningProcess& kCloning)
{
    NiScreenGeometry* pkShape = new NiScreenGeometry;
    assert(pkShape);
    CopyMembers(pkShape, kCloning);
    return pkShape;
}
//---------------------------------------------------------------------------
void NiScreenGeometry::CopyMembers(NiScreenGeometry* pkDest,
    NiCloningProcess& kCloning)
{
    NiTriShape::CopyMembers(pkDest, kCloning);
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// streaming
//---------------------------------------------------------------------------
NiObject* NiScreenGeometry::CreateObject()
{
    return new NiScreenGeometry;
}
//---------------------------------------------------------------------------
void NiScreenGeometry::LoadBinary(NiStream& kStream)
{
    NiTriShape::LoadBinary(kStream);
}
//---------------------------------------------------------------------------
void NiScreenGeometry::LinkObject(NiStream& kStream)
{
    NiTriShape::LinkObject(kStream);
}
//---------------------------------------------------------------------------
bool NiScreenGeometry::RegisterStreamables(NiStream& kStream)
{
    return NiTriShape::RegisterStreamables(kStream);
}
//---------------------------------------------------------------------------
void NiScreenGeometry::SaveBinary(NiStream& kStream)
{
    NiTriShape::SaveBinary(kStream);
}
//---------------------------------------------------------------------------
bool NiScreenGeometry::IsEqual(NiObject* pkObject)
{
    return NiTriShape::IsEqual(pkObject);
}
//---------------------------------------------------------------------------
void NiScreenGeometry::GetViewerStrings (NiTArray<char*>* pkStrings)
{
    NiTriShape::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiScreenGeometry::m_RTTI.GetName()));
}
//---------------------------------------------------------------------------
