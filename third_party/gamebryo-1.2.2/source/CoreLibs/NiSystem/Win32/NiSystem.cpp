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

#include "NiSystem.h"
#include "NiVersion.h"
#include "NiFile.h"

//---------------------------------------------------------------------------
// The following copyright notice may not be removed.
static char NDLCopyRight[] NI_UNUSED =
    "Copyright 2005 Numerical Design, Ltd.";
//---------------------------------------------------------------------------
static char acGamebryoVersion[] NI_UNUSED = 
    GAMEBRYO_MODULE_VERSION_STRING(NiSystem);
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------


//---------------------------------------------------------------------------
float NiGetCurrentTimeInSec()
{
    static bool bFirst = true;
    static LARGE_INTEGER freq;
    static LARGE_INTEGER initial;

    if (bFirst)
    {
        QueryPerformanceFrequency(&freq);
        QueryPerformanceCounter(&initial);
        bFirst = false;
    }

    LARGE_INTEGER counter;
    QueryPerformanceCounter(&counter);
    return (float)((long double)
        (counter.QuadPart - initial.QuadPart) / 
        (long double) freq.QuadPart);
}
//---------------------------------------------------------------------------
unsigned int NiGetPerformanceCounter()
{
    LARGE_INTEGER counter;

    QueryPerformanceCounter(&counter);
    return counter.LowPart;
}
//---------------------------------------------------------------------------
int NiStricmp(const char* s1, const char* s2)
{
    return stricmp(s1, s2);
}
//---------------------------------------------------------------------------
int NiStrnicmp(const char* s1, const char* s2, size_t n)
{
    return strnicmp(s1, s2, n);
}
//---------------------------------------------------------------------------
// _rotr operated on unsigned int (4 bytes on a PC).  So the non-Windows
// version should be 32 bits as well.
unsigned int NiRotr(unsigned int x, int n)
{
    return _rotr(x, n);
}
//---------------------------------------------------------------------------
// Convert a file path from Windows/Unix to Mac. 
void NiStandardizeFilePath(char* tmpPath)
{/**/}
//---------------------------------------------------------------------------
unsigned int NiGetFileSize (const char* pFilename)
{
    // get file statistics
    struct _stat info;
    int result = _stat(pFilename,&info);

    if ( result != 0 )
        // could not get statistics (maybe file does not exist)
        return 0;

    return int(info.st_size);
}
//---------------------------------------------------------------------------
