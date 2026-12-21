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

#include "NiAVObject.h"
#include "NiNode.h"

#if !defined(_WIN32)

//---------------------------------------------------------------------------
void NiAVObject::UpdateWorldData()
{
    if (m_pkParent)
    {
        // NOTE: Depends on following member order of NiAVObject:
        //  NiTransform m_kLocal;            0x00, 0x10, 0x20, 0x30
        //  NiTransform m_kWorld;            0x40, 0x50, 0x60, 0x70

        asm __volatile__("
            # Load the parent world translate and the local translate,
            # which also loads the scales in the w component.
            LQC2 vf11, 0x30(%0)          # VF11 = pntTrn,Scale
            LQC2 vf12, 0x30(%1)          # VF12 = locTrn,Scale

            # Load the parent world rotate
            LQC2 vf1, 0x00(%0)           # VF1 = pntRot col0
            LQC2 vf2, 0x10(%0)           # VF2 = pntRot col1
            LQC2 vf3, 0x20(%0)           # VF3 = pntRot col2

            # m_world.m_fScale = m_pParent->m_world.m_fScale * m_local.m_fScale
            VMUL.w vf13, vf11, vf12      # VF13.w = world scale

            # Load local rotate
            LQC2 vf4, 0x00(%1)           # VF4 = locRot col0
            LQC2 vf5, 0x10(%1)           # VF5 = locRot col1
            LQC2 vf6, 0x20(%1)           # VF6 = locRot col2

            # m_world.m_Translate = m_pParent->m_world.m_Translate + 
            #     m_pParent->m_world.m_fScale * (m_pParent->m_world.m_Rotate *
            #     m_local.m_Translate);

            # VF14 = m_pParent->m_world.m_Rotate * m_local.m_Translate
            VMULAx.xyz  ACC,  vf1, vf12
            VMADDAy.xyz ACC,  vf2, vf12
            VMADDz.xyz  vf14, vf3, vf12

            # m_world.m_Rotate = m_pParent->m_world.m_Rotate * m_local.m_Rotate
            VMULAx.xyzw  ACC, vf1, vf4
            VMADDAy.xyzw ACC, vf2, vf4
            VMADDz.xyzw  vf7, vf3, vf4   # VF7 = worldrot col0

            # VF14 = m_pParent->m_world.m_fScale * 
            #     (m_pParent->m_world.m_Rotate * m_local.m_Translate)
            VMULw.xyz vf14, vf14, vf11   # VF14 *= m_world.m_fScale

            VMULAx.xyzw  ACC, vf1, vf5
            VMADDAy.xyzw ACC, vf2, vf5
            VMADDz.xyzw  vf8, vf3, vf5   # VF8 = worldrot col1

            VADD.xyz vf13, vf14, vf11    # VF13  = worldTrans/Scale

            VMULAx.xyzw  ACC, vf1, vf6
            VMADDAy.xyzw ACC, vf2, vf6
            VMADDz.xyzw  vf9, vf3, vf6   # VF9 = worldrot col2

            SQC2 vf13, 0x70(%1)          # store world trans/scale

            # Store m_world.m_Rotate
            SQC2 vf7, 0x40(%1)
            SQC2 vf8, 0x50(%1)
            SQC2 vf9, 0x60(%1)
        ":
         : "r" (&(m_pkParent->m_kWorld)), "r" (&m_kLocal)
        );
    }
    else
    {
        m_kWorld = m_kLocal;
    }

    if (m_spCollisionObject != NULL)
    {
        m_spCollisionObject->UpdateWorldData();
    }
}

#endif // !defined(_WIN32)
