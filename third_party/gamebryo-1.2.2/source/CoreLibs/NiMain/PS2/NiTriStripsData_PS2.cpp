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

#include "NiTriStripsData.h"
#include "NiPoint4_PS2.h"

#if !defined(_WIN32)

//  Number of normals for scratch pad limit
#define TRISTRIP_NUM_NORMS_IN_SCRATCH       500
//  Position in the scratch pad (shared with SkinControl verts)
//  We will use the bottom half of scratch pad
#define TRISTRIP_POS_NORMS_IN_SCRATCH       0x0200L

//---------------------------------------------------------------------------
//  PS2-Specific 
//---------------------------------------------------------------------------
void NiTriStripsData::CalculateNormals()
{
    CreateNormals(false);

    unsigned short *pStripLists = m_pusStripLists;

#if defined(NI_NO_ASSEMBLY)
    // This C++ code shows approximately what the asm code is doing.

    memset(m_pNormal, 0, sizeof(m_pNormal[0]) * m_usVertices);

    for (unsigned short ii = 0; ii < m_usStrips; ii++)
    {
        NiPoint3 v0, p;

        unsigned int ui0 = pStripLists[0];
        unsigned int ui1 = pStripLists[1];

        v0 = m_pVertex[ui1] - m_pVertex[ui0];
        p = m_pVertex[ui1];
        float fNegate = -1.0f;

        for (unsigned short jj = 2; jj < m_pStripLengths[ii]; jj++)
        {
            unsigned int ui2 = pStripLists[jj];
            NiPoint3 v1 = m_pVertex[ui2] - p;
            NiPoint3 normal = v0.Cross(v1);
            NiPoint3::UnitizeVector(normal);
            p = m_pVertex[ui2];
            v0 = fNegate * v1;
            fNegate *= -1.0f;

            // update the running sum of normals at each vertex
            m_pNormal[ui0] += normal;
            m_pNormal[ui1] += normal;
            m_pNormal[ui2] += normal;
            ui0 = ui1;
            ui1 = ui2;
        }

        pStripLists += m_pStripLengths[ii];
    }

    NiPoint3::UnitizeVectors(m_pNormal, m_usVertices, sizeof(m_pNormal[0]));
#else
    unsigned int i;
    NiPoint4* pAlignNorms;
    
    if (m_usVertices < TRISTRIP_NUM_NORMS_IN_SCRATCH)
    {
        pAlignNorms = (NiPoint4*)(0x70000000L+TRISTRIP_POS_NORMS_IN_SCRATCH);
    }
    else
    {
        pAlignNorms = new NiPoint4[m_usVertices];
        assert(pAlignNorms);
    }
    
    memset(pAlignNorms, 0, sizeof(NiPoint4) * m_usVertices);

    for (i = 0; i < m_usStrips; i++)
    {
        unsigned long ulClobber0, ulClobber1, ulClobber2;
        unsigned long ulClobber3, ulClobber4, ulClobber5;
        unsigned int uiStripLen = m_pusStripLengths[i];

        asm __volatile__("
            # vert 0
            LHU         %3,    0(%6)               # %3   = ui0
            SLL         %5,   %3,     4            # %5  = ui0 * 16
            ADDU        %0,   %8,    %5            # %0  = &pNorm[ui0]
            LQC2        vf4,   0(%0)               # VF4  = pNorm[ui0]
            SLL         %4,    %3,    3            # %4   = ui0 * 8
            SLL         %3,    %3,    2            # %3   = ui0 * 4
            ADDU        %3,    %3,   %4            # %3   = ui0 * 12
            ADDU        %3,    %7,   %3            # %3   = &pVert[ui0]

            LDR         %5,   0x00(%3)             # %5  = 0,0,0,x
            LDL         %5,   0x07(%3)             # %5  = 0,0,y,x
            LWU         %4,   0x08(%3)             # %4   = 0,0,0,z
            PCPYLD      %5,   %4,    %5            # %5  = 0,z,y,x
            QMTC2       %5,   vf01                 # VF01 = pVert[0]

            # vert 1
            LHU         %3,    2(%6)               # %3  = ui1
            SLL         %5,    %3,   4             # %5 = ui1 * 16
            ADDU        %1,    %8,  %5             # %1 = &pNorm[ui1]
            LQC2        vf5,   0(%1)               # VF5 = pNorm[ui1]
            SLL         %4,    %3,   3             # %4  = ui1 * 8
            SLL         %3,    %3,   2             # %3  = ui1 * 4
            ADDU        %3,    %3,  %4             # %3  = ui1 * 12
            ADDU        %3,    %7,  %3             # %3  = &pVert[ui1]

            LDR         %5,   0x00(%3)             # %5  = 0,0,0,x
            LDL         %5,   0x07(%3)             # %5  = 0,0,y,x
            LWU         %4,   0x08(%3)             # %4   = 0,0,0,z
            PCPYLD      %5,   %4,   %5             # %5  = 0,z,y,x
            QMTC2       %5,   vf11                 # VF11 = pVert[ui1]

            VSUB.xyz   vf10, vf11, vf01           # vf10 = v0
            VSUBw.z    vf09, vf00, vf00w          # vf09.z = fNegate = -1.0f
            ADDIU      $13,    %6,  4             # $13 = &pStripLists[2]
            ADDIU      $12,    $0,  2             # $12 = loop counter
        1:
            # load vert m_pVertex[ui2]

            LHU         %3,   0($13)               # %3 = ui2
            ADDIU      $13,   $13,     2

            SLL         %5,    %3,     4           # %5  = ui2 * 16
            ADDU        %2,    %8,    %5           # %2  = &pNorm[ui2]
            LQC2        vf6,   0(%2)               # VF6 = pNorm[ui2]
            SLL         %4,    %3,     3           # %4  = ui2 * 8
            SLL         %3,    %3,     2           # %3  = ui2 * 4
            ADDU        %3,    %3,    %4           # %3  = ui2 * 12
            ADDU        %3,    %7,    %3           # %3  = &pVert[ui2]

            LDR         %5,    0x00(%3)            # %5  = 0,0,0,x
            LDL         %5,    0x07(%3)            # %5  = 0,0,y,x
            LWU         %4,    0x08(%3)            # %4  = 0,0,0,z
            PCPYLD      %5,    %4,    %5           # %5  = 0,z,y,x
            QMTC2       %5,    vf12                # VF12 = pVert[ui2]

            VSUB.xyz vf13, vf12, vf11          # vf13 = v1 (m_pVertex[ui2] - p)

            VOPMULA.xyz ACC, vf10, vf13
            VOPMSUB.xyz vf14, vf13, vf10            # vf14 = normal

            # unitize
            VMUL.xyz    vf07,   vf14,    vf14       
            VADDy.x     vf07,   vf07,    vf07       
            VADDz.x     vf07,   vf07,    vf07       
            VRSQRT      Q,      vf00w,   vf07x      # Q    = 1 / sqrt(VF07.x)
            VWAITQ                                  # Wait for op to complete
            VMULQ.xyz   vf14,    vf14,    Q         #

            VMOVE.xyz vf11, vf12            # p = m_pVertex[ui2]
            VMULz.xyz vf10, vf13, vf09z     # v0 = fNegate * v1
            VSUB.z vf09, vf00, vf09         # fNegate = -fNegate

            VADD.xyz vf03, vf04, vf14       # vf03 = normal[ui0] + normal
            VADD.xyz vf04, vf05, vf14       # vf04 = normal[ui1] + normal
            VADD.xyz vf05, vf06, vf14       # vf05 = normal[ui2] + normal

            SQC2 vf03, 0(%0)                # store normal[ui0]
            ADDU %0, %1, $0                 # ui0 = ui1
            ADDU %1, %2, $0                 # ui1 = ui2
            ADDIU $12, $12, 1               # increment loop counter
            BNE $12, %9, 1b

            SQC2 vf04, 0(%0)                # store last two normals
            SQC2 vf05, 0(%1)
        ": "=&r" (ulClobber0), "=&r" (ulClobber1), "=&r" (ulClobber2),
           "=&r" (ulClobber3), "=&r" (ulClobber4), "=&r" (ulClobber5)
         : "r" (pStripLists),
           "r" (m_pkVertex),
           "r" (pAlignNorms),
           "r" (uiStripLen)
         : "$12", "$13"
        );

        pStripLists += uiStripLen;
    }

    NiPoint4::UnitizeVectors(pAlignNorms, m_usVertices, m_pkNormal);

    if (m_usVertices >= TRISTRIP_NUM_NORMS_IN_SCRATCH)
    {
        delete[] pAlignNorms;
    }
#endif
    MarkAsChanged(NORMAL_MASK);
}
//---------------------------------------------------------------------------

#endif // !defined(_WIN32)