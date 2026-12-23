#include "core/Thread.h"

#include <process.h>

#include "game/GameGlobals.h"

// ---- Threads

TlsSlot::~TlsSlot() {
    if (m_index != TLS_OUT_OF_INDEXES) {
        TlsFree(m_index);
    }
}

Thread::~Thread() {
}

Thread::Thread(int priority, unsigned int stackSize) {
    m_exitSemaphore.m_handle = CreateSemaphoreA(NULL, 0, THREAD_EXIT_SEMAPHORE_MAX, NULL);
    m_state = TS_Running;
    m_startAfter = NULL;
    m_id = 0;
    m_stopRequested = false;
    m_exited = false;
    m_resumed = 0;
    m_unusedBit1 = 1;
    m_handle = NULL;
    m_stopEvent = NULL;
    m_stopEvent = CreateEventA(NULL, TRUE, FALSE, NULL);
    if (m_stopEvent == NULL) {
        throw -1;
    }
    m_handle = (HANDLE)_beginthreadex(NULL, stackSize, Entry, this, CREATE_SUSPENDED, &m_id);
    if (m_handle == NULL) {
        CloseHandle(m_stopEvent);
        m_stopEvent = NULL;
        throw -1;
    }
    if (g_firstThread == NULL) {
        g_threadSlot.SetValue(NULL);
        g_firstThread = this;
    }
    m_owner = Current();
    if (m_owner == NULL) {
        m_owner = this;
    }
    m_state = TS_Created;
    SetPriority(priority);
}

void Thread::StopAndWait() {
    if (m_id != 0 && !IsCurrent()) {
        m_stopRequested = true;
        if (IsCurrent()) {
            ExitIfCurrent();
        }
        if (m_id != 0 && m_resumed) {
            WaitForSingleObject(m_handle, INFINITE);
        }
        if (m_owner != NULL) {
            m_owner->OnChildExit(this);
        }
        CloseHandle(m_handle);
        m_handle = NULL;
        CloseHandle(m_stopEvent);
        m_stopEvent = NULL;
        m_id = 0;
        g_threadSlot.SetValue(NULL);
    }
}

void Thread::ExitIfCurrent() {
    if (IsCurrent()) {
        m_state = TS_Exiting;
        Exit();
    }
}

void Thread::Exit() {
    if (!m_exited) {
        m_exited = true;
        m_state = TS_Exiting;
        if (m_owner != NULL) {
            m_owner->OnChildExit(this);
        }
        OnExit();
        m_resumed = 0;
        if (Current() == this) {
            ReleaseSemaphore(m_exitSemaphore.m_handle, 1, NULL);
            SetEvent(m_stopEvent);
            ExitThread(0);
        }
    }
}

void Thread::Idle() {
    Pause(1);
}

void Thread::SetPriority(int priority) {
    switch (priority) {
    case -2:
        SetThreadPriority(m_handle, THREAD_PRIORITY_LOWEST);
        break;
    case -1:
        SetThreadPriority(m_handle, THREAD_PRIORITY_BELOW_NORMAL);
        break;
    case 1:
        SetThreadPriority(m_handle, THREAD_PRIORITY_ABOVE_NORMAL);
        break;
    case 2:
        SetThreadPriority(m_handle, THREAD_PRIORITY_HIGHEST);
        break;
    default:
        SetThreadPriority(m_handle, THREAD_PRIORITY_NORMAL);
        break;
    }
}

DWORD Thread::Wait(HANDLE handle, DWORD milliseconds) {
    HANDLE handles[2];
    handles[0] = m_stopEvent;
    handles[1] = handle;
    if (m_state != TS_Created && m_state != TS_Exiting) {
        DWORD result = WaitForMultipleObjects(2, handles, FALSE, milliseconds);
        switch (result) {
        case WAIT_OBJECT_0:
            ExitIfCurrent();
            return 0;
        case WAIT_OBJECT_0 + 1:
            return 0;
        default:
            return result;
        }
    }
    return WaitForSingleObject(handle, milliseconds);
}

unsigned int __stdcall Thread::Entry(void* parameter) {
    Thread* thread = static_cast<Thread*>(parameter);
    g_threadSlot.SetValue(thread);
    Idle();
    if (!thread->m_resumed) {
        thread->m_state = TS_NotResumed;
        Idle();
        Idle();
        return 0;
    }
    if (thread->m_startAfter != NULL) {
        thread->m_startAfter->Lock();
        thread->m_startAfter = NULL;
    }
    thread->OnStart();
    if (thread->m_state == TS_Created) {
        thread->m_state = TS_Running;
        Idle();
    }
    thread->Run();
    thread->Exit();
    return 0;
}
