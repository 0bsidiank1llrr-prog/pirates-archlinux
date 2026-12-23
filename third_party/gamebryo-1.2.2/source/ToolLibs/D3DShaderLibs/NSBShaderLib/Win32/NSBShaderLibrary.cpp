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

#include "NSBShaderLibrary.h"
#include "NSBLoader.h"
#include "NSBShader.h"
#include "NSBUtility.h"
#include <NiShaderLibraryDesc.h>
#include <NiD3DUtility.h>

//---------------------------------------------------------------------------
//NSBShaderLibraryPtr NSBShaderLibrary::ms_spShaderLibrary = 0;

//---------------------------------------------------------------------------
NSBShaderLibrary::NSBShaderLibrary() :
    NiD3DShaderLibrary("NSBShaderLib")
{
}
//---------------------------------------------------------------------------
NSBShaderLibrary::~NSBShaderLibrary()
{
    OutputDebugString("Releasing Binary Shaders!\n");

    m_kNSBShaderList.RemoveAll();
//    m_spShaderLibraryDesc = 0;
}
//---------------------------------------------------------------------------
NSBShaderLibrary* NSBShaderLibrary::Create(int iDirectoryCount, 
    char* pacDirectories[], bool bRecurseSubFolders) 
{
    NSBShaderLibrary* pkShaderLibrary = new NSBShaderLibrary();
    if (pkShaderLibrary)
    {
        for (int iCount = 0; iCount < iDirectoryCount; iCount++)
        {
            if (!pkShaderLibrary->LoadNSBShaders(
                pacDirectories[iCount], bRecurseSubFolders))
            {
                NiD3DUtility::Log("LoadNSBShaders failed on %s\n",
                    pacDirectories[iCount]);
            }
        }
    }

    if (pkShaderLibrary->GetNSBShaderCount() == 0)
    {
        delete pkShaderLibrary;
        pkShaderLibrary = 0;
    }

    return pkShaderLibrary;
}
//---------------------------------------------------------------------------
void NSBShaderLibrary::Shutdown()
{
//    ms_spShaderLibrary = 0;
}
//---------------------------------------------------------------------------
NSBShaderLibrary* NSBShaderLibrary::GetLibrary()
{
//    return ms_spShaderLibrary;
    assert(!"Who is calling this???");
    return 0;
}
//---------------------------------------------------------------------------
NiShaderLibraryDesc* NSBShaderLibrary::GetShaderLibraryDesc()
{
    // Set it up if it isn't???

    return NiD3DShaderLibrary::GetShaderLibraryDesc();
}
//---------------------------------------------------------------------------
void NSBShaderLibrary::SetShaderLibraryDesc(NiShaderLibraryDesc* pkDesc)
{
    NiD3DShaderLibrary::SetShaderLibraryDesc(pkDesc);
}
//---------------------------------------------------------------------------
NiShader* NSBShaderLibrary::GetShader(NiRenderer* pkRenderer, 
    const char* pacName, unsigned int uiImplementation)
{
    NiD3DRenderer* pkD3DRenderer = (NiD3DRenderer*)pkRenderer;

    NSBShader* pkNSBShader = GetNSBShader(pacName);
    if (pkNSBShader)
    {
        return (NiShader*)(pkNSBShader->GetD3DShader(pkD3DRenderer, 
            uiImplementation));
    }

    // Didn't exist? 
    return 0;
}
//---------------------------------------------------------------------------
bool NSBShaderLibrary::InsertNSBShaderIntoList(NSBShader* pkNSBShader)
{
    if (!pkNSBShader)
        return false;

    NSBShader* pkCheckShader = GetNSBShader(pkNSBShader->GetName());
    if (pkCheckShader)
    {
        NiD3DUtility::Log("Shader %s already in list??\n");
        return false;
    }

    m_kNSBShaderList.AddTail(pkNSBShader);

    // Add it to the description
    if (m_spShaderLibraryDesc == 0)
        m_spShaderLibraryDesc = new NiShaderLibraryDesc();
    if (m_spShaderLibraryDesc)
    {
        NiShaderDesc* pkDesc = pkNSBShader->GetShaderDesc();
        assert(pkDesc);
        m_spShaderLibraryDesc->AddShaderDesc(pkDesc);

        m_spShaderLibraryDesc->AddPixelShaderVersion(
            pkDesc->GetMinPixelShaderVersion());
        m_spShaderLibraryDesc->AddPixelShaderVersion(
            pkDesc->GetMaxPixelShaderVersion());
        m_spShaderLibraryDesc->AddVertexShaderVersion(
            pkDesc->GetMinVertexShaderVersion());
        m_spShaderLibraryDesc->AddVertexShaderVersion(
            pkDesc->GetMaxVertexShaderVersion());
        m_spShaderLibraryDesc->AddUserDefinedVersion(
            pkDesc->GetMinUserDefinedVersion());
        m_spShaderLibraryDesc->AddUserDefinedVersion(
            pkDesc->GetMaxUserDefinedVersion());
        m_spShaderLibraryDesc->AddPlatformFlags(
            pkDesc->GetPlatformFlags());
    }

    return true;
}
//---------------------------------------------------------------------------
unsigned int NSBShaderLibrary::GetNSBShaderCount()
{
    return m_kNSBShaderList.GetSize();
}
//---------------------------------------------------------------------------
NSBShader* NSBShaderLibrary::GetNSBShader(const char* pacName)
{
    NiTListIterator iter;

    iter = m_kNSBShaderList.GetHeadPos();
    while (iter)
    {
        NSBShader* pkNSBShader = m_kNSBShaderList.GetNext(iter);
        if (!pkNSBShader)
            continue;
        if (strcmp(pkNSBShader->GetName(), pacName) == 0)
        {
            // Found it
            return pkNSBShader;
        }
    }

    return 0;
}
//---------------------------------------------------------------------------
bool NSBShaderLibrary::LoadNSBShaders(const char* pacDirectory, 
    bool bRecurseSubFolders)
{
    bool bResult = true;

    NSBLoader* pkLoader = NSBLoader::Create();
    assert(pkLoader);

    bResult = pkLoader->LoadAllNSBFiles(this, pacDirectory, 
        bRecurseSubFolders);
    NSBLoader::Destroy();

    return bResult;
}
//---------------------------------------------------------------------------
