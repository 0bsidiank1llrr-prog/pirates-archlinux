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

#include "NiTriShapeData.h"
#include "NiPoint4_PS2.h"

#if !defined(_WIN32)

//  Number of normals for scratch pad limit
#define TRISHAPE_NUM_NORMS_IN_SCRATCH       500
//  Position in the scratch pad (shared with SkinControl verts)
//  We will use the bottom half of scratch pad
#define TRISHAPE_POS_NORMS_IN_SCRATCH       0x0200L

void NiTriShapeData::CalculateNormals ()
{
    CreateNormals(false);
    
    NiPoint4* pAlignNorms;
    NiPoint3* pVertices = m_pkVertex;
    unsigned short* pTriList = m_pusTriList;
    unsigned short usCount = GetActiveTriangleCount();
    unsigned short usVertCount = GetActiveVertexCount();

    //  Try using scratch pad ram
    if ( usVertCount < TRISHAPE_NUM_NORMS_IN_SCRATCH )
    {
        pAlignNorms = (NiPoint4*)(0x70000000L + 
            TRISHAPE_POS_NORMS_IN_SCRATCH);
    }
    else
    {
        pAlignNorms = new NiPoint4[usVertCount];
    }
    
    memset( pAlignNorms, 0, sizeof( NiPoint4 ) * usVertCount );

    unsigned long ulClobber0, ulClobber1, ulClobber2, ulClobber3;
    unsigned long ulClobber4, ulClobber5;

    asm __volatile__("
        ADDU %0, $0, $0                       # %0 = loop counter
        ADDU %1, %9, $0                       # %1 = pTriList
    _TriList_Loop:
        
        # VF4 = pNorm[iIndex+0]
        # VF5 = pNorm[iIndex+1]
        # VF6 = pNorm[iIndex+2]
        # VF1 = pVert[iIndex+0]
        # VF2 = pVert[iIndex+1]
        # VF3 = pVert[iIndex+2]
        

        # vert 0
        LHU         $8,    0x00(%1)             # R8  = iIndex
        SLL         $9,    $8,     4            # R9  = iIndex * 16
        ADDU        %3,    %8,    $9            # %3  = &pNorm[iIndex+0]
        LQC2        vf4,   0x00(%3)             # VF4 = pNorm[i+0]
        SLL         $9,    $8,     3            # R9  = iIndex * 8
        SLL         $8,    $8,     2            # R8  = iIndex * 4
        ADDU        $8,    $8,    $9            # R8  = iIndex * 12
        ADDU        $8,    %7,    $8            # R8  = &pVert[iIndex+0]

        LDR         %2,    0x00($8)             # %2  = 0,0,0,x
        LDL         %2,    0x07($8)             # %2  = 0,0,y,x
        LWU         $9,    0x08($8)             # R9  = 0,0,0,z
        PCPYLD      %2,    $9,    %2            # %2  = 0,z,y,x
        QMTC2       %2,    vf1                  # VF1 = pVert[i+0]

        # vert 1
        LHU         $8,    0x02(%1)             # R8  = iIndex
        SLL         $9,    $8,     4            # R9  = iIndex * 16
        ADDU        %4,    %8,    $9            # %4  = &pNorm[iIndex+1]
        LQC2        vf5,   0x00(%4)             # VF5 = pNorm[i+1]
        SLL         $9,    $8,     3            # R9  = iIndex * 8
        SLL         $8,    $8,     2            # R8  = iIndex * 4
        ADDU        $8,    $8,    $9            # R8  = iIndex * 12
        ADDU        $8,    %7,    $8            # R8  = &pVert[iIndex+1]

        LDR         %2,    0x00($8)             # %2  = 0,0,0,x
        LDL         %2,    0x07($8)             # %2  = 0,0,y,x
        LWU         $9,    0x08($8)             # R9  = 0,0,0,z
        PCPYLD      %2,    $9,    %2            # %2  = 0,z,y,x
        QMTC2       %2,    vf2                  # VF2 = pVert[i+1]

        # vert 2
        LHU         $8,    0x04(%1)             # R8  = iIndex
        SLL         $9,    $8,     4            # R9  = iIndex * 16
        ADDU        %5,    %8,    $9            # %5  = &pNorm[iIndex+2]
        LQC2        vf6,   0x00(%5)             # VF6 = pNorm[i+2]
        SLL         $9,    $8,     3            # R9  = iIndex * 8
        SLL         $8,    $8,     2            # R8  = iIndex * 4
        ADDU        $8,    $8,    $9            # R9  = iIndex * 12
        ADDU        $8,    %7,    $8            # R8  = &pVert[iIndex+2]

        LDR         %2,    0x00($8)             # %2  = 0,0,0,x
        LDL         %2,    0x07($8)             # %2  = 0,0,y,x
        LWU         $9,    0x08($8)             # R9  = 0,0,0,z
        PCPYLD      %2,    $9,    %2            # %2  = 0,z,y,x
        QMTC2       %2,    vf3                  # VF3  = pVert[i+2]

        ADDIU       %1,    %1, 0x06             # Increment index ptr

        # compute unit length triangle normal
        
        # NiPoint3 e1 = m_pVertex[i1] - m_pVertex[i0];
        VSUB.xyz    vf7,    vf2,    vf1     # VF7  = v[1] - v[0]
        # NiPoint3 e2 = m_pVertex[i2] - m_pVertex[i1];
        VSUB.xyz    vf8,    vf3,    vf2     # VF8  = v[2] - v[1]
        
        # NiPoint3 normal = e1.Cross(e2);
        VOPMULA.xyz ACC,    vf7,    vf8
        VOPMSUB.xyz vf9,    vf8,    vf7
        
        # NiPoint3::UnitizeVector(normal);
        VMUL.xyz    vf10,   vf9,    vf9     # VF10  = v * v
        VADDy.x     vf10,   vf10,   vf10    
        VADDz.x     vf10,   vf10,   vf10    
        VRSQRT      Q,      vf0w,   vf10x   # Q    = 1 / sqrt(VF10.x)
        VSUB.xyzw   vf11,   vf0,    vf0     # VF11 = 0,0,0,0
        VWAITQ                              # Wait for op to complete
        VMULQ.xyz   vf11,   vf9,    Q       # VF11 = VF9 * Q
        # update the running sum of normals at the various vertices
        VADD.xyz    vf4,    vf4,    vf11
        VADD.xyz    vf5,    vf5,    vf11
        VADD.xyz    vf6,    vf6,    vf11
        
        # Store the normals back in the normal array
        SQC2        vf4,    0x00(%3)       # Store result
        SQC2        vf5,    0x00(%4)       # Store result
        SQC2        vf6,    0x00(%5)       # Store result
        ADDIU        %0,    %0,     1      # Increment the counter
        BNE         %0,     %6,     _TriList_Loop
    ": "=&r" (ulClobber0),
       "=&r" (ulClobber1),
       "=&r" (ulClobber2),
       "=&r" (ulClobber3),
       "=&r" (ulClobber4),
       "=&r" (ulClobber5)
     : "r" (usCount), 
       "r" (pVertices),
       "r" (pAlignNorms),
       "r" (pTriList)
     : "$8", "$9" 
    );

    NiPoint4::UnitizeVectors( pAlignNorms, usVertCount, m_pkNormal );

    if ( usVertCount >= TRISHAPE_NUM_NORMS_IN_SCRATCH )
        delete[] pAlignNorms;

    MarkAsChanged(NORMAL_MASK);
}
//---------------------------------------------------------------------------

#endif // !defined(_WIN32)