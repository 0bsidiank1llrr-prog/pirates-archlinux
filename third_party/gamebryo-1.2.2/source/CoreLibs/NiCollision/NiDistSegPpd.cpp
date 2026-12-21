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

#include <NiMath.h>
#include "NiSqrDistance.h"

//---------------------------------------------------------------------------
float NiSqrDistance::Compute(const NiSegment& kSeg, 
    const NiParallelepiped& kPpd, float& fSegParam, float& rfPpdParam0, 
    float& rfPpdParam1, float& rfPpdParam2)
{
    NiParallelogram kFace;
    float fTmpMin;
    float fSeg;
    float fFace0;
    float fFace1;
    float fMin = FLT_MAX;

    // <B, E0, E1>
    kFace.m_kOrigin = kPpd.m_kOrigin;
    kFace.m_kEdge0 = kPpd.m_kEdge0;
    kFace.m_kEdge1 = kPpd.m_kEdge1;
    fTmpMin = NiSqrDistance::Compute(kSeg, kFace, fSeg, fFace0, fFace1);
    if (fTmpMin < fMin)
    {
        fMin = fTmpMin;
        fSegParam = fSeg;
        rfPpdParam0 = fFace0;
        rfPpdParam1 = fFace1;
        rfPpdParam2 = 0.0f;

        // does line segment intersects boundary of parallelepiped?
        if (fMin == 0.0f)
            return 0.0f;
    }

    // <B, E0, E2>
    kFace.m_kEdge1 = kPpd.m_kEdge2;
    fTmpMin = NiSqrDistance::Compute(kSeg, kFace, fSeg, fFace0, fFace1);
    if (fTmpMin < fMin)
    {
        fMin = fTmpMin;
        fSegParam = fSeg;
        rfPpdParam0 = fFace0;
        rfPpdParam1 = 0.0f;
        rfPpdParam2 = fFace1;

        // does line segment intersects boundary of parallelepiped?
        if (fMin == 0.0f)
            return 0.0f;
    }

    // <B, E1, E2>
    kFace.m_kEdge0 = kPpd.m_kEdge1;
    fTmpMin = NiSqrDistance::Compute(kSeg, kFace, fSeg, fFace0, fFace1);
    if (fTmpMin < fMin)
    {
        fMin = fTmpMin;
        fSegParam = fSeg;
        rfPpdParam0 = 0.0f;
        rfPpdParam1 = fFace0;
        rfPpdParam2 = fFace1;

        // does line segment intersects boundary of parallelepiped?
        if (fMin == 0.0f)
            return 0.0f;
    }

    // <B+E0+E1+E2, -E0, -E1>
    kFace.m_kOrigin += kPpd.m_kEdge0 + kPpd.m_kEdge1 + kPpd.m_kEdge2;
    kFace.m_kEdge0 = -kPpd.m_kEdge0;
    kFace.m_kEdge1 = -kPpd.m_kEdge1;
    fTmpMin = NiSqrDistance::Compute(kSeg, kFace, fSeg, fFace0, fFace1);
    if (fTmpMin  < fMin)
    {
        fMin = fTmpMin;
        fSegParam = fSeg;
        rfPpdParam0 = 1.0f - fFace0;
        rfPpdParam1 = 1.0f - fFace1;
        rfPpdParam2 = 1.0f;

        // does line segment intersects boundary of parallelepiped?
        if (fMin == 0.0f)
            return 0.0f;
    }

    // <B+E0+E1+E2, -E0, -E2>
    kFace.m_kEdge1 = -kPpd.m_kEdge2;
    fTmpMin = NiSqrDistance::Compute(kSeg, kFace, fSeg, fFace0, fFace1);
    if (fTmpMin < fMin)
    {
        fMin = fTmpMin;
        fSegParam = fSeg;
        rfPpdParam0 = 1.0f - fFace0;
        rfPpdParam1 = 1.0f;
        rfPpdParam2 = 1.0f - fFace1;

        // does line segment intersects boundary of parallelepiped?
        if (fMin == 0.0f)
            return 0.0f;
    }

    // <B+E0+E1+E2, -E1, -E2>
    kFace.m_kEdge0 = -kPpd.m_kEdge1;
    fTmpMin = NiSqrDistance::Compute(kSeg, kFace, fSeg, fFace0, fFace1);
    if (fTmpMin < fMin)
    {
        fMin = fTmpMin;
        fSegParam = fSeg;
        rfPpdParam0 = 1.0f;
        rfPpdParam1 = 1.0f - fFace0;
        rfPpdParam2 = 1.0f - fFace1;

        // does line segment intersects boundary of parallelepiped?
        if (fMin == 0.0f)
            return 0.0f;
    }

    // determine if the closest point is inside/outside the parallelepiped
    NiPoint3 kDiff = kSeg.m_kOrigin + fSegParam * kSeg.m_kDirection
        - kPpd.m_kOrigin;  // closest segment point - ppd origin
    float fA00 = kPpd.m_kEdge0.Dot(kPpd.m_kEdge0);
    float fA01 = kPpd.m_kEdge0.Dot(kPpd.m_kEdge1);
    float fA02 = kPpd.m_kEdge0.Dot(kPpd.m_kEdge2);
    float fA11 = kPpd.m_kEdge1.Dot(kPpd.m_kEdge1);
    float fA12 = kPpd.m_kEdge1.Dot(kPpd.m_kEdge2);
    float fA22 = kPpd.m_kEdge2.Dot(kPpd.m_kEdge2);
    float fB0 = kDiff.Dot(kPpd.m_kEdge0);
    float fB1 = kDiff.Dot(kPpd.m_kEdge1);
    float fB2 = kDiff.Dot(kPpd.m_kEdge2);
    float fCof00 = fA11 * fA22 - fA12 * fA12;
    float fCof01 = fA02 * fA12 - fA01 * fA22;
    float fCof02 = fA01 * fA12 - fA02 * fA11;
    float fCof11 = fA00 * fA22 - fA02 * fA02;
    float fCof12 = fA02 * fA01 - fA00 * fA12;
    float fCof22 = fA00 * fA11 - fA01 * fA01;

    // determinant of 3x3 matrix [Dot(edge_i, edge_j)]
    float fDenom = fA00 * fCof00 + fA01 * fCof01 + fA02 * fCof02; // fDenom >0
    assert(fDenom >= 0.0f);     

    // see if edge0 is outside parallelpiped (compare fNumer/fDenom to [0, 1])
    float fNumer = fCof00 * fB0 + fCof01 * fB1 + fCof02 * fB2;
    if (fNumer < 0.0f || fNumer > fDenom)
        return fMin;

    // see if edge1 is outside parallelpiped (compare fNumer/fDenom to [0, 1])
    fNumer = fCof01 * fB0 + fCof11 * fB1 + fCof12 * fB2;
    if (fNumer < 0.0f || fNumer > fDenom)
        return fMin;

    // see if edge2 is outside parallelpiped (compare fNumer/fDenom to [0, 1])
    fNumer = fCof02 * fB0 + fCof12 * fB1 + fCof22 * fB2;
    if (fNumer < 0.0f || fNumer > fDenom)
        return fMin;

    // line segment inside the parallelepiped
    return 0.0f;
}
//---------------------------------------------------------------------------

