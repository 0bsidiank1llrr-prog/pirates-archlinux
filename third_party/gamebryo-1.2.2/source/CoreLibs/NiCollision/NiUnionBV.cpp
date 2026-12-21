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
#include "NiCollisionPCH.h"

#include "NiUnionBV.h"
#include <NiPoint3.h>

//---------------------------------------------------------------------------
NiUnionBV::NiUnionBV() : m_kBoundingVolume(2, 1)
{
    m_uiWhichObjectIntersect = 0;
}
//---------------------------------------------------------------------------
inline NiUnionBV::NiUnionBV(const NiUnionBV& kABV)
{
    NiBoundingVolume* pkChildABV;

    m_kBoundingVolume.SetSize(kABV.m_kBoundingVolume.GetSize());

    for (unsigned int i = 0; i < kABV.m_kBoundingVolume.GetSize(); i++)
    {
        pkChildABV = kABV.m_kBoundingVolume.GetAt(i);
        if (pkChildABV)
        {
            pkChildABV = pkChildABV->Clone();
            m_kBoundingVolume.SetAt(i, pkChildABV);
        }
    }
}
//---------------------------------------------------------------------------
NiUnionBV::~NiUnionBV()
{
    RemoveAllBoundingVolumes();
}
//---------------------------------------------------------------------------
void NiUnionBV::AddBoundingVolume(NiBoundingVolume* pkABV)
{
    // bounding volume must exist
    if (!pkABV)
        return;

    // prevent adding the same bounding volume more than once
    for (unsigned int i = 0; i < m_kBoundingVolume.GetSize(); i++)
    {
        if (pkABV == m_kBoundingVolume.GetAt(i))
            return;
    }

    // Avoid increase in array size of a lot of add/removes occur.  An
    // invariant is that the array remains compact.
    m_kBoundingVolume.AddFirstEmpty(pkABV);
}
//---------------------------------------------------------------------------
void NiUnionBV::RemoveBoundingVolume(NiBoundingVolume* pkABV)
{
    for (unsigned int i = 0; i < m_kBoundingVolume.GetSize(); i++)
    {
        if (pkABV == m_kBoundingVolume.GetAt(i))
        {
            delete m_kBoundingVolume.RemoveAt(i);
            return;
        }
    }
}
//---------------------------------------------------------------------------
void NiUnionBV::RemoveAllBoundingVolumes()
{
    for (unsigned int i = 0; i < m_kBoundingVolume.GetSize(); i++)
        delete m_kBoundingVolume.GetAt(i);

    m_kBoundingVolume.RemoveAll();
}
//---------------------------------------------------------------------------
NiBoundingVolume* NiUnionBV::Create() const 
{ 
    NiUnionBV* pUnion = new NiUnionBV;
    pUnion->m_kBoundingVolume.SetSize(m_kBoundingVolume.GetSize());

    for (unsigned int i = 0; i < m_kBoundingVolume.GetSize(); i++)
    {
        NiBoundingVolume* pBvSrc = m_kBoundingVolume.GetAt(i);
        NiBoundingVolume* pBvDst = pBvSrc->Create();
        pUnion->m_kBoundingVolume.SetAt(i, pBvDst);
    }

    return pUnion; 
}
//---------------------------------------------------------------------------
void NiUnionBV::Copy(const NiBoundingVolume& kABV)
{
    if (kABV.Type() != UNION_BV)
    {
        // copy of non-union BV to union BV is not supported
        assert(false);
        return;
    }

    NiUnionBV& kUnionABV = (NiUnionBV&) kABV;

    RemoveAllBoundingVolumes();
    m_kBoundingVolume.SetSize(kUnionABV.m_kBoundingVolume.GetSize());

    for (unsigned int i = 0; i < kUnionABV.m_kBoundingVolume.GetSize(); i++)
    {
        NiBoundingVolume* pBvSrc = kUnionABV.m_kBoundingVolume.GetAt(i);
        NiBoundingVolume* pBvDst = pBvSrc->Create();
        pBvDst->Copy(*pBvSrc);
        m_kBoundingVolume.SetAt(i, pBvDst);
    }
}
//---------------------------------------------------------------------------
bool NiUnionBV::operator==(const NiBoundingVolume& kABV) const
{
    if (kABV.Type() != UNION_BV)
        return false;

    NiUnionBV& kUnionABV = (NiUnionBV&) kABV;

    if (m_kBoundingVolume.GetSize() != kUnionABV.m_kBoundingVolume.GetSize())
        return false;

    for (unsigned int i = 0; i < m_kBoundingVolume.GetSize(); i++)
    {
        if (*m_kBoundingVolume.GetAt(i) != 
            *kUnionABV.m_kBoundingVolume.GetAt(i))
        {
            return false;
        }
    }

    return true;
}
//---------------------------------------------------------------------------
bool NiUnionBV::operator!=(const NiBoundingVolume& kABV) const
{
    return !operator==(kABV);
}
//---------------------------------------------------------------------------
void NiUnionBV::UpdateWorldData(const NiBoundingVolume& kModelABV, 
    const NiTransform& kWorld)
{
    // The only caller of NiUnionBV is the internal collision system.  These
    // conditions are satisfied in every place UpdateWorldData is called.
    assert(kModelABV.Type() == UNION_BV);
    NiUnionBV& kUnionABV = *(NiUnionBV*)(&kModelABV);
    assert(m_kBoundingVolume.GetSize() 
        == kUnionABV.m_kBoundingVolume.GetSize());

    for (unsigned int i = 0; i < m_kBoundingVolume.GetSize(); i++)
    {
        m_kBoundingVolume.GetAt(i)->UpdateWorldData(
            *kUnionABV.m_kBoundingVolume.GetAt(i), kWorld);
    }
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// 'test' intersections
//---------------------------------------------------------------------------
bool NiUnionBV::UnionOtherTestIntersect(float fTime, 
    const NiBoundingVolume& kABV0, const NiPoint3& kV0, 
    const NiBoundingVolume& kABV1, const NiPoint3& kV1)
{
    assert(kABV0.Type() == UNION_BV);
    NiUnionBV& kUnionABV0 = (NiUnionBV&) kABV0;

    // returns on first found intersection
    for (unsigned int i = 0; i < kUnionABV0.m_kBoundingVolume.GetSize(); i++)
    {
        NiBoundingVolume* pkABV = kUnionABV0.m_kBoundingVolume.GetAt(i);
        if (NiBoundingVolume::TestIntersect(fTime, *pkABV, kV0, kABV1, kV1))
        {
            kUnionABV0.m_uiWhichObjectIntersect = i; 
            return true;
        }
    }

    return false;
}
//---------------------------------------------------------------------------
bool NiUnionBV::UnionUnionTestIntersect(float fTime, 
    const NiBoundingVolume& kABV0, const NiPoint3& kV0, 
    const NiBoundingVolume& kABV1, const NiPoint3& kV1)
{
    assert(kABV0.Type() == UNION_BV && kABV1.Type() == UNION_BV);
    NiUnionBV& kUnionABV0 = (NiUnionBV&) kABV0;
    NiUnionBV& kUnionABV1 = (NiUnionBV&) kABV1;

    // returns on first found intersection
    for (unsigned int i = 0; i < kUnionABV0.m_kBoundingVolume.GetSize(); 
        i++)
    {
        NiBoundingVolume* pkABV0 = kUnionABV0.m_kBoundingVolume.GetAt(i);
        for (unsigned int j = 0; j < kUnionABV1.m_kBoundingVolume.GetSize(); 
            j++)
        {
            NiBoundingVolume* pkABV1 = kUnionABV1.m_kBoundingVolume.GetAt(j);
            if (NiBoundingVolume::TestIntersect(fTime, *pkABV0, kV0, *pkABV1,
                kV1))
            {
                kUnionABV0.m_uiWhichObjectIntersect = i;
                kUnionABV1.m_uiWhichObjectIntersect = j;
                return true;
            }
        }
    }

    return false;
}
//---------------------------------------------------------------------------
bool NiUnionBV::UnionTriTestIntersect(float fTime, 
    const NiBoundingVolume& kABV0, const NiPoint3& kV0, 
    const NiPoint3& kVert0, const NiPoint3& kVert1,  const NiPoint3& kVert2, 
    const NiPoint3& kV1)
{
    assert(kABV0.Type() == UNION_BV);
    NiUnionBV& kUnionABV0 = (NiUnionBV&) kABV0;

    // returns on first found intersection
    for (unsigned int i = 0; i < kUnionABV0.m_kBoundingVolume.GetSize(); i++)
    {
        NiBoundingVolume* pkABV = kUnionABV0.m_kBoundingVolume.GetAt(i);
        if (NiBoundingVolume::TestTriIntersect(fTime, *pkABV, kV0, kVert0, 
            kVert1, kVert2, kV1))
        {
            kUnionABV0.m_uiWhichObjectIntersect = i;
            return true;
        }
    }

    return false;
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// 'find' intersections
//---------------------------------------------------------------------------
bool NiUnionBV::UnionOtherFindIntersect(float fTime, 
    const NiBoundingVolume& kABV0, const NiPoint3& kV0, 
    const NiBoundingVolume& kABV1, const NiPoint3& kV1, float& fIntrTime, 
    NiPoint3& kIntrPt, bool bCalcNormals, NiPoint3& kNormal0, 
    NiPoint3& kNormal1)
{
    assert(kABV0.Type() == UNION_BV);
    NiUnionBV& kUnionABV0 = (NiUnionBV&) kABV0;

    // returns on first found intersection
    for (unsigned int i = 0; i < kUnionABV0.m_kBoundingVolume.GetSize(); i++)
    {
        NiBoundingVolume* pkABV = kUnionABV0.m_kBoundingVolume.GetAt(i);
        if (NiBoundingVolume::FindIntersect(fTime, *pkABV, kV0, kABV1, kV1, 
            fIntrTime, kIntrPt, bCalcNormals, kNormal0, kNormal1))
        {
            kUnionABV0.m_uiWhichObjectIntersect = i;
            return true;
        }
    }

    return false;
}
//---------------------------------------------------------------------------
bool NiUnionBV::UnionUnionFindIntersect(float fTime, 
    const NiBoundingVolume& kABV0, const NiPoint3& kV0, 
    const NiBoundingVolume& kABV1, const NiPoint3& kV1, float& fIntrTime, 
    NiPoint3& kIntrPt, bool bCalcNormals, NiPoint3& kNormal0, 
    NiPoint3& kNormal1)
{
    assert(kABV0.Type() == UNION_BV && kABV1.Type() == UNION_BV);
    NiUnionBV& kUnionABV0 = (NiUnionBV&) kABV0;
    NiUnionBV& kUnionABV1 = (NiUnionBV&) kABV1;

    // returns on first found intersection
    for (unsigned int i = 0; i < kUnionABV0.m_kBoundingVolume.GetSize(); i++)
    {
        NiBoundingVolume* pkABV0 = kUnionABV0.m_kBoundingVolume.GetAt(i);
        for (unsigned int j = 0; j < kUnionABV1.m_kBoundingVolume.GetSize(); 
            j++)
        {
            NiBoundingVolume* pkABV1 = kUnionABV1.m_kBoundingVolume.GetAt(j);
            if (NiBoundingVolume::FindIntersect(fTime, *pkABV0, kV0, *pkABV1,
                kV1, fIntrTime, kIntrPt, bCalcNormals, kNormal0, kNormal1))
            {
                kUnionABV0.m_uiWhichObjectIntersect = i;
                kUnionABV1.m_uiWhichObjectIntersect = j;
                return true;
            }
        }
    }

    return false;
}
//---------------------------------------------------------------------------
bool NiUnionBV::UnionTriFindIntersect(float fTime, 
    const NiBoundingVolume& kABV0, const NiPoint3& kV0, 
    const NiPoint3& kVert0, const NiPoint3& kVert1, const NiPoint3& kVert2, 
    const NiPoint3& kV1, float& fIntrTime, NiPoint3& kIntrPt, 
    bool bCalcNormals, NiPoint3& kNormal0, NiPoint3& kNormal1)
{
    assert(kABV0.Type() == UNION_BV);
    NiUnionBV& kUnionABV0 = (NiUnionBV&) kABV0;

    // returns on first found intersection
    for (unsigned int i = 0; i < kUnionABV0.m_kBoundingVolume.GetSize(); i++)
    {
        NiBoundingVolume* pkABV = kUnionABV0.m_kBoundingVolume.GetAt(i);
        if (NiBoundingVolume::FindTriIntersect(fTime, *pkABV, kV0, kVert0, 
            kVert1, kVert2, kV1, fIntrTime, kIntrPt, bCalcNormals, kNormal0, 
            kNormal1))
        {
            kUnionABV0.m_uiWhichObjectIntersect = i; 
            return true;
        }
    }

    return false;
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// cloning
//---------------------------------------------------------------------------
NiBoundingVolume* NiUnionBV::Clone() const
{
    NiUnionBV* pClone = new NiUnionBV(*this);
    assert(pClone);
    return (NiBoundingVolume*) pClone;
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// streaming
//---------------------------------------------------------------------------
NiBoundingVolume* NiUnionBV::CreateFromStream(NiStream& stream)
{
    NiUnionBV* pkABV = new NiUnionBV;
    pkABV->LoadBinary(stream);
    return pkABV;
}
//---------------------------------------------------------------------------
void NiUnionBV::LoadBinary(NiStream& stream)
{
    NiBoundingVolume::LoadBinary(stream);

    unsigned int uiSize;
    NiStreamLoadBinary(stream, uiSize);
    for (unsigned int i = 0; i < uiSize; i++)
    {
        NiBoundingVolume* pkABV = NiBoundingVolume::CreateFromStream(stream);
        AddBoundingVolume(pkABV);
    }
}
//---------------------------------------------------------------------------
void NiUnionBV::SaveBinary(NiStream& stream)
{
    NiBoundingVolume::SaveBinary(stream);

    NiStreamSaveBinary(stream, m_kBoundingVolume.GetSize());
    for (unsigned int i = 0; i < m_kBoundingVolume.GetSize(); i++)
    {
        NiBoundingVolume* pkABV = m_kBoundingVolume.GetAt(i);
        if (pkABV)
            pkABV->SaveBinary(stream);
    }
}
//---------------------------------------------------------------------------
void NiUnionBV::AddViewerStrings(const char* pcPrefix, 
    NiTArray<char*>* pkStrings) const
{
    char* pString = new char[strlen(pcPrefix) + 12];

    sprintf(pString, "%s = UNION_BV", pcPrefix);
    pkStrings->Add(pString);

    for (unsigned int i = 0; i < GetSize(); i++)
    {
        char* pChildPrefix = new char[13];
        sprintf(pChildPrefix, "   child %i", i);
        const NiBoundingVolume* pkABV = GetBoundingVolume(i);
        pkABV->AddViewerStrings(pChildPrefix, pkStrings);
    }

    return;
}
//---------------------------------------------------------------------------
