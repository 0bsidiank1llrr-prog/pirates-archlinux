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

#ifndef NID3DXEFFECTLOADER_H
#define NID3DXEFFECTLOADER_H

#include <NiMain.h>

class NiShaderLibraryDesc;
class NiD3DXEffectShaderLibrary;

class NiD3DXEffectLoader
{
protected:
    NiD3DXEffectLoader();
    ~NiD3DXEffectLoader();

public:
    static NiD3DXEffectLoader* Create();
    static void Destroy();

    bool LoadAllD3DXEffectFiles(NiD3DXEffectShaderLibrary* pkLibrary, 
        const char* pcDirectory, bool bRecurseDirectories);

#if defined(_DX8) || defined(_DX9)
    static void* CreateEffectFromFile_DX9(void* pvD3DDevice,
        const char* pcShaderPath, unsigned int uiCreationFlags, 
        char*& pcError);
    static void* CreateEffectCompilerFromFile_DX9(const char* pcShaderPath, 
        unsigned int uiCreationFlags, char*& pcError);

    static void* CreateEffectFromCode_DX9(void* pvD3DDevice, void* pvCode, 
        unsigned int uiCodeSize, unsigned int uiCreationFlags, 
        char*& pcError);
    static void* CreateEffectCompilerFromCode_DX9(void* pvCode, 
        unsigned int uiCodeSize, unsigned int uiCreationFlags, char*& pcError);
#endif  //#if defined(_DX9)

protected:
    unsigned int GetD3DXEffectFileCount();
    const char* GetFirstD3DXEffectFile();
    const char* GetNextD3DXEffectFile();

    void FindAllD3DXEffectFiles(const char* pcDirectory, 
        bool bRecurseDirectories);
    unsigned int FindAllD3DXEffectFilesInDirectory(const char* pcDirectory, 
        const char* pcExt, bool bRecurseDirectories, 
        NiTPointerList<char*>* pkFileList);

    bool ProcessD3DXEffectFile(const char* pcFilename, const char* pcExt,
        NiTPointerList<char*>* pkFileList);

    bool LoadAllD3DXEffectFiles(NiD3DXEffectShaderLibrary* pkLibrary);

    static NiD3DXEffectLoader* ms_pkLoader;

    NiTListIterator m_kD3DXEffectListIter;
    NiTPointerList<char*> m_kD3DXEffectList;
};

#endif  //NID3DXEFFECTLOADER_H
