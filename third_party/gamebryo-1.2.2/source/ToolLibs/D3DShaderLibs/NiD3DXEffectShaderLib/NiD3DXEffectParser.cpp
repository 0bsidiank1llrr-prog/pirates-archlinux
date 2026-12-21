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
#include "NiD3DXEffectShaderLibPCH.h"

#include "NiD3DXEffectParser.h"
#include "NiD3DXEffectParameterDesc.h"

#include <NiD3DSCM_Vertex.h>

unsigned int NiD3DXEffectParser::ms_uiShaderMapIndex = 0;

//---------------------------------------------------------------------------
void NiD3DXEffectParser::ResetShaderMaps()
{
    ms_uiShaderMapIndex = 0;
}
//---------------------------------------------------------------------------
NiD3DXEffectParameterDesc* NiD3DXEffectParser::QueryPredefined(
    const char* pcSemantic, bool bColumnMatrix, unsigned int uiArrayElements)
{
    assert (pcSemantic != NULL);

    // First check the unmodified version
    unsigned int uiMapping = 0;
    unsigned int uiNumRegisters = 0;
    bool bSuccess = NiD3DSCM_Vertex::LookUpPredefinedMapping(pcSemantic, 
        uiMapping, uiNumRegisters);

    if (!bSuccess)
    {
        // Create new copy of semantic name for mangling
        unsigned int uiLen = strlen(pcSemantic);
        char* pcLowerSemantic = new char[uiLen + 1];
        unsigned int i = 0;
        for (; i < uiLen; i++)
            pcLowerSemantic[i] = (char)tolower(pcSemantic[i]);
        char* pcLastChar = pcLowerSemantic + i;
        *pcLastChar = '\0';

        // Attempt to support a number of variations:
        //   - 3ds Max semantics:
        //     [XXX]
        //     [XXX]I   (inverse)
        //     [XXX]IT  (inverse transpose)
        //       where XXX = WORLD, VIEW, PROJECTION, WORLDVIEW, or WORLDVIEWPROJ
        //   - DirectX Standard Semantics:
        //     [XXX]
        //     [XXX]Inverse             (inverse)
        //     [XXX]InverseTranspose    (inverse transpose)
        //       where XXX = World, View, Projection, WorldView, 
        //         WorldViewProjection, ViewProjection, Joint, JointWorld,
        //         JointWorldView, or JointWorldViewProjection
        bool bInverse = false;
        bool bTranspose = false;

        // Check for a Transpose matrix
        //   - [  ]IT (inverse as well!)    (3ds Max)
        //   - [  ]Transpose                (NDL, DirectX)

        if (uiLen > 2 && strncmp(pcLastChar - 2, "it", 2) == 0)
        {
            bInverse = true;
            bTranspose = true;
            uiLen -= 2;
            pcLastChar -= 2;
            *pcLastChar = '\0';
        }
        else if (uiLen > 5 && strncmp(pcLastChar - 5, "trans", 5) == 0)
        {
            bTranspose = true;
            uiLen -= 5;
            pcLastChar -= 5;
            *pcLastChar = '\0';
        }
        else if (uiLen > 9 && strncmp(pcLastChar - 9, "transpose", 9) == 0)
        {
            bTranspose = true;
            uiLen -= 9;
            pcLastChar -= 9;
            *pcLastChar = '\0';
        }

        // Check for an Inverse matrix
        //   - Inv[]                (NDL)
        //   - []I                  (3ds Max)
        //   - []Inverse            (DirectX)
        if (uiLen > 3 && strncmp(pcLowerSemantic, "inv", 3) == 0)
        {
            bInverse = true;
            for (i = 0; i < uiLen - 3; i++)
                pcLowerSemantic[i] = pcLowerSemantic[i + 3];
            uiLen -= 3;
            pcLastChar -= 3;
            *pcLastChar = '\0';
        }
        else if (uiLen > 1 && strncmp(pcLastChar - 1, "i", 1) == 0)
        {
            bInverse = true;
            uiLen -= 1;
            pcLastChar -= 1;
            *pcLastChar = '\0';
        }
        else if (uiLen > 7 && strncmp(pcLastChar - 7, "inverse", 7) == 0)
        {
            bInverse = true;
            uiLen -= 7;
            pcLastChar -= 7;
            *pcLastChar = '\0';
        }

        // Check for column matrix to transpose if necessary
        if (bColumnMatrix)
            bTranspose = !bTranspose;

        // Assemble components into new semantic;
        unsigned int uiNewLen = uiLen + 1 +
            (bInverse ? 3 : 0) + (bTranspose ? 9 : 0);
        char* pcNewSemantic = new char[uiNewLen];
        sprintf(pcNewSemantic, "%s%s%s",
            (bInverse ? "Inv" : ""),
            pcLowerSemantic,
            (bTranspose ? "Transpose" : ""));
        delete[] pcLowerSemantic;

        bSuccess = NiD3DSCM_Vertex::LookUpPredefinedMapping(pcNewSemantic, 
            uiMapping, uiNumRegisters);

        delete[] pcNewSemantic;
    }

    if (bSuccess)
    {
        // Semantic corresponds to a Gamebryo constant map value

        NiD3DXEffectParameterPredefinedDesc* pkDesc = 
            NiD3DXEffectParameterDesc::GetPredefinedDesc();
        pkDesc->m_pcPredefined = pcSemantic;
        pkDesc->m_uiMapping = uiMapping;
        // Handle bone matrices
        if (uiMapping >= NiD3DSCM_Vertex::SCMV_DEF_BONE_MATRIX_3 &&
            uiMapping <= NiD3DSCM_Vertex::SCMV_DEF_SKINBONE_MATRIX_4)
        {
            pkDesc->m_uiArrayCount = uiArrayElements;
        }
        else
        {
            pkDesc->m_uiArrayCount = 1;
        }

        return pkDesc;
    }

    return NULL;
}
//---------------------------------------------------------------------------
