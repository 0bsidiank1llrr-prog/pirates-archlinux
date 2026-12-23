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
#include "NiSourceCubeMap.h"
#include <NiSearchPath.h>
#include <NiSystem.h>

NiImplementRTTI(NiSourceCubeMap, NiSourceTexture);

//---------------------------------------------------------------------------
NiSourceCubeMap* NiSourceCubeMap::Create(const char* pcFilename,
    FormatPrefs& kPrefs)
{
    NiSourceCubeMap* pkCubeMap = new NiSourceCubeMap;
    assert(pkCubeMap);

    pkCubeMap->m_kFormatPrefs = kPrefs;

    pkCubeMap->m_pcFilename = new char[strlen(pcFilename) + 1];
    strcpy(pkCubeMap->m_pcFilename, pcFilename);
    NiStandardizeFilePath(pkCubeMap->m_pcFilename);

    return pkCubeMap;
}
//---------------------------------------------------------------------------
NiSourceCubeMap* NiSourceCubeMap::Create(const char* pcPosXFilename,
    const char* pcNegXFilename, const char* pcPosYFilename,
    const char* pcNegYFilename, const char* pcPosZFilename,
    const char* pcNegZFilename, NiRenderer* pkRenderer,
    FormatPrefs& kPrefs)
{
    NiSourceCubeMap* pkTexture = new NiSourceCubeMap;
    assert(pkTexture);

    pkTexture->m_kFormatPrefs = kPrefs;

    const char* apcNames[FACE_NUM];
    apcNames[FACE_POS_X] = pcPosXFilename;
    apcNames[FACE_NEG_X] = pcNegXFilename;
    apcNames[FACE_POS_Y] = pcPosYFilename;
    apcNames[FACE_NEG_Y] = pcNegYFilename;
    apcNames[FACE_POS_Z] = pcPosZFilename;
    apcNames[FACE_NEG_Z] = pcNegZFilename;

    unsigned int i;
    for (i = 0; i < FACE_NUM; i++)
    {
        pkTexture->m_apcFaceFilenames[i] = new char[strlen(apcNames[i]) + 1];
        strcpy(pkTexture->m_apcFaceFilenames[i], apcNames[i]);
        NiStandardizeFilePath(pkTexture->m_apcFaceFilenames[i]);

        pkTexture->m_apcFacePlatformFilenames[i] 
            = NiImageConverter::ConvertFilenameToPlatformSpecific(
            pkTexture->m_apcFaceFilenames[i]);
    }

    pkTexture->SetCurrentCubeFace(FACE_POS_X);

    if (pkRenderer && !pkRenderer->CreateSourceCubeMapRendererData(pkTexture))
    {
        delete pkTexture;
        return NULL;
    }

    return pkTexture;
}
//---------------------------------------------------------------------------
NiSourceCubeMap* NiSourceCubeMap::Create(NiPixelData* pkPosXRaw, 
    NiPixelData* pkNegXRaw, NiPixelData* pkPosYRaw, 
    NiPixelData* pkNegYRaw, NiPixelData* pkPosZRaw, 
    NiPixelData* pkNegZRaw, NiRenderer* pkRenderer,
    FormatPrefs& kPrefs)
{
    NiSourceCubeMap* pkTexture = new NiSourceCubeMap;
    assert(pkTexture);

    pkTexture->m_kFormatPrefs = kPrefs;

    // All Faces of a cube map must be square and the same size
    assert(pkPosXRaw->GetWidth() == pkPosXRaw->GetHeight());
    assert(pkPosXRaw->GetWidth() == pkNegXRaw->GetWidth());
    assert(pkPosXRaw->GetWidth() == pkNegXRaw->GetHeight());
    assert(pkPosXRaw->GetWidth() == pkPosYRaw->GetWidth());
    assert(pkPosXRaw->GetWidth() == pkPosYRaw->GetHeight());
    assert(pkPosXRaw->GetWidth() == pkNegYRaw->GetWidth());
    assert(pkPosXRaw->GetWidth() == pkNegYRaw->GetHeight());
    assert(pkPosXRaw->GetWidth() == pkPosZRaw->GetWidth());
    assert(pkPosXRaw->GetWidth() == pkPosZRaw->GetHeight());
    assert(pkPosXRaw->GetWidth() == pkNegZRaw->GetWidth());
    assert(pkPosXRaw->GetWidth() == pkNegZRaw->GetHeight());

    // All Faces of a cube map must be the same format
    assert(pkPosXRaw->GetPixelFormat() == pkNegXRaw->GetPixelFormat());
    assert(pkPosXRaw->GetPixelFormat() == pkPosYRaw->GetPixelFormat());
    assert(pkPosXRaw->GetPixelFormat() == pkNegYRaw->GetPixelFormat());
    assert(pkPosXRaw->GetPixelFormat() == pkPosZRaw->GetPixelFormat());
    assert(pkPosXRaw->GetPixelFormat() == pkNegZRaw->GetPixelFormat());

    pkTexture->m_aspFaceSrcPixelDatas[FACE_POS_X] = pkPosXRaw;
    pkTexture->m_aspFaceSrcPixelDatas[FACE_NEG_X] = pkNegXRaw;
    pkTexture->m_aspFaceSrcPixelDatas[FACE_POS_Y] = pkPosYRaw;
    pkTexture->m_aspFaceSrcPixelDatas[FACE_NEG_Y] = pkNegYRaw;
    pkTexture->m_aspFaceSrcPixelDatas[FACE_POS_Z] = pkPosZRaw;
    pkTexture->m_aspFaceSrcPixelDatas[FACE_NEG_Z] = pkNegZRaw;

    pkTexture->SetCurrentCubeFace(FACE_POS_X);

    if (pkRenderer && !pkRenderer->CreateSourceCubeMapRendererData(pkTexture))
    {
        delete pkTexture;
        return NULL;
    }

    return pkTexture;
}
//---------------------------------------------------------------------------
void NiSourceCubeMap::LoadPixelDataFromFile()
{
    if (m_apcFaceFilenames[m_eFace])
    {
        // Because the application cannot change the filename, we can 
        // safely assume that, if the source NiPixelData instance exists,
        // that the dimensions are correct.  So there is no need to 
        // destroy the pixel data.

        // This will fill the existing pixel data if available and matching
        NiPixelDataPtr spFileData 
            = NiImageConverter::GetImageConverter()->ReadImageFile(
            m_apcFacePlatformFilenames[m_eFace], 
            m_aspFaceSrcPixelDatas[m_eFace]);

        // If the existing image data could not be reused or did not
        // exist, point the source pixel data pointer to the new data
        if (m_aspFaceSrcPixelDatas[m_eFace])
        {
            if (spFileData != m_aspFaceSrcPixelDatas[m_eFace])
            {
                // We should only get here if the image could not be 
                // loaded into the existing data object - this would
                // seem to imply that the file or filename have changed
                m_aspFaceSrcPixelDatas[m_eFace] = spFileData;
            }
        }
        else
        {
            m_aspFaceSrcPixelDatas[m_eFace] = spFileData;
        }

        m_spSrcPixelData = m_aspFaceSrcPixelDatas[m_eFace];
    }
}
//---------------------------------------------------------------------------
void NiSourceCubeMap::DestroyAppPixelData()
{
    m_spSrcPixelData = 0;
    m_aspFaceSrcPixelDatas[m_eFace] = 0;
}
//---------------------------------------------------------------------------
NiSourceCubeMap::NiSourceCubeMap()
{
    unsigned int i;
    for (i = 0; i < FACE_NUM; i++)
    {
        m_apcFaceFilenames[i] = NULL;
        m_apcFacePlatformFilenames[i] = NULL;
        m_aspFaceSrcPixelDatas[i] = 0;
    }

    m_eFace = FACE_POS_X;
}
//---------------------------------------------------------------------------
NiSourceCubeMap::~NiSourceCubeMap()
{
    m_spSrcPixelData = 0;

    unsigned int i;
    for (i = 0; i < FACE_NUM; i++)
    {
        delete[] m_apcFaceFilenames[i];
        delete[] m_apcFacePlatformFilenames[i];
        m_aspFaceSrcPixelDatas[i] = 0;
    }
}
//---------------------------------------------------------------------------
bool NiSourceCubeMap::CreateRendererData()
{
#if defined(NGC) || defined(PS2)
    NiOutputDebugString(
        "Encountered source cube map. This effect will not render.\n");
#else
    NiRenderer* pkRenderer = NiRenderer::GetRenderer();

    if (pkRenderer && !pkRenderer->CreateSourceCubeMapRendererData(this))
        return false;
#endif

    return true;   
}
//---------------------------------------------------------------------------
// streaming
//---------------------------------------------------------------------------
NiObject* NiSourceCubeMap::CreateObject()
{
    return new NiSourceCubeMap;
}
//---------------------------------------------------------------------------
void NiSourceCubeMap::LoadBinary(NiStream& kStream)
{
    // We completely bypass NiSourceTexture here b/c we don't stream
    // its data members..

    NiTexture::LoadBinary(kStream);

    // IncRefCount() guarantees that "this" won't be deleted
    // by kStream.ChangeObject if this is a shared texture.
    IncRefCount();

    NiBool bExternalTexture = false;
        
    NiStreamLoadBinary(kStream, bExternalTexture);

    // Read in all the filenames and convert them to platform specific if 
    // possible
    unsigned int ui = 0;
    for (ui = 0; ui < FACE_NUM; ui++)
    {
        kStream.LoadCString(m_apcFaceFilenames[ui]);
        if (m_apcFaceFilenames[ui])
        {
            m_apcFacePlatformFilenames[ui] = NiImageConverter::
                ConvertFilenameToPlatformSpecific(m_apcFaceFilenames[ui]);
        }
    }
    
    // We use the first filename in the list as a key.
    if (m_apcFaceFilenames[0] && m_pcFilename == NULL) 
    {
        m_pcFilename = new char[strlen(m_apcFaceFilenames[0]) + 1];
        strcpy(m_pcFilename, m_apcFaceFilenames[0]);

        assert (m_pcPlatformFilename == NULL);
        m_pcPlatformFilename = new char[
            strlen(m_apcFacePlatformFilenames[0]) + 1];
        strcpy(m_pcPlatformFilename, m_apcFacePlatformFilenames[0]);
    }

    // Handle the array of pixel data pointers
    kStream.SetNumberOfLinkIDs(FACE_NUM);

    for (ui = 0; ui < FACE_NUM; ui++)
    {
        kStream.ReadLinkID();   // m_spSrcPixelData
    }

    // Don't look for shared textures until we know how to do it right.

    if (bExternalTexture)
    {  
        char acFile[NI_MAX_PATH];

        // Grab the search path object and prepare to search for the file
        NiSearchPath& kPath = *kStream.GetSearchPath();

        for (unsigned int ui = 0; ui < FACE_NUM; ui++)
        {
            kPath.SetFilePath(m_apcFacePlatformFilenames[ui]);
            kPath.Reset();
            while (kPath.GetNextSearchPath(acFile))
            {
                if (NiFile::Access(acFile, NiFile::READ_ONLY))
                {
                    // Found the image on disk - use it
                    delete[] m_apcFacePlatformFilenames[ui];
                    m_apcFacePlatformFilenames[ui] = new char[NI_MAX_PATH];
                    strcpy(m_apcFacePlatformFilenames[ui], acFile);
                    m_eFace = (NiSourceCubeMap::FaceID) ui;
                    LoadPixelDataFromFile();
                    assert(m_aspFaceSrcPixelDatas[m_eFace] != NULL);
                    break;
                }
            }
        }
    }

    NiStreamLoadEnum(kStream, m_kFormatPrefs.m_ePixelLayout);
    NiStreamLoadEnum(kStream, m_kFormatPrefs.m_eMipMapped);
    NiStreamLoadEnum(kStream, m_kFormatPrefs.m_eAlphaFmt);

    NiBool bStatic = m_bStatic;
    NiStreamLoadBinary(kStream, bStatic);
    m_bStatic = (bStatic != 0);
    DecRefCount();
}
//---------------------------------------------------------------------------
void NiSourceCubeMap::LinkObject(NiStream& kStream)
{
    NiTexture::LinkObject(kStream);

    if (kStream.GetNumberOfLinkIDs() == FACE_NUM)
    {
        for (unsigned int ui = 0; ui < FACE_NUM; ui++)
        {
            m_aspFaceSrcPixelDatas[ui] = 
                (NiPixelData*)kStream.GetObjectFromLinkID();
        }
    }
}
//---------------------------------------------------------------------------
void NiSourceCubeMap::PostLinkObject(NiStream& kStream)
{
 
    // This cannot be done in LinkObject, as we must assume that the 
    // NiPixelData object (if any) has been linked as well, in case the 
    // NiPixelData object contains a palette.
    if (NiSourceTexture::ms_bPreload)
    {
        //Creating the renderer data may delete the pixels on a shared
        //texture, so we must protect the cleanup code in streaming.
        NiStream::LockCleanupSection();
        bool bRet = CreateRendererData();
        NiStream::UnlockCleanupSection();
        if (!bRet)
            NiOutputDebugString("Failed to create Cube Map renderer data!\n");
    }
}
//---------------------------------------------------------------------------
bool NiSourceCubeMap::RegisterStreamables(NiStream& kStream)
{
    if (!NiSourceTexture::RegisterStreamables(kStream))
        return false;

    bool bReturn = true;
    for (unsigned int ui = 0; ui < FACE_NUM; ui++)
    {
        if (m_aspFaceSrcPixelDatas[ui] != NULL)
        {
            bool bRegistered = 
                m_aspFaceSrcPixelDatas[ui]->RegisterStreamables(kStream);
            bReturn &= bRegistered;
        }
    }
    return bReturn;
}
//---------------------------------------------------------------------------
void NiSourceCubeMap::SaveBinary(NiStream& kStream)
{
    NiTexture::SaveBinary(kStream);

    NiBool bExternalImage = (m_aspFaceSrcPixelDatas[0] == NULL);
    NiStreamSaveBinary(kStream, bExternalImage);
    
    unsigned int ui = 0;
    for (ui = 0; ui < FACE_NUM; ui++)
        kStream.SaveCString(m_apcFaceFilenames[ui]);
    for (ui = 0; ui < FACE_NUM; ui++)
        kStream.SaveLinkID(m_aspFaceSrcPixelDatas[ui]);

    // Stream individual components of FormatPrefs
    NiStreamSaveEnum(kStream, m_kFormatPrefs.m_ePixelLayout);
    NiStreamSaveEnum(kStream, m_kFormatPrefs.m_eMipMapped);
    NiStreamSaveEnum(kStream, m_kFormatPrefs.m_eAlphaFmt);

    NiBool bStatic = m_bStatic;
    NiStreamSaveBinary(kStream, bStatic);
}
//---------------------------------------------------------------------------
bool NiSourceCubeMap::IsEqual(NiObject* pkObject)
{
    if (!NiTexture::IsEqual(pkObject))
        return false;

    NiSourceCubeMap* pkTexture = (NiSourceCubeMap*)pkObject;

    for (unsigned int ui = 0; ui < FACE_NUM; ui++)
    {
        if ((m_apcFaceFilenames[ui] && !pkTexture->m_apcFaceFilenames[ui]) ||
            (!m_apcFaceFilenames[ui] && pkTexture->m_apcFaceFilenames[ui]) ||
            (m_apcFaceFilenames[ui] && strcmp(m_apcFaceFilenames[ui], 
            pkTexture->m_apcFaceFilenames[ui])))
        {
            return false;
        }


        if ((m_aspFaceSrcPixelDatas[ui] && !pkTexture->m_spSrcPixelData) || 
            (!m_spSrcPixelData && pkTexture->m_spSrcPixelData) ||
            (m_spSrcPixelData && 
            !m_spSrcPixelData->IsEqual(pkTexture->m_spSrcPixelData)))
        {
            return false;
        }
    }

    if ((m_kFormatPrefs.m_ePixelLayout != 
        pkTexture->m_kFormatPrefs.m_ePixelLayout) ||
        (m_kFormatPrefs.m_eMipMapped != 
        pkTexture->m_kFormatPrefs.m_eMipMapped) ||
        (m_kFormatPrefs.m_eAlphaFmt != 
        pkTexture->m_kFormatPrefs.m_eAlphaFmt) ||
        (m_bStatic != pkTexture->m_bStatic))
    {
        return false;
    }

    return true;
}
//---------------------------------------------------------------------------
void NiSourceCubeMap::GetViewerStrings(NiTArray<char*>* pkStrings)
{
    NiSourceTexture::GetViewerStrings(pkStrings);
    pkStrings->Add(NiGetViewerString(NiSourceCubeMap::m_RTTI.GetName()));
}
//---------------------------------------------------------------------------
