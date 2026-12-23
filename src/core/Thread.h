#ifndef CORE_THREAD_H
#define CORE_THREAD_H

#include "game/GameGlobals.h"
#include "game/GameTypes.h"

// ---- Threads: a Win32 thread object that knows the thread that created it, and the locks it waits on

// A thread-local storage index, freed with the object.
class TlsSlot {
public:
    TlsSlot() : m_index(TlsAlloc()) {}
    virtual ~TlsSlot();

    void* GetValue() const {
        return m_index != TLS_OUT_OF_INDEXES ? TlsGetValue(m_index) : NULL;
    }
    void SetValue(void* value) {
        if (m_index != TLS_OUT_OF_INDEXES) {
            TlsSetValue(m_index, value);
        }
    }

    DWORD m_index;
};

class Mutex {
public:
    Mutex() : m_handle(NULL) {
        m_handle = CreateMutexA(NULL, FALSE, NULL);
        if (m_handle == NULL) {
            throw -1;
        }
    }
    virtual ~Mutex() {
        CloseHandle(m_handle);
    }

    // Waits for the mutex; on a game thread the wait also ends when the thread is told to stop.
    DWORD Lock();
    // The same with a time limit: WAIT_OBJECT_0 when it is taken (a limit of 0 tries once).
    DWORD Lock(DWORD milliseconds);

    HANDLE m_handle;
};

// The semaphore a thread releases when it exits.
class Semaphore {
public:
    Semaphore() {}
    virtual ~Semaphore() {
        CloseHandle(m_handle);
    }

    HANDLE m_handle;
};

enum eThreadState {
    TS_Created = 0,
    TS_Running = 1,
    TS_NotResumed = 2,  // resumed without Start: the thread returned without running
    TS_Exiting = 3,
};

enum {
    THREAD_EXIT_SEMAPHORE_MAX = 1000000,
};

// A thread created suspended; Start resumes it. Run is the body; the thread ends through Exit, which tells the
// creating thread (the owner) and releases m_exitSemaphore.
class Thread {
public:
    Thread(int priority, unsigned int stackSize);
    virtual ~Thread();

    virtual void Run() {}
    virtual void OnExit() {}
    virtual void OnStart() {}
    // Called by nothing in src/; no thread class overrides it.
    virtual bool UnusedSlot4() {
        return false;
    }
    virtual void OnChildExit(Thread* child) {}

    static Thread* Current() {
        return static_cast<Thread*>(g_threadSlot.GetValue());
    }
    bool IsCurrent() const {
        return m_id == GetCurrentThreadId();
    }
    void Start(Mutex* startAfter) {
        m_startAfter = startAfter;
        if (!m_resumed) {
            m_resumed = 1;
            ResumeThread(m_handle);
        }
    }

    void StopAndWait();
    // Asks the thread to stop at its next wait (exiting now when called on it).
    void RequestStop() {
        m_stopRequested = true;
        if (IsCurrent()) {
            ExitIfCurrent();
        }
    }
    void ExitIfCurrent();
    void Exit();
    // Gives up the time slice; a game thread that has been told to stop exits here.
    static void Idle();
    // The same for a given time (inline where the game waits longer than Idle).
    static void Pause(DWORD milliseconds) {
        Thread* current = Current();
        if (current != NULL && current->m_state != TS_Created && current->m_state != TS_Exiting) {
            if (WaitForSingleObject(current->m_stopEvent, milliseconds) == WAIT_OBJECT_0) {
                current->ExitIfCurrent();
            }
            return;
        }
        SleepEx(milliseconds, FALSE);
    }
    void SetPriority(int priority);
    DWORD Wait(HANDLE handle, DWORD milliseconds);
    static unsigned int __stdcall Entry(void* thread);

    bool m_exited;
    Semaphore m_exitSemaphore;
    Thread* m_owner;  // the thread that created this one, or this one
    int m_state;      // eThreadState
    Mutex* m_startAfter;
    bool m_stopRequested;
    HANDLE m_stopEvent;  // manual reset: set to make the thread exit at its next wait
    unsigned char m_resumed : 1;
    unsigned char m_unusedBit1 : 1;
    int m_unused28;
    HANDLE m_handle;
    unsigned int m_id;
};

inline DWORD Mutex::Lock() {
    HANDLE handle = m_handle;
    Thread* current = Thread::Current();
    if (current != NULL) {
        return current->Wait(handle, INFINITE);
    }
    return WaitForSingleObject(handle, INFINITE);
}

inline DWORD Mutex::Lock(DWORD milliseconds) {
    HANDLE handle = m_handle;
    Thread* current = Thread::Current();
    if (current != NULL) {
        return current->Wait(handle, milliseconds);
    }
    return WaitForSingleObject(handle, milliseconds);
}

#endif
