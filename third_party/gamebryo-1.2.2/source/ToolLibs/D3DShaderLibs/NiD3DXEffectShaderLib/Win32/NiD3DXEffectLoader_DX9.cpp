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

#include "NiD3DXEffectLoader.h"

#include <D3D9.h>

#include <NiNewUndef.h>
#include <D3DX9.h>
#include <NiNewRedef.h>

#if defined(_DEBUG)
    // In February 2005 SDK update, D3DX9dt.lib no longer exists
    #if D3DX_SDK_VERSION >= 24
        #pragma comment(lib, "D3DX9d.lib")
    #else //#if D3DX_SDK_VERSION >= 24
        #pragma comment(lib, "D3DX9dt.lib")
    #endif //#if D3DX_SDK_VERSION >= 24
#else //#if defined(_DEBUG)
    #pragma comment(lib, "D3DX9.lib")
#endif //#if defined(_DEBUG)

#if defined(_USRDLL)
// DLL build
#pragma comment(lib, "dxguid.lib")
#pragma comment(lib, "user32.lib")
#pragma comment(lib, "gdi32.lib")
#pragma comment(lib, "advapi32.lib")
#endif

//---------------------------------------------------------------------------
void* NiD3DXEffectLoader::CreateEffectFromFile_DX9(void* pvD3DDevice, 
    const char* pcShaderPath, unsigned int uiCreationFlags, char*& pcError)
{
    assert (pvD3DDevice);

    LPDIRECT3DDEVICE9 pkD3DDevice = (LPDIRECT3DDEVICE9)pvD3DDevice;

    LPD3DXEFFECT pkEffect;
    LPD3DXBUFFER pkErrors;

    // Create the effect from the file
    HRESULT eResult = ::D3DXCreateEffectFromFile(pkD3DDevice, pcShaderPath, 
        NULL, NULL, uiCreationFlags, NULL, &pkEffect, &pkErrors);

    if (FAILED(eResult))
    {
        if (pkErrors)
        {
            LPVOID pvBuff = pkErrors->GetBufferPointer();
            if (pvBuff)
            {
                pcError = new char[pkErrors->GetBufferSize()];
                assert (pcError);
                strcpy(pcError, (const char*)pvBuff);
            }
            pkErrors->Release();
        }
        else
        {
            NiOutputDebugString("No Error Reported\n");
        }
        return NULL;
    }

    if (pkErrors)
        pkErrors->Release();

    return pkEffect;
}
//---------------------------------------------------------------------------
void* NiD3DXEffectLoader::CreateEffectCompilerFromFile_DX9(
    const char* pcShaderPath, unsigned int uiCreationFlags, char*& pcError)
{
    LPD3DXEFFECTCOMPILER pkEffectCompiler;
    LPD3DXBUFFER pkErrors;

    // Create the effect compiler from the file
    HRESULT eResult = ::D3DXCreateEffectCompilerFromFile(pcShaderPath, NULL, NULL,
        uiCreationFlags, &pkEffectCompiler, &pkErrors);

    if (FAILED(eResult))
    {
        if (pkErrors)
        {
            LPVOID pvBuff = pkErrors->GetBufferPointer();
            if (pvBuff)
            {
                pcError = new char[pkErrors->GetBufferSize()];
                assert (pcError);
                strcpy(pcError, (const char*)pvBuff);
            }
            pkErrors->Release();
        }
        else
        {
            NiOutputDebugString("No Error Reported\n");
        }
        return NULL;
    }

    if (pkErrors)
        pkErrors->Release();

    return pkEffectCompiler;
}
//---------------------------------------------------------------------------
void* NiD3DXEffectLoader::CreateEffectFromCode_DX9(void* pvD3DDevice, 
    void* pvCode, unsigned int uiCodeSize, unsigned int uiCreationFlags, 
    char*& pcError)
{
    assert (pvD3DDevice);

    LPDIRECT3DDEVICE9 pkD3DDevice = (LPDIRECT3DDEVICE9)pvD3DDevice;

    LPD3DXEFFECT pkEffect;
    LPD3DXBUFFER pkErrors;

    // Create the effect from the code
    HRESULT eResult = ::D3DXCreateEffect(pkD3DDevice, pvCode, uiCodeSize, 
        NULL, NULL, uiCreationFlags, NULL, &pkEffect, &pkErrors);

    if (FAILED(eResult))
    {
        if (pkErrors)
        {
            LPVOID pvBuff = pkErrors->GetBufferPointer();
            if (pvBuff)
            {
                pcError = new char[pkErrors->GetBufferSize()];
                assert (pcError);
                strcpy(pcError, (const char*)pvBuff);
            }
            pkErrors->Release();
        }
        else
        {
            NiOutputDebugString("No Error Reported\n");
        }
        return NULL;
    }

    if (pkErrors)
        pkErrors->Release();

    return pkEffect;
}
//---------------------------------------------------------------------------
void* NiD3DXEffectLoader::CreateEffectCompilerFromCode_DX9(void* pvCode, 
    unsigned int uiCodeSize, unsigned int uiCreationFlags, char*& pcError)
{
    LPD3DXEFFECTCOMPILER pkEffectCompiler;
    LPD3DXBUFFER pkErrors;

    // Create the effect compiler from the code
    HRESULT eResult = ::D3DXCreateEffectCompiler((LPCSTR)pvCode, uiCodeSize, NULL, 
        NULL, uiCreationFlags, &pkEffectCompiler, &pkErrors);

    if (FAILED(eResult))
    {
        if (pkErrors)
        {
            LPVOID pvBuff = pkErrors->GetBufferPointer();
            if (pvBuff)
            {
                pcError = new char[pkErrors->GetBufferSize()];
                assert (pcError);
                strcpy(pcError, (const char*)pvBuff);
            }
            pkErrors->Release();
        }
        else
        {
            NiOutputDebugString("No Error Reported\n");
        }
        return NULL;
    }

    if (pkErrors)
        pkErrors->Release();

    return pkEffectCompiler;
}
//---------------------------------------------------------------------------
