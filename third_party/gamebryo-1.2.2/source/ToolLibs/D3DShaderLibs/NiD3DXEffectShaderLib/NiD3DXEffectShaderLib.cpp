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
//---------------------------------------------------------------------------
// Precompiled Header
#include "NiD3DXEffectShaderLibPCH.h"

#include "NiD3DXEffectShaderLib.h"
#include "NiD3DXEffectShaderLibrary.h"
#include "NiD3DXEffectLoader.h"
#include "NiD3DXEffectFactory.h"
#include "NiD3DXEffectShaderSDM.h"

#include <NiD3DShaderLibraryInterface.h>
#include <NiShaderAttributeDesc.h>
#include <NiShaderDesc.h>
#include <NiShaderLibraryDesc.h>

//---------------------------------------------------------------------------
#if defined(_USRDLL)
BOOL WINAPI DllMain(HINSTANCE hinstDLL, ULONG fdwReason, LPVOID lpvReserved)
{
    OutputDebugString("NiD3DXEffectShaderLib> DLLMain CALL - ");

    switch (fdwReason)
    {
    case DLL_PROCESS_ATTACH:
        {
            //  Initialize anything needed here
            //  If failed, return FALSE
            OutputDebugString("PROCESS ATTACH!\n");
            NiD3DXEffectShaderSDM::Init();

            NiD3DXEffectFactory::SetApplicationInstance(hinstDLL);
        }
        break;
    case DLL_THREAD_ATTACH:
        {
            OutputDebugString("THREAD ATTACH!\n");
        }
        break;
    case DLL_PROCESS_DETACH:
        {
            //  Shutdown anything needed here
            OutputDebugString("PROCESS DETACH!\n");
            NiD3DXEffectShaderSDM::Shutdown();
            NiStaticDataManager::RemoveLibrary(NiD3DXEffectShaderSDM::Init, 
                NiD3DXEffectShaderSDM::Shutdown);
        }
        break;
    case DLL_THREAD_DETACH:
        {
            OutputDebugString("THREAD DETACH!\n");
        }
        break;
    }

    return (TRUE);
}
//---------------------------------------------------------------------------
NID3DXEFFECTSHADER_ENTRY bool LoadShaderLibrary(NiRenderer* pkRenderer, 
    int iDirectoryCount, char* apcDirectories[], bool bRecurseSubFolders, 
    NiShaderLibrary** ppkLibrary)
{
    NiD3DXEffectShaderLibrary* pkLibrary = NiD3DXEffectShaderLibrary::Create(
        (NiD3DRenderer*)pkRenderer, iDirectoryCount, apcDirectories, 
        bRecurseSubFolders);

    *ppkLibrary = pkLibrary;
    return (pkLibrary != NULL);
}
//---------------------------------------------------------------------------
NID3DXEFFECTSHADER_ENTRY unsigned int GetCompilerVersion(void)
{
    return (_MSC_VER);
}
#endif  //#if defined(_USRDLL)
//---------------------------------------------------------------------------
#if defined(_LIB)
bool NiD3DXEffectShaderLib_LoadShaderLibrary(NiRenderer* pkRenderer, 
    int iDirectoryCount, char* apcDirectories[], bool bRecurseSubFolders, 
    NiShaderLibrary** ppkLibrary)
{
    NiD3DXEffectShaderLibrary* pkLibrary = NiD3DXEffectShaderLibrary::Create(
        (NiD3DRenderer*)pkRenderer, iDirectoryCount, apcDirectories, 
        bRecurseSubFolders);

    *ppkLibrary = pkLibrary;
    return (pkLibrary != NULL);
}
#endif  //#if defined(_LIB)
//---------------------------------------------------------------------------
unsigned int NiD3DXEffectShaderLib_GetD3DXEffectCreationFlags()
{
    return NiD3DXEffectFactory::GetD3DXEffectCreationFlags();
}
//---------------------------------------------------------------------------
void NiD3DXEffectShaderLib_SetD3DXEffectCreationFlags(unsigned int uiFlags)
{
    NiD3DXEffectFactory::SetD3DXEffectCreationFlags(uiFlags);
}
//---------------------------------------------------------------------------
void NiD3DXEffectShaderLib_SetApplicationInstance(HINSTANCE hInstance)
{
    NiD3DXEffectFactory::SetApplicationInstance(hInstance);
}
//---------------------------------------------------------------------------
