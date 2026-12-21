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

#include "NiRTLib.h"
#include "NiMatrix3.h"
#include "NiQuaternion.h"

#if !defined(_WIN32)

//---------------------------------------------------------------------------
NiQuaternion NiQuaternion::operator* (float c) const
{
    asm __volatile__("
        LQC2        vf1,    0x00($5)        # VF1  = z,y,x,w
        MFC1        $8,     %0              # R8   = 0,0,0,c
        QMTC2       $8,     vf2             # VF2  = 0,0,0,c
        VMULx.xyzw  vf1,    vf1,    vf2     # VF1  = cz,cy,cx,cw
        SQC2        vf1,    0x00($4)        # Store result
    ": 
     : "f" (c)
     : "$8"
    );
}
//---------------------------------------------------------------------------
NiQuaternion operator* (float c, const NiQuaternion& q)
{
    asm __volatile__("
        LQC2        vf1,    0x00($5)        # VF1  = z,y,x,w
        MFC1        $8,     %0              # R8   = 0,0,0,c
        QMTC2       $8,     vf2             # VF2  = 0,0,0,c
        VMULx.xyzw  vf1,    vf1,    vf2     # VF1  = cz,cy,cx,cw
        SQC2        vf1,    0x00($4)        # Store result
    ": 
     : "f" (c)
     : "$8"
    );
}
//---------------------------------------------------------------------------
float NiQuaternion::Dot (const NiQuaternion& p, const NiQuaternion& q)
{
    register float  fRet;
    
    asm __volatile__("
        LQC2        vf1,    0x00(%1)        # VF1  = p
        LQC2        vf2,    0x00(%2)        # VF2  = q
        VMUL.xyzw   vf3,    vf1,    vf2     # VF3  = p*q
        VADDy.x     vf3,    vf3,    vf3     # Sum them
        VADDw.z     vf3,    vf3,    vf3      
        VADDz.x     vf3,    vf3,    vf3      
        QMFC2       $8,     vf3             # R8   = result
        MTC1        $8,     %0              # Set fRet
    ": "=f" (fRet)
     : "r" (&p), "r" (&q)
     : "$8"
    );
    
    return fRet;
}
//---------------------------------------------------------------------------
NiQuaternion NiQuaternion::Exp (const NiQuaternion& q)
{
    // q = A*(x*i+y*j+z*k) where (x,y,z) is unit length
    // exp(q) = cos(A)+sin(A)*(x*i+y*j+z*k)
    register float fAngle;
        
    asm __volatile__("
        LQC2        vf1,    0x00(%1)        # VF1  = p
        VMUL.xyz    vf1,    vf1,    vf1     # VF1  = p^2
        VADDz.x     vf1,    vf1,    vf1     # Sum them
        VADDy.x     vf1,    vf1,    vf1      
        VSQRT       Q,      vf1x            # Q    = sqrt()
        VWAITQ                              # wait for calc
        CFC2        $8,     $vi22           # R8   = sqrt()
        MTC1        $8,     %0              # Set fAngle
    ": "=f" (fAngle)
     : "r" (&q)
     : "$8"
    );
    
    float cs = NiCos(fAngle);
    float sn = NiSin(fAngle);

    // When A is near zero, sin(A)/A is approximately 1.  Use
    // exp(q) = cos(A)+A*(x*i+y*j+z*k)
    float coeff = ( NiAbs(sn) < ms_fEpsilon ? 1.0f : sn/fAngle );

    NiQuaternion result(cs, coeff * q.m_fX, coeff * q.m_fY, coeff * q.m_fZ);

    return result;
}
//---------------------------------------------------------------------------
// Compute 1/sqrt(s) using a tangent line approximation.
// These constants are outside of the function because
// not all compilers are smart enough to precompute the values.
static const float ISQRT_NEIGHBORHOOD = 0.959066f;
static const float ISQRT_SCALE = 1.000311f;
static const float ISQRT_ADDITIVE_CONSTANT = ISQRT_SCALE / 
    (float)NiSqrt(ISQRT_NEIGHBORHOOD);
static const float ISQRT_FACTOR = ISQRT_SCALE * (-0.5f / 
    (ISQRT_NEIGHBORHOOD * (float)NiSqrt(ISQRT_NEIGHBORHOOD)));
inline float NiQuaternion::ISqrt_approx_in_neighborhood(float s) 
{
    return ISQRT_ADDITIVE_CONSTANT + (s - ISQRT_NEIGHBORHOOD) * ISQRT_FACTOR;
}
//---------------------------------------------------------------------------
// Normalize a quaternion using the above approximation.
void NiQuaternion::FastNormalize() 
{
    float s = m_fX*m_fX + m_fY*m_fY + m_fZ*m_fZ + m_fW*m_fW; // length^2
    float k = ISqrt_approx_in_neighborhood(s);

    if (s <= 0.91521198f) {
        k *= ISqrt_approx_in_neighborhood(k * k * s);

        if (s <= 0.65211970f) {
            k *= ISqrt_approx_in_neighborhood(k * k * s);
        }
    }

    m_fX *= k;
    m_fY *= k;
    m_fZ *= k;
    m_fW *= k;
}
//---------------------------------------------------------------------------
inline float NiQuaternion::Lerp(float v0, float v1, float fPerc)
{
    return v0 + fPerc * (v1 - v0);
}
//---------------------------------------------------------------------------
// CounterWarp: A helper function used by Slerp.
inline float NiQuaternion::CounterWarp(float t, float fCos) 
{
    const float ATTENUATION = 0.82279687f;
    const float WORST_CASE_SLOPE = 0.58549219f;

    float fFactor = 1.0f - ATTENUATION * fCos;
    fFactor *= fFactor;
    float fK = WORST_CASE_SLOPE * fFactor;

    return t*(fK*t*(2.0f*t - 3.0f) + 1.0f + fK);
}
//---------------------------------------------------------------------------
NiQuaternion NiQuaternion::Slerp (float t, const NiQuaternion& p,
    const NiQuaternion& q)
{
    // assert:  Dot(p,q) >= 0 (guaranteed in NiRotKey::Interpolate methods)
    // (but not necessarily true when coming from a Squad call)

    // This algorithm is Copyright (c) 2002 Jonathan Blow, from his article 
    // "Hacking Quaternions" in Game Developer Magazine, March 2002.
    
    float fCos = Dot(p, q);

    float fTPrime;
    if (t <= 0.5f) {
        fTPrime = CounterWarp(t, fCos);
    } else {
        fTPrime = 1.0f - CounterWarp(1.0f - t, fCos);
    }

    NiQuaternion kResult(
        Lerp(p.GetW(), q.GetW(), fTPrime),
        Lerp(p.GetX(), q.GetX(), fTPrime),
        Lerp(p.GetY(), q.GetY(), fTPrime),
        Lerp(p.GetZ(), q.GetZ(), fTPrime));

    kResult.FastNormalize();
    return kResult;
}
//---------------------------------------------------------------------------

#endif // !defined(_WIN32)