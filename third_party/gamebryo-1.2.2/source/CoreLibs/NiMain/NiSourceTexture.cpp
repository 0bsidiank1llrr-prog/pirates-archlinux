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
#include "NiMainPCH.h"

#include "NiImageConverter.h"
#include "NiRenderer.h"
#include "NiSourceTexture.h"
#include <NiSearchPath.h>
#include <NiSystem.h>

NiImplementRTTI(NiSourceTexture, NiTexture);

//---------------------------------------------------------------------------
// Class static data members
//---------------------------------------------------------------------------
NiSourceTexture::FormatPrefs NiSourceTexture::ms_kDefaultPrefs;
bool NiSourceTexture::ms_bPreload = true;
bool NiSourceTexture::ms_bMipmap = true;
bool NiSourceTexture::ms_bDestroyAppData = false;
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
NiSourceTexture* NiSourceTexture::Create(const char* pcFilename,
    FormatPrefs& kPrefs, bool bLoadDirectToRendererHint)
{
    NiSourceTexture* pkTexture = new NiSourceTexture;
    assert(pkTexture);

    pkTexture->m_kFormatPrefs = kPrefs;
    pkTexture->m_bLoadDirectToRendererHint = bLoadDirectToRendererHint;

    pkTexture->m_pcFilename = new char[strlen(pcFilename) + 1];
    strcpy(pkTexture->m_pcFilename, pcFilename);
    NiStandardizeFilePath(pkTexture->m_pcFilename);

    pkTexture->m_pcPlatformFilename 
        = NiImageConverter::ConvertFilenameToPlatformSpecific(
        pkTexture->m_pcFilename);

    if (ms_bPreload && !pkTexture->CreateRendererData())
    {
        delete pkTexture;
        return 0;
    }
    else
    {
        return pkTexture;
    }
}
//---------------------------------------------------------------------------
NiSourceTexture* NiSourceTexture::Create(NiPixelData* pkPixelData,
   FormatPrefs& kPrefs)
{
    NiSourceTexture* pkTexture = new NiSourceTexture;
    assert(pkTexture);

    pkTexture->m_kFormatPrefs = kPrefs;
    pkTexture->m_spSrcPixelData = pkPixelData;

    if (ms_bPreload && !pkTexture->CreateRendererData())
    {
        delete pkTexture;
        return 0;
    }
    else
    {
        return pkTexture;
    }
}
//---------------------------------------------------------------------------
bool NiSourceTexture::CreateRendererData() 
{
    NiRenderer* pkRenderer = NiRenderer::GetRenderer();
    if (pkRenderer && !pkRenderer->CreateSourceTextureRendererData(this))
        return false;

    if (ms_bDestroyAppData && GetRendererData() && m_bStatic)
        DestroyAppPixelData();

    return true;
}
//---------------------------------------------------------------------------
unsigned int NiSourceTexture::GetWidth() const
{
    if (m_pkRendererData)
        return m_pkRendererData->GetWidth();
    else if (m_spSrcPixelData)
        return m_spSrcPixelData->GetWidth();
    else
        return 0;
}
//---------------------------------------------------------------------------
unsigned int NiSourceTexture::GetHeight() const
{
    if (m_pkRendererData)
        return m_pkRendererData->GetHeight();
    else if (m_spSrcPixelData)
        return m_spSrcPixelData->GetHeight();
    else
        return 0;
}
//---------------------------------------------------------------------------
void NiSourceTexture::LoadPixelDataFromFile()
{
    if (m_pcFilename && !m_spSrcPixelData)
    {
        // Because the application cannot change the filename, we can 
        // safely assume that, if the source NiPixelData instance exists,
        // that the dimensions are correct.  So there is no need to 
        // destroy the pixel data.

        // This will fill the existing pixel data if available and matching
        NiPixelDataPtr spFileData 
            = NiImageConverter::GetImageConverter()->ReadImageFile(
            m_pcPlatformFilename, m_spSrcPixelData);

        // If the existing image data could not be reused or did not
        // exist, point the source pixel data pointer to the new data
        if (m_spSrcPixelData)
        {
            if (spFileData != m_spSrcPixelData)
            {
                // We should only get here if the image could not be 
                // loaded into the existing data object - this would
                // seem to imply that the file or filename have changed
                m_spSrcPixelData = spFileData;
            }
        }
        else
        {
            m_spSrcPixelData = spFileData;
        }
    }
}
//---------------------------------------------------------------------------
void NiSourceTexture::DestroyAppPixelData()
{
    m_spSrcPixelData = 0;
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// streaming
//---------------------------------------------------------------------------
NiObject* NiSourceTexture::CreateObject()
{
    return new NiSourceTexture;
}
//---------------------------------------------------------------------------
void NiSourceTexture::LoadBinary(NiStream& kStream)
{
    NiTexture::LoadBinary(kStream);

    // IncRefCount() guarantees that "this" won't be deleted
    // by kStream.ChangeObject if this is a shared texture.
    IncRefCount();

    NiBool bExternalTexture = false;
        
    if (kStream.GetFileVersion() < NiStream::GetVersion(10, 0, 1, 4))
    {
        NiBool bSaveName;
        NiStreamLoadBinary(kStream, bSaveName);
    
        if (bSaveName)
        {
            kStream.LoadCString(m_pcFilename);
            m_spSrcPixelData = NULL;
            bExternalTexture = true;
            kStream.SetNumberOfLinkIDs(0);
        }
        else
        {
            m_pcFilename = NULL;
            
            NiBool bSavePixelData;
            NiStreamLoadBinary(kStream, bSavePixelData);
            if (bSavePixelData)
            {
                kStream.SetNumberOfLinkIDs(1);
                kStream.ReadLinkID();   // m_spSrcPixelData
            }
            else
            {
                kStream.SetNumberOfLinkIDs(0);
            }
        }
    }
    else
    {
        NiStreamLoadBinary(kStream, bExternalTexture);
        kStream.LoadCString(m_pcFilename);
        kStream.SetNumberOfLinkIDs(1);
        kStream.ReadLinkID();   // m_spSrcPixelData
    }

    if (m_pcFilename)
    {
        m_pcPlatformFilename = 
            NiImageConverter::ConvertFilenameToPlatformSpecific(m_pcFilename);
    }

    if (bExternalTexture)
    {
        
        // Grab the search path object and prepare to search for the file
        NiSearchPath& kPath = *kStream.GetSearchPath();
        kPath.SetFilePath(m_pcPlatformFilename);
        kPath.Reset();

        // First, look for the file in the texture palette without even
        // touching the disk
        char acFile[NI_MAX_PATH];
        NiTexture* pkShared = NULL;
        while (!pkShared && kPath.GetNextSearchPath(acFile))
            pkShared = kStream.GetTexture(acFile, this);

        if (pkShared)
        {
            // Image with the given filename found in the texture palette
            delete[] m_pcPlatformFilename;
            m_pcPlatformFilename = new char[NI_MAX_PATH];
            strcpy(m_pcPlatformFilename, acFile);

            // "this" will be deleted when DecRefCount() is called
            // at the end of LoadBinary.
            kStream.ChangeObject((NiSourceTexture*) pkShared);
        }
        else
        {    
            // Image not found in texture palette under any of the possible
            // paths - search for the image on disk at all of the same paths
            kPath.Reset();
            while (kPath.GetNextSearchPath(acFile))
            {
                if (NiFile::Access(acFile, NiFile::READ_ONLY))
                {
                    // Found the image on disk - use it
                    delete[] m_pcPlatformFilename;
                    m_pcPlatformFilename = new char[NI_MAX_PATH];
                    strcpy(m_pcPlatformFilename, acFile);
                    kStream.SetTexture(m_pcPlatformFilename, this);
                    break;
                }
            }
        }
    }
    else
    {
        if (m_pcPlatformFilename)
        { 
            NiTexture* pkShared = kStream.GetTexture(
                m_pcPlatformFilename, this);
            if (!pkShared)      
            {
                kStream.SetTexture(m_pcPlatformFilename, this);
            }
            else
            {
                kStream.ChangeObject((NiSourceTexture*) pkShared);
            }
        }
    }

    NiStreamLoadEnum(kStream, m_kFormatPrefs.m_ePixelLayout);
    NiStreamLoadEnum(kStream, m_kFormatPrefs.m_eMipMapped);
    NiStreamLoadEnum(kStream, m_kFormatPrefs.m_eAlphaFmt);

    if (kStream.GetFileVersion() < NiStream::GetVersion(3, 3, 0, 12))
    {
        if (m_kFormatPrefs.m_ePixelLayout == FormatPrefs::BUMPMAP)
        {
            // prior to 3.3.0.12, there was no bump mapping, so this must
            // have been PIX_DEFAULT
            m_kFormatPrefs.m_ePixelLayout = FormatPrefs::PIX_DEFAULT;
        }
    }
    else if (kStream.GetFileVersion() < NiStream::GetVersion(5, 0, 0, 1))
    {
        if (m_kFormatPrefs.m_ePixelLayout == FormatPrefs::PALETTIZED_4)
        {
            // prior to 5.0.0.1, there was no PALETTIZED_4, so this must
            // have been PIX_DEFAULT
            m_kFormatPrefs.m_ePixelLayout = FormatPrefs::PIX_DEFAULT;
        }
    }

    NiBool bStatic;
    NiStreamLoadBinary(kStream, bStatic);
    m_bStatic = bStatic ? true : false;

    if (kStream.GetFileVersion() >= NiStream::GetVersion(10, 1, 0, 103))
    {
        // prior to 10.1.0.103, there was no LoadDirectToRenderer hint
        NiBool bLoadDirectToRendererHint;
        NiStreamLoadBinary(kStream, bLoadDirectToRendererHint);
        m_bLoadDirectToRendererHint = bLoadDirectToRendererHint ? 
            true : false;
    }

    DecRefCount();
}
//---------------------------------------------------------------------------
void NiSourceTexture::LinkObject(NiStream& kStream)
{
    NiTexture::LinkObject(kStream);

    if (kStream.GetNumberOfLinkIDs())
        m_spSrcPixelData = (NiPixelData*)kStream.GetObjectFromLinkID();
}
//---------------------------------------------------------------------------
void NiSourceTexture::PostLinkObject(NiStream& kStream)
{
    // This cannot be done in LinkObject, as we must assume that the 
    // NiPixelData object (if any) has been linked as well, in case the 
    // NiPixelData object contains a palette.
    if (ms_bPreload)
    {
        //Creating the renderer data may delete the pixels on a shared
        //texture, so we must protect the cleanup code in streaming.
        NiStream::LockCleanupSection();
        bool bRet = CreateRendererData();
        NiStream::UnlockCleanupSection();
        assert(bRet);
    }
}
//---------------------------------------------------------------------------
bool NiSourceTexture::RegisterStreamables(NiStream& kStream)
{
    if (!NiTexture::RegisterStreamables(kStream))
        return false;

    // Register the NiPixelData only if it exist
    if (m_spSrcPixelData)
        return m_spSrcPixelData->RegisterStreamables(kStream);

    return true;
}
//---------------------------------------------------------------------------
void NiSourceTexture::SaveBinary(NiStream& kStream)
{
    NiTexture::SaveBinary(kStream);

    NiBool bExternalImage = (m_spSrcPixelData == NULL);
    NiStreamSaveBinary(kStream, bExternalImage);
    kStream.SaveCString(m_pcFilename);
    kStream.SaveLinkID(m_spSrcPixelData);

    // Stream individual components of FormatPrefs
    NiStreamSaveEnum(kStream, m_kFormatPrefs.m_ePixelLayout);
    NiStreamSaveEnum(kStream, m_kFormatPrefs.m_eMipMapped);
    NiStreamSaveEnum(kStream, m_kFormatPrefs.m_eAlphaFmt);

    NiBool bStatic = m_bStatic;
    NiStreamSaveBinary(kStream, bStatic);

    NiBool bLoadDirectToRendererHint = m_bLoadDirectToRendererHint;
    NiStreamSaveBinary(kStream, bLoadDirectToRendererHint);
}
//---------------------------------------------------------------------------
bool NiSourceTexture::IsEqual(NiObject* pkObject)
{
    if (!NiTexture::IsEqual(pkObject))
        return false;

    NiSourceTexture* pkTexture = (NiSourceTexture*)pkObject;

    if ((m_pcFilename && !pkTexture->m_pcFilename) ||
        (!m_pcFilename && pkTexture->m_pcFilename) ||
        (m_pcFilename && strcmp(m_pcFilename, pkTexture->m_pcFilename)))
    {
        return false;
    }

    if ((m_spSrcPixelData && !pkTexture->m_spSrcPixelData) || 
        (!m_spSrcPixelData && pkTexture->m_spSrcPixelData) ||
        (m_spSrcPixelData && 
        !m_spSrcPixelData->IsEqual(pkTexture->m_spSrcPixelData)))
    {
        return false;
    }

    if ((m_kFormatPrefs.m_ePixelLayout != 
        pkTexture->m_kFormatPrefs.m_ePixelLayout) ||
        (m_kFormatPrefs.m_eMipMapped != 
        pkTexture->m_kFormatPrefs.m_eMipMapped) ||
        (m_kFormatPrefs.m_eAlphaFmt != 
        pkTexture->m_kFormatPrefs.m_eAlphaFmt) ||
        (m_bStatic != pkTexture->m_bStatic) ||
        (m_bLoadDirectToRendererHint != 
        pkTexture->m_bLoadDirectToRendererHint))
    {
        return false;
    }

    return true;
}
//---------------------------------------------------------------------------
void NiSourceTexture::GetViewerStrings(NiTArray<char*>* pkStrings)
{
    NiTexture::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiSourceTexture::m_RTTI.GetName()));
}
//---------------------------------------------------------------------------
void NiSourceTexture::SetFilename(const char* pcFilename)
{
    delete [] m_pcFilename;
    m_pcFilename = new char[strlen(pcFilename) + 1];
    strcpy(m_pcFilename, pcFilename);
    NiStandardizeFilePath(m_pcFilename);

    m_pcPlatformFilename = 
        NiImageConverter::ConvertFilenameToPlatformSpecific(m_pcFilename);
}
//---------------------------------------------------------------------------
