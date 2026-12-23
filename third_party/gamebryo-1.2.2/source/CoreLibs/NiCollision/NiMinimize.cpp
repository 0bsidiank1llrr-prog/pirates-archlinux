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

#include <NiRTLib.h>
#include <NiMath.h>
#include "NiMinimize.h"

const float fZeroTol = 1e-3f;

//---------------------------------------------------------------------------
NiMinimize::NiMinimize(Function pfnFunction, unsigned int uiMaxLevel, 
    unsigned int uiMaxBracket, void* pvUserData)
{
    assert(pfnFunction);
    m_pfnFunction = pfnFunction;
    m_uiMaxLevel = uiMaxLevel;
    m_uiMaxBracket = uiMaxBracket;
    m_pvUserData = pvUserData;
    m_fTolerance = 1e-05f;
}
//---------------------------------------------------------------------------
void NiMinimize::SetTolerance(float fTolerance)
{
    m_fTolerance = fTolerance;
}
//---------------------------------------------------------------------------
void NiMinimize::GetMinimum(float fT0, float fT1, float fTInitial, 
    float& fTMin, float& fFMin)
{
    assert(fT0 <= fTInitial && fTInitial <= fT1);

    m_fTMin = NI_INFINITY;
    m_fFMin = NI_INFINITY;

    float fF0 = m_pfnFunction(fT0, m_pvUserData);
    float fFInitial = m_pfnFunction(fTInitial, m_pvUserData);
    float fF1 = m_pfnFunction(fT1, m_pvUserData);

    GetMinimum(fT0, fF0, fTInitial, fFInitial, fT1, fF1, m_uiMaxLevel);

    fTMin = m_fTMin;
    fFMin = m_fFMin;
}
//---------------------------------------------------------------------------
void NiMinimize::GetMinimum(float fT0, float fF0, float fTm, float fFm, 
    float fT1, float fF1, unsigned int uiLevel)
{
    if (fF0 < m_fFMin)
    {
        m_fTMin = fT0;
        m_fFMin = fF0;
    }

    if (fFm < m_fFMin)
    {
        m_fTMin = fTm;
        m_fFMin = fFm;
    }

    if (fF1 < m_fFMin)
    {
        m_fTMin = fT1;
        m_fFMin = fF1;
    }

    if (uiLevel-- == 0)
        return;

    if ((fT1 - fTm) * (fF0 - fFm) > (fTm - fT0) * (fFm - fF1))
    {
        // quadratic fit has positive second derivative at midpoint

        if (fF1 > fF0)
        {
            if (fFm >= fF0) // increasing, repeat on [t0, tm]
                GetMinimum(fT0, fF0, fTm, fFm, uiLevel);
            else // not monotonic, have a bracket
                GetBracketedMinimum(fT0, fF0, fTm, fFm, fT1, fF1, uiLevel);
        }
        else if (fF1 < fF0)
        {
            if (fFm >= fF1) // decreasing, repeat on [tm, t1]
                GetMinimum(fTm, fFm, fT1, fF1, uiLevel);
            else // not monotonic, have a bracket
                GetBracketedMinimum(fT0, fF0, fTm, fFm, fT1, fF1, uiLevel);
        }
        else
        {
            // constant, repeat on [t0, tm] and [tm, t1]
            GetMinimum(fT0, fF0, fTm, fFm, uiLevel);
            GetMinimum(fTm, fFm, fT1, fF1, uiLevel);
        }
    }
    else
    {
        // quadratic fit has nonpositive second derivative at midpoint

        if (fF1 > fF0)      // repeat on [t0, tm]
        {
            GetMinimum(fT0, fF0, fTm, fFm, uiLevel);
        }
        else if (fF1 < fF0) // repeat on [tm, t1]
        {
            GetMinimum(fTm, fFm, fT1, fF1, uiLevel);
        }
        else   // repeat on [t0, tm] and [tm, t1]
        {
            GetMinimum(fT0, fF0, fTm, fFm, uiLevel);
            GetMinimum(fTm, fFm, fT1, fF1, uiLevel);
        }
    }
}
//---------------------------------------------------------------------------
void NiMinimize::GetMinimum(float fT0, float fF0, float fT1, float fF1, 
    unsigned int uiLevel)
{
    if (fF0 < m_fFMin)
    {
        m_fTMin = fT0;
        m_fFMin = fF0;
    }

    if (fF1 < m_fFMin)
    {
        m_fTMin = fT1;
        m_fFMin = fF1;
    }

    if (uiLevel-- == 0)
        return;

    float fTm = 0.5f * (fT0 + fT1);
    float fFm = m_pfnFunction(fTm, m_pvUserData);

    if (fF0 - 2.0f*fFm + fF1 > 0.0f)
    {
        // quadratic fit has positive second derivative at midpoint

        if (fF1 > fF0)
        {
            if (fFm >= fF0)  // increasing, repeat on [t0, tm]
                GetMinimum(fT0, fF0, fTm, fFm, uiLevel);
            else // not monotonic, have a bracket
                GetBracketedMinimum(fT0, fF0, fTm, fFm, fT1, fF1, uiLevel);
        }
        else if (fF1 < fF0)
        {
            if (fFm >= fF1) // decreasing, repeat on [tm, t1]
                GetMinimum(fTm, fFm, fT1, fF1, uiLevel);
            else // not monotonic, have a bracket
                GetBracketedMinimum(fT0, fF0, fTm, fFm, fT1, fF1, uiLevel);
        }
        else
        {
            // constant, repeat on [t0, tm] and [tm, t1]
            GetMinimum(fT0, fF0, fTm, fFm, uiLevel);
            GetMinimum(fTm, fFm, fT1, fF1, uiLevel);
        }
    }
    else
    {
        // quadratic fit has nonpositive second derivative at midpoint

        if (fF1 > fF0) // repeat on [t0, tm]
        {
            GetMinimum(fT0, fF0, fTm, fFm, uiLevel);
        }
        else if (fF1 < fF0) // repeat on [tm, t1]
        {
            GetMinimum(fTm, fFm, fT1, fF1, uiLevel);
        }
        else
        {
            // repeat on [t0, tm] and [tm, t1]
            GetMinimum(fT0, fF0, fTm, fFm, uiLevel);
            GetMinimum(fTm, fFm, fT1, fF1, uiLevel);
        }
    }
}
//---------------------------------------------------------------------------
void NiMinimize::GetBracketedMinimum(float fT0, float fF0, float fTm, 
    float fFm, float fT1, float fF1, unsigned int uiLevel)
{
    for (unsigned int uiI = 0; uiI < m_uiMaxBracket; uiI++)
    {
        // update minimum value
        if (fFm < m_fFMin)
        {
            m_fTMin = fTm;
            m_fFMin = fFm;
        }

        // test for convergence
        const float fEps = 1e-08f, fTol = 1e-04f;
        if (NiAbs(fT1-fT0) <= 2.0f * fTol * NiAbs(fTm) + fEps)
            break;

        // compute vertex of interpolating parabola
        float fDT0 = fT0 - fTm;
        float fDT1 = fT1 - fTm;
        float fDF0 = fF0 - fFm;
        float fDF1 = fF1 - fFm;
        float fTmp0 = fDT0 * fDF1;
        float fTmp1 = fDT1 * fDF0;
        float fDenom = fTmp1 - fTmp0;
        if (NiAbs(fDenom) < fEps)
           return;

        float fTv = fTm + 0.5f * (fDT1 * fTmp1 - fDT0 * fTmp0) / fDenom;
        assert(fT0 <= fTv && fTv <= fT1);
        float fFv = m_pfnFunction(fTv, m_pvUserData);

        if (fTv < fTm)
        {
            if (fFv < fFm)
            {
                fT1 = fTm;
                fF1 = fFm;
                fTm = fTv;
                fFm = fFv;
            }
            else
            {
                fT0 = fTv;
                fF0 = fFv;
            }
        }
        else if (fTv > fTm)
        {
            if (fFv < fFm)
            {
                fT0 = fTm;
                fF0 = fFm;
                fTm = fTv;
                fFm = fFv;
            }
            else
            {
                fT1 = fTv;
                fF1 = fFv;
            }
        }
        else
        {
            // vertex of parabola is already at middle sample point
            GetMinimum(fT0, fF0, fTm, fFm, uiLevel);
            GetMinimum(fTm, fFm, fT1, fF1, uiLevel);
        }
    }
}
//---------------------------------------------------------------------------
bool NiMinimize::BoundTime(unsigned int uiLevel, float fT0, float fF0, 
    float fT1, float fF1)
{
    if ((fF0 >= -fZeroTol) && (fF1 < fZeroTol))
    {
        return true;
    }
    assert(!((fF0 < -fZeroTol) && (fF1 >= fZeroTol)));

    if (uiLevel-- == 0)
        return false;

    float fT = 0.5f * (fT0 + fT1);
    float fF = m_pfnFunction(fT, m_pvUserData);

    return BoundTime(uiLevel, fT0, fF0, fT, fF)
        || BoundTime(uiLevel, fT, fF, fT1, fF1);
}
//---------------------------------------------------------------------------
bool NiMinimize::BoundTime(unsigned int uiLevel, float fT0, float fF0, 
    float fT1, float fF1, float& fB0, float& fB1, float& fR0, float& fR1)
{
    if ((fF0 >= -fZeroTol) && (fF1 < fZeroTol))
    {
        fB0 = fT0;
        fB1 = fT1;
        fR0 = fF0;
        fR1 = fF1;
        return true;
    }
    assert(!((fF0 < -fZeroTol) && (fF1 >= fZeroTol)));

    if (uiLevel-- == 0)
        return false;

    float fT = 0.5f * (fT0 + fT1);
    float fF = m_pfnFunction(fT, m_pvUserData);

    return BoundTime(uiLevel, fT0, fF0, fT, fF, fB0, fB1, fR0, fR1)
        || BoundTime(uiLevel, fT, fF, fT1, fF1, fB0, fB1, fR0, fR1);
}
//---------------------------------------------------------------------------
bool NiMinimize::FindFirstZero (float fT0, float fF0, float fT1, float fF1, 
    float& fT)
{
    float fB0 = fT0;
    float fB1 = fT1;
    float fR0 = fF0;
    float fR1 = fF1;

    // Find an interval [fB0, fB1] for which:
    //   m_pfnFunction(fB0) > fFTarget > m_pfnFunction(fB1).
    if (fF1 >= -fZeroTol)
        if (!BoundTime(m_uiMaxLevel, fT0, fF0, fT1, fF1, fB0, fB1, fR0, fR1))
            return false;

    if (NiAbs(fR0) <= fZeroTol)
    {
        fT = fB0;
        return true;
    }
    if (NiAbs(fR1) <= fZeroTol)
    {
        fT = fB1;
        return true;
    }

    float fPrevT = 0.0f, fR = 0.0f;
    if ((fR0 >= -fZeroTol) && (fR1 < fZeroTol))
    {
        fPrevT = fB0;
    }
    else if ((fR0 < fZeroTol) && (fR1 < fZeroTol))  // Interpenetration.
    {
        fT = 0.0f;
        return true;
    }
    else
    {
        return false;
    }

    // Bisect [fB0, fB1] to find fT such that Func(fT) = 0
    for (unsigned int uiI = 0; uiI < m_uiMaxBracket; uiI++)
    {
        fT = 0.5f * (fB0 + fB1);
        fR = m_pfnFunction(fT, m_pvUserData);

        if ((fR0 >= -fZeroTol) && (fR < fZeroTol))
        {
            fB1 = fT;
            fR1 = fR;
        }
        else if ((fR >= -fZeroTol) && (fR1 < fZeroTol))
        {
            fB0 = fT;
            fR0 = fR;
        }
        else
        {
            break;
        }

        if (fR >= -fZeroTol)
            fPrevT = fT;
    }

    if (fR < fZeroTol)  // Leave in non-collision state.
    {
        assert(fPrevT <= fT);
        fT = fPrevT;
    }

    return true;
}
//---------------------------------------------------------------------------
