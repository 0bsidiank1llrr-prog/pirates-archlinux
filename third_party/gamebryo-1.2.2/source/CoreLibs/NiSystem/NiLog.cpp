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

#include "NiLog.h"

#ifndef NI_LOGGER_DISABLE

char NiLogger::ms_acBuffer[MAX_OUTPUT_LENGTH];
NiLogMessageOptions NiLogger::ms_akMessageOptions[NIMESSAGE_MAX_TYPES];
NiLogger::NiLogFile* NiLogger::ms_apkLogFile[MAX_NUM_LOGFILES];
unsigned int NiLogger::ms_uiLogFileCount = 0;
bool NiLogger::ms_bInitialize = true;

//---------------------------------------------------------------------------
NiLogMessageOptions::NiLogMessageOptions() : m_bOutputToDebugWindow(false), 
    m_iLogID(-1), m_bPrependTimestamp (false)
{
}
//---------------------------------------------------------------------------
NiLogger::NiLogger(int iMessageType, const char* pcFormat, ...)
{
    m_iMessageType = iMessageType;
    if(OkayToOutput() && pcFormat)
    {
#if defined(WIN32)
        EnterCriticalSection(GetCriticalSection());
#endif
        va_list kArgList;
        va_start( kArgList, pcFormat );

        FormatOutput(pcFormat, kArgList);

        va_end(kArgList);

        LogBuffer();
#if defined(WIN32)
        LeaveCriticalSection(GetCriticalSection());
#endif
    }

}
//---------------------------------------------------------------------------
NiLoggerDirect::NiLoggerDirect(int iLogID, const char* pcFormat, ...)
{
#if defined(WIN32)
    EnterCriticalSection(GetCriticalSection());
#endif
    m_iMessageType = NIMESSAGE_RESERVED_FOR_LOGDIRECT;
    ms_akMessageOptions[m_iMessageType].m_iLogID = iLogID; 

    va_list kArgList;
    va_start( kArgList, pcFormat );

    FormatOutput(pcFormat, kArgList);

    va_end(kArgList);

    LogBuffer();
#if defined(WIN32)
    LeaveCriticalSection(GetCriticalSection());
#endif
}
//---------------------------------------------------------------------------
bool NiLogger::OkayToOutput()
{
    return (m_iMessageType >= 0 && m_iMessageType < NIMESSAGE_MAX_TYPES && 
        (ms_akMessageOptions[m_iMessageType].m_bOutputToDebugWindow || 
        ms_akMessageOptions[m_iMessageType].m_iLogID != -1)); 
}
//---------------------------------------------------------------------------
void NiLogger::FormatOutput(const char* pcFormat, va_list kArgList)
{
    char* pcBuffer = ms_acBuffer;
    unsigned int uiMaxOutputLength = MAX_OUTPUT_LENGTH;

    if (ms_akMessageOptions[m_iMessageType].m_bPrependTimestamp)
    {
        // prepend optional timestamp
        sprintf(pcBuffer, "%f: ", NiGetCurrentTimeInSec());
        unsigned int uiTimestampStrlen = strlen(pcBuffer);
        uiMaxOutputLength -= uiTimestampStrlen;
        pcBuffer += uiTimestampStrlen;

    }

#if defined(WIN32) || defined(_XBOX)
    _vsnprintf(pcBuffer, uiMaxOutputLength, pcFormat, kArgList);
#elif defined(SN_TARGET_PS2)
    vsprintf(pcBuffer, pcFormat, kArgList);
#else   
    vsnprintf(pcBuffer, uiMaxOutputLength, pcFormat, kArgList);
#endif
    // snprintf does not terminate with a null character when it prints out 
    // characters to the stream, so we guarantee this behavior by
    // setting the last character to '\0' in all cases.
    pcBuffer[uiMaxOutputLength -1] = '\0';

}
//---------------------------------------------------------------------------
void NiLogger::LogBuffer()
{
    if (ms_akMessageOptions[m_iMessageType].m_bOutputToDebugWindow)
    {
#if defined(WIN32)
        OutputDebugStringA(ms_acBuffer);
#elif defined(NGC)
        OSReport(ms_acBuffer);
#elif defined(PS2)
        fputs(ms_acBuffer, stderr);
#endif
    }

#if !defined(NGC)
    if (ms_akMessageOptions[m_iMessageType].m_iLogID >= 0)
    {
        NiLogger::NiLogFile* pkLogFile =
            ms_apkLogFile[ms_akMessageOptions[m_iMessageType].m_iLogID];

        if (pkLogFile)
            pkLogFile->Log(ms_acBuffer);
    }
#endif
}

