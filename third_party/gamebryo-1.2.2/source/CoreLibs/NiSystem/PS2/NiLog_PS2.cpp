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
    if (m_iFile >= 0)
    {
        Log("/******************************************************\n");
        char acMsg[256];
        sprintf(acMsg, "* %s - Log File Closed\n", m_acName);
        Log(acMsg);
        Log("******************************************************/\n");

        sceClose(m_iFile);
    }
    m_iFile = -1;
}
//---------------------------------------------------------------------------
bool NiLogger::NiLogFile::OpenFile(OpenMode eOpenMode, bool bCommitToDisk)
{
    int iMode;
    switch (eOpenMode)
    {
    case OPEN_APPEND:
        iMode = SCE_WRONLY | SCE_CREAT;
        break;
    case OPEN_OVERWRITE:
        iMode = SCE_WRONLY | SCE_CREAT | SCE_TRUNC;
        break;
    default:
        assert (!"NiLogger::OPEN_UNIQUENAME Not yet supported");
        m_iFile = -1;
        return false;
    }
    enum 
    { 
        MAX_LEN = 256 
    };
    char acName[MAX_LEN];
    assert(strlen(NiFile::GetFileLoadingPrefix()) + strlen(m_acName) +
        strlen(NiFile::GetFileLoadingSuffix()) < MAX_LEN);
    strcpy(acName, NiFile::GetFileLoadingPrefix());
    strcat(acName, m_acName);
    strcat(acName, NiFile::GetFileLoadingSuffix());

    m_iFile = sceOpen(acName, iMode);

    if (m_iFile < 0)
        return false;

    if (eOpenMode == OPEN_APPEND)
    {
        sceLseek(m_iFile, 0, SCE_SEEK_END);
    }

    Log("/******************************************************\n");
    char acMsg[256];
    sprintf(acMsg, "* %s - Log File Opened\n", m_acName);
    Log(acMsg);
    Log("******************************************************/\n");

    return true;
}
//---------------------------------------------------------------------------

void NiLogger::NiLogFile::Log(char* pcMessage)
{
    if (m_iFile < 0)
        return;

    int iBytesToWrite = UnixToDos(pcMessage);

    sceWrite(m_iFile, (void *) pcMessage, iBytesToWrite);
    // no equivalent to fflush on PS2 (?)
}
//---------------------------------------------------------------------------
void NiLogger::FlushAllLogs()
{
    // no equivalent to fflush on PS2 (?)
}
//---------------------------------------------------------------------------
#endif // #ifndef NI_LOGGER_DISABLE
//---------------------------------------------------------------------------

