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

#include "NiSkinInstance.h"
#include "NiMatrix4_PS2.h"
#include "NiRenderer.h"
#include <eekernel.h>

#if !defined(_WIN32)

//---------------------------------------------------------------------------
NiSkinInstance::~NiSkinInstance()
{
    // Deletion of m_pkBoneMatrices is handled by 
    // NiPS2Renderer::RemoveSkinInstance:
    NiRenderer::RemoveSkinInstance(this);
    delete[] m_ppkBones;
}
//---------------------------------------------------------------------------
void NiSkinInstance::SetSkinPartition(NiSkinPartition* pkSkinPartition)
{
    assert(m_spSkinData);

    m_spSkinData->SetSkinPartition(pkSkinPartition);
}

//---------------------------------------------------------------------------
void NiSkinInstance::InitializeBones()
{
    // Allocate transforms
    assert(m_pkBoneMatrices == NULL);
    unsigned int uiBones = m_spSkinData->GetBoneCount();
    // Allocate enough space to store two tranforms for each bone (for
    // alternate frames).
    assert(sizeof(NiMatrix4) == 64);
    m_pkBoneMatrices = (NiMatrix4*) NiPS2Allocator::GetAllocator()->MemAlign(
        64, 2 * 64 * uiBones);
    FlushCache(WRITEBACK_DCACHE);
}

//---------------------------------------------------------------------------
static void CalculateWorldToSkin(const NiTransform& kRootParentToWorld,
    const NiTransform& kRootParentToSkin)
{
    // Calculcate world to skin matrix and leave it in vf21-24.

    NiTransform kWorldToSkin, kWorldToRootParent;
    kRootParentToWorld.Invert(kWorldToRootParent);
    kWorldToSkin = kRootParentToSkin * kWorldToRootParent;

    asm __volatile__("
        LQC2 vf24, 0x30(%0)
        LQC2 vf21, 0x00(%0)
        LQC2 vf22, 0x10(%0)
        LQC2 vf23, 0x20(%0)
        VMULw.xyz vf21, vf21, vf24
        VMULw.xyz vf22, vf22, vf24
        VMULw.xyz vf23, vf23, vf24
        # vf21-24 = kWorldToSkin
        ": 
         : "r" (&kWorldToSkin)
    );
}

//---------------------------------------------------------------------------
static void CalculateTransform(const NiTransform& kBoneToWorld, 
    const NiTransform& kSkinToBone)
{
    // This function assumes that the kWorldToSkin transform is already 
    // loaded into VU0 registers vf21-24.
    // It computes the kWorldToSkin * kBoneToWorld * kSkinToBone and leaves
    // it in VU0 registers vf01-04.

    asm __volatile__("
        LQC2 vf12, 0x30(%0)
        LQC2 vf09, 0x00(%0)
        LQC2 vf10, 0x10(%0)
        LQC2 vf11, 0x20(%0)
        VMULw.xyz vf09, vf09, vf12
        VMULw.xyz vf10, vf10, vf12
        VMULw.xyz vf11, vf11, vf12
        
        # vf09-12 = kBoneToWorld
        
        LQC2 vf16, 0x30(%1)
        LQC2 vf13, 0x00(%1)
        LQC2 vf14, 0x10(%1)
        LQC2 vf15, 0x20(%1)
        VMULw.xyz vf13, vf13, vf16
        VMULw.xyz vf14, vf14, vf16
        VMULw.xyz vf15, vf15, vf16
        
        # vf13-16 = kSkinToBone
        
        VMULAx.xyzw ACC, vf21, vf09
        VMADDAy.xyzw ACC, vf22, vf09
        VMADDz.xyzw vf17, vf23, vf09
        
        VMULAx.xyzw ACC, vf21, vf10
        VMADDAy.xyzw ACC, vf22, vf10
        VMADDz.xyzw vf18, vf23, vf10
        
        VMULAx.xyzw ACC, vf21, vf11
        VMADDAy.xyzw ACC, vf22, vf11
        VMADDz.xyzw vf19, vf23, vf11
        
        VMULAw.xyzw ACC, vf24, vf00
        VMADDAx.xyzw ACC, vf21, vf12
        VMADDAy.xyzw ACC, vf22, vf12
        VMADDz.xyzw vf20, vf23, vf12
        
        # vf17-20 = kWorldToSkin * kBoneToWorld
        
        VMULAx.xyzw ACC, vf17, vf13
        VMADDAy.xyzw ACC, vf18, vf13
        VMADDz.xyzw vf01, vf19, vf13
        
        VMULAx.xyzw ACC, vf17, vf14
        VMADDAy.xyzw ACC, vf18, vf14
        VMADDz.xyzw vf02, vf19, vf14
        
        VMULAx.xyzw ACC, vf17, vf15
        VMADDAy.xyzw ACC, vf18, vf15
        VMADDz.xyzw vf03, vf19, vf15
        
        VMULAw.xyzw ACC, vf20, vf00
        VMADDAx.xyzw ACC, vf17, vf16
        VMADDAy.xyzw ACC, vf18, vf16
        VMADDz.xyzw vf04, vf19, vf16
        
        # vf01-04 = final transform 
        # (kWorldToSkin * kBoneToWorld * kSkinToBone)        
        ":
         : "r" (&kBoneToWorld),
           "r" (&kSkinToBone)
    );
}

