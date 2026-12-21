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
#include "NiSystemPCH.h"

#include "NiSystem.h"
#include "NiSystemSDM.h"

bool NiSystemSDM::ms_bInitialized = false;

#ifdef NISYSTEM_EXPORT
BOOL APIENTRY DllMain(HANDLE hModule, DWORD ulReason, LPVOID lpReserved)
{
    switch (ulReason)
    {
        case DLL_PROCESS_ATTACH:
            NiSystemSDM::Init();
            break;
        case DLL_PROCESS_DETACH:
            NiSystemSDM::Shutdown();
            break;
    }
    return TRUE;
}
#endif

//---------------------------------------------------------------------------
void NiSystemSDM::Init()
{
    NiImplementSDMInitCheck();

    // Because NiLogger may allocate memory, the memory manager is 
    // initialized before the log system. 

    // IMPORTANT NOTE: This means, during initialization, the memory manager 
    // may not use the log system. Any calls to NILOG, NILOGDIRECT, or 
    // NiOutputDebugString during memory manager initialization will likely 
    // crash.

#ifdef NGC
    NiNGCMemManager::_SDMInit();
#endif

#ifdef NI_USE_MEMORY_MANAGEMENT
#ifdef USE_NI_SMALL_ALLOC_MANAGER
    NiSmallAllocManager::_SDMInit();
#endif
    NiMemManager::_SDMInit();
#endif

#if defined(PS2)
    NiFile::_SDMInit();
#endif

#ifndef NI_LOGGER_DISABLE
    NiLogger::_SDMInit();
#endif // #ifndef NI_LOGGER_DISABLE

}
//---------------------------------------------------------------------------
void NiSystemSDM::Shutdown()
{
    NiImplementSDMShutdownCheck();

#if defined(PS2)
    NiFile::_SDMShutdown();
#endif

#ifdef NI_USE_MEMORY_MANAGEMENT
    NiMemManager::_SDMShutdown();
#ifdef USE_NI_SMALL_ALLOC_MANAGER
    NiSmallAllocManager::_SDMShutdown();
#endif
#endif
#ifndef NI_LOGGER_DISABLE
    NiLogger::_SDMShutdown();
#endif // #ifndef NI_LOGGER_DISABLE

#ifdef NGC
    NiNGCMemManager::_SDMShutdown();
#endif
}
//---------------------------------------------------------------------------
