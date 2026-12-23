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
#include "NiAnimationPCH.h"

#include "NiBSplineBasisData.h"

NiImplementRTTI(NiBSplineBasisData, NiObject);

//---------------------------------------------------------------------------
NiBSplineBasisData::NiBSplineBasisData()
{
}
//---------------------------------------------------------------------------
NiBSplineBasisData::~NiBSplineBasisData ()
{
    
}
//---------------------------------------------------------------------------
void NiBSplineBasisData::SetBasis(const NiBSplineBasis<float, 3>* 
    pkBasisDegree3)
{
    assert(pkBasisDegree3);

    m_kBasisDegree3 = *(pkBasisDegree3);
}
//---------------------------------------------------------------------------
NiBSplineBasis<float, 3>& NiBSplineBasisData::GetDegree3Basis() 
{
    return m_kBasisDegree3;
}
//---------------------------------------------------------------------------
// Cloning
//---------------------------------------------------------------------------
NiObject* NiBSplineBasisData::CreateClone(NiCloningProcess& kCloning)
{
    NiBSplineBasisData* pkClone = new NiBSplineBasisData;
    CopyMembers(pkClone, kCloning);
    return pkClone;
}
//---------------------------------------------------------------------------
void NiBSplineBasisData::CopyMembers(NiBSplineBasisData* pkDest,
    NiCloningProcess& kCloning)
{
    NiObject::CopyMembers(pkDest, kCloning);
    pkDest->m_kBasisDegree3 = m_kBasisDegree3;
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// Streaming
//---------------------------------------------------------------------------
NiObject* NiBSplineBasisData::CreateObject()
{
    return new NiBSplineBasisData;
}
//---------------------------------------------------------------------------
void NiBSplineBasisData::LoadBinary(NiStream& kStream)
{
    NiObject::LoadBinary(kStream);
    m_kBasisDegree3.LoadBinary(kStream);
}
//---------------------------------------------------------------------------
void NiBSplineBasisData::LinkObject(NiStream& stream)
{
    NiObject::LinkObject(stream);
}
//---------------------------------------------------------------------------
bool NiBSplineBasisData::RegisterStreamables(NiStream& stream)
{
    return NiObject::RegisterStreamables(stream);
}
//---------------------------------------------------------------------------
void NiBSplineBasisData::SaveBinary(NiStream& kStream)
{
    NiObject::SaveBinary(kStream);   
    m_kBasisDegree3.SaveBinary(kStream);
}
//---------------------------------------------------------------------------
bool NiBSplineBasisData::IsEqual(NiObject* pkObject)
{
    if (!NiObject::IsEqual(pkObject))
    {
        return false;
    }

    NiBSplineBasisData* pkData = (NiBSplineBasisData*) pkObject;
    return pkData->m_kBasisDegree3.IsEqual(&m_kBasisDegree3);
}
//---------------------------------------------------------------------------
void NiBSplineBasisData::GetViewerStrings(NiTArray<char*>* pStrings)
{
    NiObject::GetViewerStrings(pStrings);

    pStrings->Add(NiGetViewerString(NiBSplineBasisData::m_RTTI.GetName()));
}
//---------------------------------------------------------------------------