//---------------------------------------------------------------------------
void NiSkinInstance::CalculateTransforms(bool bOddFrame)
{
    if (m_pkBoneMatrices == NULL)
    {
        InitializeBones();
    }

    CalculateWorldToSkin(m_pkRootParent->GetWorldTransform(),
        m_spSkinData->GetRootParentToSkin());

    const NiSkinData::BoneData* pkBoneData = m_spSkinData->GetBoneData();
    unsigned int uiBones = m_spSkinData->GetBoneCount();

    u_long128* puqData = (u_long128*) (0x20000000 | (unsigned int) 
        (&m_pkBoneMatrices[uiBones * bOddFrame]));

    for (unsigned int i = 0; i < uiBones; i++)
    {
        CalculateTransform(m_ppkBones[i]->GetWorldTransform(),
            pkBoneData[i].m_kSkinToBone);

        asm __volatile__("
            SQC2 vf01, 0x00(%0)
            SQC2 vf02, 0x10(%0)
            SQC2 vf03, 0x20(%0)
            SQC2 vf04, 0x30(%0)
            ": 
             : "r" (puqData)
        );

        puqData += 4;
    }
}

//---------------------------------------------------------------------------
void NiSkinInstance::Deform(const NiPoint3* pkSrcVertex,
    const NiPoint3* pkSrcNormal, unsigned int uiVertices,
    NiPoint3* pkDstVertex, NiPoint3* pkDstNormal, NiPoint3* pkDstBinormal,
    NiPoint3* pkDstTangent, unsigned int uiStride) const
{
    assert(uiStride == sizeof(NiPoint3));
    assert(pkDstBinormal == NULL);
    assert(pkDstTangent == NULL);

    CalculateWorldToSkin(m_pkRootParent->GetWorldTransform(),
        m_spSkinData->GetRootParentToSkin());

    const NiSkinData::BoneData* pkBoneData = m_spSkinData->GetBoneData();
    unsigned int uiBones = m_spSkinData->GetBoneCount();

    if (pkSrcNormal == NULL || pkDstNormal == NULL)
    {
        memset(pkDstVertex, 0, sizeof(pkDstVertex[0]) * uiVertices);
        
        for (unsigned int i = 0; i < uiBones; i++)
        {
            unsigned int uiBoneVerts = pkBoneData[i].m_usVerts;

            CalculateTransform(m_ppkBones[i]->GetWorldTransform(),
                pkBoneData[i].m_kSkinToBone);
            
            const NiSkinData::BoneVertData* pkBoneVertData =
                pkBoneData[i].m_pkBoneVertData;

            unsigned long ulTmp0, ulTmp2, ulTmp3;
            u_long128 uqTmp1;

            asm __volatile__("
              1:
                LHU %1, 0(%5)           # vert index
                LWU %0, 4(%5)           # weight
                QMTC2 %0, vf5           # vf5.x = weight
                SLL %0, %1, 3           # 8 * ulVert
                SLL %1, %1, 2           # 4 * ulVert
                ADD %3, %0, %1          # 12 * ulVert
                ADD %2, %3, %6          # &srcvertex  

                LWU %1, 8(%2)
                LDR %0, 0(%2)
                LDL %0, 7(%2)
                PCPYLD %1, %1, %0
                QMTC2 %1, vf6           # vf6.xyz = srcvertex

                VMULAw.xyz ACC, vf4, vf0
                VMADDAx.xyz ACC, vf1, vf6
                VMADDAy.xyz ACC, vf2, vf6
                VMADDz.xyz vf7, vf3, vf6

                ADD %2, %3, %7          # &dstvertex
                LWU %1, 8(%2)

                VMULx.xyz vf8, vf7, vf5

                LDR %0, 0(%2)
                LDL %0, 7(%2)
                PCPYLD %1, %1, %0
                QMTC2 %1, vf9           # vf9.xyz = dstvertex

                VADD.xyz vf10, vf9, vf8 # dstvertex += transformed srcvertex
                QMFC2 %1, vf10
                SW %1, 0(%2)
                PROT3W %1, %1
                SW %1, 4(%2)
                PROT3W %1, %1
                SW %1, 8(%2)

                SUB %4, %4, 1           # boneverts--
                ADD %5, %5, 8           # bonevertdata++
                BNE %4, $0, 1b
            ": "=&r" (ulTmp0),       // 0 
               "=&r" (uqTmp1),       // 1
               "=&r" (ulTmp2),       // 2
               "=&r" (ulTmp3)        // 3
             : "r" (uiBoneVerts),    // 4
               "r" (pkBoneVertData), // 5
               "r" (pkSrcVertex),    // 6
               "r" (pkDstVertex)     // 7
            );
        }
    }
    else
    {
        enum
        {
            SPR_QUADS = 1024
        };

        NiPoint4* pkAlignNormal;

        if (uiVertices > SPR_QUADS)
        {
            pkAlignNormal = new NiPoint4[uiVertices];
        }
        else
        {
            pkAlignNormal = (NiPoint4*) 0x70000000;
        }

        memset(pkDstVertex, 0, sizeof(pkDstVertex[0]) * uiVertices);
        memset(pkAlignNormal, 0, sizeof(pkAlignNormal[0]) * uiVertices);
        
        for (unsigned int i = 0; i < uiBones; i++)
        {
            unsigned int uiBoneVerts = pkBoneData[i].m_usVerts;

            CalculateTransform(m_ppkBones[i]->GetWorldTransform(),
                pkBoneData[i].m_kSkinToBone);
            
            const NiSkinData::BoneVertData* pkBoneVertData =
                pkBoneData[i].m_pkBoneVertData;

            unsigned long ulTmp0, ulTmp2, ulTmp3;
            u_long128 uqTmp1;

            asm __volatile__("
              1:
                LHU %1, 0(%5)               # usVert
                LWU %0, 4(%5)               # weight
                QMTC2 %0, vf5               # vf5.x = weight
                SLL $8, %1, 4               # 16 * usVert
                SLL %0, %1, 3               # 8 * usVert
                SLL %1, %1, 2               # 4 * usVert
                ADD %3, %0, %1              # 12 * usVert

                ADD %2, %3, %6              # &srcvertex  
                LWU %1, 8(%2)
                ADD $11, %3, %8             # &srcnormal

                LDR %0, 0(%2)
                LDL %0, 7(%2)
                PCPYLD %1, %1, %0
                QMTC2 %1, vf6               # vf6.xyz = srcvertex
                LWU $10, 8($11)

                LDR $9, 0($11)
                LDL $9, 7($11)

                VMULAw.xyz ACC, vf04, vf00
                VMADDAx.xyz ACC, vf01, vf06
                VMADDAy.xyz ACC, vf02, vf06
                VMADDz.xyz vf07, vf03, vf06 # vf7 = xformed vertex

                PCPYLD $10, $10, $9
                QMTC2 $10, vf16             # vf16.xyz = srcnormal
                ADD %2, %3, %7              # &dstvertex
                LWU %1, 8(%2)

                VMULx.xyz vf8, vf7, vf5     # vf8 = weight * xformed vertex

                LDR %0, 0(%2)
                LDL %0, 7(%2)
                PCPYLD %1, %1, %0
                QMTC2 %1, vf9               # vf9.xyz = dstvertex

                VMULAx.xyz ACC, vf01, vf16
                VMADDAy.xyz ACC, vf02, vf16
                VMADDz.xyz vf17, vf03, vf16 # vf17 = xformed normal

                VADD.xyz vf10, vf9, vf8     # dstvert += weighted xformed vert
                QMFC2 %1, vf10

                ADD $11, $8, %9             # &dstnormal
                LQC2 vf19, 0($11)           # vf19.xyz = dstnormal
                VMULx.xyz vf18, vf17, vf5   # vf18 = weight * xformed normal

                SW %1, 0(%2)
                PROT3W %1, %1
                SW %1, 4(%2)
                VADD.xyz vf20, vf19, vf18   # dstnorm += weighted xformed norm
                PROT3W %1, %1
                SW %1, 8(%2)

                SUB %4, %4, 1           # boneverts--
                ADD %5, %5, 8           # bonevertdata++
                SQC2 vf20, 0($11)
                BNE %4, $0, 1b
            ": "=&r" (ulTmp0),       // 0 
               "=&r" (uqTmp1),       // 1
               "=&r" (ulTmp2),       // 2
               "=&r" (ulTmp3)        // 3
             : "r" (uiBoneVerts),    // 4
               "r" (pkBoneVertData), // 5
               "r" (pkSrcVertex),    // 6
               "r" (pkDstVertex),    // 7
               "r" (pkSrcNormal),    // 8
               "r" (pkAlignNormal)   // 9
             : "$8", "$9", "$10", "$11"
            );
        }

        NiPoint4::UnitizeVectors(pkAlignNormal, uiVertices, pkDstNormal);
        if (uiVertices > SPR_QUADS)
        {
            delete[] pkAlignNormal;
        }
    }
}

#endif // !defined(_WIN32)