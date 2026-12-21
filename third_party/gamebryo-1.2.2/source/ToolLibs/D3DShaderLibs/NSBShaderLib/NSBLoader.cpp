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
#include "NSBShaderLibPCH.h"

#include "NSBLoader.h"
#include "NSBShaderLibrary.h"

#include <NiD3DUtility.h>
#include <NiShaderLibraryDesc.h>

//---------------------------------------------------------------------------
NSBLoader* NSBLoader::ms_pkLoader = 0;

//---------------------------------------------------------------------------
NSBLoader::NSBLoader()
{
    m_kBinaryList.RemoveAll();
}
//---------------------------------------------------------------------------
NSBLoader::~NSBLoader()
{
    m_kBinaryListIter = m_kBinaryList.GetHeadPos();
    while (m_kBinaryListIter)
    {
        char* pszName = m_kBinaryList.GetNext(m_kBinaryListIter);
        if (pszName)
            delete [] pszName;
    }
    m_kBinaryList.RemoveAll();
}
//---------------------------------------------------------------------------
NSBLoader* NSBLoader::Create()
{
    if (!ms_pkLoader)
        ms_pkLoader = new NSBLoader();

    return ms_pkLoader;
}
//---------------------------------------------------------------------------
void NSBLoader::Destroy()
{
    if (ms_pkLoader)
        delete ms_pkLoader;

    ms_pkLoader = 0;
}
//---------------------------------------------------------------------------
bool NSBLoader::LoadAllNSBFiles(NSBShaderLibrary* pkLibrary, 
    const char* pszDirectory, bool bRecurseSubDirs)
{
    FindAllNSBFiles(pszDirectory, bRecurseSubDirs);
    if (!LoadAllNSBFiles(pkLibrary))
        return false;

    return true;
}
//---------------------------------------------------------------------------
unsigned int NSBLoader::GetBinaryFileCount()
{
    return m_kBinaryList.GetSize();
}
//---------------------------------------------------------------------------
const char* NSBLoader::GetFirstBinaryFile()
{
    m_kBinaryListIter = m_kBinaryList.GetHeadPos();
    
    if (m_kBinaryListIter)
        return m_kBinaryList.GetNext(m_kBinaryListIter);
    return 0;
}
//---------------------------------------------------------------------------
const char* NSBLoader::GetNextBinaryFile()
{
    if (m_kBinaryListIter)
        return m_kBinaryList.GetNext(m_kBinaryListIter);
    return 0;
}
//---------------------------------------------------------------------------
void NSBLoader::FindAllNSBFiles(const char* pszDirectory, 
    bool bRecurseDirectories)
{
    LoadAllNSBFilesInDirectory(pszDirectory, ".NSB", bRecurseDirectories,
        &m_kBinaryList);
}
//---------------------------------------------------------------------------
unsigned int NSBLoader::LoadAllNSBFilesInDirectory(const char* pszDirectory, 
    const char* pszExt, bool bRecurseDirectories, 
    NiTPointerList<char*>* pkFileList)
{
    if (!pszDirectory || (strcmp(pszDirectory, "") == 0))
        return 0;
    if (!pszExt || (strcmp(pszExt, "") == 0))
        return 0;

    unsigned int uiCount    = 0;
    char szFilePath[_MAX_PATH];

    strncpy(szFilePath, pszDirectory, _MAX_PATH);
    int iLen = strlen(szFilePath);
    if ((szFilePath[iLen - 1] != '\\') && (szFilePath[iLen - 1] != '/'))
    {
        szFilePath[iLen] = '\\';
        szFilePath[iLen + 1] = 0;
    }

    NiStandardizeFilePath(szFilePath);

    WIN32_FIND_DATA wfd ;
    HANDLE hFile = NULL;
    char szFileName[_MAX_PATH];
    char szFileName2[_MAX_PATH];
    DWORD dwAttrib;
    bool bDone = false;

    memset(&wfd, 0, sizeof(WIN32_FIND_DATA));

    strcpy(szFileName, pszDirectory);
    iLen = strlen(szFileName);
    if ((szFileName[iLen - 1] != '\\') && (szFileName[iLen - 1] != '/'))
    {
        szFileName[iLen] = '\\';
        szFileName[iLen + 1] = 0;
    }
    // This will cover the case when the directory is a mapped network
    // drive...
    strcat(szFileName, "*");

    NiStandardizeFilePath(szFileName);

    hFile = FindFirstFile(szFileName, &wfd);
    if (INVALID_HANDLE_VALUE != hFile)
    {
        strcpy(szFileName2, szFilePath);
        strcat(szFileName2, wfd.cFileName);

        NiStandardizeFilePath(szFileName2);

        while (!bDone)
        {
            strcpy(szFileName2, szFilePath);
            strcat(szFileName2, wfd.cFileName);

            if (hFile == INVALID_HANDLE_VALUE)
            {
                DWORD dwLastErr = GetLastError();
                NiD3DUtility::Log("Invalid handle on FindXXXXXFile\n");
                bDone = true;
            }
            else
            {
                dwAttrib = GetFileAttributes(szFileName2);
                if ((dwAttrib & FILE_ATTRIBUTE_DIRECTORY))
                {
                    if (strcmp(wfd.cFileName, "."))
                    {
                        if (strcmp(wfd.cFileName, ".."))
                        {
                            // If we are recursing... do it
                            if (bRecurseDirectories)
                            {
                                strcat(szFileName2, "\\");
                                NiD3DUtility::Log("    Recurse directory %s\n",
                                    szFileName2);
                                uiCount += LoadAllNSBFilesInDirectory(
                                    szFileName2, pszExt, bRecurseDirectories,
                                    pkFileList);
                            }
                        }
                    }
                }
                else
                {
                    if (ProcessNSBFile(szFileName2, pszExt, pkFileList))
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
bool NSBLoader::ProcessNSBFile(const char* pszFilename, const char* pszExt,
    NiTPointerList<char*>* pkFileList)
{
    if (!pszFilename || (strcmp(pszFilename, "") == 0))
        return false;

    char    szExt[_MAX_EXT];

    NiD3DUtility::GetFileExtension(pszFilename, szExt, _MAX_EXT);
    if (stricmp(szExt, pszExt) == 0)
    {
        NiD3DUtility::Log("        Found %s File %s\n", pszExt, pszFilename);

        // Add it to the list
        char* pszNew = new char[strlen(pszFilename) + 1];
        assert(pszNew);

        strcpy(pszNew, pszFilename);

        pkFileList->AddTail(pszNew);
        return true;
    }

    return false;
}
//---------------------------------------------------------------------------
bool NSBLoader::LoadAllNSBFiles(NSBShaderLibrary* pkLibrary)
{
    unsigned int uiSuccessCount = 0;
    bool bResult = true;

    const char* pszFile = GetFirstBinaryFile();
    while (pszFile)
    {
        assert(pkLibrary);

        // Parse the name and see if it's in the list.
        char szFileName[_MAX_PATH];
        NiD3DUtility::GetFileName(pszFile, szFileName, _MAX_PATH);

        if (pkLibrary->GetNSBShader(szFileName))
        {
            NiD3DUtility::Log("%s (%s) already loaded?\n", 
                szFileName, pszFile);
        }
        else
        {
            NiD3DUtility::Log("Attempting to load %s\n", pszFile);

            NSBShader* pkNSBShader = new NSBShader();
            if (pkNSBShader)
            {
                if (pkNSBShader->Load(pszFile))
                {
                    NiD3DUtility::Log("Loaded %s\n", pszFile);
                    pkLibrary->InsertNSBShaderIntoList(pkNSBShader);
                    uiSuccessCount++;
                }
                else
                {
                    NiD3DUtility::Log("Failed to load %s\n", pszFile);
                    delete pkNSBShader;
                    bResult = false;
                }
            }
            else
            {
                bResult = false;
            }
        }
        pszFile = GetNextBinaryFile();
    }

    if (uiSuccessCount)
        return true;

    return bResult;
}
//---------------------------------------------------------------------------
