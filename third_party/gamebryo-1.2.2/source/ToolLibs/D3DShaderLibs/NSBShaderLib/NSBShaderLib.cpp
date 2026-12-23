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
#include "NSBShaderLibPCH.h"

#include "NSBShaderLib.h"
#include "NSBShaderLibrary.h"
#include "NSBLoader.h"
#include "NSBShaderLibLibType.h"
#include "NSBShaderLibSDM.h"
#include "NSBUtility.h"

#include <NiD3DShaderLibraryInterface.h>
#include <NiShaderAttributeDesc.h>
#include <NiShaderDesc.h>
#include <NiShaderLibraryDesc.h>

//---------------------------------------------------------------------------

static NSBShaderLibSDM NSBShaderLibSDMObject;

//---------------------------------------------------------------------------
#if defined(_USRDLL)
BOOL WINAPI DllMain(HINSTANCE hinstDLL, ULONG fdwReason, LPVOID lpvReserved)
{
    OutputDebugString("NSBShaderLib> DLLMain CALL - ");

    switch (fdwReason)
    {
    case DLL_PROCESS_ATTACH:
        {
            //  Initialize anything needed here
            //  If failed, return FALSE
            OutputDebugString("PROCESS ATTACH!\n");
            NSBShaderLibSDM::Init();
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
            NSBShaderLibSDM::Shutdown();
            NiStaticDataManager::RemoveLibrary(NSBShaderLibSDM::Init, 
                NSBShaderLibSDM::Shutdown);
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
NSBSHADERLIB_ENTRY bool LoadShaderLibrary(NiRenderer* pkRenderer, 
    int iDirectoryCount, char* pszDirectories[], bool bRecurseSubFolders, 
    NiShaderLibrary** ppkLibrary)
{
    NSBUtility::SetRenderer((NiD3DRenderer*)pkRenderer);
    NSBShaderLibrary* pkLibrary = NSBShaderLibrary::Create(iDirectoryCount, 
        pszDirectories, bRecurseSubFolders);
    if (pkLibrary)
        pkLibrary->SetRenderer((NiD3DRenderer*)pkRenderer);
    
    *ppkLibrary = pkLibrary;
    return (*ppkLibrary != NULL);
}
//---------------------------------------------------------------------------
NSBSHADERLIB_ENTRY unsigned int GetCompilerVersion(void)
{
    return (_MSC_VER);
}
//---------------------------------------------------------------------------
#endif  //#if defined(_USRDLL)
//---------------------------------------------------------------------------
#if defined(_LIB)
//---------------------------------------------------------------------------
bool NSBShaderLib_LoadShaderLibrary(NiRenderer* pkRenderer, 
    int iDirectoryCount, char* pszDirectories[], 
    bool bRecurseSubFolders, NiShaderLibrary** ppkLibrary)
{
    NSBUtility::SetRenderer((NiD3DRenderer*)pkRenderer);
    NSBShaderLibrary* pkLibrary = NSBShaderLibrary::Create(iDirectoryCount, 
        pszDirectories, bRecurseSubFolders);
    if (pkLibrary)
        pkLibrary->SetRenderer((NiD3DRenderer*)pkRenderer);

    *ppkLibrary = pkLibrary;
    return (*ppkLibrary != NULL);
}
//---------------------------------------------------------------------------
#endif
//---------------------------------------------------------------------------
