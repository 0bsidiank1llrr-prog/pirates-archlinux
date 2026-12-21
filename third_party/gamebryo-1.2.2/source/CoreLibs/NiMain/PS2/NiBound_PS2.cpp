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

#include "NiBound.h"
#include "NiMath.h"
#include "NiMatrix3.h"
#include "NiNode.h"
#include "NiPlane.h"
#include "NiPoint3.h"
#include "NiRTLib.h"

#if !defined(_WIN32)

//---------------------------------------------------------------------------
bool NiBound::operator== (const NiBound& bound)
{
    unsigned long ulRet;

    asm __volatile__("
        LQC2        vf1,    0x00(%1)        # VF1  = bound
        LQC2        vf2,    0x00(%2)        # VF2  = this
        VSUB.xyzw   vf3,    vf2,    vf1     # VF3  = this - bound
        sync.p
        CFC2        $8,     $vi17           # Grab the STATUS flag
        XORI        $10,    $8,     0x0f    # See if all Z bits set
        VNOP
        BNE         $10,    $0,     _Bnd_opEquals_Fail
        VNOP
        LI          %0,     1               # return true
        J           _Bnd_opEquals_Exit      # See ya
        VNOP
    _Bnd_opEquals_Fail:
        LI          %0,     0               # return false
    _Bnd_opEquals_Exit:
        VNOP
    ": "=r" (ulRet)
     : "r" (&bound), "r" (this)
     : "$8", "$9", "$10"
    );

    return ulRet;
}
//---------------------------------------------------------------------------
bool NiBound::operator<= (const NiBound& bound)
{
    unsigned long ulRet;

    asm __volatile__("
        LQC2        vf1,    0x00(%1)        # VF1  = bound
        LQC2        vf2,    0x00(%2)        # VF2  = this
        MFC1        $9,     %3              # load ms_fFuzzFactor
        VNOP
        VSUB.xyzw   vf3,    vf1,    vf2     # VF3  = bound - this
        VMUL.xyz    vf4,    vf3,    vf3     # VF4  = diff^2
        VADDy.x     vf4,    vf4,    vf4     # VF4x = 
        VADDz.x     vf4,    vf4,    vf4     # VF4x = Length^2
        VSQRT       Q,      vf4x            # Q   = sqrt(fVal)
        QMTC2       $9,     vf5
        VWAITQ                              # wait for calc
        VADDq.x     vf4,    vf0,    Q       # VF4x = diff.Length()
        VSUBw.x     vf4,    vf4,    vf3     # VF4x = Length()-(bndR-thisR)
        VSUB.x      vf4,    vf4,    vf5     # VF4x-= ms_fFuzzFactor
        sync.p
        CFC2        $8,     $vi17            # Grab the STATUS flag
        ANDI        $10,    $8,     0x88    # See if X z OR s bits set
        VNOP
        BEQ         $10,    $0,     _Bnd_opLTE_Fail
        VNOP
        LI          %0,     1               # return true
        J           _Bnd_opLTE_Exit         # See ya
        VNOP
    _Bnd_opLTE_Fail:
        LI          %0,     0               # return false
    _Bnd_opLTE_Exit:
        VNOP
    ": "=r" (ulRet)
     : "r" (&bound), "r" (this), "f" (ms_fFuzzFactor)
     : "$8", "$9", "$10"
    );

    return ulRet;
}
//---------------------------------------------------------------------------
bool NiBound::operator>= (const NiBound& bound)
{
    unsigned long ulRet;

    asm __volatile__("
        LQC2        vf1,    0x00(%1)        # VF1  = bound
        LQC2        vf2,    0x00(%2)        # VF2  = this
        VSUB.xyzw   vf3,    vf1,    vf2     # VF3  = bound - this
        VMUL.xyz    vf4,    vf3,    vf3     # VF4  = diff^2
        VADDy.x     vf4,    vf4,    vf4     # VF4x = 
        VADDz.x     vf4,    vf4,    vf4     # VF4x = Length^2
        VSQRT       Q,      vf4x            # Q   = sqrt(fVal)
        MFC1        $9,     %3              # load ms_fFuzzFactor
        VNOP
        QMTC2       $9,     vf5
        VWAITQ                              # wait for calc
        VADDq.x     vf4,    vf0,    Q       # VF4x = diff.Length()
        VADDw.x     vf4,    vf4,    vf3     # VF4x = Lenght()-(bRad-thisR)
        VSUB.x      vf4,    vf4,    vf5     # VF4x-= ms_fFuzzFactor
        sync.p
        CFC2        $8,     $vi17           # Grab the STATUS flag
        ANDI        $10,    $8,     0x88    # See if X z OR s bits set
        BEQ         $10,    $0,     _Bnd_opGTE_Fail
        VNOP
        LI          %0,     1               # return true
        J           _Bnd_opGTE_Exit         # See ya
        VNOP
    _Bnd_opGTE_Fail:
        LI          %0,     0               # return false
    _Bnd_opGTE_Exit:
        VNOP
    ": "=r" (ulRet)
     : "r" (&bound), "r" (this), "f" (ms_fFuzzFactor)
     : "$8", "$9", "$10"
    );

    return ulRet;
}
//---------------------------------------------------------------------------
void NiBound::ComputeFromData(int iQuantity, const NiPoint3* pkData)
{
    if (iQuantity <= 0)
    {
        m_kCenter = NiPoint3::ZERO;
        m_fRadius = 0.0f;
        return;
    }

    // compute the axis-aligned box containing the data
    NiPoint3 kMin = pkData[0];
    NiPoint3 kMax = kMin;
    int i;
    for (i = 1; i < iQuantity; i++) 
    {
        kMin.x = NiMin(kMin.x, pkData[i].x);
        kMin.y = NiMin(kMin.y, pkData[i].y);
        kMin.z = NiMin(kMin.z, pkData[i].z);
        kMax.x = NiMax(kMax.x, pkData[i].x);
        kMax.y = NiMax(kMax.y, pkData[i].y);
        kMax.z = NiMax(kMax.z, pkData[i].z);
    }

    // sphere center is the axis-aligned box center
    m_kCenter = 0.5f * (kMin + kMax);

    // compute the radius
    float fRadiusSqr = 0.0f;
    for(i = 0; i < iQuantity; i++) 
    {
        NiPoint3 diff = pkData[i] - m_kCenter;
        float fLengthSqr = diff * diff;
        fRadiusSqr = NiMax(fRadiusSqr, fLengthSqr);
    }
    m_fRadius = NiSqrt(fRadiusSqr);
}
//---------------------------------------------------------------------------
void NiBound::Merge(const NiBound *pBound)
{
    // difference of this' and pBound's sphere center
    NiPoint3 diff = m_kCenter-pBound->m_kCenter;
    
    float fLengthSqr = diff*diff;
    float fDeltaRad = pBound->m_fRadius - m_fRadius;
    float fDeltaRadSqr = fDeltaRad*fDeltaRad;
    float fLength, fAlpha;
    
    if (fDeltaRad >= 0.0f)
    {
        if (fDeltaRadSqr >= fLengthSqr)
        {
            // pBound's sphere encloses this's sphere
            m_kCenter = pBound->m_kCenter;
            m_fRadius = pBound->m_fRadius;
        }
        else
        {
            // this' sphere does not enclose pBound's sphere
            fLength = NiSqrt(fLengthSqr);
            if (fLength > ms_fTolerance)
            {
                fAlpha = (fLength - fDeltaRad)/(2.0f*fLength);
                m_kCenter = pBound->m_kCenter + fAlpha*diff;
            }
            m_fRadius = 0.5f*(pBound->m_fRadius+fLength+m_fRadius);
        }
    }
    else if (fDeltaRadSqr < fLengthSqr)
    {
        // this' sphere does not enclose pBound's sphere
        fLength = NiSqrt(fLengthSqr);
        if (fLength > ms_fTolerance)
        {
            fAlpha = (fLength - fDeltaRad)/(2.0f*fLength);
            m_kCenter = pBound->m_kCenter + fAlpha*diff;
        }
        m_fRadius = 0.5f*(pBound->m_fRadius+fLength+m_fRadius);
    }
    // else this's sphere encloses pBound's sphere
}
//---------------------------------------------------------------------------
void NiBound::Update (const NiBound& bound, const NiTransform& xform)
{
    asm __volatile__("
        # Load bound
        LQC2            vf3,    0x00(%1)
        # Load xform
        LQC2            vf4,    0x00(%2)
        LQC2            vf5,    0x10(%2)
        LQC2            vf6,    0x20(%2)
        LQC2            vf10,   0x30(%2)
        
        # m_center = xform.m_fScale * (xform.m_Rotate * bound.m_center) + 
        #     xform.m_Translate;
        VMULAx.xyz      ACC,    vf4,    vf3
        VMADDAy.xyz     ACC,    vf5,    vf3
        VMADDz.xyz      vf12,   vf6,    vf3
        VMULw.xyz       vf12,   vf12,   vf10
      
        VADD.xyz        vf12,   vf12,   vf10    # VF12d += VF10d
        # m_fRadius = xform.m_fScale * bound.m_fRadius;
        VMULw.w         vf12,   vf3,    vf10
        
        #   Store it
        SQC2            vf12,   0x00(%0)
    ": 
     : "r" (this), "r"(&bound), "r" (&xform)
     : "$8"
    );
}
//---------------------------------------------------------------------------

#endif // !defined(_WIN32)