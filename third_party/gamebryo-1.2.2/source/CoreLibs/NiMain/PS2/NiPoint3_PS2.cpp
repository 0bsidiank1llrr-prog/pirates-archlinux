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

#include "NiPoint3.h"

// initialization for fast square roots
unsigned int* NiPoint3::ms_pSqrtTable = 0;
//---------------------------------------------------------------------------
void NiPoint3::_SDMInit()
{
    ms_pSqrtTable = InitSqrtTable();
}
//---------------------------------------------------------------------------
void NiPoint3::_SDMShutdown()
{
    delete[] ms_pSqrtTable; 
    ms_pSqrtTable = 0;
}
//---------------------------------------------------------------------------
void NiPoint3::UnitizeVectors(NiPoint3* pV, unsigned int uiNum,
    unsigned int uiStride)
{
    asm __volatile__("
        LUI             $8,     0x3f80          # R8   = 1.0f
        MTC1            $8,     $f10            # f10  = 1.0f
    _NiPoint3_UV_Loop:
        LWC1            $f3,    0x00(%0)        # f3   = pt[i].x
        LWC1            $f4,    0x04(%0)        # f4   = pt[i].y
        LWC1            $f5,    0x08(%0)        # f5   = pt[i].z
        MULA.s          $f3,    $f3             # ACC  = x*x
        MADDA.s         $f4,    $f4             # ACC += y*y
        MADD.s          $f6,    $f5,    $f5     # f6   = ACC + z*z
        RSQRT.s         $f7,    $f10,   $f6     # f7   = 1/(Sqrt(f6))
        MUL.s           $f3,    $f3,    $f7     # f3   = x / Sqrt(f6)
        MUL.s           $f4,    $f4,    $f7     # f4   = y / Sqrt(f6)
        MUL.s           $f5,    $f5,    $f7     # f5   = z / Sqrt(f6)
        SWC1            $f3,    0x00(%0)        # Store back out
        SWC1            $f4,    0x04(%0)
        SWC1            $f5,    0x08(%0)
        ADDI            %1,     -1              # Decrement the counter
        ADD             %0,     %2              # Increment the src vector
        BNE             $0,     %1,     _NiPoint3_UV_Loop   # b if ctr != 0
    ": 
     : "r" (pV), "r" (uiNum), "r" (uiStride)
     : "$8", "$f3", "$f4", "$f5", "$f6", "$f7", "$f10"
    );
}

//---------------------------------------------------------------------------
void NiPoint3::PointsPlusEqualFloatTimesPoints(NiPoint3* pkDst, float f,
    const NiPoint3* pkSrc, unsigned int uiVerts)
{
    // pkDst and pkSrc should be quadword-aligned:
    assert(((unsigned int) pkDst & 0xf) == 0);
    assert(((unsigned int) pkSrc & 0xf) == 0);

    // clamp uiVerts to multiple of 4 since each loop iteration processes 4
    // verts
    unsigned int uiClamped = uiVerts & ~3;
    unsigned long j, ulDst, ulSrc;
            
    asm __volatile__("
        QMTC2 %6, vf7             # vf7.x = f
        OR %0, $0, $0             # j = 0
        OR %1, %4, $0             # ulDst = pkDst
        OR %2, %5, $0             # ulSrc = pkSrc
      1:
        LQC2 vf1, 0(%1)
        LQC2 vf2, 0(%2)

        LQC2 vf3, 16(%1)
        LQC2 vf4, 16(%2)

        LQC2 vf5, 32(%1)
        LQC2 vf6, 32(%2)
        
        VMULAw.xyzw ACC, vf1, vf0
        VMADDx.xyzw vf1, vf2, vf7
        
        VMULAw.xyzw ACC, vf3, vf0
        VMADDx.xyzw vf3, vf4, vf7
        
        VMULAw.xyzw ACC, vf5, vf0
        VMADDx.xyzw vf5, vf6, vf7
        
        ADD %0, %0, 4             # j += 4
        ADD %2, %2, 48            # ulSrc += 48
        
        SQC2 vf1, 0(%1)
        SQC2 vf3, 16(%1)
        SQC2 vf5, 32(%1)
        
        ADD %1, %1, 48            # ulDst += 48
        BNE %0, %3, 1b
    ": "=&r" (j), "=&r" (ulDst), "=&r" (ulSrc)
     : "r" (uiClamped),
       "r" (pkDst),
       "r" (pkSrc),
       "r" (f)
    );

    // handle the vertices excluded by the clamp:
    for (unsigned int i = uiClamped; i < uiVerts; i++)
    {
        pkDst[i] += f * pkSrc[i];
    }
}

//---------------------------------------------------------------------------
void NiPoint3::WeightedPointsPlusWeightedPoints(NiPoint3* pkDst,
    float fWeight, const NiPoint3* pkSrc, unsigned int uiVerts)
{
    float fOneMinusWeight = 1.0f - fWeight;
    for (unsigned int ui = 0; ui < uiVerts; ui++)
    {
        pkDst[ui] = fOneMinusWeight * pkSrc[ui] + fWeight * pkDst[ui];
    }
}