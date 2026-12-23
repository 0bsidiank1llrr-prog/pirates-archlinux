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

#include "NiD3DXEffectCreation.h"

#include "NiD3DXEffectLoader.h"

//---------------------------------------------------------------------------
void* NiD3DXEffectCreation::CreateEffectFromFile(void* pvD3DDevice, 
    const char* pcShaderPath, unsigned int uiCreationFlags, char*& pcError)
{
#if defined(_DX8) || defined(_DX9)

#if defined(_DX9)
    if (pvD3DDevice)
    {
        return NiD3DXEffectLoader::CreateEffectFromFile_DX9(pvD3DDevice, 
            pcShaderPath, uiCreationFlags, pcError);
    }
#endif //#if defined(_DX9)
    // Under DX8 or when no device exists, parse using DX9 ID3DXEffectCompiler

    return NiD3DXEffectLoader::CreateEffectCompilerFromFile_DX9(pcShaderPath, 
        uiCreationFlags, pcError);
#endif //#if defined(_DX8) || defined(_DX9)
}
//---------------------------------------------------------------------------
void* NiD3DXEffectCreation::CreateEffectFromCode(void* pvD3DDevice, 
    void* pvCode, unsigned int uiCodeSize, unsigned int uiCreationFlags, 
    char*& pcError)
{
#if defined(_DX8) || defined(_DX9)

#if defined(_DX9)
    if (pvD3DDevice)
    {
        return NiD3DXEffectLoader::CreateEffectFromCode_DX9(pvD3DDevice, 
            pvCode, uiCodeSize, uiCreationFlags, pcError);
    }
#endif //#if defined(_DX9)

    // Under DX8 or when no device exists, parse using DX9 ID3DXEffectCompiler

    return NiD3DXEffectLoader::CreateEffectCompilerFromCode_DX9(pvCode, 
        uiCodeSize, uiCreationFlags, pcError);

#endif //#if defined(_DX8) || defined(_DX9)
}
//---------------------------------------------------------------------------
