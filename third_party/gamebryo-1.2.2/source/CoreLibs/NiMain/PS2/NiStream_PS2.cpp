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

#include "NiStream.h"
#include <eekernel.h>

enum
{
    STACK_QUADS = 4096
};

//---------------------------------------------------------------------------
void NiStream::BackgroundLoadEntry(void* pvArg)
{
    NiStream* pkStream = (NiStream*) pvArg;

    pkStream->m_bBackgroundLoadExitStatus = (pkStream->m_pkIstr == NULL) ?
        pkStream->Load(pkStream->m_acFileName) :
        pkStream->LoadStream();

    pkStream->BackgroundLoadOnExit();

    // Before signalling semaphore, raise our priority to highest
    // possible value to make sure this thread exits before control
    // returns to foreground thread, which does things like delete this
    // thread's stack.

    ChangeThreadPriority(pkStream->m_iBackgroundThread, 1);

    SignalSema(pkStream->m_iSema);
    ExitDeleteThread();
}

//---------------------------------------------------------------------------
void NiStream::BackgroundLoadBegin()
{
    assert(m_eBackgroundLoadStatus == IDLE);

    // Set m_uiLoad to UINT_MAX so we can determine in BackgroundLoadPoll
    // whether the background thread has run far enough to set the variables
    // we use to compute progress.
    m_uiLoad = UINT_MAX;

    // Create a semaphore used to indicate when the load is done.
    SemaParam kSema;
    kSema.initCount = 0;
    kSema.maxCount = 1;
    m_iSema = CreateSema(&kSema);
    assert(m_iSema != -1);

    // Create thread.
    ThreadParam kThread;
    kThread.entry = BackgroundLoadEntry;
    kThread.stack = m_puqBackgroundStack = new u_long128[STACK_QUADS];
#ifdef _DEBUG
    unsigned long* pulStack = (unsigned long*) m_puqBackgroundStack;
    for (unsigned int i = 0; i < 2 * STACK_QUADS; i++)
    {
        pulStack[i] = 0x1234567890abcdef;
    }
#endif
    kThread.stackSize = 16 * STACK_QUADS;
    kThread.gpReg = &_gp;
    kThread.initPriority = 32;
    m_iBackgroundThread = CreateThread(&kThread);
    StartThread(m_iBackgroundThread, (void*) this);

    m_eBackgroundLoadStatus = LOADING;
}

//---------------------------------------------------------------------------
void NiStream::BackgroundLoadCleanup()
{
    DeleteSema(m_iSema);
    m_eBackgroundLoadStatus = IDLE;
    delete[] m_puqBackgroundStack;
}

//---------------------------------------------------------------------------
NiStream::ThreadStatus NiStream::BackgroundLoadPoll(LoadState* pkLoadState)
{
    if (m_eBackgroundLoadStatus == LOADING ||
        m_eBackgroundLoadStatus == CANCELLING)
    {
        int iPoll = PollSema(m_iSema);
        
        if (iPoll != -1)
        {        
            assert(iPoll == m_iSema);
            BackgroundLoadCleanup();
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
        WaitSema(m_iSema);
        BackgroundLoadCleanup();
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
        ResumeThread(m_iBackgroundThread);
        m_eBackgroundLoadStatus = LOADING;
    }
}
//---------------------------------------------------------------------------
void NiStream::DoThreadPause()
{
    m_eBackgroundLoadStatus = PAUSED;
    SuspendThread(m_iBackgroundThread);
}
    
