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
#include "NiPixelData.h"
#include <NiFile.h>
#include <NiFilename.h>
#include <NiSystem.h>

NiImageConverterPtr NiImageConverter::ms_spConverter = 0;
char* NiImageConverter::ms_pcPlatformSubDir = 0;

//---------------------------------------------------------------------------
void NiImageConverter::_SDMInit()
{
    ms_spConverter = new NiImageConverter;
}
//---------------------------------------------------------------------------
void NiImageConverter::_SDMShutdown()
{
    ms_spConverter = 0;
}
//---------------------------------------------------------------------------
NiImageConverter* NiImageConverter::GetImageConverter()
{
    return ms_spConverter;
}
//---------------------------------------------------------------------------
void NiImageConverter::SetImageConverter(NiImageConverter* pkConverter)
{
    ms_spConverter = pkConverter;
}
//---------------------------------------------------------------------------
NiImageConverter::NiImageConverter()
{
}
//---------------------------------------------------------------------------
NiImageConverter::~NiImageConverter()
{
    if (ms_pcPlatformSubDir)
    {
        delete [] ms_pcPlatformSubDir;
    }
    ms_pcPlatformSubDir = NULL;
}
//---------------------------------------------------------------------------
bool NiImageConverter::ReadImageFileInfo(const char* pcFilename,
    NiPixelFormat& kFmt, bool& bMipmap, unsigned int& uiWidth, 
    unsigned int& uiHeight)
{
    NiFilename kFileName(pcFilename);
    const char* pcExt = kFileName.GetExt();

    if (m_kReader.CanReadFile(pcExt))
    {
        NiFile* kIst = NiFile::GetFile(pcFilename, NiFile::READ_ONLY);
        if ((!kIst) || (!(*kIst)))
        {
            delete kIst;
            return false;
        }
        
        if (m_kReader.ReadHeader(*kIst, uiWidth, uiHeight, kFmt, bMipmap))
        {
            delete kIst;
            return true;
        }

        delete kIst;
    }

    return false;
}
//---------------------------------------------------------------------------
NiPixelData* NiImageConverter::ReadImageFile(const char* pcFilename,
    NiPixelData* pkOptDest)
{
    NiFilename kFileName(pcFilename);
    const char* pcExt = kFileName.GetExt();

    if (m_kReader.CanReadFile(pcExt))
    {
        NiFile* kIst = NiFile::GetFile(pcFilename, NiFile::READ_ONLY);
        if ((!kIst) || (!(*kIst)))
        {
            delete kIst;
            return false;
        }
        NiPixelData* pkDest = m_kReader.ReadFile(*kIst, pkOptDest);

        if (pkDest)
        {
            delete kIst;
            return pkDest;
        }

        delete kIst;
    }

    return NULL;
}
//---------------------------------------------------------------------------
bool NiImageConverter::CanConvertPixelData(const NiPixelFormat& kSrcFmt, 
    const NiPixelFormat& kDestFmt) const
{
    return kSrcFmt == kDestFmt;
}
//---------------------------------------------------------------------------
NiPixelData* NiImageConverter::ConvertPixelData(const NiPixelData& kSrc, 
    const NiPixelFormat& kDestFmt, NiPixelData* pkOptDest, bool bMipmap)
{
    if (kSrc.GetPixelFormat() != kDestFmt)
        return NULL;

    if (pkOptDest)
    {
        if (pkOptDest == &kSrc)
        {
            // Source equals optional destination - return without any copies
            return pkOptDest;
        }
        else if ((pkOptDest->GetPixelFormat() == kDestFmt) &&
            (pkOptDest->GetWidth() == kSrc.GetWidth()) &&
            (pkOptDest->GetHeight() == kSrc.GetHeight()) &&
            (pkOptDest->GetNumMipmapLevels() <= kSrc.GetNumMipmapLevels()))
        {
            // Destination size, format and miplevels match - copy into 
            // supplied destination data objects
            unsigned uiMaxLevel = pkOptDest->GetNumMipmapLevels();
            for (unsigned int uiMip = 0; uiMip < uiMaxLevel; uiMip++)
            {
                memcpy(pkOptDest->GetPixels(uiMip), kSrc.GetPixels(uiMip), 
                    kSrc.GetSizeInBytes(uiMip));
            }

            if (kSrc.GetPalette())
            {
                // Copy the palette.
                if (!pkOptDest->GetPalette())
                    pkOptDest->SetPalette(new NiPalette(*kSrc.GetPalette()));
                else
                    *pkOptDest->GetPalette() = *kSrc.GetPalette();
            }

            return pkOptDest;
        }
    }
    
    // allocate the required destination data and copy into it
    NiPixelData* pkDest = new NiPixelData(kSrc);

    return pkDest;
}
//---------------------------------------------------------------------------
const char* NiImageConverter::GetPlatformSpecificSubdirectory() 
{
    return ms_pcPlatformSubDir;
}
//---------------------------------------------------------------------------
void NiImageConverter::SetPlatformSpecificSubdirectory(const char* pcSubDir)
{
    if (ms_pcPlatformSubDir)
    {
        delete [] ms_pcPlatformSubDir;
    }

    if (pcSubDir)
    {
        ms_pcPlatformSubDir = new char[strlen(pcSubDir) + 1];
        strcpy(ms_pcPlatformSubDir, pcSubDir);
        NiStandardizeFilePath(ms_pcPlatformSubDir);
    }
    else
    {
        ms_pcPlatformSubDir = NULL;
    }
}
//---------------------------------------------------------------------------
char* NiImageConverter::ConvertFilenameToPlatformSpecific(const char* pcPath)
{
    if (ms_pcPlatformSubDir)
    {
        NiFilename kPlatform(pcPath);
        kPlatform.SetPlatformSubDir(ms_pcPlatformSubDir);

        char* pcPlatformPath = new char[260];
        kPlatform.GetFullPath(pcPlatformPath);

        return pcPlatformPath;
    }
    else
    {
        unsigned int uiLength = strlen(pcPath) + 1;
        char* pcPlatformPath = new char[uiLength];
        memcpy(pcPlatformPath, pcPath, uiLength);

        return pcPlatformPath;
    }
}
//---------------------------------------------------------------------------

