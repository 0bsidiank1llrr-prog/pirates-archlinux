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

#include "NiBltSource.h"
#include "NiBool.h"
#include "NiImageConverter.h"
#include "NiRenderer.h"
#include "NiTList.h"
#include <NiSearchPath.h>
#include <NiSystem.h>

NiImplementRTTI(NiBltSource, NiObject);

NiBltSource* NiBltSource::ms_pkHead = 0;
NiBltSource* NiBltSource::ms_pkTail = 0;
NiCriticalSection NiBltSource::ms_kBltListCriticalSection;

//---------------------------------------------------------------------------
NiBltSource* NiBltSource::Create(const char* pcFilename)
{
    NiBltSource* pkBlt = new NiBltSource;
    assert(pkBlt);

    pkBlt->m_pcFilename = new char[strlen(pcFilename) + 1];
    strcpy(pkBlt->m_pcFilename, pcFilename);
    NiStandardizeFilePath(pkBlt->m_pcFilename);

    pkBlt->m_pcPlatformFilename 
        = NiImageConverter::ConvertFilenameToPlatformSpecific(
        pkBlt->m_pcFilename);

    if (!pkBlt->CreateRendererData())
    {
        delete pkBlt;
        return 0;
    }
    else
    {
        return pkBlt;
    }
}
//---------------------------------------------------------------------------
NiBltSource* NiBltSource::Create(NiPixelData* pkPixelData)
{
    NiBltSource* pkBlt = new NiBltSource;
    assert(pkBlt);

    pkBlt->m_spSrcPixelData = pkPixelData;

    if (!pkBlt->CreateRendererData())
    {
        delete pkBlt;
        return 0;
    }
    else
    {
        return pkBlt;
    }
}
//---------------------------------------------------------------------------
bool NiBltSource::CreateRendererData() 
{
    NiRenderer* pkRenderer = NiRenderer::GetRenderer();
    if (pkRenderer &&!pkRenderer->CreateBltSourceRendererData(this))
        return false;

    return true;
}
//---------------------------------------------------------------------------
// streaming
//---------------------------------------------------------------------------
NiObject* NiBltSource::CreateObject()
{
    return new NiBltSource;
}
//---------------------------------------------------------------------------
void NiBltSource::LoadBinary(NiStream& kStream)
{
    NiObject::LoadBinary(kStream);

    NiBool bSaveName;
    NiStreamLoadBinary(kStream, bSaveName);
    if (bSaveName)
    {
        kStream.LoadCString(m_pcFilename);

        m_pcPlatformFilename 
            = NiImageConverter::ConvertFilenameToPlatformSpecific(
            m_pcFilename);

        // Grab the search path object and prepare to search for the file
        NiSearchPath& kPath = *kStream.GetSearchPath();
        kPath.SetFilePath(m_pcPlatformFilename);
        kPath.Reset();

        // Search for the image on disk at all of the standard paths
        char acFile[NI_MAX_PATH];
        while (kPath.GetNextSearchPath(acFile))
        {
            if (NiFile::Access(acFile, NiFile::READ_ONLY))
            {
                // Found the image on disk - use it
                strcpy(m_pcPlatformFilename, acFile);
                break;
            }
        }
    }
    else
    {
        NiBool bSavePixelData;
        NiStreamLoadBinary(kStream, bSavePixelData);
        if (bSavePixelData)
            kStream.ReadLinkID();   // m_spSrcPixelData
    }
}
//---------------------------------------------------------------------------
void NiBltSource::LinkObject(NiStream& kStream)
{
    NiObject::LinkObject(kStream);

    m_spSrcPixelData = (NiPixelData*)kStream.GetObjectFromLinkID();

    bool bRet = CreateRendererData();
    assert(bRet);
}
//---------------------------------------------------------------------------
bool NiBltSource::RegisterStreamables(NiStream& kStream)
{
    if (!NiObject::RegisterStreamables(kStream))
        return false;

    // Register the NiPixelData only if filename does not exist
    if (!m_pcFilename && m_spSrcPixelData)
        return m_spSrcPixelData->RegisterStreamables(kStream);

    return true;
}
//---------------------------------------------------------------------------
void NiBltSource::SaveBinary(NiStream& kStream)
{
    NiObject::SaveBinary(kStream);

    // Save either the filename or the NiPixelData
    if (m_pcFilename)
    {
        NiStreamSaveBinary(kStream, (NiBool)true);
        kStream.SaveCString(m_pcFilename);
    }
    else if (m_spSrcPixelData)
    {
        NiStreamSaveBinary(kStream, (NiBool)false);
        NiStreamSaveBinary(kStream, (NiBool)true);
        kStream.SaveLinkID(m_spSrcPixelData);
    }
    else
    {
        NiStreamSaveBinary(kStream, (NiBool)false);
        NiStreamSaveBinary(kStream, (NiBool)false);
    }
}
//---------------------------------------------------------------------------
bool NiBltSource::IsEqual(NiObject* pkObject)
{
    if (!NiObject::IsEqual(pkObject))
        return false;

    return true;
}
//---------------------------------------------------------------------------
void NiBltSource::GetViewerStrings(NiTArray<char*>* pkStrings)
{
    NiObject::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiBltSource::m_RTTI.GetName()));
}
//---------------------------------------------------------------------------
