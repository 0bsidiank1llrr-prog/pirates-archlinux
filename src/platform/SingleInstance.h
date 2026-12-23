#ifndef PLATFORM_SINGLEINSTANCE_H
#define PLATFORM_SINGLEINSTANCE_H

#include <windows.h>

// Opens the named mutex; false if another instance already holds it, in which case that instance's window is
// brought to the front.
bool CheckSingleInstance(const char* mutexName, const char* windowClass, const char* windowName, HANDLE* mutex);

#endif
