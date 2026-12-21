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
#include "NiMainPCH.h"

#include "NiStream.h"
#include <process.h>

//---------------------------------------------------------------------------
unsigned __stdcall NiStream::BackgroundLoadEntry(void *pvArg)
{
    NiStream* pkStream = (NiStream*) pvArg;
    pkStream->m_bBackgroundLoadExitStatus = (pkStream->m_pkIstr == NULL) ?
        pkStream->Load(pkStream->m_acFileName) : pkStream->LoadStream();
    pkStream->BackgroundLoadOnExit();
    return 0;
}

//---------------------------------------------------------------------------
void NiStream::BackgroundLoadBegin()
{
    assert(m_eBackgroundLoadStatus == IDLE);

    // Set m_uiLoad to UINT_MAX so we can determine in BackgroundLoadPoll
    // whether the background thread has run far enough to set the variables
    // we use to compute progress.
    m_uiLoad = UINT_MAX;

    unsigned uThread;

    // Create thread in suspended state so we can lower its priority before
    // it goes off and running.
    m_hLoadThread = (HANDLE) _beginthreadex(NULL, 0,
        NiStream::BackgroundLoadEntry, this, CREATE_SUSPENDED, &uThread);
    assert(m_hLoadThread != 0);

    // Lower background thread's priority so that it never steals cycles from
    // the main thread.
    SetThreadPriority(m_hLoadThread, THREAD_PRIORITY_BELOW_NORMAL);
    ResumeThread(m_hLoadThread);

    m_eBackgroundLoadStatus = LOADING;
}

//---------------------------------------------------------------------------
NiStream::ThreadStatus NiStream::BackgroundLoadPoll(LoadState* pkLoadState)
{
    if (m_eBackgroundLoadStatus == LOADING ||
        m_eBackgroundLoadStatus == CANCELLING)
    {
        DWORD dwCode;
        BOOL bCode = GetExitCodeThread(m_hLoadThread, &dwCode);
        
        if (dwCode != STILL_ACTIVE)
        {
            BOOL bClose = CloseHandle(m_hLoadThread);
            assert(bClose != 0);
            m_eBackgroundLoadStatus = IDLE;
        }
    }

    if (pkLoadState != NULL && (m_eBackgroundLoadStatus == LOADING ||
        m_eBackgroundLoadStatus == PAUSED))
    {
        BackgroundLoadEstimateProgress(*pkLoadState);
    }

    return m_eBackgroundLoadStatus;
}

//---------------------------------------------------------------------------
bool NiStream::BackgroundLoadFinish()
{
    if (m_eBackgroundLoadStatus == PAUSED)
    {
        BackgroundLoadResume();
    }

    if (m_eBackgroundLoadStatus == LOADING ||
        m_eBackgroundLoadStatus == CANCELLING)
    {
        WaitForSingleObject(m_hLoadThread, INFINITE);
        BackgroundLoadPoll(NULL);
        assert(m_eBackgroundLoadStatus == IDLE);
    }

    return m_bBackgroundLoadExitStatus;
}

//---------------------------------------------------------------------------
void NiStream::BackgroundLoadCancel()
{
    if (m_eBackgroundLoadStatus == PAUSED)
    {
        BackgroundLoadResume();
    }

    if (m_eBackgroundLoadStatus == LOADING)
    {
        m_eBackgroundLoadStatus = CANCELLING;
    }
}

//---------------------------------------------------------------------------
void NiStream::BackgroundLoadPause()
{
    if (m_eBackgroundLoadStatus == LOADING)
    {
        m_eBackgroundLoadStatus = PAUSING;
    }
}

//---------------------------------------------------------------------------
void NiStream::BackgroundLoadResume()
{
    if (m_eBackgroundLoadStatus == PAUSED)
    {
        ResumeThread(m_hLoadThread);
        m_eBackgroundLoadStatus = LOADING;
    }
}
//---------------------------------------------------------------------------
void NiStream::DoThreadPause()
{
    m_eBackgroundLoadStatus = PAUSED;
    SuspendThread(m_hLoadThread);
}
