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
#define FACE_PREAMBLE \
    NiParallelogram kPgm; \
    float fMin = FLT_MAX; \
    float fTmpMin; \
    float fTmpParam0; \
    float fTmpParam1;
//---------------------------------------------------------------------------
#define FACE_P0_EQUAL_0 \
    kPgm.m_kOrigin = kPpd.m_kOrigin; \
    kPgm.m_kEdge0 = kPpd.m_kEdge1; \
    kPgm.m_kEdge1 = kPpd.m_kEdge2; \
    fTmpMin = NiSqrDistance::Compute(kPnt, kPgm, fTmpParam0, fTmpParam1); \
    if (fTmpMin < fMin) \
    { \
        fMin = fTmpMin; \
        fPpdParam0 = 0; \
        fPpdParam1 = fTmpParam0; \
        fPpdParam2 = fTmpParam1; \
    }
//---------------------------------------------------------------------------
#define FACE_P0_EQUAL_1 \
    kPgm.m_kOrigin = kPpd.m_kOrigin + kPpd.m_kEdge0; \
    kPgm.m_kEdge0 = kPpd.m_kEdge1; \
    kPgm.m_kEdge1 = kPpd.m_kEdge2; \
    fTmpMin = NiSqrDistance::Compute(kPnt, kPgm, fTmpParam0, fTmpParam1); \
    if (fTmpMin < fMin) \
    { \
        fMin = fTmpMin; \
        fPpdParam0 = 1; \
        fPpdParam1 = fTmpParam0; \
        fPpdParam2 = fTmpParam1; \
    }
//---------------------------------------------------------------------------
#define FACE_P1_EQUAL_0 \
    kPgm.m_kOrigin = kPpd.m_kOrigin; \
    kPgm.m_kEdge0 = kPpd.m_kEdge0; \
    kPgm.m_kEdge1 = kPpd.m_kEdge2; \
    fTmpMin = NiSqrDistance::Compute(kPnt, kPgm, fTmpParam0, fTmpParam1); \
    if (fTmpMin < fMin) \
    { \
        fMin = fTmpMin; \
        fPpdParam0 = fTmpParam0; \
        fPpdParam1 = 0; \
        fPpdParam2 = fTmpParam1; \
    }
//---------------------------------------------------------------------------
#define FACE_P1_EQUAL_1 \
    kPgm.m_kOrigin = kPpd.m_kOrigin + kPpd.m_kEdge1; \
    kPgm.m_kEdge0 = kPpd.m_kEdge0; \
    kPgm.m_kEdge1 = kPpd.m_kEdge2; \
    fTmpMin = NiSqrDistance::Compute(kPnt, kPgm, fTmpParam0, fTmpParam1); \
    if (fTmpMin < fMin) \
    { \
        fMin = fTmpMin; \
        fPpdParam0 = fTmpParam0; \
        fPpdParam1 = 1; \
        fPpdParam2 = fTmpParam1; \
    }
//---------------------------------------------------------------------------
#define FACE_P2_EQUAL_0 \
    kPgm.m_kOrigin = kPpd.m_kOrigin; \
    kPgm.m_kEdge0 = kPpd.m_kEdge0; \
    kPgm.m_kEdge1 = kPpd.m_kEdge1; \
    fTmpMin = NiSqrDistance::Compute(kPnt, kPgm, fTmpParam0, fTmpParam1); \
    if (fTmpMin < fMin) \
    { \
        fMin = fTmpMin; \
        fPpdParam0 = fTmpParam0; \
        fPpdParam1 = fTmpParam1; \
        fPpdParam2 = 0; \
    }
//---------------------------------------------------------------------------
#define FACE_P2_EQUAL_1 \
    kPgm.m_kOrigin = kPpd.m_kOrigin + kPpd.m_kEdge2; \
    kPgm.m_kEdge0 = kPpd.m_kEdge0; \
    kPgm.m_kEdge1 = kPpd.m_kEdge1; \
    fTmpMin = NiSqrDistance::Compute(kPnt, kPgm, fTmpParam0, fTmpParam1); \
    if (fTmpMin < fMin) \
    { \
        fMin = fTmpMin; \
        fPpdParam0 = fTmpParam0; \
        fPpdParam1 = fTmpParam1; \
        fPpdParam2 = 1; \
    }