//---------------------------------------------------------------------------
void NiLogger::_SDMInit()
{
    ms_bInitialize = true;
    for (unsigned int uiLogFile = 0; uiLogFile < MAX_NUM_LOGFILES; 
        uiLogFile++)
    {
        // init log file slots to 0
        ms_apkLogFile[uiLogFile] = 0;        
    }

    NiLogBehavior::Get()->Initialize();

}
//---------------------------------------------------------------------------
void NiLogger::_SDMShutdown()
{
    CloseAllLogs();
#if defined(WIN32)
    DeleteCriticalSection(GetCriticalSection());
#endif
}
//---------------------------------------------------------------------------
#if defined(WIN32)
CRITICAL_SECTION* NiLogger::GetCriticalSection()
{
    static CRITICAL_SECTION kCriticalSection;
    if (ms_bInitialize)
    {
        InitializeCriticalSection(&kCriticalSection);
        ms_bInitialize = false;
    }
    return &kCriticalSection;
}
#endif
//---------------------------------------------------------------------------

int NiLogger::OpenLog(const char* pcFilename, OpenMode eOpenMode, 
    bool bFlushOnWrite, bool bCommitToDisk)
{
#if defined(NGC)
    // file writing not supported on NGC
    return -1;
#else
    if (ms_uiLogFileCount == NiLogger::MAX_NUM_LOGFILES)
    {
        // No available slots.
        return -1;
    }

    // Find an open slot
    int iSlot = 0;
    
    while (iSlot < NiLogger::MAX_NUM_LOGFILES)
    {
        if (NiLogger::ms_apkLogFile[iSlot] == 0)
        {
            // Found one.
            break;
        }
        iSlot++;
    }

    // Make sure we found one
    if (iSlot == NiLogger::MAX_NUM_LOGFILES)
    {
        // there are no slots available
        assert(!"NiLogger::OpenLog - no slots available.");
        return -1;
    }

    // Create the log file instance
    NiLogger::ms_apkLogFile[iSlot] = new NiLogFile(pcFilename, eOpenMode, 
        bFlushOnWrite, bCommitToDisk);
    if (NiLogger::ms_apkLogFile[iSlot] == 0)
    {
        // Failed to create the file!
        return -1;
    }

    NiLogger::ms_uiLogFileCount++;

    return iSlot;
#endif // defined(NGC)
}
//---------------------------------------------------------------------------
void NiLogger::CloseLog(int iLogID)
{
#if !defined(NGC)
    if (iLogID >= 0 && iLogID < NiLogger::MAX_NUM_LOGFILES && 
        NiLogger::ms_apkLogFile[iLogID])
    {
        delete NiLogger::ms_apkLogFile[iLogID];
        NiLogger::ms_apkLogFile[iLogID] = 0;
        NiLogger::ms_uiLogFileCount--;
    }
#endif
}
//---------------------------------------------------------------------------
void NiLogger::CloseAllLogs()
{
#if !defined(NGC)
    for (unsigned int uiLogID = 0; uiLogID < NiLogger::MAX_NUM_LOGFILES; 
        uiLogID++)
    {
        delete NiLogger::ms_apkLogFile[uiLogID];
        NiLogger::ms_apkLogFile[uiLogID] = 0;
    }
    NiLogger::ms_uiLogFileCount = 0;
#endif
}
//---------------------------------------------------------------------------
int NiLogger::UnixToDos(char* pcString)
{
    // printf formatting may be unix or dos depending on platform.
    // This function may be used to convert the string to dos
    // format.

    // It reformats in a temporary buffer and then copies the temporary
    // buffer over the original one.
    char acTempBuffer[MAX_OUTPUT_LENGTH];

    const char cLF = 0x0A;
    const char cCR = 0x0D;

    char cPrevChar = '\0';
    char* pcChar = &pcString[0];

    int iNewLength = 0;

    while (*pcChar != '\0')
    {
        if (( *pcChar == cLF) && ( cPrevChar != cCR) && 
            iNewLength < MAX_OUTPUT_LENGTH-3)
        {
            acTempBuffer[iNewLength++] = cCR;
            acTempBuffer[iNewLength++] = cLF;
        }
        else if (iNewLength < MAX_OUTPUT_LENGTH-2)
        {
            acTempBuffer[iNewLength++] = *pcChar;
        }
        cPrevChar = *pcChar;
        pcChar++;
    }
    acTempBuffer[iNewLength] = '\0';
    
    strcpy(pcString, acTempBuffer);

    return iNewLength;
}
//---------------------------------------------------------------------------
#endif // #ifndef NI_LOGGER_DISABLE

