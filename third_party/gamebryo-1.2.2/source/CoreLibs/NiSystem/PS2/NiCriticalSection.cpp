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

#include "NiCriticalSection.h"
#include <assert.h>

// SignalSema and WaitSema are very expensive function calls, so this code
// only calls them if one thread tries to enter a critical section while
// it is locked by another thread.

//---------------------------------------------------------------------------

// This preprocessor define removes the non-inline versions of these
// functions from the library and uses the inline versions.  This allows
// all synchronization code to compile out if a user undefines
// NI_MULTITHREADED.
#if defined(NI_MULTITHREADED)
NiCriticalSection::NiCriticalSection()
{
    SemaParam kSema;

    kSema.initCount = 0;
    kSema.maxCount = 0;
    m_iCriticalSema = CreateSema(&kSema);
    assert(m_iCriticalSema != -1);
    m_iCount = 1;

    m_iThreadOwner = 0;
    m_uiLockCount = 0;
}
//---------------------------------------------------------------------------
void NiCriticalSection::Lock()
{
    int iThread = GetThreadId();
    assert(iThread != 0);

    if (m_iThreadOwner != iThread)
    {
        DI();
        
        bool bWait = (--m_iCount < 0);
        
        EI();
                
        if (bWait)
        {
            WaitSema(m_iCriticalSema);
        }
        
        m_iThreadOwner = iThread;
    }

    m_uiLockCount++;
}
//---------------------------------------------------------------------------
void NiCriticalSection::Unlock()
{ 
    assert(m_iThreadOwner == GetThreadId());

    if (--m_uiLockCount == 0)
    {
        m_iThreadOwner = 0;

        DI();
        
        bool bSignal = (++m_iCount <= 0);
        
        EI();

        if (bSignal)
        {
            SignalSema(m_iCriticalSema);
        }        
    }
}
#endif
