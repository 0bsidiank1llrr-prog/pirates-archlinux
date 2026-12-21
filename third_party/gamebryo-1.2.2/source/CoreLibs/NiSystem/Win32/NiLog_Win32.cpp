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

//---------------------------------------------------------------------------
NiLogger::NiLogFile::NiLogFile(const char* pcName, OpenMode eOpenMode, 
    bool bFlushOnWrite, bool bCommitToDisk)
{
    assert(pcName);

    strcpy(m_acName, pcName);
    m_bFlushOnWrite = bFlushOnWrite;

    if (!OpenFile(eOpenMode, bCommitToDisk))
    {
        assert(!"NiLogger::NiLogFile::NiLogFile - Failed to open file!");
    }

}
//---------------------------------------------------------------------------
NiLogger::NiLogFile::~NiLogFile()
{
    CloseFile();
}
//---------------------------------------------------------------------------
void NiLogger::NiLogFile::CloseFile()
{
    if (m_pkFile)
    {
        Log("/******************************************************\n");
        char acMsg[256];
        sprintf(acMsg, "* %s - Log File Closed\n", m_acName);
        Log(acMsg);

#if defined(WIN32) && !defined(_XBOX)
        SYSTEMTIME kSysTime;

        GetSystemTime(&kSysTime);
        sprintf(acMsg, "*     %02d/%02d/%04d - %2d:%02d:%02d\n", 
            kSysTime.wMonth, kSysTime.wDay, kSysTime.wYear,
            kSysTime.wHour, kSysTime.wMinute, kSysTime.wSecond);
        Log(acMsg);
#endif  //#if defined(WIN32) && !defined(_XBOX)

        Log("******************************************************/\n");

        fclose(m_pkFile);
    }
    m_pkFile = 0;
}
//---------------------------------------------------------------------------
bool NiLogger::NiLogFile::OpenFile(OpenMode eOpenMode, bool bCommitToDisk)
{
    char acOpenMode[5];

    switch (eOpenMode)
    {
    case OPEN_APPEND:
        strcpy(acOpenMode, "a+t");
        break;
    case OPEN_OVERWRITE:
        strcpy(acOpenMode, "wt");
        break;
    default:
        assert (!"NiLogger::OPEN_UNIQUENAME Not yet supported");
        m_pkFile = 0;
        return false;
    }

    if (bCommitToDisk)
        strcat(acOpenMode, "c");

    m_pkFile = fopen(m_acName, acOpenMode);
    
    if (!m_pkFile)
        return false;

    Log("/******************************************************\n");
    char acMsg[256];
    sprintf(acMsg, "* %s - Log File Opened\n", m_acName);
    Log(acMsg);
#if defined(WIN32) && !defined(_XBOX)
    SYSTEMTIME kSysTime;

    GetSystemTime(&kSysTime);
    sprintf(acMsg, "*     %02d/%02d/%04d - %2d:%02d:%02d\n", 
        kSysTime.wMonth, kSysTime.wDay, kSysTime.wYear,
        kSysTime.wHour, kSysTime.wMinute, kSysTime.wSecond);
    Log(acMsg);
#endif  //#if defined(WIN32) && !defined(_XBOX)
    Log("******************************************************/\n");

    return true;
}
//---------------------------------------------------------------------------

void NiLogger::NiLogFile::Log(char* pcMessage)
{
    if (!m_pkFile)
        return;

    fwrite(pcMessage, sizeof(char), strlen(pcMessage), m_pkFile);
    if (m_bFlushOnWrite)
        fflush(m_pkFile);
}
//---------------------------------------------------------------------------
void NiLogger::FlushAllLogs()
{
    for (unsigned int uiLogID = 0; uiLogID < NiLogger::MAX_NUM_LOGFILES; 
        uiLogID++)
    {
        if (NiLogger::ms_apkLogFile[uiLogID])
            fflush(NiLogger::ms_apkLogFile[uiLogID]->m_pkFile);
    }
}
//---------------------------------------------------------------------------
#endif // #ifndef NI_LOGGER_DISABLE
//---------------------------------------------------------------------------

