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

#include "NiMath.h"
#include "NiPoint3.h"
 
const float NI_INFINITY = FLT_MAX;
const float NI_PI = 4.0f * NiATan(1.0f);
const float NI_HALF_PI = 0.5f * NI_PI;
const float NI_TWO_PI = 2.0f * NI_PI;

//---------------------------------------------------------------------------
float NiFastATan2(float fY, float fX)
{
    // Poly approximation valid for |z| <= 1.  To compute ATAN(z)
    // for z > 1, use ATAN(z) = PI/2 - ATAN(1/z).  For z < -1, use
    // ATAN(z) = -PI/2 - ATAN(1/z).

    if (fX == 0.0f && fY == 0.0f)
        return 0.0f;

    float fOffset = 0.0f;
    float fZ;
    if (NiAbs(fY) > NiAbs(fX))
    {
        //  |fY/fX| > 1 so use 1/z identities.
        fZ = fX / fY;
        if (fZ > 0.0f)
        {
            fOffset = NI_HALF_PI;
        }
        else if (fZ < 0.0f)
        {
            fOffset = -NI_HALF_PI;
        }
        else // fZ == 0.0f
        {
            // special case for 90deg and -90deg
            return (fY > 0.0f) ? NI_HALF_PI : -NI_HALF_PI;
        }
    }
    else
    {
        fZ = fY / fX;

        if (fZ == 0.0f)
        {
            // special case for 0deg and 180deg
            return (fX > 0.0f) ? 0.0f : NI_PI;
        }
    }

    float fZ2 = fZ * fZ;

    // Polynomial approximation of degree 9, P(z).
    // |ATAN(z)-P(z)| <= 1e-05

    float fResult;
    fResult = 0.0208351f;
    fResult *= fZ2;
    fResult -= 0.0851330f;
    fResult *= fZ2;
    fResult += 0.1801410f;
    fResult *= fZ2;
    fResult -= 0.3302995f;
    fResult *= fZ2;
    fResult += 0.9998660f;
    fResult *= fZ;

    if (fOffset)
        fResult = fOffset - fResult;

    // find proper solution to two arg arctan
    if (fY < 0.0f && fX < 0.0f)  // quadrant IV
        fResult -= NI_PI;
    if (fY > 0.0f && fX < 0.0f)  // quadrant II
        fResult += NI_PI;

    // assert(NiAbs(fResult - NiATan2(fY, fX)) <= 1e-05);

    return fResult;
}
//---------------------------------------------------------------------------
float NiCapelliATan2(float fY, float fX)
{
    // This algorithm is based on Ron Capelli's 
    // "Fast Approximation to the Arctangent", in Graphics Gems II.

    // This function is about 2x faster than libc atan2, and has an average
    // error of just over 1%.  

    assert (fY != 0.0f || fX != 0.0f);

    float fAngleKey;
    // determine octant
    if (fX > 0)
    {
        if (fY > 0)
        {
            if (fX > fY)
            {
                // octant 0
                fAngleKey = fY / fX;
            }
            else
            {
                // octant 1
                fAngleKey = 1.0f + (1.0f - (fX / fY));
            }
        }
        else
        {
            float fAbsY = -fY;
            if (fX > fAbsY)
            {
                // octant -1 (7)
                fAngleKey = (1.0f - (fAbsY / fX)) - 1.0f;
            }
            else
            {
                // octant 6
                fAngleKey = 6.0f + (fX / fAbsY);
            }
        }
    }
    else
    {
        float fAbsX = -fX;
        if (fY > 0)
        {
            if (fAbsX > fY)
            {
                // octant 3
                fAngleKey = 3.0f + (1.0f - (fY / fAbsX));
            }
            else
            {
                // octant 2
                fAngleKey = 2.0f + (fAbsX / fY);
            }
        }
        else
        {
            float fAbsY = -fY;
            if (fAbsX > fAbsY)
            {
                // octant 4
                fAngleKey = 4.0f + (fAbsY / fAbsX);
            }
            else
            {
                // octant 5
                fAngleKey = 5.0f + (1.0f - (fAbsX / fAbsY));
            }
        }
    }

    // -1 <= fAngleKey <= 7.  Convert to -PI/8 <= fAngleKey <= 2PI
    return fAngleKey * 0.7853981633974483f;
}
//---------------------------------------------------------------------------