//---------------------------------------------------------------------------
static float Reg0m(const NiPoint3& kPnt, const NiParallelepiped& kPpd, 
    float& fPpdParam0, float& fPpdParam1, float& fPpdParam2)
{
    FACE_PREAMBLE;
    FACE_P2_EQUAL_0;
    return fMin;
}
//---------------------------------------------------------------------------
static float Reg0p(const NiPoint3& kPnt, const NiParallelepiped& kPpd, 
    float& fPpdParam0, float& fPpdParam1, float& fPpdParam2)
{
    FACE_PREAMBLE;
    FACE_P2_EQUAL_1;
    return fMin;
}
//---------------------------------------------------------------------------
static float Reg1m(const NiPoint3& kPnt, const NiParallelepiped& kPpd, 
    float& fPpdParam0, float& fPpdParam1, float& fPpdParam2)
{
    FACE_PREAMBLE;
    FACE_P0_EQUAL_1;
    FACE_P2_EQUAL_0;
    return fMin;
}
//---------------------------------------------------------------------------
static float Reg1(const NiPoint3& kPnt, const NiParallelepiped& kPpd, 
    float& fPpdParam0, float& fPpdParam1, float& fPpdParam2)
{
    FACE_PREAMBLE;
    FACE_P0_EQUAL_1;
    return fMin;
}
//---------------------------------------------------------------------------
static float Reg1p(const NiPoint3& kPnt, const NiParallelepiped& kPpd, 
    float& fPpdParam0, float& fPpdParam1, float& fPpdParam2)
{
    FACE_PREAMBLE;
    FACE_P0_EQUAL_1;
    FACE_P2_EQUAL_1;
    return fMin;
}
//---------------------------------------------------------------------------
static float Reg2m(const NiPoint3& kPnt, const NiParallelepiped& kPpd, 
    float& fPpdParam0, float& fPpdParam1, float& fPpdParam2)
{
    FACE_PREAMBLE;
    FACE_P0_EQUAL_1;
    FACE_P1_EQUAL_1;
    FACE_P2_EQUAL_0;
    return fMin;
}
//---------------------------------------------------------------------------
static float Reg2(const NiPoint3& kPnt, const NiParallelepiped& kPpd, 
    float& fPpdParam0, float& fPpdParam1, float& fPpdParam2)
{
    FACE_PREAMBLE;
    FACE_P0_EQUAL_1;
    FACE_P1_EQUAL_1;
    return fMin;
}
//---------------------------------------------------------------------------
static float Reg2p(const NiPoint3& kPnt, const NiParallelepiped& kPpd, 
    float& fPpdParam0, float& fPpdParam1, float& fPpdParam2)
{
    FACE_PREAMBLE;
    FACE_P0_EQUAL_1;
    FACE_P1_EQUAL_1;
    FACE_P2_EQUAL_1;
    return fMin;
}
//---------------------------------------------------------------------------
static float Reg3m(const NiPoint3& kPnt, const NiParallelepiped& kPpd, 
    float& fPpdParam0, float& fPpdParam1, float& fPpdParam2)
{
    FACE_PREAMBLE;
    FACE_P1_EQUAL_1;
    FACE_P2_EQUAL_0;
    return fMin;
}
//---------------------------------------------------------------------------
static float Reg3(const NiPoint3& kPnt, const NiParallelepiped& kPpd, 
    float& fPpdParam0, float& fPpdParam1, float& fPpdParam2)
{
    FACE_PREAMBLE;
    FACE_P1_EQUAL_1;
    return fMin;
}
//---------------------------------------------------------------------------
static float Reg3p(const NiPoint3& kPnt, const NiParallelepiped& kPpd, 
    float& fPpdParam0, float& fPpdParam1, float& fPpdParam2)
{
    FACE_PREAMBLE;
    FACE_P1_EQUAL_1;
    FACE_P2_EQUAL_1;
    return fMin;
}
//---------------------------------------------------------------------------
static float Reg4m(const NiPoint3& kPnt, const NiParallelepiped& kPpd, 
    float& fPpdParam0, float& fPpdParam1, float& fPpdParam2)
{
    FACE_PREAMBLE;
    FACE_P0_EQUAL_0;
    FACE_P1_EQUAL_1;
    FACE_P2_EQUAL_0;
    return fMin;
}
//---------------------------------------------------------------------------
static float Reg4(const NiPoint3& kPnt, const NiParallelepiped& kPpd, 
    float& fPpdParam0, float& fPpdParam1, float& fPpdParam2)
{
    FACE_PREAMBLE;
    FACE_P0_EQUAL_0;
    FACE_P1_EQUAL_1;
    return fMin;
}
//---------------------------------------------------------------------------
static float Reg4p(const NiPoint3& kPnt, const NiParallelepiped& kPpd, 
    float& fPpdParam0, float& fPpdParam1, float& fPpdParam2)
{
    FACE_PREAMBLE;
    FACE_P0_EQUAL_0;
    FACE_P1_EQUAL_1;
    FACE_P2_EQUAL_1;
    return fMin;
}
//---------------------------------------------------------------------------
static float Reg5m(const NiPoint3& kPnt, const NiParallelepiped& kPpd, 
    float& fPpdParam0, float& fPpdParam1, float& fPpdParam2)
{
    FACE_PREAMBLE;
    FACE_P0_EQUAL_0;
    FACE_P2_EQUAL_0;
    return fMin;
}
//---------------------------------------------------------------------------
static float Reg5(const NiPoint3& kPnt, const NiParallelepiped& kPpd, 
    float& fPpdParam0, float& fPpdParam1, float& fPpdParam2)
{
    FACE_PREAMBLE;
    FACE_P0_EQUAL_0;
    return fMin;
}
//---------------------------------------------------------------------------
static float Reg5p(const NiPoint3& kPnt, const NiParallelepiped& kPpd, 
    float& fPpdParam0, float& fPpdParam1, float& fPpdParam2)
{
    FACE_PREAMBLE;
    FACE_P0_EQUAL_0;
    FACE_P2_EQUAL_1;
    return fMin;
}
//---------------------------------------------------------------------------
static float Reg6m(const NiPoint3& kPnt, const NiParallelepiped& kPpd, 
    float& fPpdParam0, float& fPpdParam1, float& fPpdParam2)
{
    FACE_PREAMBLE;
    FACE_P0_EQUAL_0;
    FACE_P1_EQUAL_0;
    FACE_P2_EQUAL_0;
    return fMin;
}
//---------------------------------------------------------------------------
static float Reg6(const NiPoint3& kPnt, const NiParallelepiped& kPpd, 
    float& fPpdParam0, float& fPpdParam1, float& fPpdParam2)
{
    FACE_PREAMBLE;
    FACE_P0_EQUAL_0;
    FACE_P1_EQUAL_0;
    return fMin;
}
//---------------------------------------------------------------------------
static float Reg6p(const NiPoint3& kPnt, const NiParallelepiped& kPpd, 
    float& fPpdParam0, float& fPpdParam1, float& fPpdParam2)
{
    FACE_PREAMBLE;
    FACE_P0_EQUAL_0;
    FACE_P1_EQUAL_0;
    FACE_P2_EQUAL_1;
    return fMin;
}
//---------------------------------------------------------------------------
static float Reg7m(const NiPoint3& kPnt, const NiParallelepiped& kPpd, 
    float& fPpdParam0, float& fPpdParam1, float& fPpdParam2)
{
    FACE_PREAMBLE;
    FACE_P1_EQUAL_0;
    FACE_P2_EQUAL_0;
    return fMin;
}
//---------------------------------------------------------------------------
static float Reg7(const NiPoint3& kPnt, const NiParallelepiped& kPpd, 
    float& fPpdParam0, float& fPpdParam1, float& fPpdParam2)
{
    FACE_PREAMBLE;
    FACE_P1_EQUAL_0;
    return fMin;
}
//---------------------------------------------------------------------------
static float Reg7p(const NiPoint3& kPnt, const NiParallelepiped& kPpd, 
    float& fPpdParam0, float& fPpdParam1, float& fPpdParam2)
{
    FACE_PREAMBLE;
    FACE_P1_EQUAL_0;
    FACE_P2_EQUAL_1;
    return fMin;
}
//---------------------------------------------------------------------------
static float Reg8m(const NiPoint3& kPnt, const NiParallelepiped& kPpd, 
    float& fPpdParam0, float& fPpdParam1, float& fPpdParam2)
{
    FACE_PREAMBLE;
    FACE_P0_EQUAL_1;
    FACE_P1_EQUAL_0;
    FACE_P2_EQUAL_0;
    return fMin;
}
//---------------------------------------------------------------------------
static float Reg8(const NiPoint3& kPnt, const NiParallelepiped& kPpd, 
    float& fPpdParam0, float& fPpdParam1, float& fPpdParam2)
{
    FACE_PREAMBLE;
    FACE_P0_EQUAL_1;
    FACE_P1_EQUAL_0;
    return fMin;
}
//---------------------------------------------------------------------------
static float Reg8p(const NiPoint3& kPnt, const NiParallelepiped& kPpd, 
    float& fPpdParam0, float& fPpdParam1, float& fPpdParam2)
{
    FACE_PREAMBLE;
    FACE_P0_EQUAL_1;
    FACE_P1_EQUAL_0;
    FACE_P2_EQUAL_1;
    return fMin;
}
//---------------------------------------------------------------------------
// 3D Array of pointers to the above functions
static float (*SqrDistRegion[3][3][3])(const NiPoint3&, 
    const NiParallelepiped&, float&, float&, float&) =
{
    {{Reg6m, Reg6, Reg6p}, {Reg5m, Reg5, Reg5p}, {Reg4m, Reg4, Reg4p}}, 
    {{Reg7m, Reg7, Reg7p}, {Reg0m,  0  , Reg0p}, {Reg3m, Reg3, Reg3p}}, 
    {{Reg8m, Reg8, Reg8p}, {Reg1m, Reg1, Reg1p}, {Reg2m, Reg2, Reg2p}}
};
//---------------------------------------------------------------------------
float NiSqrDistance::Compute(const NiPoint3& kPnt, 
    const NiParallelepiped& kPpd, float& fPpdParam0, float& fPpdParam1, 
    float& fPpdParam2)
{
    NiPoint3 kDiff = kPnt - kPpd.m_kOrigin;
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
    float fDet = NiAbs(fA00 * fCof00 + fA01 * fCof01 + fA02 * fCof02);

    const float fTolerance = 1e-05f;
    if (fDet >= fTolerance)
    {
        float fCof11 = fA00 * fA22 - fA02 * fA02;
        float fCof12 = fA02 * fA01 - fA00 * fA12;
        float fCof22 = fA00 * fA11 - fA01 * fA01;

        fPpdParam0 = fCof00 * fB0 + fCof01 * fB1 + fCof02 * fB2;
        fPpdParam1 = fCof01 * fB0 + fCof11 * fB1 + fCof12 * fB2;
        fPpdParam2 = fCof02 * fB0 + fCof12 * fB1 + fCof22 * fB2;

        int i0 = (fPpdParam0 < 0 ? 0 : (fPpdParam0 <= fDet ? 1 : 2));
        int i1 = (fPpdParam1 < 0 ? 0 : (fPpdParam1 <= fDet ? 1 : 2));
        int i2 = (fPpdParam2 < 0 ? 0 : (fPpdParam2 <= fDet ? 1 : 2));

        if (i0 == 1 && i1 == 1 && i2 == 1)
        {
            // Only region 0 requires a division.  Defer until as late as
            // possible (being now).
            float fInvDet = 1.0f / fDet;
            fPpdParam0 *= fInvDet;
            fPpdParam1 *= fInvDet;
            fPpdParam2 *= fInvDet;
            return 0.0f;
        }
        else
        {
            return SqrDistRegion[i0][i1][i2](kPnt, kPpd, fPpdParam0, 
                fPpdParam1, fPpdParam2);
        }
    }
    else
    {
        // parallelepiped is degenerate (a parallelogram or a line segment)
        NiParallelogram kPgm;
        kPgm.m_kOrigin = kPpd.m_kOrigin;

        if (NiAbs(fCof00) <= fTolerance)
        {
            // E0 and E1 are parallel
            kPgm.m_kEdge0 = kPpd.m_kEdge1;
            kPgm.m_kEdge1 = kPpd.m_kEdge2;
            fPpdParam0 = 0.0f;
            return NiSqrDistance::Compute(kPnt, kPgm, fPpdParam1, 
                fPpdParam2);
        }
        else
        {
            // E0 and E2 are parallel or E1 and E2 are parallel
            kPgm.m_kEdge0 = kPpd.m_kEdge0;
            kPgm.m_kEdge1 = kPpd.m_kEdge1;
            fPpdParam2 = 0.0f;
            return NiSqrDistance::Compute(kPnt, kPgm, fPpdParam0, 
                fPpdParam1);
        }
    }
}
//---------------------------------------------------------------------------

