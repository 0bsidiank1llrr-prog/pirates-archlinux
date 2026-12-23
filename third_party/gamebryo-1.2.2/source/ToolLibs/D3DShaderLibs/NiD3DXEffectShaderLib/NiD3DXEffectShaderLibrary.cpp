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

#include "NiD3DXEffectShaderLibrary.h"
#include "NiD3DXEffectFactory.h"
#include "NiD3DXEffectFile.h"
#include "NiD3DXEffectLoader.h"
#include "NiD3DXEffectTechnique.h"
#include "NiD3DXEffectTechniqueSet.h"
#include <NiShaderLibraryDesc.h>
#include <NiD3DUtility.h>

//---------------------------------------------------------------------------
NiD3DXEffectShaderLibrary::NiD3DXEffectShaderLibrary() :
    NiD3DShaderLibrary("NiD3DXEffectShaderLib")
{
}
//---------------------------------------------------------------------------
NiD3DXEffectShaderLibrary::~NiD3DXEffectShaderLibrary()
{
    NiOutputDebugString("Releasing D3DXEffect Shaders!\n");

    NiTListIterator kIter = m_kD3DXEffectFileList.GetHeadPos();
    while (kIter)
    {
        NiD3DXEffectFile* pkFile = m_kD3DXEffectFileList.RemovePos(kIter);
        delete pkFile;
    }
}
//---------------------------------------------------------------------------
NiD3DXEffectShaderLibrary* NiD3DXEffectShaderLibrary::Create(
    NiD3DRenderer* pkD3DRenderer, int iDirectoryCount, char* apcDirectories[], 
    bool bRecurseSubFolders) 
{
#if defined(_DX8) || defined(_DX9)
    if (pkD3DRenderer == NULL && 
        NiD3DXEffectFactory::GetApplicationInstance() == NULL)
    {
        return NULL;
    }
#endif //#if defined(_DX8) || defined(_DX9)

    NiD3DXEffectShaderLibrary* pkShaderLibrary = 
        new NiD3DXEffectShaderLibrary();

    pkShaderLibrary->SetRenderer(pkD3DRenderer);

    if (pkShaderLibrary)
    {
        for (int i = 0; i < iDirectoryCount; i++)
        {
            bool bSuccess = pkShaderLibrary->LoadD3DXEffectFiles(
                apcDirectories[i], bRecurseSubFolders);
            if (!bSuccess)
            {
                NiD3DUtility::Log("LoadD3DXEffectFiles failed on %s\n",
                    apcDirectories[i]);
            }
        }

        if (pkShaderLibrary->GetD3DXEffectFileCount() == 0)
        {
            delete pkShaderLibrary;
            pkShaderLibrary = 0;
        }
    }

    return pkShaderLibrary;
}
//---------------------------------------------------------------------------
void NiD3DXEffectShaderLibrary::Shutdown()
{ /* */ }
//---------------------------------------------------------------------------
NiShaderLibraryDesc* NiD3DXEffectShaderLibrary::GetShaderLibraryDesc()
{
    return NiD3DShaderLibrary::GetShaderLibraryDesc();
}
//---------------------------------------------------------------------------
void NiD3DXEffectShaderLibrary::SetShaderLibraryDesc(
    NiShaderLibraryDesc* pkDesc)
{
    NiD3DShaderLibrary::SetShaderLibraryDesc(pkDesc);
}
//---------------------------------------------------------------------------
void NiD3DXEffectShaderLibrary::SetRenderer(NiD3DRenderer* pkRenderer)
{
    if (m_pkD3DRenderer != pkRenderer)
    {
        NiD3DShaderLibrary::SetRenderer(pkRenderer);

        // this will mark all existing D3DXEffect objects as invalid
        NiD3DXEffectFactory::SetD3DRenderer(pkRenderer);
    }
}
//---------------------------------------------------------------------------
NiShader* NiD3DXEffectShaderLibrary::GetShader(NiRenderer* pkRenderer, 
    const char* pcName, unsigned int uiImplementation)
{
    assert (NiIsKindOf(NiD3DRenderer, pkRenderer));
    SetRenderer((NiD3DRenderer*)pkRenderer);

    NiD3DXEffectFile* pkFile = NULL;
    if (!m_kD3DXEffectTechniqueMap.GetAt(pcName, pkFile) || pkFile == NULL)
        return NULL;

    return (NiShader*)pkFile->GetD3DShader((NiD3DRenderer*)pkRenderer, pcName, 
        uiImplementation);
}
//---------------------------------------------------------------------------
bool NiD3DXEffectShaderLibrary::InsertD3DXEffectFileIntoList(
    NiD3DXEffectFile* pkD3DXEffectFile)
{
    if (!pkD3DXEffectFile)
        return false;

    NiD3DXEffectFile* pkCheckFile = GetD3DXEffectFile(
        pkD3DXEffectFile->GetName());
    if (pkCheckFile)
    {
        NiD3DUtility::Log("File %s already in list??\n", 
            pkD3DXEffectFile->GetName());
        return false;
    }

    m_kD3DXEffectFileList.AddTail(pkD3DXEffectFile);

    // Add it to the description
    if (m_spShaderLibraryDesc == 0)
        m_spShaderLibraryDesc = new NiShaderLibraryDesc();
    assert (m_spShaderLibraryDesc);

    NiShaderDesc* pkDesc = pkD3DXEffectFile->GetFirstShaderDesc();
    while (pkDesc)
    {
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
        
        pkDesc = pkD3DXEffectFile->GetNextShaderDesc();
    };

    NiD3DXEffectTechnique* pkTech = pkD3DXEffectFile->GetFirstTechnique();
    while (pkTech)
    {
        m_kD3DXEffectTechniqueMap.SetAt(pkTech->GetName(), pkD3DXEffectFile);
        pkTech = pkD3DXEffectFile->GetNextTechnique();
    }

    return true;
}
//---------------------------------------------------------------------------
unsigned int NiD3DXEffectShaderLibrary::GetD3DXEffectFileCount()
{
    return m_kD3DXEffectFileList.GetSize();
}
//---------------------------------------------------------------------------
NiD3DXEffectFile* NiD3DXEffectShaderLibrary::GetD3DXEffectFile(
    const char* pcName)
{
    NiTListIterator kIter = m_kD3DXEffectFileList.GetHeadPos();
    while (kIter)
    {
        NiD3DXEffectFile* pkFile = m_kD3DXEffectFileList.GetNext(kIter);
        if (pkFile->GetName() == pcName)
            return pkFile;
    }
    return NULL;
}
//---------------------------------------------------------------------------
bool NiD3DXEffectShaderLibrary::LoadD3DXEffectFiles(const char* pcDirectory, 
    bool bRecurseSubFolders)
{
    bool bResult = true;

    NiD3DXEffectLoader* pkLoader = NiD3DXEffectLoader::Create();
    assert(pkLoader);

    bResult = pkLoader->LoadAllD3DXEffectFiles(this, pcDirectory, 
        bRecurseSubFolders);

    return bResult;
}
//---------------------------------------------------------------------------
