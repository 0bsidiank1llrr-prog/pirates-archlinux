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
#include "NiMemManager.h"
#include "NiLog.h"
//---------------------------------------------------------------------------
#ifdef NI_USE_MEMORY_MANAGEMENT
//---------------------------------------------------------------------------
//  Overriding global new and delete...
#include <NiNewUndef.h>
//---------------------------------------------------------------------------
void* operator new(size_t size)
{
#ifdef NI_MEMORY_DEBUGGER
    // This should not be called if NI_MEMORY_DEBUGGER is defined.
    // The problem is that new has not been redefined to
    // new(__FILE__, __LINE__).  Include NiMemManager.h in the offending 
    // source file.
    NILOG(NIMESSAGE_MEMORY_0, "NiMemManager: new called instead of new(__FILE__, __LINE__)\n");
#endif 
    NiMemManager::ms_uiCalls_New++;

    void* pvMem;
#ifdef USE_NI_SMALL_ALLOC_MANAGER
    if (size < 255)
    {
        assert (NiSmallAllocManager::GetManager());
#ifdef SMALL_DATA_ALIGNMENT
        unsigned int uiSizeMod = size % SMALL_DATA_ALIGNMENT;
        // only allocate sizes divisible by SMALL_DATA_ALIGNMENT
        if (uiSizeMod > 0) 
            size += SMALL_DATA_ALIGNMENT - uiSizeMod;
#endif
        pvMem = NiSmallAllocManager::GetManager()->Alloc(size);
    }
    else
#endif //#ifdef USE_NI_SMALL_ALLOC_MANAGER
    {
        pvMem = malloc(size);
    }

#ifdef NI_MEMORY_DEBUGGER
    if (NiMemManager::ms_bTrackerEnabled)
        NiMemManager::AddBytesAllocatedByPointer(pvMem, size);
    else
        NiMemManager::AddBytesAllocated(size);
#endif // #ifdef NI_MEMORY_DEBUGGER

    return pvMem;
}
//---------------------------------------------------------------------------
void* operator new(size_t size, char* pcFile, int iLine)
{
    NiMemManager::ms_uiCalls_New++;

    void* pvMem;
#ifdef USE_NI_SMALL_ALLOC_MANAGER
    if (size < 255)
    {
        assert (NiSmallAllocManager::GetManager());
#ifdef SMALL_DATA_ALIGNMENT
        unsigned int uiSizeMod = size % SMALL_DATA_ALIGNMENT;
        // only allocate sizes divisible by SMALL_DATA_ALIGNMENT
        if (uiSizeMod > 0) 
            size += SMALL_DATA_ALIGNMENT - uiSizeMod;
#endif
        pvMem = NiSmallAllocManager::GetManager()->Alloc(size);
    }
    else
#endif // #ifdef USE_NI_SMALL_ALLOC_MANAGER
    {
        pvMem = malloc(size);
    }

    if (NiMemManager::ms_bTrackerEnabled)
        NiMemManager::AddBytesAllocatedByPointer(pvMem, size, pcFile, iLine);
    else
        NiMemManager::AddBytesAllocated(size);

    return pvMem;
}
//---------------------------------------------------------------------------
void operator delete(void* pvMem)
{
    if (pvMem)
    {
#ifdef USE_NI_SMALL_ALLOC_MANAGER
        assert (NiSmallAllocManager::GetManager());
#endif //#ifdef USE_NI_SMALL_ALLOC_MANAGER
        NiMemManager::ms_uiCalls_Delete++;
#ifdef NI_MEMORY_DEBUGGER
        if (NiMemManager::ms_bTrackerEnabled)
            NiMemManager::DeleteBytesAllocatedByPointer(pvMem);
#endif // #ifdef NI_MEMORY_DEBUGGER
#ifdef USE_NI_SMALL_ALLOC_MANAGER
        if (!NiSmallAllocManager::GetManager()->Free(pvMem))
#endif //#ifdef USE_NI_SMALL_ALLOC_MANAGER
            free(pvMem);
    }
}
//---------------------------------------------------------------------------
void operator delete(void* pvMem, char* pcFile, int iLine)
{
    if (pvMem)
    {
#ifdef USE_NI_SMALL_ALLOC_MANAGER
        assert (NiSmallAllocManager::GetManager());
#endif // #ifdef USE_NI_SMALL_ALLOC_MANAGER
        NiMemManager::ms_uiCalls_Delete++;
        if (NiMemManager::ms_bTrackerEnabled)
            NiMemManager::DeleteBytesAllocatedByPointer(pvMem, pcFile, iLine);
#ifdef USE_NI_SMALL_ALLOC_MANAGER
        if (!NiSmallAllocManager::GetManager()->Free(pvMem))
#endif // #ifdef USE_NI_SMALL_ALLOC_MANAGER
            free(pvMem);
    }
}
//---------------------------------------------------------------------------
// array operator new and delete
//---------------------------------------------------------------------------
void* operator new[](size_t size)
{
#ifdef NI_MEMORY_DEBUGGER
    // This should not be called if NI_MEMORY_DEBUGGER is defined.
    // The problem is that new has not been redefined to
    // new(__FILE__, __LINE__).  Include NiMemManager.h in the offending 
    // source file.
    NILOG(NIMESSAGE_MEMORY_0, "NiMemManager: new called instead of new(__FILE__, __LINE__)\n");
#endif 
    NiMemManager::ms_uiCalls_New++;

    void* pvMem;
#ifdef USE_NI_SMALL_ALLOC_MANAGER
    if (size < 255)
    {
        assert (NiSmallAllocManager::GetManager());
#ifdef SMALL_DATA_ALIGNMENT
        unsigned int uiSizeMod = size % SMALL_DATA_ALIGNMENT;
        // only allocate sizes divisible by SMALL_DATA_ALIGNMENT
        if (uiSizeMod > 0) 
            size += SMALL_DATA_ALIGNMENT - uiSizeMod;
#endif
        pvMem = NiSmallAllocManager::GetManager()->Alloc(size);
    }
    else
#endif // #ifdef USE_NI_SMALL_ALLOC_MANAGER
    {
        pvMem = malloc(size);
    }

#ifdef NI_MEMORY_DEBUGGER
    if (NiMemManager::ms_bTrackerEnabled)
        NiMemManager::AddBytesAllocatedByPointer(pvMem, size);
    else
        NiMemManager::AddBytesAllocated(size);
#endif // #ifdef NI_MEMORY_DEBUGGER

    return pvMem;
}
//---------------------------------------------------------------------------
void* operator new[](size_t size, char* pcFile, int iLine)
{
    NiMemManager::ms_uiCalls_New++;

    void* pvMem;
#ifdef USE_NI_SMALL_ALLOC_MANAGER
    if (size < 255)
    {
        assert (NiSmallAllocManager::GetManager());
#ifdef SMALL_DATA_ALIGNMENT
        unsigned int uiSizeMod = size % SMALL_DATA_ALIGNMENT;
        // only allocate sizes divisible by SMALL_DATA_ALIGNMENT
        if (uiSizeMod > 0) 
            size += SMALL_DATA_ALIGNMENT - uiSizeMod;
#endif
        pvMem = NiSmallAllocManager::GetManager()->Alloc(size);
    }
    else
#endif // #ifdef USE_NI_SMALL_ALLOC_MANAGER
    {
        pvMem = malloc(size);
    }

    if (NiMemManager::ms_bTrackerEnabled)
        NiMemManager::AddBytesAllocatedByPointer(pvMem, size, pcFile, iLine);
    else
        NiMemManager::AddBytesAllocated(size);

    return pvMem;
}
//---------------------------------------------------------------------------
void operator delete[](void* pvMem)
{
    if (pvMem)
    {
#ifdef USE_NI_SMALL_ALLOC_MANAGER
        assert (NiSmallAllocManager::GetManager());
#endif // #ifdef USE_NI_SMALL_ALLOC_MANAGER
        NiMemManager::ms_uiCalls_Delete++;
#ifdef NI_MEMORY_DEBUGGER
        if (NiMemManager::ms_bTrackerEnabled)
            NiMemManager::DeleteBytesAllocatedByPointer(pvMem);
#endif // #ifdef NI_MEMORY_DEBUGGER
#ifdef USE_NI_SMALL_ALLOC_MANAGER
        if (!NiSmallAllocManager::GetManager()->Free(pvMem))
#endif //#ifdef USE_NI_SMALL_ALLOC_MANAGER
            free(pvMem);
    }
}
//---------------------------------------------------------------------------
void operator delete[](void* pvMem, char* pcFile, int iLine)
{
    if (pvMem)
    {
#ifdef USE_NI_SMALL_ALLOC_MANAGER
        assert (NiSmallAllocManager::GetManager());
#endif //#ifdef USE_NI_SMALL_ALLOC_MANAGER
        NiMemManager::ms_uiCalls_Delete++;
        if (NiMemManager::ms_bTrackerEnabled)
            NiMemManager::DeleteBytesAllocatedByPointer(pvMem, pcFile, iLine);
#ifdef USE_NI_SMALL_ALLOC_MANAGER
        if (!NiSmallAllocManager::GetManager()->Free(pvMem))
#endif //#ifdef USE_NI_SMALL_ALLOC_MANAGER
            free(pvMem);
    }
}
//---------------------------------------------------------------------------
void NiMemManager::AllocateTrackerBlock()
{
    NiMemTrack* pkTracker = 0;
    NiMemTrack* pkLastTracker = 0;

    pkTracker = (NiMemTrack*)malloc(sizeof(NiMemTrack));
    assert(pkTracker);
    pkTracker->m_pvMem = 0;
    pkTracker->m_ulSize = 0;
    pkTracker->m_pkNext = ms_pkTrackerFree;
    if (ms_pkTrackerFree)
        ms_pkTrackerFree->m_pkPrev = pkTracker;
    pkTracker->m_pkPrev = 0;

    pkLastTracker = pkTracker;

    for (unsigned int ui = 1; ui < 128; ui++)
    {
        pkTracker = (NiMemTrack*)malloc(sizeof(NiMemTrack));
        assert(pkTracker);
        pkTracker->m_pvMem = 0;
        pkTracker->m_ulSize = 0;
        pkTracker->m_pkNext = pkLastTracker;
        if (pkLastTracker)
            pkLastTracker->m_pkPrev = pkTracker;
        pkTracker->m_pkPrev = 0;
        
        pkLastTracker = pkTracker;
        ms_uiTrackersAllocated++;
    }
    ms_pkTrackerFree = pkLastTracker;
}
//---------------------------------------------------------------------------
void NiMemManager::PurgeTrackers()
{
    while (ms_pkTrackerList)
    {
        NiMemTrack* pkDelete = ms_pkTrackerList;
        ms_pkTrackerList= ms_pkTrackerList->m_pkNext;
        free(pkDelete);
    }

    while (ms_pkTrackerFree)
    {
        NiMemTrack* pkDelete = ms_pkTrackerFree;
        ms_pkTrackerFree= ms_pkTrackerFree->m_pkNext;
        free(pkDelete);
    }

#ifndef NIMEM_RECLAIM_TRACKERS    
    while (ms_pkTrackerDeleted)
    {
        NiMemTrack* pkDelete = ms_pkTrackerDeleted;
        ms_pkTrackerDeleted= ms_pkTrackerDeleted->m_pkNext;
        free(pkDelete);
    }
#endif
}
//---------------------------------------------------------------------------

#else // #ifndef NI_USE_MEMORY_MANAGEMENT
//---------------------------------------------------------------------------
//  Custom memory manager
//---------------------------------------------------------------------------
#endif
