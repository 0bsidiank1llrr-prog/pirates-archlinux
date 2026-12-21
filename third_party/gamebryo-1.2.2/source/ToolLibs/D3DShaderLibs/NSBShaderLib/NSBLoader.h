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

#ifndef NSBLOADER_H
#define NSBLOADER_H

#include <NiMain.h>

class NiShaderLibraryDesc;
class NSBShaderLibrary;

class NSBLoader
{
protected:
    NSBLoader();

public:
    ~NSBLoader();

    static NSBLoader* Create();
    static void Destroy();

    bool LoadAllNSBFiles(NSBShaderLibrary* pkLibrary, 
        const char* pszDirectory, bool bRecurseDirectories);

    unsigned int GetBinaryFileCount();
    const char* GetFirstBinaryFile();
    const char* GetNextBinaryFile();

protected:
    void FindAllNSBFiles(const char* pszDirectory, 
        bool bRecurseDirectories);
    unsigned int LoadAllNSBFilesInDirectory(const char* pszDirectory, 
        const char* pszExt, bool bRecurseDirectories, 
        NiTPointerList<char*>* pkFileList);

    bool ProcessNSBFile(const char* pszFilename, const char* pszExt,
        NiTPointerList<char*>* pkFileList);

    bool LoadAllNSBFiles(NSBShaderLibrary* pkLibrary);

    static NSBLoader* ms_pkLoader;

    NiTListIterator m_kBinaryListIter;
    NiTPointerList<char*> m_kBinaryList;
};

#endif  //NSBLOADER_H
