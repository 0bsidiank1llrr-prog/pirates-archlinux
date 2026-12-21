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
// The following copyright notice may not be removed.
#include "NiSystem.h"
static char NDLCopyRight[] NI_UNUSED =
    "Copyright 2005 Numerical Design, Ltd.";

#include "NiVersion.h"
static char acGamebryoVersion[] NI_UNUSED = 
    GAMEBRYO_MODULE_VERSION_STRING(NiSystem);

#include "NiFile.h"
#include <eekernel.h>

//---------------------------------------------------------------------------
static void NiAlarmHandler(int iAlarm, u_short usCount, void* pvArg);

void NiAlarmHandler(int iAlarm, u_short usCount, void* pvArg)
{
    int iThread = (int) pvArg;
    iWakeupThread(iThread);
    ExitHandler();
}

//---------------------------------------------------------------------------
void NiSleep(unsigned int uiMilliseconds)
{
    int iThread = GetThreadId();
    SetAlarm(16 * uiMilliseconds, NiAlarmHandler, (void*) iThread);
    SleepThread();
}

//---------------------------------------------------------------------------
float NiGetCurrentTimeInSec()
{
    unsigned int uiTime = NiGetPerformanceCounter();
    const float fMhz = 294912000.0f;
    static const float sfPeriod = UINT_MAX / fMhz;
    static float sfLastTime = 0.0f;
    static float sfTotalTime = 0.0f;

    float fCurrTime = uiTime / fMhz;
    float fNewTotal = sfTotalTime + ((fCurrTime >= sfLastTime) ?
        (fCurrTime - sfLastTime) : sfPeriod - (sfLastTime - fCurrTime));

    if (fNewTotal != sfTotalTime)
    {
        sfLastTime = fCurrTime;
        sfTotalTime = fNewTotal;
    }

    return sfTotalTime;
}
//---------------------------------------------------------------------------
int NiStricmp(const char* s1, const char* s2)
{
    return strcasecmp(s1, s2);
}
//---------------------------------------------------------------------------
int NiStrnicmp(const char* s1, const char* s2, size_t n)
{
    return strncasecmp(s1, s2, n);
}
//---------------------------------------------------------------------------
// _rotr operated on unsigned int (4 bytes on a PC).  So the non-Windows
// version should be 32 bits as well.
unsigned int NiRotr(unsigned int x, int n)
{
    // don't cast to unsigned int; we want a warning if the # of bits is wrong
    return (x >> n) | (x << (32 - n));
}
//---------------------------------------------------------------------------
void NiStandardizeFilePath(char* tmpPath)
{
}
//---------------------------------------------------------------------------
unsigned int NiGetFileSize (const char* pFilename)
{
    enum { MAX_LEN = 300 };
    char acName[MAX_LEN];
    assert(strlen(NiFile::GetFileLoadingPrefix()) + 
        strlen(pFilename) + 
        strlen(NiFile::GetFileLoadingSuffix()) < MAX_LEN);

    strcpy(acName, NiFile::GetFileLoadingPrefix());
    strcat(acName, pFilename);
    strcat(acName, NiFile::GetFileLoadingSuffix());
    
    unsigned int uiLen = 0;
    int iFileID = sceOpen(acName, SCE_RDONLY);
    if (iFileID >= 0)
    {
        unsigned int uiStart = sceLseek(iFileID, 0, SCE_SEEK_SET);
        unsigned int uiEnd = sceLseek(iFileID, 0, SCE_SEEK_END);
        uiLen = uiEnd - uiStart;
        sceClose(iFileID);
    }
    
    return uiLen;
}