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

#include <NiSystem.h>
#include "NiProcessor.h"
#include "NiTransform.h"

#if !defined(_WIN32)

//---------------------------------------------------------------------------
void NiProcessorSpecificCode::TransformPoints (unsigned short uiVerts,
         const float* pModel, float* pWorld, const NiTransform* pXform)
{
    asm __volatile__("
        # Load the matrix - one time only
        LQC2            vf1,    0x00(%3)        # VF1  = Mat col0
        LQC2            vf2,    0x10(%3)        # VF2  = Mat col1
        LQC2            vf3,    0x20(%3)        # VF3  = Mat col2
        
        # Load the translate and scale factor
        LQC2            vf4,    0x30(%3)        # VF4  = Tx,Ty,Tz,Scale
        
        # Multiply the matrix by fScale
        VMULw.xyz       vf1,    vf1,    vf4
        VMULw.xyz       vf2,    vf2,    vf4
        VMULw.xyz       vf3,    vf3,    vf4
    _NiPSC_TxPtsVu0_Loop:
        
        # Load the model vector
        LDR             $13,    0x00(%1)
        LDL             $13,    0x07(%1)
        LWU             $14,    0x08(%1)        # R14 = 0,0,0,v.z
        PCPYLD          $15,    $14,    $13     # R15 = 0,z,y,x
        QMTC2           $15,    vf6             # VF8 = Src Vector
        
        # Multiply by scaled matrix
        VMULAx.xyz      ACC,    vf1,    vf6     # ACCd  =        VF1d * VF6x
        VMADDAy.xyz     ACC,    vf2,    vf6     # ACCd  = ACCd + VF2d * VF6y
        VMADDz.xyz      vf7,    vf3,    vf6     # VF7   = ACCd + VF3d * VF6z
        
        # Add the translation
        VADD.xyz        vf7,    vf7,    vf4
        
        # Store the result
        QMFC2           $13,    vf7             # Store result in R13
        SW              $13,    0x00(%2)        # Store result X
        PROT3W          $14,    $13             # Rotate y into lsw
        SW              $14,    0x04(%2)        # Store result y
        PROT3W          $13,    $14             # Rotate z into lsw
        SW              $13,    0x08(%2)        # Store result z
        
        # Handle the looping conditions
        ADDI            %1,     0x0C
        ADDI            %2,     0x0C
        ADDI            %0,     -1              # Decrement the counter
        BNE             $0,     %0,     _NiPSC_TxPtsVu0_Loop
    ":
     : "r" (uiVerts), "r" (pModel), "r" (pWorld), "r" (pXform)
     : "$12", "$13", "$14", "$15"
    );
}
//---------------------------------------------------------------------------
void NiProcessorSpecificCode::TransformVectors ( unsigned short uiVerts,
         const float* pModel, float* pWorld, NiMatrix3* pMatrix )
{
    asm __volatile__("
        
        # Load the matrix - one time only
        LQC2            vf1,    0x00(%3)        # VF1  = Mat col0
        LQC2            vf2,    0x10(%3)        # VF2  = Mat col1
        LQC2            vf3,    0x20(%3)        # VF3  = Mat col2        
        
    _NiPSC_TxVectsVu0_Loop:
        
        # Load the model vector
        LDR             $13,    0x00(%1)
        LDL             $13,    0x07(%1)
        LWU             $14,    0x08(%1)        # R14 = 0,0,0,v.z
        PCPYLD          $15,    $14,    $13     # R15 = 0,z,y,x
        QMTC2           $15,    vf6             # VF8 = Src Vector
        
        # Multiply by matrix
        VMULAx.xyzw     ACC,    vf1,    vf6     # ACCd  =        VF1d * VF6x
        VMADDAy.xyzw    ACC,    vf2,    vf6     # ACCd  = ACCd + VF2d * VF6y
        VMADDz.xyzw     vf7,    vf3,    vf6     # VF7   = ACCd + VF3d * VF6z
        
        # Store the result
        QMFC2           $13,    vf7             # Store result in R13
        SW              $13,    0x00(%2)        # Store result X
        PROT3W          $14,    $13             # Rotate y into lsw
        SW              $14,    0x04(%2)        # Store result y
        PROT3W          $13,    $14             # Rotate z into lsw
        SW              $13,    0x08(%2)        # Store result z
        
        # Handle the looping conditions
        ADDI            %1,     0x0C
        ADDI            %2,     0x0C
        ADDI            %0,     -1              # Decrement the counter
        BNE             $0,     %0,     _NiPSC_TxVectsVu0_Loop
    ":
     : "r" (uiVerts), "r" (pModel), "r" (pWorld), "r" (pMatrix) 
     : "$11", "$12", "$13", "$14", "$15"
    );
}
//---------------------------------------------------------------------------

#endif // !defined(_WIN32)