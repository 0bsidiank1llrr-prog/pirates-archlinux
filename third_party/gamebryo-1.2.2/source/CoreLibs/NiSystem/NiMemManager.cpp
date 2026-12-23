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

#include "NiMemManager.h"
#include "NiLog.h"
#include "NiFilename.h"

#ifdef NI_USE_MEMORY_MANAGEMENT

unsigned int NiMemManager::ms_uiNextID = 0;

bool NiMemManager::ms_bTrackerEnabled = true;
bool NiMemManager::ms_bDumpAllocFreesEnabled = false;
unsigned int NiMemManager::ms_uiCalls_New = 0;
unsigned int NiMemManager::ms_uiCalls_Delete = 0;
unsigned int NiMemManager::ms_uiBytes_Allocated = 0;
unsigned int NiMemManager::ms_uiBytes_MaxAllocated = 0;
unsigned int NiMemManager::ms_uiBytes_MaxChunkAllocated = 0;
unsigned int NiMemManager::ms_uiBytes_RunningTotalAllocated = 0;
unsigned int NiMemManager::ms_uiBytes_Freed = 0;
unsigned int NiMemManager::ms_uiTrackersAllocated = 0;
NiMemManager::NiMemTrack* NiMemManager::ms_pkTrackerList = 0;
NiMemManager::NiMemTrack* NiMemManager::ms_pkTrackerFree = 0;
NiMemManager::TimeEvent* NiMemManager::ms_pkTimestamps = 0;
float NiMemManager::ms_fTime_MaxAllocated = 0.0f;
float NiMemManager::ms_fTime_Init = 0.0f;
#ifndef NIMEM_RECLAIM_TRACKERS
NiMemManager::NiMemTrack* NiMemManager::ms_pkTrackerDeleted = 0;
#endif
//---------------------------------------------------------------------------
void NiMemManager::_SDMInit()
{
    ms_fTime_Init = NiGetCurrentTimeInSec();
    ms_uiBytes_Allocated = 0;
    ms_uiBytes_MaxAllocated = 0;
    ms_uiBytes_MaxChunkAllocated = 0;
    ms_uiBytes_RunningTotalAllocated = 0;
    ms_uiBytes_Freed = 0;
    ms_uiTrackersAllocated = 0;

    ms_pkTrackerList = 0;
    ms_pkTrackerFree = 0;
    ms_pkTimestamps = 0;
#ifndef NIMEM_RECLAIM_TRACKERS
    ms_pkTrackerDeleted = 0;
#endif

    AllocateTrackerBlock();

}
//---------------------------------------------------------------------------
void NiMemManager::_SDMShutdown()
{
    NILOG(NIMESSAGE_MEMORY_0, "\n###################################\n"
        "### NiMemManager Shutting Down...\n"
        "###\n"
        "### Import this file into Excel\n"
        "### and run the NIMemoryReport.xla\n"
        "### macro to generate a report.\n"
        "###################################\n\n");

    NiMemManager::DumpMemoryStats();
    NiMemManager::DumpMemory();
    
    TimeEvent* pkStamp = ms_pkTimestamps;
    while (pkStamp)
    {
        TimeEvent* pkNextStamp = pkStamp->m_pkNext;
        delete pkStamp;
        pkStamp = pkNextStamp;
    }
    ms_pkTimestamps = 0;

    PurgeTrackers();
}
//---------------------------------------------------------------------------
void NiMemManager::AddBytesAllocated(unsigned long ulSize)
{
    ms_uiBytes_Allocated += ulSize;
    float fNewTime = NiGetCurrentTimeInSec();
    if (ms_uiBytes_Allocated > ms_uiBytes_MaxAllocated)
    {
        ms_uiBytes_MaxAllocated = ms_uiBytes_Allocated;
        ms_fTime_MaxAllocated = fNewTime;
    }
    if (ulSize > ms_uiBytes_MaxChunkAllocated)
        ms_uiBytes_MaxChunkAllocated = ulSize;
    ms_uiBytes_RunningTotalAllocated += ulSize;
}
//---------------------------------------------------------------------------
void NiMemManager::AddBytesAllocatedByPointer(void* pv, 
    unsigned long ulSize, char* pcFile, int iLine)
{
    ms_uiBytes_Allocated += ulSize;
    float fNewTime = NiGetCurrentTimeInSec();
    if (ms_uiBytes_Allocated > ms_uiBytes_MaxAllocated)
    {
        ms_uiBytes_MaxAllocated = ms_uiBytes_Allocated;
        ms_fTime_MaxAllocated = fNewTime;
    }
    if (ulSize > ms_uiBytes_MaxChunkAllocated)
        ms_uiBytes_MaxChunkAllocated = ulSize;
    ms_uiBytes_RunningTotalAllocated += ulSize;

    if (ms_bDumpAllocFreesEnabled)
    {
        NILOG(NIMESSAGE_MEMORY_0, "Allocate % 9d - %9lu - % 6d - %s\n", ms_uiNextID, 
            ulSize, iLine, pcFile);
    }

    //  Grab a free one
    NiMemTrack* pkNewTrack = GrabFreeTracker();
    if (pkNewTrack)
    {
        pkNewTrack->m_uiID = ms_uiNextID++;
        pkNewTrack->m_pvMem = pv;
        pkNewTrack->m_ulSize = ulSize;
        pkNewTrack->m_uiBytesAllocated = ms_uiBytes_Allocated;

        if (pcFile)
        {
            NiFilename kFilename(pcFile);
            strncpy(pkNewTrack->m_acFile, kFilename.GetFilename(), 
                NiMemTrack::PATH_LEN);
            strncat(pkNewTrack->m_acFile, kFilename.GetExt(), 
                NiMemTrack::PATH_LEN);
        }
        else
        {
            pkNewTrack->m_acFile[0] = '\0';
        }
        pkNewTrack->m_iLine = iLine;

        pkNewTrack->m_pkNext = ms_pkTrackerList;
        pkNewTrack->m_pkPrev = 0;
        pkNewTrack->m_fNewTime = fNewTime;
        if (ms_pkTrackerList)
            ms_pkTrackerList->m_pkPrev = pkNewTrack;

        ms_pkTrackerList = pkNewTrack;
    }
    else
    {
        assert(0);
    }

}
//---------------------------------------------------------------------------
void NiMemManager::DeleteBytesAllocatedByPointer(void* pv, 
    char* pcFile, int iLine)
{
     // this should not happen
    if (!ms_pkTrackerList)
        return;

    //  Find the pointer in the list
    bool bFound = false;
    NiMemTrack* pkTrack = ms_pkTrackerList;

    float fDeleteTime = NiGetCurrentTimeInSec();
    
    while (!bFound)
    {
        if (pkTrack->m_pvMem == pv)
        {
            // found it
            if (ms_bDumpAllocFreesEnabled)
            {
                NILOG(NIMESSAGE_MEMORY_0, "Free     %9u - %9lu - % 6d - %s\n", 
                    pkTrack->m_uiID, pkTrack->m_ulSize, 
                    pkTrack->m_iLine, pkTrack->m_acFile);
            }

            ms_uiBytes_Allocated -= pkTrack->m_ulSize;
            ms_uiBytes_Freed += pkTrack->m_ulSize;
            
            pkTrack->m_fDeleteTime = fDeleteTime;

            //  Remove it from the list
            if (pkTrack->m_pkNext)
                pkTrack->m_pkNext->m_pkPrev = pkTrack->m_pkPrev;
            if (pkTrack->m_pkPrev)
                pkTrack->m_pkPrev->m_pkNext = pkTrack->m_pkNext;
            if (ms_pkTrackerList == pkTrack)
                ms_pkTrackerList = pkTrack->m_pkNext;

#ifdef NIMEM_RECLAIM_TRACKERS
            pkTrack->m_pvMem = 0;
            pkTrack->m_ulSize = 0;
            //  Put it in the free list
            pkTrack->m_pkNext = ms_pkTrackerFree;
            pkTrack->m_pkPrev = 0;
            if (ms_pkTrackerFree)
                ms_pkTrackerFree->m_pkPrev = pkTrack;
            ms_pkTrackerFree = pkTrack;
#else
            //  Put it in the deleted list
            pkTrack->m_pkNext = ms_pkTrackerDeleted;
            pkTrack->m_pkPrev = 0;
            if (ms_pkTrackerDeleted)
                ms_pkTrackerDeleted->m_pkPrev = pkTrack;
            ms_pkTrackerDeleted = pkTrack;
#endif

            bFound = true;
        }
        else
        {
            pkTrack  = pkTrack->m_pkNext;
            if (pkTrack == 0)
            {
                if (ms_bDumpAllocFreesEnabled)
                {
                    NILOG(NIMESSAGE_MEMORY_0, "Free     UNKNOWN!\n");
                }
                //  Lost chain... how did this happen?
                //  Just exit, and lose it
                bFound = true;
            }
        }
    }
}
//---------------------------------------------------------------------------
void NiMemManager::DumpMemoryStats()
{
    //  Just dump out our stats to the debug window

    NILOG(NIMESSAGE_MEMORY_0, "###################################\n"
        "### Gamebryo Memory Statistics...\n"
        "###################################\n"
        "\n"
        "CALLS:\n");

    // call counts
    NILOG(NIMESSAGE_MEMORY_0, "new                                      , "
        "%9u\n", ms_uiCalls_New);
    NILOG(NIMESSAGE_MEMORY_0, "delete                                   , "
        "%9u\n", ms_uiCalls_Delete);
    NILOG(NIMESSAGE_MEMORY_0, "Allocate tracker                         , "
        "%9u\n", ms_uiTrackersAllocated);

    // byte counts
    NILOG(NIMESSAGE_MEMORY_0, "\nBYTES:\n");

    NILOG(NIMESSAGE_MEMORY_0, "Currently Allocated                      , "
        "%9u , (%8u KB)\n", ms_uiBytes_Allocated, 
        ms_uiBytes_Allocated / NiMemManager::MEMORY_MULT_KB);
    NILOG(NIMESSAGE_MEMORY_0, "Maximum allocated (high water mark)      , "
        "%9u , (%8u KB)\n", ms_uiBytes_MaxAllocated, 
        ms_uiBytes_MaxAllocated / NiMemManager::MEMORY_MULT_KB);
    NILOG(NIMESSAGE_MEMORY_0, "Largest chunk allocated                  , "
        "%9u , (%8u KB)\n", ms_uiBytes_MaxChunkAllocated, 
        ms_uiBytes_MaxChunkAllocated / NiMemManager::MEMORY_MULT_KB);
    NILOG(NIMESSAGE_MEMORY_0, "Sum of all allocations                   , "
        "%9u , (%8u KB)\n", ms_uiBytes_RunningTotalAllocated, 
        ms_uiBytes_RunningTotalAllocated / NiMemManager::MEMORY_MULT_KB);
    NILOG(NIMESSAGE_MEMORY_0, "Sum af all frees                         , "
        "%9u , (%8u KB)\n", ms_uiBytes_Freed, 
        ms_uiBytes_Freed / NiMemManager::MEMORY_MULT_KB);
    unsigned int uiBytesAverageChunkSize = 
        ms_uiBytes_RunningTotalAllocated / ms_uiCalls_New;
    NILOG(NIMESSAGE_MEMORY_0, "Average chunk size                       , "
        "%9u , (%8u KB)\n", uiBytesAverageChunkSize, 
        uiBytesAverageChunkSize / NiMemManager::MEMORY_MULT_KB);

    // timestamps
    NILOG(NIMESSAGE_MEMORY_0, "\nTIMES (seconds after application init):\n");

    NILOG(NIMESSAGE_MEMORY_0, "High water mark                          , "
        "%9.5f\n", ms_fTime_MaxAllocated - ms_fTime_Init);

    TimeEvent* pkStamp = ms_pkTimestamps;
    while (pkStamp)
    {
        NILOG(NIMESSAGE_MEMORY_0, "%-41.41s, %9.5f\n", pkStamp->m_pcString,
            pkStamp->m_fTime);
        pkStamp = pkStamp->m_pkNext;
    }

#ifdef USE_NI_SMALL_ALLOC_MANAGER
    if(NiSmallAllocManager::GetManager())
        NiSmallAllocManager::GetManager()->DumpMemoryStats();
#endif
}
//---------------------------------------------------------------------------
void NiMemManager::DumpMemory()
{
    //  Just dump out our stats to the debug window

    NILOG(NIMESSAGE_MEMORY_0, "\n#################################\n"
        "### Gamebryo Memory Currently Allocated ...\n"
        "###################################\n\n");

    NILOG(NIMESSAGE_MEMORY_0, "       ID ,    Pointer ,      Size ,    NewTime ,   Lifetime , AllocedAtNew ,   Line , File\n");
    float fCurrentTime = NiGetCurrentTimeInSec();

    NiMemTrack* pkTrack = ms_pkTrackerList;
    while (pkTrack)
    {
        NILOG(NIMESSAGE_MEMORY_0, "% 9d , 0x%08x , % 9ld , %10.5f , %10.5f ,    % 9ld , % 6d , %s\n", 
            pkTrack->m_uiID, (unsigned int) pkTrack->m_pvMem, pkTrack->m_ulSize, 
            pkTrack->m_fNewTime - ms_fTime_Init,
            fCurrentTime - pkTrack->m_fNewTime,
            pkTrack->m_uiBytesAllocated, 
            pkTrack->m_iLine, pkTrack->m_acFile);
        pkTrack = pkTrack->m_pkNext;
    }
    NILOG(NIMESSAGE_MEMORY_0, "\n");

#ifndef NIMEM_RECLAIM_TRACKERS    
    NILOG(NIMESSAGE_MEMORY_0, "###################################\n"
        "### Gamebryo Freed Memory ...\n"
        "###################################\n\n");

    NILOG(NIMESSAGE_MEMORY_0, "       ID ,    Pointer ,      Size ,    NewTime ,   Lifetime , AllocedAtNew ,   Line , File\n");
    pkTrack = ms_pkTrackerDeleted;
    while (pkTrack)
    {
        NILOG(NIMESSAGE_MEMORY_0, "% 9d , 0x%08x , % 9ld , %10.5f , %10.5f ,    % 9ld , % 6d , %s\n", 
            pkTrack->m_uiID, (unsigned int) pkTrack->m_pvMem, pkTrack->m_ulSize, 
            pkTrack->m_fNewTime - ms_fTime_Init,
            pkTrack->m_fDeleteTime - pkTrack->m_fNewTime,
            pkTrack->m_uiBytesAllocated, 
            pkTrack->m_iLine, pkTrack->m_acFile);
        pkTrack = pkTrack->m_pkNext;
    }
    NILOG(NIMESSAGE_MEMORY_0, "\n");
#endif
}
//---------------------------------------------------------------------------
void NiMemManager::Timestamp(const char* pcString)
{
    TimeEvent* pkNewStamp = new TimeEvent;
    pkNewStamp->m_pcString = pcString;
    pkNewStamp->m_fTime = NiGetCurrentTimeInSec();
    pkNewStamp->m_pkNext = ms_pkTimestamps;
    ms_pkTimestamps = pkNewStamp;
}
//---------------------------------------------------------------------------
#ifdef NI_MEMORY_DEBUGGER
#include "NiNewUndef.h"
//---------------------------------------------------------------------------
#ifdef PS2
void* nimemalign(size_t alignment, size_t size, char* pcFile, int iLine)
{
    NiMemManager::ms_uiCalls_New++;

    void* pvMem = memalign(alignment, size);

    if (NiMemManager::ms_bTrackerEnabled)
        NiMemManager::AddBytesAllocatedByPointer(pvMem, size, pcFile, iLine);
    else
        NiMemManager::AddBytesAllocated(size);

    return pvMem;
}
#endif
//---------------------------------------------------------------------------
void* nimalloc(size_t size, char* pcFile, int iLine)
{
    NiMemManager::ms_uiCalls_New++;

    void* pvMem = malloc(size);

    if (NiMemManager::ms_bTrackerEnabled)
        NiMemManager::AddBytesAllocatedByPointer(pvMem, size, pcFile, iLine);
    else
        NiMemManager::AddBytesAllocated(size);

    return pvMem;
}
//---------------------------------------------------------------------------
void* nirealloc(void* pvMem, size_t size, char* pcFile, int iLine)
{
    NiMemManager::ms_uiCalls_New++;

    pvMem = realloc(pvMem, size);

    if (NiMemManager::ms_bTrackerEnabled)
        NiMemManager::AddBytesAllocatedByPointer(pvMem, size, pcFile, iLine);
    else
        NiMemManager::AddBytesAllocated(size);

    return pvMem;
}
//---------------------------------------------------------------------------
void nifree(void* pvMem, char* pcFile, int iLine)
{
    if (pvMem)
    {
        NiMemManager::ms_uiCalls_Delete++;
        if (NiMemManager::ms_bTrackerEnabled)
            NiMemManager::DeleteBytesAllocatedByPointer(pvMem, pcFile, iLine);

        free(pvMem);
    }

}
#include "NiNewRedef.h"
#endif // #ifdef NI_MEMORY_DEBUGGER
//---------------------------------------------------------------------------

#else // #ifndef NI_USE_MEMORY_MANAGEMENT
//---------------------------------------------------------------------------
//  Custom memory manager
//---------------------------------------------------------------------------
#endif
