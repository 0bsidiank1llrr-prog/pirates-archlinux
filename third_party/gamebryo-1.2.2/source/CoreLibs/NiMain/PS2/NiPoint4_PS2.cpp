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

#include <NiPoint4_PS2.h>

#if !defined(_WIN32)

//---------------------------------------------------------------------------
void NiPoint4::UnitizeVectors( NiPoint4 *p4In, unsigned int uiCount,
    NiPoint3* p3Out )
{
    u_long128 uqClobber0;
    unsigned long ulClobber1, ulClobber2, ulClobber3;

    asm __volatile__("
        ADDU             %1, %4, $0              # %1 = p4In
        ADDU             %2, $0, $0              # %2 = loop counter
        ADDU             %3, %6, $0              # %3 = p3Out
    _VAlignNormList_Loop:
        # Load
        LQC2            vf1,    0x00(%1)        # VF1  = Norm[i]
        # Calculate
        VMUL.xyz        vf2,    vf1,    vf1     # VF2  = v*v
        VADDy.x         vf2,    vf2,    vf2     # VF2.x= VF2.x+VF2.y
        VADDz.x         vf2,    vf2,    vf2     # VF2.x= VF2.x+VF2.y+VF2.z
        VRSQRT          Q,      vf0w,   vf2x    # Q    = 1/sqrt(VF2.x)
        ADDIU           %1,     0x10            # Increment the src
        ADDIU           %2,     1               # Increment the counter
        ADDIU           %3,     0x0C            # Increment the dst
        VWAITQ
        VMULQ.xyz       vf3,    vf1,    Q       # VF3  = Norm[i]*Q
        # Store
        QMFC2           %0,    vf3              # Store result in %0
        SW              %0,    -12(%3)          # Store result x
        PROT3W          %0,    %0               # Rotate y into LSW
        SW              %0,    -8(%3)           # Store result y
        PROT3W          %0,    %0               # Rotate z into LSW
        SW              %0,    -4(%3)           # Store result z
        BNE             %2,     %5,     _VAlignNormList_Loop
    ": "=&r" (uqClobber0), 
       "=&r" (ulClobber1), 
       "=&r" (ulClobber2), 
       "=&r" (ulClobber3)
     : "r" (p4In),
       "r" (uiCount),
       "r" (p3Out)
     : "memory"
    );
}

#endif // !defined(_WIN32)