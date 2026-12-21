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

#ifndef NSBSHADERLIBRARY_H
#define NSBSHADERLIBRARY_H

#include "NSBShaderLibLibType.h"

#include <NSBShader.h>
#include <NiD3DShaderLibrary.h>
#include <NiTPointerList.h>

NiSmartPointer(NiShaderLibraryDesc);
NiSmartPointer(NSBShaderLibrary);

class NSBSHADERLIB_ENTRY NSBShaderLibrary : public NiD3DShaderLibrary
{
protected:
    NSBShaderLibrary();

public:
    virtual ~NSBShaderLibrary();

    static NSBShaderLibrary* Create(int iDirectoryCount, 
        char* pacDirectories[], bool bRecurseSubFolders);
    static void Shutdown();
    static NSBShaderLibrary* GetLibrary();

    virtual NiShader* GetShader(NiRenderer* pkRenderer, 
        const char* pacName, unsigned int uiImplementation);

    virtual NiShaderLibraryDesc* GetShaderLibraryDesc();

    // *** begin NDL internal use only ***
    virtual void SetShaderLibraryDesc(NiShaderLibraryDesc* pkLibDesc);

    bool InsertNSBShaderIntoList(NSBShader* pkNSBShader);
    unsigned int GetNSBShaderCount();
    NSBShader* GetNSBShader(const char* pacName);
    bool LoadNSBShaders(const char* pacDirectory, 
        bool bRecurseSubFolders);
    // *** end NDL internal use only ***

protected:
//    static NSBShaderLibraryPtr ms_spShaderLibrary;
    NiTPointerList<NSBShaderPtr> m_kNSBShaderList;
};

#endif  //NSBSHADERLIBRARY_H
