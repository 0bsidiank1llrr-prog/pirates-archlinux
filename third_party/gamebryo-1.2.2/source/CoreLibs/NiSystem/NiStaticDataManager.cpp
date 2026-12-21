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

#include "NiStaticDataManager.h"
#include "NiSystemSDM.h"
#include "NiRTLib.h"

unsigned int NiStaticDataManager::ms_uiNumLibraries = 0;
NiStaticDataManager::InitFunction
    NiStaticDataManager::ms_pfnRootInitFunction = NULL;
NiStaticDataManager::ShutdownFunction
    NiStaticDataManager::ms_pfnRootShutdownFunction = NULL;
NiStaticDataManager::InitFunction 
    NiStaticDataManager::ms_apfnInitFunctions[NI_NUM_LIBRARIES];
NiStaticDataManager::ShutdownFunction 
    NiStaticDataManager::ms_apfnShutdownFunctions[NI_NUM_LIBRARIES];

//---------------------------------------------------------------------------
void NiStaticDataManager::Init()
{
    // NiSystem is a required library, so its Init functions is called
    // directly instead of being registered.
    
    NiSystemSDM::Init();
    if (ms_pfnRootInitFunction)
        ms_pfnRootInitFunction();

    for (unsigned int ui = 0; ui < ms_uiNumLibraries; ui++)
    {
        (*ms_apfnInitFunctions[ui])();
    }        
}
//---------------------------------------------------------------------------
void NiStaticDataManager::Shutdown()
{
    // NiSystem is a required library, so its Shutdown functions is called
    // directly instead of being registered.    
    
    for (unsigned int ui = 0; ui < ms_uiNumLibraries; ui++)
    {
        (*ms_apfnShutdownFunctions[ui])();
    }        

    if (ms_pfnRootShutdownFunction)
        ms_pfnRootShutdownFunction();
    NiSystemSDM::Shutdown();
}
//---------------------------------------------------------------------------
void NiStaticDataManager::SetRootLibrary(InitFunction pfnInit,
    ShutdownFunction pfnShutdown)
{
    ms_pfnRootInitFunction = pfnInit;
    ms_pfnRootShutdownFunction = pfnShutdown;
}
//---------------------------------------------------------------------------
void NiStaticDataManager::AddLibrary(InitFunction pfnInit, 
        ShutdownFunction pfnShutdown)
{
    assert(ms_uiNumLibraries < NI_NUM_LIBRARIES); 
    ms_apfnInitFunctions[ms_uiNumLibraries] = pfnInit; 
    ms_apfnShutdownFunctions[ms_uiNumLibraries] = pfnShutdown; 
    ms_uiNumLibraries++; 
}
//---------------------------------------------------------------------------
void NiStaticDataManager::RemoveLibrary(InitFunction pfnInit,
    ShutdownFunction pfnShutdown)
{
    unsigned int uiRemove;
    for (uiRemove = 0; uiRemove < ms_uiNumLibraries; uiRemove++)
    {
        if (ms_apfnInitFunctions[uiRemove] == pfnInit &&
            ms_apfnShutdownFunctions[uiRemove] == pfnShutdown)
        {
            break;
        }
    }

    assert(uiRemove != ms_uiNumLibraries);

    for (unsigned int ui = uiRemove; ui < ms_uiNumLibraries - 1; ui++)
    {
        ms_apfnInitFunctions[ui] = ms_apfnInitFunctions[ui + 1];
        ms_apfnShutdownFunctions[ui] = ms_apfnShutdownFunctions[ui + 1];
    }

    ms_uiNumLibraries--;
}
//---------------------------------------------------------------------------
