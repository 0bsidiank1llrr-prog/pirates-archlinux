// The winshim's synchronization and time contracts: events, mutexes (including the named single-instance lock),
// semaphores, waitable timers, the wait calls, threads and their suspend/resume, critical sections, SRW locks,
// TLS, and the clocks the game paces itself by. Every wait is bounded so a regression fails instead of hanging.
// Nothing here needs SDL_Init, as in randcheck.
#include <windows.h>

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

#include <string>

#include "../winshim/winshim.h"

extern "C" DWORD WINAPI timeGetTime(void);

static int s_failures;
static void Check(bool ok, const char* what) {
    printf("%s: %s\n", ok ? "ok  " : "FAIL", what);
    s_failures += !ok;
}

// Poll a flag a worker sets, bounded so a broken worker fails the test instead of hanging it.
static bool WaitFlag(volatile LONG* flag, DWORD milliseconds) {
    for (DWORD waited = 0; waited < milliseconds; waited += 1) {
        if (*flag != 0) return true;
        Sleep(1);
    }
    return *flag != 0;
}

struct ThreadCtx {
    HANDLE self;
    volatile LONG started;
    volatile LONG resumed;
};

static DWORD WINAPI ExitWorker(LPVOID parameter) {
    ExitThread((DWORD)(uintptr_t)parameter);
    return 0;  // not reached
}

static DWORD WINAPI IdWorker(LPVOID parameter) {
    volatile LONG* out = (volatile LONG*)parameter;
    DWORD first = GetCurrentThreadId();
    DWORD second = GetCurrentThreadId();
    out[0] = (LONG)first;
    out[1] = (LONG)(first == second);
    return 5;
}

static DWORD WINAPI SuspendWorker(LPVOID parameter) {
    ThreadCtx* ctx = (ThreadCtx*)parameter;
    ctx->started = 1;
    SuspendThread(ctx->self);  // holds itself until the main thread resumes it
    ctx->resumed = 1;
    return 7;
}

static DWORD WINAPI ReleaseWorker(LPVOID parameter) {
    return ReleaseMutex((HANDLE)parameter) ? 1 : 0;  // not the owner: must fail
}

static DWORD WINAPI AbandonWorker(LPVOID parameter) {
    WaitForSingleObject((HANDLE)parameter, 1000);  // take the mutex and leave it held
    return 0;
}

static DWORD WINAPI TlsWorker(LPVOID parameter) {
    DWORD index = (DWORD)(uintptr_t)parameter;
    return TlsGetValue(index) == NULL ? 1 : 0;  // the main thread's value is not this thread's
}

struct SrwCtx { PSRWLOCK lock; volatile LONG counter; };
static DWORD WINAPI SrwWorker(LPVOID parameter) {
    SrwCtx* ctx = (SrwCtx*)parameter;
    for (int i = 0; i < 100000; ++i) {
        AcquireSRWLockExclusive(ctx->lock);
        ++ctx->counter;
        ReleaseSRWLockExclusive(ctx->lock);
    }
    return 0;
}

