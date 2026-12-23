#include "render/FramePacing.h"

#ifdef PIRATES_MODERN
#include <NiDX9Renderer.h>
#include <stdio.h>
#include <windows.h>

#include "render/Renderer.h"

bool g_bVsync = true;
int g_frameRateLimit = 0;

const int g_frameRateLimitChoices[FRAME_RATE_LIMIT_CHOICES] = {0, 30, 60, 90, 120, 144, 165, 240};

static const int s_minFrameRateLimit = 10;
static const int s_maxFrameRateLimit = 1000;

int ToFrameRateLimit(int value) {
    if (value <= 0) {
        return 0;
    }
    return value < s_minFrameRateLimit ? s_minFrameRateLimit
           : value > s_maxFrameRateLimit ? s_maxFrameRateLimit : value;
}

const char* GetFrameRateLimitName(int limit) {
    static char s_name[16];
    if (limit <= 0) {
        return "Unlimited";
    }
    sprintf(s_name, "%d", limit);
    return s_name;
}

void SetVsync(bool on) {
    g_bVsync = on;
    if (g_spRenderer != NULL) {
        g_spRenderer->SetPresentationInterval(on ? NiDX9Renderer::PRESENT_INTERVAL_ONE
                                             : NiDX9Renderer::PRESENT_INTERVAL_IMMEDIATE);
    }
}

// The schedule runs on the performance counter: each frame is due a period after the last one was due, so the rate
// does not drift with how late each wait wakes. A frame that comes more than a period late starts the schedule
// again from now (no burst of short frames to catch up). The wait sleeps on a high-resolution timer to within about a
// millisecond of the time, then spins the rest.
void LimitFrameRate() {
    static LARGE_INTEGER s_frequency;
    static long long s_due;
    static HANDLE s_timer;
    static bool s_timerTried;
    if (g_frameRateLimit <= 0) {
        s_due = 0;
        return;
    }
    if (s_frequency.QuadPart == 0) {
        QueryPerformanceFrequency(&s_frequency);
    }
    if (!s_timerTried) {
        s_timerTried = true;
        s_timer = CreateWaitableTimerExW(NULL, NULL, CREATE_WAITABLE_TIMER_HIGH_RESOLUTION, TIMER_ALL_ACCESS);
    }
    long long period = s_frequency.QuadPart / g_frameRateLimit;
    LARGE_INTEGER now;
    QueryPerformanceCounter(&now);
    if (s_due == 0 || now.QuadPart - s_due > period) {
        s_due = now.QuadPart + period;
        return;
    }
    long long sleepMargin = s_frequency.QuadPart / 1000;
    long long remaining = s_due - now.QuadPart;
    if (remaining > sleepMargin * 2) {
        long long sleepTicks = remaining - sleepMargin;
        if (s_timer != NULL) {
            LARGE_INTEGER dueTime;
            dueTime.QuadPart = -(sleepTicks * 10000000 / s_frequency.QuadPart);
            if (SetWaitableTimer(s_timer, &dueTime, 0, NULL, NULL, FALSE)) {
                WaitForSingleObject(s_timer, INFINITE);
            }
        } else {
            Sleep((DWORD)(sleepTicks * 1000 / s_frequency.QuadPart));
        }
    }
    do {
        YieldProcessor();
        QueryPerformanceCounter(&now);
    } while (now.QuadPart < s_due);
    s_due += period;
}
#endif
