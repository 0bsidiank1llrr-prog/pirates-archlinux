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
// Precompiled Header
#include "NiD3DXEffectShaderLibPCH.h"

#include "NiD3DXEffectLoader.h"
#include "NiD3DXEffectFactory.h"
#include "NiD3DXEffectShaderLibrary.h"

#include <NiD3DUtility.h>
#include <NiShaderLibraryDesc.h>

//---------------------------------------------------------------------------
NiD3DXEffectLoader* NiD3DXEffectLoader::ms_pkLoader = 0;

//---------------------------------------------------------------------------
NiD3DXEffectLoader::NiD3DXEffectLoader()
{
    m_kD3DXEffectList.RemoveAll();
}
//---------------------------------------------------------------------------
NiD3DXEffectLoader::~NiD3DXEffectLoader()
{
    m_kD3DXEffectListIter = m_kD3DXEffectList.GetHeadPos();
    while (m_kD3DXEffectListIter)
    {
        char* pcName = m_kD3DXEffectList.GetNext(m_kD3DXEffectListIter);
        if (pcName)
            delete [] pcName;
    }
    m_kD3DXEffectList.RemoveAll();
}
//---------------------------------------------------------------------------
NiD3DXEffectLoader* NiD3DXEffectLoader::Create()
{
    if (ms_pkLoader)
    {
        NiTListIterator kIter = ms_pkLoader->m_kD3DXEffectList.GetHeadPos();
        while (kIter)
        {
            char* pcName = ms_pkLoader->m_kD3DXEffectList.GetNext(kIter);
            if (pcName)
                delete[] pcName;
        }
        ms_pkLoader->m_kD3DXEffectList.RemoveAll();
    }
    else
    {
        ms_pkLoader = new NiD3DXEffectLoader();
    }

    return ms_pkLoader;
}
//---------------------------------------------------------------------------
void NiD3DXEffectLoader::Destroy()
{
    if (ms_pkLoader)
        delete ms_pkLoader;

    ms_pkLoader = 0;
}
//---------------------------------------------------------------------------
bool NiD3DXEffectLoader::LoadAllD3DXEffectFiles(
    NiD3DXEffectShaderLibrary* pkLibrary, const char* pcDirectory, 
    bool bRecurseSubDirs)
{
    FindAllD3DXEffectFiles(pcDirectory, bRecurseSubDirs);
    if (!LoadAllD3DXEffectFiles(pkLibrary))
        return false;

    return true;
}
//---------------------------------------------------------------------------
unsigned int NiD3DXEffectLoader::GetD3DXEffectFileCount()
{
    return m_kD3DXEffectList.GetSize();
}
//---------------------------------------------------------------------------
const char* NiD3DXEffectLoader::GetFirstD3DXEffectFile()
{
    m_kD3DXEffectListIter = m_kD3DXEffectList.GetHeadPos();
    
    if (m_kD3DXEffectListIter)
        return m_kD3DXEffectList.GetNext(m_kD3DXEffectListIter);
    return 0;
}
//---------------------------------------------------------------------------
const char* NiD3DXEffectLoader::GetNextD3DXEffectFile()
{
    if (m_kD3DXEffectListIter)
        return m_kD3DXEffectList.GetNext(m_kD3DXEffectListIter);
    return 0;
}
//---------------------------------------------------------------------------
void NiD3DXEffectLoader::FindAllD3DXEffectFiles(const char* pcDirectory, 
    bool bRecurseDirectories)
{
    FindAllD3DXEffectFilesInDirectory(pcDirectory, ".FX", bRecurseDirectories,
        &m_kD3DXEffectList);
}
//---------------------------------------------------------------------------
unsigned int NiD3DXEffectLoader::FindAllD3DXEffectFilesInDirectory(
    const char* pcDirectory, const char* pcExt, bool bRecurseDirectories, 
    NiTPointerList<char*>* pkFileList)
{
    if (!pcDirectory || (strcmp(pcDirectory, "") == 0))
        return 0;
    if (!pcExt || (strcmp(pcExt, "") == 0))
        return 0;

    char acFilePath[_MAX_PATH];
    strncpy(acFilePath, pcDirectory, _MAX_PATH);
    int iLen = strlen(acFilePath);
    if ((acFilePath[iLen - 1] != '\\') && (acFilePath[iLen - 1] != '/'))
    {
        acFilePath[iLen] = '\\';
        acFilePath[iLen + 1] = 0;
    }

    char acFileName[_MAX_PATH];
    strcpy(acFileName, pcDirectory);
    iLen = strlen(acFileName);
    if ((acFileName[iLen - 1] != '\\') && (acFileName[iLen - 1] != '/'))
    {
        acFileName[iLen] = '\\';
        acFileName[iLen + 1] = 0;
    }

    // This will cover the case when the directory is a mapped network
    // drive...
    strcat(acFileName, "*");

    unsigned int uiCount = 0;
    bool bDone = false;
    char acFileName2[_MAX_PATH];

    WIN32_FIND_DATA wfd;
    memset(&wfd, 0, sizeof(WIN32_FIND_DATA));
    HANDLE hFile = FindFirstFile(acFileName, &wfd);

    if (INVALID_HANDLE_VALUE != hFile)
    {
        strcpy(acFileName2, acFilePath);
        strcat(acFileName2, wfd.cFileName);

        while (!bDone)
        {
            strcpy(acFileName2, acFilePath);
            strcat(acFileName2, wfd.cFileName);

            if (hFile == INVALID_HANDLE_VALUE)
            {
                DWORD dwLastErr = GetLastError();
                NiD3DUtility::Log("Invalid handle on FindXXXXXFile\n");
                bDone = true;
            }
            else
            {
                DWORD dwAttrib = GetFileAttributes(acFileName2);
                if ((dwAttrib & FILE_ATTRIBUTE_DIRECTORY))
                {
                    if (strcmp(wfd.cFileName, "."))
                    {
                        if (strcmp(wfd.cFileName, ".."))
                        {
                            // If we are recursing... do it
                            if (bRecurseDirectories)
                            {
                                strcat(acFileName2, "\\");
                                NiD3DUtility::Log("    Recurse directory %s\n",
                                    acFileName2);
                                uiCount += FindAllD3DXEffectFilesInDirectory(
                                    acFileName2, pcExt, bRecurseDirectories,
                                    pkFileList);
                            }
                        }
                    }
                }
                else
                {
                    if (ProcessD3DXEffectFile(acFileName2, pcExt, pkFileList))
                        uiCount++;
                }
            }

            if (FindNextFile(hFile, &wfd) == false)
                bDone = true;
        }

        FindClose(hFile);
    }

    return uiCount;
}
//---------------------------------------------------------------------------
bool NiD3DXEffectLoader::ProcessD3DXEffectFile(const char* pcFilename, 
    const char* pcExt, NiTPointerList<char*>* pkFileList)
{
    if (!pcFilename || (strcmp(pcFilename, "") == 0))
        return false;

    char acExt[_MAX_EXT];

    NiD3DUtility::GetFileExtension(pcFilename, acExt, _MAX_EXT);
    if (stricmp(acExt, pcExt) == 0)
    {
        NiD3DUtility::Log("        Found %s File %s\n", pcExt, pcFilename);

        // Add it to the list
        char* pcNew = new char[strlen(pcFilename) + 1];
        assert(pcNew);

        strcpy(pcNew, pcFilename);

        pkFileList->AddTail(pcNew);
        return true;
    }

    return false;
}
//---------------------------------------------------------------------------
bool NiD3DXEffectLoader::LoadAllD3DXEffectFiles(
    NiD3DXEffectShaderLibrary* pkLibrary)
{
    const char* pcFile = GetFirstD3DXEffectFile();
    while (pcFile)
    {
        assert(pkLibrary);

        // Parse the name and see if it's in the list.
        char acFileName[_MAX_PATH];
        NiD3DUtility::GetFileName(pcFile, acFileName, _MAX_PATH);

        if (pkLibrary->GetD3DXEffectFile(acFileName))
        {
            NiD3DUtility::Log("%s (%s) already loaded?\n", 
                acFileName, pcFile);
        }
        else
        {
            NiD3DUtility::Log("Attempting to load %s\n", pcFile);

            NiD3DXEffectFile* pkD3DXEffectFile = 
                NiD3DXEffectFactory::CreateD3DXEffectFromFile(pcFile);
            if (pkD3DXEffectFile)
            {
                NiD3DUtility::Log("Loaded %s\n", pcFile);
                pkLibrary->InsertD3DXEffectFileIntoList(pkD3DXEffectFile);
            }
            else
            {
                NiD3DUtility::Log("Failed to load %s\n", pcFile);
            }
        }
        pcFile = GetNextD3DXEffectFile();
    }

    // Always return true, even if no files successfully loaded
    return true;
}
//---------------------------------------------------------------------------