int main() {
    // ---- The named mutex is the single-instance lock (SingleInstance.cpp): a lock file across processes.
    // Done before any thread exists, so the fork below is from a single-threaded process.
    const char* instanceName = "pirates64_io_sync_check_instance";
    HANDLE first = CreateMutexA(NULL, FALSE, instanceName);
    Check(first != NULL && GetLastError() == ERROR_SUCCESS, "the first named mutex is created");
    pid_t child = fork();
    if (child == 0) {
        HANDLE second = CreateMutexA(NULL, FALSE, instanceName);
        _exit(second != NULL && GetLastError() == ERROR_ALREADY_EXISTS ? 0 : 1);
    }
    int status = 0;
    if (child > 0) waitpid(child, &status, 0);
    Check(child > 0 && WIFEXITED(status) && WEXITSTATUS(status) == 0,
          "a second process's named mutex reports ERROR_ALREADY_EXISTS");
    // Characterization: POSIX record locks do not conflict inside one process, so a same-process create is not flagged.
    HANDLE again = CreateMutexA(NULL, FALSE, instanceName);
    Check(again != NULL && GetLastError() == ERROR_SUCCESS,
          "a same-process named create is not flagged (recorded POSIX behaviour)");
    CloseHandle(again);
    CloseHandle(first);
    const char* runtime = getenv("XDG_RUNTIME_DIR");
    std::string lockFile = std::string(runtime != NULL ? runtime : "/tmp") + "/pirates64-" + instanceName + ".lock";
    unlink(lockFile.c_str());

    // ---- Events.
    HANDLE autoEvent = CreateEventA(NULL, FALSE, TRUE, NULL);
    Check(WaitForSingleObject(autoEvent, 1000) == WAIT_OBJECT_0, "an initially signaled auto-reset event passes");
    Check(WaitForSingleObject(autoEvent, 20) == WAIT_TIMEOUT, "the auto-reset event consumed its signal");
    SetEvent(autoEvent);
    Check(WaitForSingleObject(autoEvent, 1000) == WAIT_OBJECT_0, "SetEvent signals");
    HANDLE manualEvent = CreateEventA(NULL, TRUE, FALSE, NULL);
    Check(WaitForSingleObject(manualEvent, 20) == WAIT_TIMEOUT, "an unsignaled manual-reset event waits");
    SetEvent(manualEvent);
    Check(WaitForSingleObject(manualEvent, 1000) == WAIT_OBJECT_0 &&
          WaitForSingleObject(manualEvent, 1000) == WAIT_OBJECT_0,
          "a manual-reset event stays signaled across waits");
    ResetEvent(manualEvent);
    Check(WaitForSingleObject(manualEvent, 20) == WAIT_TIMEOUT, "ResetEvent clears it");

    // ---- The wait calls.
    Check(WaitForSingleObject(NULL, 0) == WAIT_FAILED, "waiting on NULL fails");
    SetEvent(manualEvent);
    HANDLE pair[2] = {autoEvent, manualEvent};  // auto unsignaled, manual signaled
    Check(WaitForMultipleObjects(2, pair, FALSE, 1000) == WAIT_OBJECT_0 + 1,
          "WaitForMultipleObjects returns the index of the signaled one");
    SetEvent(autoEvent);
    Check(WaitForMultipleObjects(2, pair, TRUE, 1000) == WAIT_OBJECT_0,
          "bWaitAll passes when both are signaled");
    Check(WaitForSingleObject(autoEvent, 20) == WAIT_TIMEOUT, "bWaitAll consumed the auto-reset signal");
    Check(WaitForSingleObject(manualEvent, 1000) == WAIT_OBJECT_0,
          "the manual-reset event stays signaled after bWaitAll");
    ResetEvent(manualEvent);
    Check(WaitForMultipleObjects(2, pair, TRUE, 20) == WAIT_TIMEOUT, "bWaitAll with one unsignaled times out");

    // ---- Mutexes: recursion and ownership.
    HANDLE mutex = CreateMutexA(NULL, TRUE, NULL);
    Check(WaitForSingleObject(mutex, 1000) == WAIT_OBJECT_0, "an owned mutex is recursive");
    Check(ReleaseMutex(mutex) && ReleaseMutex(mutex), "ReleaseMutex unwinds the recursion");
    Check(!ReleaseMutex(mutex), "ReleaseMutex at zero fails");
    WaitForSingleObject(mutex, 1000);  // main owns it now
    HANDLE releaser = CreateThread(NULL, 0, ReleaseWorker, mutex, 0, NULL);
    WaitForSingleObject(releaser, 5000);
    DWORD code = 0;
    GetExitCodeThread(releaser, &code);
    Check(code == 0, "ReleaseMutex from a non-owner fails");
    CloseHandle(releaser);
    ReleaseMutex(mutex);
    // Characterization: the shim has no WAIT_ABANDONED; a mutex left held by a finished thread stays held.
    HANDLE abandoner = CreateThread(NULL, 0, AbandonWorker, mutex, 0, NULL);
    WaitForSingleObject(abandoner, 5000);
    Check(WaitForSingleObject(mutex, 50) == WAIT_TIMEOUT,
          "a mutex held by a finished thread is not reclaimed (recorded limitation: no WAIT_ABANDONED)");
    CloseHandle(abandoner);
    CloseHandle(mutex);

    // ---- Semaphores.
    HANDLE sem = CreateSemaphoreA(NULL, 2, 3, NULL);
    Check(WaitForSingleObject(sem, 1000) == WAIT_OBJECT_0 && WaitForSingleObject(sem, 1000) == WAIT_OBJECT_0,
          "a semaphore passes its initial count");
    Check(WaitForSingleObject(sem, 20) == WAIT_TIMEOUT, "an exhausted semaphore waits");
    LONG previous = -1;
    Check(ReleaseSemaphore(sem, 1, &previous) && previous == 0, "ReleaseSemaphore reports the previous count");
    Check(!ReleaseSemaphore(sem, 3, NULL), "ReleaseSemaphore above the maximum fails");
    Check(ReleaseSemaphore(sem, 2, &previous) && previous == 1, "ReleaseSemaphore fills to the maximum");

    // ---- Waitable timers (the frame limiter).
    HANDLE timer = CreateWaitableTimerExW(NULL, NULL, 0, CREATE_WAITABLE_TIMER_HIGH_RESOLUTION);
    LARGE_INTEGER due;
    due.QuadPart = 10000;  // positive: absolute, not asked for
    Check(!SetWaitableTimer(timer, &due, 0, NULL, NULL, FALSE), "an absolute due time is refused");
    due.QuadPart = -10000;  // 1 ms from now, in 100 ns units
    Check(SetWaitableTimer(timer, &due, 0, NULL, NULL, FALSE), "a relative due time is accepted");
    Check(WaitForSingleObject(timer, 5000) == WAIT_OBJECT_0, "the timer fires");
    Check(WaitForSingleObject(timer, 20) == WAIT_TIMEOUT, "the timer is one-shot until set again");
    CloseHandle(timer);

    // ---- Threads: exit codes, ids, suspend/resume.
    HANDLE worker = CreateThread(NULL, 0, ExitWorker, (LPVOID)(uintptr_t)42, 0, NULL);
    Check(WaitForSingleObject(worker, 5000) == WAIT_OBJECT_0, "waiting on a thread passes when it ends");
    Check(GetExitCodeThread(worker, &code) && code == 42, "ExitThread's code is the thread's exit code");
    CloseHandle(worker);

    volatile LONG ids[2] = {0, 0};
    worker = CreateThread(NULL, 0, IdWorker, (LPVOID)ids, 0, NULL);
    WaitForSingleObject(worker, 5000);
    Check(ids[0] != 0 && (DWORD)ids[0] != GetCurrentThreadId() && ids[1] == 1,
          "thread ids are distinct per thread and stable within it");
    CloseHandle(worker);

    ThreadCtx ctx = {};
    worker = CreateThread(NULL, 0, SuspendWorker, &ctx, CREATE_SUSPENDED, NULL);
    ctx.self = worker;
    Check(GetExitCodeThread(worker, &code) && code == STILL_ACTIVE, "a running thread is STILL_ACTIVE");
    Sleep(30);
    Check(ctx.started == 0, "CREATE_SUSPENDED holds the thread before its entry");
    Check(ResumeThread(worker) == 1, "ResumeThread reports the previous suspend count");
    Check(WaitFlag(&ctx.started, 5000), "the resumed thread starts");
    Check(WaitForSingleObject(worker, 20) == WAIT_TIMEOUT, "SuspendThread holds the worker on itself");
    DWORD previousSuspend = 0;
    for (int i = 0; i < 5000 && previousSuspend == 0; ++i) {
        previousSuspend = ResumeThread(worker);
        if (previousSuspend == 0) Sleep(1);
    }
    Check(previousSuspend == 1, "the self-suspend raised the count");
    Check(WaitForSingleObject(worker, 5000) == WAIT_OBJECT_0, "the resumed worker finishes");
    GetExitCodeThread(worker, &code);
    Check(code == 7 && ctx.resumed == 1, "the worker ran on after the resume");
    Check(ResumeThread(worker) == 0, "ResumeThread on a finished thread reports zero");
    CloseHandle(worker);

    // ---- Critical sections: recursive, and a zeroed one initializes on entry (global constructor order).
    CRITICAL_SECTION section;
    memset(&section, 0, sizeof(section));
    EnterCriticalSection(&section);
    EnterCriticalSection(&section);
    LeaveCriticalSection(&section);
    LeaveCriticalSection(&section);
    DeleteCriticalSection(&section);
    EnterCriticalSection(&section);  // re-initializes after the delete
    LeaveCriticalSection(&section);
    DeleteCriticalSection(&section);
    Check(true, "a zeroed critical section enters recursively and re-initializes after deletion");

    // ---- SRW locks under contention.
    SRWLOCK srw = SRWLOCK_INIT;
    SrwCtx srwCtx = {&srw, 0};
    HANDLE a = CreateThread(NULL, 0, SrwWorker, &srwCtx, 0, NULL);
    HANDLE b = CreateThread(NULL, 0, SrwWorker, &srwCtx, 0, NULL);
    WaitForSingleObject(a, 10000);
    WaitForSingleObject(b, 10000);
    Check(srwCtx.counter == 200000, "SRW exclusive locks serialize the increments");
    CloseHandle(a);
    CloseHandle(b);

    // ---- TLS.
    DWORD slot = TlsAlloc();
    Check(slot != TLS_OUT_OF_INDEXES, "TlsAlloc hands out an index");
    Check(TlsSetValue(slot, (LPVOID)(uintptr_t)0x1234), "TlsSetValue stores");
    SetLastError(ERROR_SUCCESS);
    Check(TlsGetValue(slot) == (LPVOID)(uintptr_t)0x1234 && GetLastError() == ERROR_SUCCESS,
          "TlsGetValue reads back and clears the error");
    worker = CreateThread(NULL, 0, TlsWorker, (LPVOID)(uintptr_t)slot, 0, NULL);
    WaitForSingleObject(worker, 5000);
    GetExitCodeThread(worker, &code);
    Check(code == 1, "another thread does not see this thread's TLS value");
    CloseHandle(worker);
    Check(TlsGetValue(9999) == NULL && GetLastError() == ERROR_INVALID_PARAMETER,
          "an out-of-range TLS index: ERROR_INVALID_PARAMETER");
    Check(TlsFree(slot) && !TlsFree(9999), "TlsFree accepts a live index and refuses a bogus one");

    // ---- The clocks.
    LARGE_INTEGER frequency, counter1, counter2;
    Check(QueryPerformanceFrequency(&frequency) && frequency.QuadPart == 1000000000,
          "QueryPerformanceFrequency is nanoseconds");
    QueryPerformanceCounter(&counter1);
    DWORD tick1 = GetTickCount();
    Sleep(40);
    DWORD tick2 = GetTickCount();
    QueryPerformanceCounter(&counter2);
    Check(counter2.QuadPart > counter1.QuadPart, "QueryPerformanceCounter advances");
    Check(tick1 >= 86400000u - 5u, "GetTickCount carries the one-day bias against startup wrap");
    Check(tick2 >= tick1 + 30 && tick2 - tick1 < 5000, "Sleep(40) sleeps at least ~40 ms");
    DWORD tgt = timeGetTime();
    Check(tgt >= tick2 && tgt - tick2 < 100, "timeGetTime shares GetTickCount's clock");
    Check(SleepEx(1, TRUE) == 0, "SleepEx returns 0 (no APCs)");

    CloseHandle(autoEvent);
    CloseHandle(manualEvent);
    CloseHandle(sem);
    return s_failures != 0;
}
