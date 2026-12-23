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

#include "NiBMPReader.h"
#include "NiDDSReader.h"
#include "NiDevImageConverter.h"
#include "NiNIFImageReader.h"
#include "NiPalette.h"
#include "NiPixelData.h"
#include "NiPixelFormat.h"
#include "NiSGIReader.h"
#include "NiTGAReader.h"
#include <NiFile.h>
#include <NiFilename.h>
#include <NiSystem.h>

//---------------------------------------------------------------------------
const NiPixelFormat NiDevImageConverter::RGB555(
    0x0000001f, 0x000003e0, 0x00007c00, 0x00000000, 16);
const NiPixelFormat NiDevImageConverter::RGBA5551(
    0x0000001f, 0x000003e0, 0x00007c00, 0x00008000, 16);

const NiPixelFormat NiDevImageConverter::XBOX_RGB565(
    0xF800, 0x07E0, 0x001F, 0, 16);
const NiPixelFormat NiDevImageConverter::XBOX_RGBA5551(
    0x7C00, 0x03E0, 0x001F, 0x8000, 16);
const NiPixelFormat NiDevImageConverter::XBOX_RGBA4444(
    0x0F00, 0x00F0, 0x000F, 0xF000, 16);
const NiPixelFormat NiDevImageConverter::XBOX_RGB888(
    0x00ff0000, 0x0000ff00, 0x000000ff, 0, 32);
const NiPixelFormat NiDevImageConverter::XBOX_RGBA8888(
    0x00ff0000, 0x0000ff00, 0x000000ff, 0xff000000, 32);

const NiPixelFormat NiDevImageConverter::NGC_RGB565(
    0xf800, 0x07E0, 0x001f, 0x0000, 16);
const NiPixelFormat NiDevImageConverter::NGC_RGBA4443(
    0x0f00, 0x00f0, 0x000f, 0x7000, 16);
//---------------------------------------------------------------------------
NiDevImageConverter::NiDevImageConverter()
{
    m_kReaders.AddHead(new NiBMPReader);
    m_kReaders.AddHead(new NiDDSReader);
    m_kReaders.AddHead(new NiSGIReader);
    m_kReaders.AddHead(new NiTGAReader);
    m_kReaders.AddHead(new NiNIFImageReader);
}
//---------------------------------------------------------------------------
NiDevImageConverter::~NiDevImageConverter()
{
    while (m_kReaders.GetSize())
        delete m_kReaders.RemoveHead();
}
//---------------------------------------------------------------------------
void NiDevImageConverter::AddReader(NiImageReader *pkReader)
{
    m_kReaders.AddHead(pkReader);
}
//---------------------------------------------------------------------------
bool NiDevImageConverter::CanReadImageFile(const char* pcFilename) const
{
    NiTListIterator pkIter = m_kReaders.GetHeadPos();

    char acStandardFilename[NI_MAX_PATH];
    strcpy(acStandardFilename, pcFilename);
    NiStandardizeFilePath(acStandardFilename);
    NiFilename kFileName(acStandardFilename);
    const char* pcExt = kFileName.GetExt();

    while (pkIter)
    {
        NiImageReader* pkReader = m_kReaders.GetNext(pkIter);

        if (pkReader->CanReadFile(pcExt))
        {
            NiFile* pkIstr = NiFile::GetFile(acStandardFilename, 
                NiFile::READ_ONLY);
            if ((!pkIstr) || (!(*pkIstr)))
            {
                delete pkIstr;
                return false;
            }

            delete pkIstr;
            return true;
        }
    }

    return false;
}
//---------------------------------------------------------------------------
bool NiDevImageConverter::ReadImageFileInfo(const char* pcFilename,
    NiPixelFormat& kFmt, bool& bMipmap, unsigned int& uiWidth,
    unsigned int& uiHeight)
{
    NiTListIterator pkIter = m_kReaders.GetHeadPos();

    char acStandardFilename[NI_MAX_PATH];
    strcpy(acStandardFilename, pcFilename);
    NiStandardizeFilePath(acStandardFilename);
    NiFilename kFileName(acStandardFilename);
    const char* pcExt = kFileName.GetExt();

    while (pkIter)
    {
        NiImageReader* pkReader = m_kReaders.GetNext(pkIter);

        if (pkReader->CanReadFile(pcExt))
        {
            NiFile* pkIstr = NiFile::GetFile(acStandardFilename, 
                NiFile::READ_ONLY);
            if ((!pkIstr) || (!(*pkIstr)))
            {
                delete pkIstr;
                return false;
            }

            if (pkReader->ReadHeader(*pkIstr, uiWidth, uiHeight, kFmt,
                bMipmap))
            {
                delete pkIstr;
                return true;
            }

            delete pkIstr;
        }
    }

    return false;
}
//---------------------------------------------------------------------------
NiPixelData* NiDevImageConverter::ReadImageFile(const char* pcFilename,
    NiPixelData* pkOptDest)
{
    NiTListIterator pkIter = m_kReaders.GetHeadPos();

    char acStandardFilename[NI_MAX_PATH];
    strcpy(acStandardFilename, pcFilename);
    NiStandardizeFilePath(acStandardFilename);
    NiFilename kFileName(acStandardFilename);
    const char* pcExt = kFileName.GetExt();

    while (pkIter)
    {
        NiImageReader* pkReader = m_kReaders.GetNext(pkIter);

        if (pkReader->CanReadFile(pcExt))
        {
            NiFile* pkIstr = NiFile::GetFile(acStandardFilename, 
                NiFile::READ_ONLY);
            if ((!pkIstr) || (!(*pkIstr)))
            {
                delete pkIstr;
                return false;
            }

            NiPixelData* pkDest = pkReader->ReadFile(*pkIstr, pkOptDest);

            if (pkDest)
            {
                delete pkIstr;
                return pkDest;
            }

            delete pkIstr;
        }
    }

    return NULL;
}
//---------------------------------------------------------------------------
bool NiDevImageConverter::CanConvertPixelData(const NiPixelFormat& kSrcFmt, 
    const NiPixelFormat& kDestFmt) const
{
    NiPixelFormat::Format eDestFmt = kDestFmt.GetFormat();
    unsigned int uiDestBPP = kDestFmt.GetBitsPerPixel();
    PixelBits kDestBits(kDestFmt);

    if (kSrcFmt == kDestFmt)
        return true;

    // cannot convert from any format into compressed format
    if (kDestFmt.GetCompressed())
        return false;

    // When dealing with 24-bit data, only support B8G8R8 and R8G8B8
    if ((uiDestBPP == 24) && ((kDestBits.m_uiGM != 0x00ff00) || 
        ((kDestBits.m_uiRM != 0x0000ff) && (kDestBits.m_uiRM != 0xff0000))))
    {
        return false;
    }

    if ((kSrcFmt == NiPixelFormat::PAL4) ||
        (kSrcFmt == NiPixelFormat::PALA4))
    {
        // Currently, we only support convertion to 24,32 bit
        if ((eDestFmt == NiPixelFormat::RGB) || 
            (eDestFmt == NiPixelFormat::RGBA))
        {
            if (uiDestBPP != 24 && uiDestBPP != 32)
                return false;
        }
        else if ((kDestFmt != NiPixelFormat::PAL4) &&
            (kDestFmt != NiPixelFormat::PALA4))
        {
            return false;
        }
    }
    else if ((kSrcFmt == NiPixelFormat::PAL8) || 
        (kSrcFmt == NiPixelFormat::PALA8))
    {
        // Destination formats are PALA8, 16 bit RGB(A), 24 bit RGB
        // and 32 bit RGB(A)
        if ((eDestFmt == NiPixelFormat::RGB) || 
            (eDestFmt == NiPixelFormat::RGBA))
        {
            if ((uiDestBPP != 16) && (uiDestBPP != 24) && (uiDestBPP != 32))
                return false;
        }
        else if ((kDestFmt != NiPixelFormat::PAL8) && 
            (kDestFmt != NiPixelFormat::PALA8)) 
        {
            // We cannot convert to any formats other than PAL8 or PALA8
            return false;
        }
    }
    else if ((kSrcFmt == NiPixelFormat::RGB24) || 
        (kSrcFmt == NiPixelFormat::RGBA32) || kSrcFmt.GetCompressed())
    {
        // Note the term above allowing compressed formats - if a compressed
        // format it given, then it can be pre-converted into RGBA32
        if ((eDestFmt == NiPixelFormat::RGB) || 
            (eDestFmt == NiPixelFormat::RGBA) ||
            (eDestFmt == NiPixelFormat::BUMP) || 
            (eDestFmt == NiPixelFormat::BUMPLUMA))
        {
            if ((uiDestBPP != 16) && (uiDestBPP != 24) && (uiDestBPP != 32))
                return false;
        }
        else
        {
            return false;
        }
    }
    else if ((kSrcFmt == NiPixelFormat::BUMP16) || 
        (kSrcFmt == NiPixelFormat::BUMPLUMA32))
    {
        // Note the term above allowing compressed formats - if a compressed
        // format it given, then it can be pre-converted into RGBA32
        if ((eDestFmt == NiPixelFormat::BUMP) || 
            (eDestFmt == NiPixelFormat::BUMPLUMA))
        {
            if ((uiDestBPP != 16) && (uiDestBPP != 24) && (uiDestBPP != 32))
                return false;
        }
        else
        {
            return false;
        }
    }
    else if ((kSrcFmt == NiPixelFormat::RGBA16 ||
        (kSrcFmt == NiPixelFormat::BGRA16)))
    {
        if (uiDestBPP != 16)
            return false;
        
        // We only support RGBA5551 or BGRA5551
        // in any case, alpha and green should have the same mask.
        if (kDestBits.m_uiAM != 0x00008000 ||
            kDestBits.m_uiGM != 0x000003e0)
            return false;

        if (((kDestBits.m_uiRM != 0x0000001f) ||
             (kDestBits.m_uiBM != 0x00007c00)) &&
            ((kDestBits.m_uiRM != 0x00007c00) ||
             (kDestBits.m_uiBM != 0x0000001f)))
             return false;
    }
    else
    {
        return false;
    }

    return true;
}
//---------------------------------------------------------------------------
NiPixelData* NiDevImageConverter::ConvertPixelData(const NiPixelData& kSrc,
    const NiPixelFormat& kDestFmt, NiPixelData* pkOptDest, bool bMipmap)
{
    NiPixelDataPtr spCompressionTmp;
    const NiPixelData* pkSrcTmp = &kSrc;

    // If the source format is compressed, and the destination is not, then
    // we have to pre-convert to RGBA32.  This is another expansion step,
    // but will only be needed if the application compressed their source
    // textures and are running on a renderer/device that cannot use
    // compressed textures.
    if (kSrc.GetPixelFormat().GetCompressed() &&
        (kDestFmt.GetFormat() != kSrc.GetPixelFormat().GetFormat()))
    {
        // DO NOT return spCompressionTemp, as it will be deleted on exit
        spCompressionTmp = m_kCodec.ExpandCompressedData(kSrc);
        pkSrcTmp = spCompressionTmp;
    }

    NiPixelDataPtr spMipmap;

    const NiPixelData* pkPostMipmap = NULL;

    // Mipmap if needed - we cannot mipmap if the destination format is
    // a non-RGB(A) format other than a bump map, as the outcome of 
    // GenerateMipmapLevels will always be RGB(A), and we cannot convert 
    // from RGB(A) to a non-RGB(A) format other than a bump format
    if (bMipmap && (pkSrcTmp->GetNumMipmapLevels() <= 1) &&
       ((kDestFmt.GetFormat() == NiPixelFormat::RGB) ||
        (kDestFmt.GetFormat() == NiPixelFormat::RGBA) ||
        (kDestFmt.GetFormat() == NiPixelFormat::BUMP) ||
        (kDestFmt.GetFormat() == NiPixelFormat::BUMPLUMA)))
    {
        // If the optional destination is flat, then don't pass it to the
        // mipmap operation.
        spMipmap = NiDevImageConverter::GenerateMipmapLevels(pkSrcTmp, 
            pkOptDest);

        if (spMipmap)
            pkPostMipmap = spMipmap;
        else
            pkPostMipmap = pkSrcTmp; 
    }
    else
    {
        pkPostMipmap = pkSrcTmp;
    }

    // If there is an optional destination, the use it unless:
    // 1) The optional destination's format does not match the specified 
    //    destination format
    // OR
    // 2) Mipmapping is required and the optional destination is flat
    if (pkOptDest && (pkOptDest->GetPixelFormat() == kDestFmt) 
        && (!bMipmap || (pkOptDest->GetNumMipmapLevels() > 1)))
    {
        // Source equals post-mipmap equals optional destination - just
        // return the pointer to the optional dest
        if (pkOptDest == pkPostMipmap)
        {
            return pkOptDest;
        }
        else
        {
            // This will fail if the destination does not match in any way
            if (ConvertPixelDataFormat(*pkOptDest, *pkPostMipmap, -1))
                return pkOptDest;
        }
    }
    
    NiPixelDataPtr spBumpmap;

    const NiPixelData* pkPostBumpmap = pkPostMipmap;

    // if the source data is RGB24 and the dest is BUMP or BUMP32, then we
    // convert the RGB24 to BUMP16 using forward differencing.  Alternatively,
    // if the source is RGBA32 and the dest is BUMP or BUMP32, then we
    // convert the RGBA32 to BUMPLUMA32 using forward differencing.  
    if ((kDestFmt.GetFormat() == NiPixelFormat::BUMP) || 
        (kDestFmt.GetFormat() == NiPixelFormat::BUMPLUMA))
    {
        spBumpmap = GenerateBumpMap(*pkPostMipmap, kDestFmt);

        if (spBumpmap)
            pkPostBumpmap = spBumpmap;
    }

    // allocate the required destination data
    NiPixelData* pkDest = new NiPixelData(pkPostBumpmap->GetWidth(), 
        pkPostBumpmap->GetHeight(), kDestFmt, 
        pkPostBumpmap->GetNumMipmapLevels());

    if (ConvertPixelDataFormat(*pkDest, *pkPostBumpmap, -1))
        return pkDest;
    else
        return NULL;
}
//---------------------------------------------------------------------------
bool NiDevImageConverter::ConvertPixelDataFormat(NiPixelData& kDest, 
    const NiPixelData& kSrc, int iMipmapLevel)
{
    const NiPixelFormat& kSrcFmt = kSrc.GetPixelFormat();
    const NiPixelFormat& kDestFmt = kDest.GetPixelFormat();

    // For now, we can only convert into RGB formats (not PAL or compressed
    // unless there is no conversion

    if ((kSrc.GetWidth() != kDest.GetWidth()) || 
        (kSrc.GetHeight() != kDest.GetHeight()))
        return false;

    // if iMipmapLevel is -1, then all mimpmap levels are copied
    // The source must have at least as many mipmap levels as the dest
    unsigned int uiMinLevel, uiMaxLevel;
    if (iMipmapLevel == -1)
    {
        if (kSrc.GetNumMipmapLevels() < kDest.GetNumMipmapLevels())
            return false;

        uiMinLevel = 0;
        uiMaxLevel = kDest.GetNumMipmapLevels() - 1;
    }
    else
    {
        // If a mipmap level is specified, it must exist in the source and
        // dest
        if ((unsigned int)iMipmapLevel >= kSrc.GetNumMipmapLevels())
            return false;

        if ((unsigned int)iMipmapLevel >= kDest.GetNumMipmapLevels())
            return false;

        uiMinLevel = uiMaxLevel = (unsigned int)iMipmapLevel;
    }

    // can copy any format into the same format, even if we can't do
    // conversions involving such formats
    if (kSrcFmt == kDestFmt)
    {
        for (unsigned int uiMip = uiMinLevel; uiMip <= uiMaxLevel; uiMip++)
        {
            memcpy(kDest.GetPixels(uiMip), kSrc.GetPixels(uiMip), 
                kSrc.GetSizeInBytes(uiMip));
        }

        if (kSrc.GetPalette())
        {
            // Copy the palette
            if (!kDest.GetPalette())
                kDest.SetPalette(new NiPalette(*kSrc.GetPalette()));
            else
                *kDest.GetPalette() = *kSrc.GetPalette();
        }

        return true;
    }

    NiPixelFormat::Format eDestFmt = kDestFmt.GetFormat();
    NiPixelFormat::Format eSrcFmt = kSrcFmt.GetFormat();
    unsigned int uiDestBPP = kDestFmt.GetBitsPerPixel();
    unsigned int uiSrcBPP = kSrcFmt.GetBitsPerPixel();
    PixelBits kDestBits(kDestFmt);
    PixelBits kSrcBits(kSrcFmt);

    // cannot convert from any format into compressed format
    if ((eDestFmt == NiPixelFormat::COMPRESS1) ||
        (eDestFmt == NiPixelFormat::COMPRESS3) ||
        (eDestFmt == NiPixelFormat::COMPRESS5))
    {
        return false;
    }

    // When dealing with 24-bit data, only support B8G8R8 and R8G8B8
    if ((uiDestBPP == 24) && ((kDestBits.m_uiGM != 0x00ff00) || 
        ((kDestBits.m_uiRM != 0x0000ff) && (kDestBits.m_uiRM != 0xff0000))))
    {
        return false;
    }

    ConverterFunc pfnConverter = NULL;

    if (kSrcFmt == NiPixelFormat::PAL4)
    {
        if (!kSrc.GetPalette())
            return false;

        // Destination formats are PALA4, 
        // and 32 bit RGB(A)
        if ((eDestFmt == NiPixelFormat::RGB) || 
            (eDestFmt == NiPixelFormat::RGBA))
        {
            if (uiDestBPP == 24)
                pfnConverter = &NiDevImageConverter::ConvertPAL4To24;
            else if (uiDestBPP == 32)
                pfnConverter = &NiDevImageConverter::ConvertPAL4To32;
            else
                return false;
        }
        else if (kDestFmt == NiPixelFormat::PALA4) 
        {
            // Copy the image data and the palette, putting 255's in the
            // alpha components of the palette entries
            for (unsigned int uiMip = uiMinLevel; uiMip <= uiMaxLevel; uiMip++)
            {
                memcpy(kDest.GetPixels(uiMip), kSrc.GetPixels(uiMip), 
                    kSrc.GetSizeInBytes(uiMip));
            }

            if (kSrc.GetPalette())
            {
                if (!kDest.GetPalette())
                    kDest.SetPalette(new NiPalette(*kSrc.GetPalette()));
                else
                    *kDest.GetPalette() = *kSrc.GetPalette();

                NiPalette::PaletteEntry* pkEntries 
                    = kDest.GetPalette()->GetEntries();

                unsigned int uiEntries = kDest.GetPalette()->GetNumEntries();

                for (unsigned int i = 0; i < uiEntries; i++)
                {
                    pkEntries->m_ucAlpha = 255;
                }

                return true;
            }
            else 
            {
                return false;
            }
        }
        else
        {
            // The equal formats case above handled PAL4 to PAL4, and the
            // case just above this handled PAL4 to PALA4
            // So, this must be a non-4-bit palette format.  We can't
            // convert that
            return false;
        }
    }
    else if (kSrcFmt == NiPixelFormat::PALA4)
    {
        if (!kSrc.GetPalette())
            return false;

        if ((eDestFmt == NiPixelFormat::RGB) || 
            (eDestFmt == NiPixelFormat::RGBA))
        {
            if (uiDestBPP == 24)
                pfnConverter = &NiDevImageConverter::ConvertPALA4To24;
            else if (uiDestBPP == 32)
                pfnConverter = &NiDevImageConverter::ConvertPALA4To32;
            else
                return false;
        }
        else if (kDestFmt == NiPixelFormat::PAL4) 
        {
            // Copy the image data and the palette, creating the palette with
            // no alpha
            for (unsigned int uiMip = uiMinLevel; uiMip <= uiMaxLevel; uiMip++)
            {
                memcpy(kDest.GetPixels(uiMip), kSrc.GetPixels(uiMip), 
                    kSrc.GetSizeInBytes(uiMip));
            }

            if (kSrc.GetPalette())
            {
                kDest.SetPalette(new NiPalette(false, 16,
                    kSrc.GetPalette()->GetEntries()));

                return true;
            }
            else
            {
                return false;
            }

        }
        else
        {
            // The equal formats case above handled PALA4 to PALA4, and the
            // case just above this handled PALA4 to PAL4
            // So, this must be a non-4-bit palette format.  We can't
            // convert that
            return false;
        }
    }
    else if (kSrcFmt == NiPixelFormat::PAL8)
    {
        if (!kSrc.GetPalette())
            return false;

        // Destination formats are PALA8, 16 bit RGB(A), 24 bit RGB
        // and 32 bit RGB(A)
        if ((eDestFmt == NiPixelFormat::RGB) || 
            (eDestFmt == NiPixelFormat::RGBA))
        {
            if (uiDestBPP == 16)
                pfnConverter = &NiDevImageConverter::ConvertPAL8To16;
            else if (uiDestBPP == 24)
                pfnConverter = &NiDevImageConverter::ConvertPAL8To24;
            else if (uiDestBPP == 32)
                pfnConverter = &NiDevImageConverter::ConvertPAL8To32;
            else
                return false;
        }
        else if (kDestFmt == NiPixelFormat::PALA8) 
        {
            // Copy the image data and the palette, putting 255's in the
            // alpha components of the palette entries
            for (unsigned int uiMip = uiMinLevel; uiMip <= uiMaxLevel; uiMip++)
            {
                memcpy(kDest.GetPixels(uiMip), kSrc.GetPixels(uiMip), 
                    kSrc.GetSizeInBytes(uiMip));
            }

            if (kSrc.GetPalette())
            {
                if (!kDest.GetPalette())
                    kDest.SetPalette(new NiPalette(*kSrc.GetPalette()));
                else
                    *kDest.GetPalette() = *kSrc.GetPalette();

                NiPalette::PaletteEntry* pkEntries 
                    = kDest.GetPalette()->GetEntries();

                unsigned int uiEntries = kDest.GetPalette()->GetNumEntries();

                for (unsigned int i = 0; i < uiEntries; i++)
                {
                    pkEntries->m_ucAlpha = 255;
                }

                return true;
            }
            else
            {
                return false;
            }

        }
        else
        {
            // The equal formats case above handled PAL8 to PAL8, and the
            // case just above this handled PAL8 to PALA8
            // So, this must be a non-8-bit palette format.  We can't
            // convert that
            return false;
        }
    }
    else if (kSrcFmt == NiPixelFormat::PALA8)
    {
        if (!kSrc.GetPalette())
            return false;

        if ((eDestFmt == NiPixelFormat::RGB) || 
            (eDestFmt == NiPixelFormat::RGBA))
        {
            if (uiDestBPP == 16)
                pfnConverter = &NiDevImageConverter::ConvertPALA8To16;
            else if (uiDestBPP == 24)
                pfnConverter = &NiDevImageConverter::ConvertPALA8To24;
            else if (uiDestBPP == 32)
                pfnConverter = &NiDevImageConverter::ConvertPALA8To32;
            else
                return false;
        }
        else if (kDestFmt == NiPixelFormat::PAL8) 
        {
            // Copy the image data and the palette, creating the palette with
            // no alpha
            for (unsigned int uiMip = uiMinLevel; uiMip <= uiMaxLevel; uiMip++)
            {
                memcpy(kDest.GetPixels(uiMip), kSrc.GetPixels(uiMip), 
                    kSrc.GetSizeInBytes(uiMip));
            }

            if (kSrc.GetPalette())
            {
                kDest.SetPalette(new NiPalette(false, 256,
                    kSrc.GetPalette()->GetEntries()));

                return true;
            }
            else 
            {
                return false;
            }

        }
        else
        {
            // The equal formats case above handled PALA8 to PALA8, and the
            // case just above this handled PALA8 to PAL8
            // So, this must be a non-8-bit palette format.  We can't
            // convert that
            return false;
        }
    }
    else if (kSrcFmt == NiPixelFormat::RGB24)
    {
        // Destination formats are 16 bit RGB(A), 24 bit RGB(A) 
        // and 32 bit RGB(A)    
        if ((eDestFmt == NiPixelFormat::RGB) || 
            (eDestFmt == NiPixelFormat::RGBA))
        {
            if (uiDestBPP == 16)
                pfnConverter = &NiDevImageConverter::ConvertRGB24To16;
            else if (uiDestBPP == 24)
                pfnConverter = &NiDevImageConverter::ConvertRGB24To24;
            else if (uiDestBPP == 32)
                pfnConverter = &NiDevImageConverter::ConvertRGB24To32;
            else
                return false;
        }
        else
        {
            return false;
        }
    }
    else if (kSrcFmt == NiPixelFormat::RGBA32)
    {
        if ((eDestFmt == NiPixelFormat::RGB) || 
            (eDestFmt == NiPixelFormat::RGBA))
        {
            if (uiDestBPP == 16)
                pfnConverter = &NiDevImageConverter::ConvertRGBA32To16;
            else if (uiDestBPP == 24)
                pfnConverter = &NiDevImageConverter::ConvertRGBA32To24; 
            else if (uiDestBPP == 32)
                pfnConverter = &NiDevImageConverter::ConvertRGBA32To32; 
            else
                return false;
        }
        else
        {
            return false;
        }
    }
    else if (kSrcFmt == NiPixelFormat::BUMP16)
    {
        if ((eDestFmt == NiPixelFormat::BUMP) || 
            (eDestFmt == NiPixelFormat::BUMPLUMA))
        {
            if (uiDestBPP == 16)
                pfnConverter = &NiDevImageConverter::ConvertBUMP16To16;
            else if (uiDestBPP == 32)
                pfnConverter = &NiDevImageConverter::ConvertBUMP16To32; 
            else
                return false;
        }
        else
        {
            return false;
        }
    }
    else if (kSrcFmt == NiPixelFormat::BUMPLUMA32)
    {
        if ((eDestFmt == NiPixelFormat::BUMP) || 
            (eDestFmt == NiPixelFormat::BUMPLUMA))
        {
            if (uiDestBPP == 16)
                pfnConverter = &NiDevImageConverter::ConvertBUMPLUMA32To16;
            else if (uiDestBPP == 32)
                pfnConverter = &NiDevImageConverter::ConvertBUMPLUMA32To32; 
            else
                return false;
        }
        else
        {
            return false;
        }
    }
    else if (kSrcFmt == NiPixelFormat::RGBA16 &&
        kDestFmt == NiPixelFormat::BGRA16)
    {
        pfnConverter 
            = &NiDevImageConverter::ConvertRGBA16ToBGRA16;
    }
    else if (kSrcFmt == NiPixelFormat::BGRA16 &&
        kDestFmt == NiPixelFormat::RGBA16)
    {
        pfnConverter 
            = &NiDevImageConverter::ConvertBGRA16ToRGBA16;

    }
    else
    {

        // Was not a conversion from standard format to odd format
        // Perhaps it is a conversion from an odd format to a standard format
        // We only support conversions to RGB24 and RGBA32
        // Also, only 16, 24 and 32-bit sources are supported
        if ((eSrcFmt != NiPixelFormat::RGB) && 
            (eSrcFmt != NiPixelFormat::RGBA))
        {
            return false;
        }

        if (kDestFmt == NiPixelFormat::RGBA32)
        {
            if (uiSrcBPP == 16)
            {
                if (kSrcBits.m_uiAM)
                {
                    pfnConverter 
                        = &NiDevImageConverter::Convert16AlphaToRGBA32;
                }
                else
                {
                    pfnConverter 
                        = &NiDevImageConverter::Convert16NoAlphaToRGBA32;
                }
            }
            else if (uiSrcBPP == 24)
            {
                pfnConverter = &NiDevImageConverter::Convert24ToRGBA32;
            }
            else if (uiSrcBPP == 32)
            {
                if (kSrcBits.m_uiAM)
                {
                    pfnConverter 
                        = &NiDevImageConverter::Convert32AlphaToRGBA32;
                }
                else
                {
                    pfnConverter 
                        = &NiDevImageConverter::Convert32NoAlphaToRGBA32;
                }
            }
            else
                return false;
        }
        else if (kDestFmt == NiPixelFormat::RGB24)
        {
            if (uiSrcBPP == 16)
                pfnConverter = &NiDevImageConverter::Convert16ToRGB24;
            else if (uiSrcBPP == 24)
                pfnConverter = &NiDevImageConverter::Convert24ToRGB24;
            else if (uiSrcBPP == 32)
                pfnConverter = &NiDevImageConverter::Convert32ToRGB24;
            else
                return false;
        }
        else
        {
            return false;
        }
    }
    
    for (unsigned int uiMip = uiMinLevel; uiMip <= uiMaxLevel; uiMip++)
    {
        (*pfnConverter)(kDest.GetWidth(uiMip), kDest.GetHeight(uiMip),
            kDest.GetPixels(uiMip), kSrc.GetPalette(), 
            kDestBits, kSrc.GetPixels(uiMip), kSrcBits);
    }

    return true;
}
//---------------------------------------------------------------------------
bool NiDevImageConverter::IsASupportedMipmapGenerationFormat(
    const NiPixelFormat& kSrcFmt) const
{
    if (IsAnAlphaSupportedMipmapGenerationFormat(kSrcFmt) ||
        IsANonAlphaSupportedMipmapGenerationFormat(kSrcFmt))
        return true;
    return false;
}
//---------------------------------------------------------------------------
bool NiDevImageConverter::IsAnAlphaSupportedMipmapGenerationFormat(
    const NiPixelFormat& kSrcFmt) const
{
    if ((kSrcFmt == NiPixelFormat::PALA4) ||
        (kSrcFmt == NiPixelFormat::PALA8) ||
        (kSrcFmt == NiPixelFormat::RGBA32))
        return true;
    return false;
}
//---------------------------------------------------------------------------
bool NiDevImageConverter::IsANonAlphaSupportedMipmapGenerationFormat(
    const NiPixelFormat& kSrcFmt) const
{
    if ((kSrcFmt == NiPixelFormat::PAL4) ||
        (kSrcFmt == NiPixelFormat::PAL8) || 
        (kSrcFmt == NiPixelFormat::RGB24))
        return true;
    return false;
}
//---------------------------------------------------------------------------
NiPixelData* NiDevImageConverter::GenerateMipmapLevels(
    const NiPixelData* pkSrc, NiPixelData* pkOptDest)
{
    const NiPixelFormat& kSrcFmt = pkSrc->GetPixelFormat();
    unsigned int uiFineRowStride;

    NiPixelFormat kDestFmt;

    if (IsANonAlphaSupportedMipmapGenerationFormat(kSrcFmt))
    {
        kDestFmt = NiPixelFormat::RGB24;
        uiFineRowStride = pkSrc->GetWidth()*3;
    }
    else if (IsAnAlphaSupportedMipmapGenerationFormat(kSrcFmt))
    {
        kDestFmt = NiPixelFormat::RGBA32;
        uiFineRowStride = pkSrc->GetWidth()*4;
    }
    else
        return NULL;

    NiPixelData* pkDest = 0;

    if (pkOptDest && (pkOptDest->GetPixelFormat() == kDestFmt) &&
        (pkOptDest->GetNumMipmapLevels() > 1))
    {
        pkDest = pkOptDest;
    }

    if (!pkDest)
    {
        pkDest = new NiPixelData(pkSrc->GetWidth(), pkSrc->GetHeight(), 
            kDestFmt, 0);
    }

    unsigned int uiMipmapLevels = pkDest->GetNumMipmapLevels();

    // if the source and the dest are not the same object, then we need to
    // copy/reformat the base mipmap level to the destination
    if (pkSrc != pkDest)
    {
        if(!ConvertPixelDataFormat(*pkDest, *pkSrc))
            return NULL;
    }

    if (kDestFmt == NiPixelFormat::RGB24)
    {
        unsigned int i, j, k;
        for (k = 1; k < uiMipmapLevels; k++)
        {
            const unsigned char* pucFine = pkDest->GetPixels(k - 1);
            unsigned char* pucCoarse = pkDest->GetPixels(k);

            unsigned int uiCoarseWidth = pkDest->GetWidth(k);
            unsigned int uiCoarseHeight = pkDest->GetHeight(k);
            unsigned int uiFineRowStride = pkDest->GetWidth(k - 1) * 3;

            if (pkDest->GetWidth(k - 1) == 1)
            {
                // if the fine level has a width of one, must special-case
                for (j = 0; j < uiCoarseHeight; j++)
                {
                    *(pucCoarse++) = ((unsigned int)pucFine[0] 
                        + (unsigned int)pucFine[3]) >> 1;
                    *(pucCoarse++) = ((unsigned int)pucFine[1] +
                        (unsigned int)pucFine[4]) >> 1;
                    *(pucCoarse++) = ((unsigned int)pucFine[2] + 
                        (unsigned int)pucFine[5]) >> 1;

                    // step down two pixels
                    pucFine += 6; 
                }
            }
            else if (pkDest->GetHeight(k - 1) == 1)
            {
                // if the fine level has a height of one, must special-case
                for (i = 0; i < uiCoarseWidth; i++)
                {
                    *(pucCoarse++) = ((unsigned int)pucFine[0] 
                        + (unsigned int)pucFine[3]) >> 1;
                    *(pucCoarse++) = ((unsigned int)pucFine[1] +
                        (unsigned int)pucFine[4]) >> 1;
                    *(pucCoarse++) = ((unsigned int)pucFine[2] + 
                        (unsigned int)pucFine[5]) >> 1;

                    pucFine += 6; // step over two pixels
                }
            }
            else
            {
                for (j = 0; j < uiCoarseHeight; j++)
                {
                    for (i = 0; i < uiCoarseWidth; i++)
                    {
                        *(pucCoarse++) 
                            = ((unsigned int)pucFine[0] 
                            + (unsigned int)pucFine[3] +
                            (unsigned int)pucFine[uiFineRowStride] + 
                            (unsigned int)pucFine[uiFineRowStride + 3]) >> 2;
                        *(pucCoarse++) 
                            = ((unsigned int)pucFine[1] +
                            (unsigned int)pucFine[4] +
                            (unsigned int)pucFine[uiFineRowStride + 1] + 
                            (unsigned int)pucFine[uiFineRowStride + 4]) >> 2;
                        *(pucCoarse++) 
                            = ((unsigned int)pucFine[2] + 
                            (unsigned int)pucFine[5] +
                            (unsigned int)pucFine[uiFineRowStride + 2] + 
                            (unsigned int)pucFine[uiFineRowStride + 5]) >> 2;

                        pucFine += 6; // step over two pixels
                    }
            
                    pucFine += uiFineRowStride; // an extra row
                }
            }
        }
    }
    else if (kDestFmt == NiPixelFormat::RGBA32)
    {
        unsigned int i, j, k;
        for (k = 1; k < uiMipmapLevels; k++)
        {
            const unsigned char* pucFine = pkDest->GetPixels(k - 1);
            unsigned char* pucCoarse = pkDest->GetPixels(k);

            unsigned int uiCoarseWidth = pkDest->GetWidth(k);
            unsigned int uiCoarseHeight = pkDest->GetHeight(k);
            unsigned int uiFineRowStride = pkDest->GetWidth(k - 1) * 4;

            if (pkDest->GetWidth(k - 1) == 1)
            {
                // if the fine level has a width of one, must special-case
                for (j = 0; j < uiCoarseHeight; j++)
                {
                    *(pucCoarse++) = ((unsigned int)pucFine[0] 
                        + (unsigned int)pucFine[4]) >> 1;
                    *(pucCoarse++) = ((unsigned int)pucFine[1] +
                        (unsigned int)pucFine[5]) >> 1;
                    *(pucCoarse++) = ((unsigned int)pucFine[2] + 
                        (unsigned int)pucFine[6]) >> 1;
                    *(pucCoarse++) = ((unsigned int)pucFine[3] + 
                        (unsigned int)pucFine[7]) >> 1;

                    // step down two pixels
                    pucFine += 8; 
                }
            }
            else if (pkDest->GetHeight(k - 1) == 1)
            {
                // if the fine level has a height of one, must special-case
                for (i = 0; i < uiCoarseWidth; i++)
                {
                    *(pucCoarse++) = ((unsigned int)pucFine[0] 
                        + (unsigned int)pucFine[4]) >> 1;
                    *(pucCoarse++) = ((unsigned int)pucFine[1] +
                        (unsigned int)pucFine[5]) >> 1;
                    *(pucCoarse++) = ((unsigned int)pucFine[2] + 
                        (unsigned int)pucFine[6]) >> 1;
                    *(pucCoarse++) = ((unsigned int)pucFine[3] + 
                        (unsigned int)pucFine[7]) >> 1;

                    pucFine += 8; // step over two pixels
                }
            }
            else
            {
                for (j = 0; j < uiCoarseHeight; j++)
                {
                    for (i = 0; i < uiCoarseWidth; i++)
                    {
                        *(pucCoarse++) 
                            = ((unsigned int)pucFine[0] 
                            + (unsigned int)pucFine[4] +
                            (unsigned int)pucFine[uiFineRowStride] + 
                            (unsigned int)pucFine[uiFineRowStride + 4]) >> 2;
                        *(pucCoarse++) 
                            = ((unsigned int)pucFine[1] +
                            (unsigned int)pucFine[5] +
                            (unsigned int)pucFine[uiFineRowStride + 1] + 
                            (unsigned int)pucFine[uiFineRowStride + 5]) >> 2;
                        *(pucCoarse++) 
                            = ((unsigned int)pucFine[2] + 
                            (unsigned int)pucFine[6] +
                            (unsigned int)pucFine[uiFineRowStride + 2] + 
                            (unsigned int)pucFine[uiFineRowStride + 6]) >> 2;
                        *(pucCoarse++) 
                            = ((unsigned int)pucFine[3] + 
                            (unsigned int)pucFine[7] +
                            (unsigned int)pucFine[uiFineRowStride + 3] + 
                            (unsigned int)pucFine[uiFineRowStride + 7]) >> 2;

                        pucFine += 8; // step over two pixels
                    }
            
                    pucFine += uiFineRowStride; // an extra row
                }
            }
        }
    }

    return pkDest;
}
//---------------------------------------------------------------------------
NiPixelData* NiDevImageConverter::GenerateMipmapPyramidFromFiles(
    const char* apcFilenames[], unsigned int uiNumLevels,
    const NiPixelData* pkSrc)
{
    if (!apcFilenames[0])
        return 0;

    NiPixelData* pkDest;
    NiPixelFormat kFmt;
    bool bMipmap;
    unsigned int uiWidth;
    unsigned int uiHeight;

    if (ReadImageFileInfo(apcFilenames[0], kFmt, bMipmap, uiWidth, uiHeight))
    {
        pkDest = new NiPixelData(uiWidth, uiHeight, kFmt, uiNumLevels);

        if (!pkDest)
            return 0;

        for (unsigned int i = 0; i < uiNumLevels; i++)
        {
            if (!apcFilenames[i])
            {
                delete pkDest;
                return 0;
            }

            NiPixelDataPtr spLevel;

            if (i == 0 && pkSrc)
                spLevel = (NiPixelData*)pkSrc;
            else
                spLevel = ReadImageFile(apcFilenames[i], NULL);

            if (!spLevel)
            {
                delete pkDest;
                return 0;
            }

            if (pkDest->GetSizeInBytes(i) != spLevel->GetSizeInBytes())
            {
                delete pkDest;
                return 0;
            }

            memcpy(pkDest->GetPixels(i), spLevel->GetPixels(), 
                spLevel->GetSizeInBytes());

            if (!i && kFmt.GetPalettized())
            {
                // Use the palette from the base image
                pkDest->SetPalette(spLevel->GetPalette());
            }
        }
    }
    else
    {
        return 0;
    }

    return pkDest;
}
//---------------------------------------------------------------------------
NiPixelData* NiDevImageConverter::ConvertForPlatform(Platform ePlatform, 
    const NiTexture::FormatPrefs& kPrefs, const NiPixelData* pkSrc,
    const NiPixelFormat& kDesiredFormat)
{
    assert(pkSrc);
    const NiPixelFormat& kSrcFmt = pkSrc->GetPixelFormat();

    const NiPixelFormat* pkDestFmt = FindClosestPixelFormat(ePlatform, 
        kPrefs, kSrcFmt, kDesiredFormat);

    if (pkDestFmt == &kSrcFmt)
    {
        // don't convert, since pkSrc is already in correct format
        return (NiPixelData*)pkSrc;
    }

    if (pkDestFmt == NULL)
    {
        return NULL;
    }

    if (*pkDestFmt == pkSrc->GetPixelFormat())
        return (NiPixelData*)pkSrc;

    if (CanConvertPixelData(pkSrc->GetPixelFormat(),*pkDestFmt) == false)
    {
        return NULL;
    }

    // allocate the required destination data
    NiPixelData* pkDest = new NiPixelData(pkSrc->GetWidth(), 
        pkSrc->GetHeight(), *pkDestFmt, pkSrc->GetNumMipmapLevels());

    if (ConvertPixelDataFormat(*pkDest, *pkSrc, -1))
        return pkDest;
    else
        return NULL;
}
//---------------------------------------------------------------------------
const NiPixelFormat* NiDevImageConverter::FindClosestPixelFormat(
    Platform ePlatform, const NiTexture::FormatPrefs& kFmtPrefs, 
    const NiPixelFormat& kSrcFmt, const NiPixelFormat& kDesiredFmt) const
{
    const NiPixelFormat* pkDestFmt;
    switch (ePlatform)
    {
        case ANY:
            // Temporary code to prevent palettized bump maps on Win32
            // In the future, this code should exist in separate
            // FindClosestPixelFormatDX8 and FindClosestPixelFormatDX9
            // functions, but that will require changing the tools'
            // interface.
            if ((kDesiredFmt.GetPalettized() || 
                (kDesiredFmt.GetBitsPerPixel() == 16)) &&
                (kFmtPrefs.m_ePixelLayout == NiTexture::FormatPrefs::BUMPMAP))
            {
                return &NiPixelFormat::RGBA32;
            }
            else
            {
                // return directly
                return &kDesiredFmt;
            }
        case PLAYSTATION2:
            pkDestFmt = FindClosestPixelFormatPS2(kFmtPrefs, 
                kSrcFmt, kDesiredFmt);
            break;
        case XBOX:
            pkDestFmt = FindClosestPixelFormatXBOX(kFmtPrefs, 
                kSrcFmt, kDesiredFmt);
            break;
        case GAMECUBE:
            pkDestFmt = FindClosestPixelFormatNGC(kFmtPrefs, 
                kSrcFmt, kDesiredFmt);
            break;
    }
    return pkDestFmt;
}
//---------------------------------------------------------------------------
bool NiDevImageConverter::ScalePixelDataAlpha(NiPixelData* pkSrc, 
    float fInScale)
{
    if (!pkSrc)
        return false;

    if (fInScale == 255.0f)
        return true;

    const NiPixelFormat& kFmt = pkSrc->GetPixelFormat();
    if (kFmt!= NiPixelFormat::PALA4 && 
        kFmt != NiPixelFormat::PALA8 && 
        kFmt != NiPixelFormat::RGBA32)
        return false;

    const float fScaleVal = fInScale / 255.0f;

    if (kFmt == NiPixelFormat::RGBA32)
    {
        unsigned int uiPS = pkSrc->GetPixelStride();

        for (unsigned int m = 0; m < pkSrc->GetNumMipmapLevels(); m++)
        {
            unsigned char* pucData = pkSrc->GetPixels(m);
            unsigned int uiRS = uiPS * pkSrc->GetWidth(m);
            unsigned int uiIndex = 0;
            
            for (unsigned int i = 0; i < pkSrc->GetWidth(m); i++)
            {
                for (unsigned int j = 0; j < pkSrc->GetHeight(m); j++)
                {
                    uiIndex = i * uiPS + j * uiRS + 3;
                    pucData[uiIndex] = 
                        (unsigned char)(pucData[uiIndex] * fScaleVal);
                }
            }
        }
    }
    else if (kFmt == NiPixelFormat::PALA8)
    {
        NiPalette* pkPalette = pkSrc->GetPalette();
        NiPalette::PaletteEntry* pkPaletteEntries = pkPalette->GetEntries();
        for (unsigned int i = 0; i < pkPalette->GetNumEntries(); i++)
        {
            unsigned char ucValue = pkPaletteEntries[i].m_ucAlpha;
            ucValue = (unsigned char)(ucValue * fScaleVal);
            pkPaletteEntries[i].m_ucAlpha = ucValue;
        }
    }
    else if (kFmt == NiPixelFormat::PALA4)
    {
        NiPalette* pkPalette = pkSrc->GetPalette();
        NiPalette::PaletteEntry* pkPaletteEntries = pkPalette->GetEntries();
        for (unsigned int i = 0; i < pkPalette->GetNumEntries(); i++)
        {
            unsigned char ucValue = pkPaletteEntries[i].m_ucAlpha;
            ucValue = (unsigned char)(ucValue * fScaleVal);
            pkPaletteEntries[i].m_ucAlpha = ucValue;
        }
    }


    return true;
}
//---------------------------------------------------------------------------
NiPixelData* NiDevImageConverter::ConvertForPS2ThreePass(NiPixelData* pkSrc,
    float fInScale /* = 127.0f */)
{
    NiPixelDataPtr spIn = pkSrc;
    NiPixelDataPtr spSrc;

    const NiPixelFormat& kFmt = pkSrc->GetPixelFormat();
    if (kFmt != NiPixelFormat::RGB24)
    {
        if (CanConvertPixelData(kFmt, NiPixelFormat::RGB24))
        {
            spSrc = ConvertPixelData(*spIn, NiPixelFormat::RGB24, NULL,
                pkSrc->GetNumMipmapLevels() > 1);
        }
        else
        {
            return 0;
        }
    }
    else
    {
        spSrc = spIn;
    }

    assert(spSrc);
    assert(spSrc->GetPixelStride() == 3);
    const unsigned int uiPixelStride = 3;
    const float fScaleVal = fInScale / 255.0f;
    NiPixelData* pkDest = new NiPixelData(spSrc->GetWidth(), 
        spSrc->GetHeight(), NiPixelFormat::RGB24NONINTERLEAVED, 
        spSrc->GetNumMipmapLevels());
    for (unsigned int m = 0; m < spSrc->GetNumMipmapLevels(); m++)
    {
        const unsigned char* pcOrigPix = spSrc->GetPixels(m);
        unsigned char* pcNewPix = pkDest->GetPixels(m);
        unsigned int uiWidth = pkSrc->GetWidth(m);
        unsigned int uiHeight = pkSrc->GetHeight(m);
        unsigned int uiRowStride = uiWidth * uiPixelStride;
        unsigned int uiPixArea = uiWidth * uiHeight;
        unsigned int uiOrigIndex; 
        unsigned int uiNewIndex; 
        unsigned int uiChannelIter = 0;

        for (unsigned int j = 0; j < uiHeight; j++)
        {
            for (unsigned int i = 0; i < uiWidth; i++)
            {
                for (unsigned int k = 0; k < 3; k++)
                {
                    uiOrigIndex = i * uiPixelStride + j * uiRowStride + k;
                    uiNewIndex = uiPixArea * k + uiChannelIter;
                    assert(uiNewIndex < uiPixArea * 3);
                    pcNewPix[uiNewIndex] = (unsigned char)
                        (pcOrigPix[uiOrigIndex] * fScaleVal);
                }

                if (++uiChannelIter == uiPixArea)
                    uiChannelIter = 0;
            }
        }
    }

    return pkDest;
}
//---------------------------------------------------------------------------
const NiPixelFormat* NiDevImageConverter::FindClosestPixelFormatPS2(
    const NiTexture::FormatPrefs& kFmtPrefs,
    const NiPixelFormat& kSrcFmt, const NiPixelFormat& kDesiredFmt) const
{
    bool bSrcAlpha = kSrcFmt.GetPalettized() ? 
        kSrcFmt.GetPaletteHasAlpha() : 
        kSrcFmt.GetBits(NiPixelFormat::ALPHA) > 0;
    if (kSrcFmt.GetCompressed())
        bSrcAlpha = true;

    // Rather than check if kFmtPrefs.m_ePixelLayout equals
    // NiTexture::FormatPrefs::TRUE_COLOR_32, we'll let that case be handled
    // by the catch-all return statement at the end of the function, which
    // returns either NiPixelFormat::RGBA32 or NiPixelFormat::RGB24, depending
    // on whether the source has alpha.
    
    if (kFmtPrefs.m_ePixelLayout == NiTexture::FormatPrefs::HIGH_COLOR_16)
    {
        return &NiDevImageConverter::RGBA5551;
    }
    
    if (kFmtPrefs.m_ePixelLayout == NiTexture::FormatPrefs::PALETTIZED_4)
    {
        return &NiPixelFormat::PALA4;
    }
    
    if (kFmtPrefs.m_ePixelLayout == NiTexture::FormatPrefs::PALETTIZED_8)
    {
        return &NiPixelFormat::PALA8;
    }
    
    if (kFmtPrefs.m_ePixelLayout == NiTexture::FormatPrefs::PIX_DEFAULT)
    {
        // Similar to how we didn't bother checking for
        // NiTexture::FormatPrefs::TRUE_COLOR_32 above, we won't bother
        // checking for values of 32 or 24 bits per pixel here. The default
        // code at the end of this function handles those cases.
        
        switch (kDesiredFmt.GetBitsPerPixel())
        {
        case 16:
            return &NiDevImageConverter::RGBA5551;
        case 8:
            return &NiPixelFormat::PALA8;
        case 4:
            return &NiPixelFormat::PALA4;
        }
    }
    
    return bSrcAlpha ? &NiPixelFormat::RGBA32 : &NiPixelFormat::RGB24;
}
//---------------------------------------------------------------------------
const NiPixelFormat* NiDevImageConverter::FindClosestPixelFormatXBOX(
    const NiTexture::FormatPrefs& kFmtPrefs,
    const NiPixelFormat& kSrcFmt, const NiPixelFormat& kDesiredFmt) const
{
    bool bSrcAlpha = kSrcFmt.GetPalettized() ? 
        kSrcFmt.GetPaletteHasAlpha() : 
        kSrcFmt.GetBits(NiPixelFormat::ALPHA) > 0;

    if (kSrcFmt.GetCompressed())
        bSrcAlpha = true;

    if (kFmtPrefs.m_ePixelLayout == NiTexture::FormatPrefs::TRUE_COLOR_32)
    {
        // 32-bit requested
        return &NiDevImageConverter::XBOX_RGBA8888;
    }

    if (kFmtPrefs.m_ePixelLayout == NiTexture::FormatPrefs::HIGH_COLOR_16)
    {
        if (bSrcAlpha)
        {
            // If the desired format only has 1-bit alpha, return 5551
            // Otherwise, return 4444
            if (kFmtPrefs.m_eAlphaFmt == NiTexture::FormatPrefs::BINARY)
                return &NiDevImageConverter::XBOX_RGBA5551;
            else
                return &NiDevImageConverter::XBOX_RGBA4444;
        }
        else
        {
            // No alpha --> return 565
            return &NiDevImageConverter::XBOX_RGB565;
        }
    }

    if (kFmtPrefs.m_ePixelLayout == NiTexture::FormatPrefs::COMPRESSED)
    {
        // If there is alpha in the image, we will default to DXT5,
        // otherwise we will use DXT1.
        if (bSrcAlpha && 
            (kFmtPrefs.m_eAlphaFmt == NiTexture::FormatPrefs::SMOOTH))
        {
            return &NiPixelFormat::DXT5;
        }
        else
        {
            return &NiPixelFormat::DXT1;
        }
    }

    if (kFmtPrefs.m_ePixelLayout == NiTexture::FormatPrefs::BUMPMAP)
    {
        // Bumpmaps --> 32-bit
        return &NiPixelFormat::RGBA32;
    }

    if ((kFmtPrefs.m_ePixelLayout == NiTexture::FormatPrefs::PALETTIZED_8) ||
        (kFmtPrefs.m_ePixelLayout == NiTexture::FormatPrefs::PALETTIZED_4))
    {
        // If there is alpha, return PALA8 to utilize alpha palettes
        // Otherwise, return a straight PAL8
        if (bSrcAlpha)
            return &NiPixelFormat::PALA8;
        else
            return &NiPixelFormat::PAL8;
    }

    if (kFmtPrefs.m_ePixelLayout == NiTexture::FormatPrefs::PIX_DEFAULT)
    {
        if (kDesiredFmt.GetPalettized())
        {
            // If palettized, return the appropriate PAL format
            if (bSrcAlpha)
                return &NiPixelFormat::PALA8;
            else
                return &NiPixelFormat::PAL8;
        }

        if (kDesiredFmt.GetCompressed())
            return &kDesiredFmt;

        if (kDesiredFmt.GetBitsPerPixel() == 16)
        {
            if (bSrcAlpha)
            {
                if (kSrcFmt.GetBits(NiPixelFormat::ALPHA) == 0x8000)
                    return &NiDevImageConverter::XBOX_RGBA5551;
                else
                    return &NiDevImageConverter::XBOX_RGBA4444;
            }
            else
            {
                return &NiDevImageConverter::XBOX_RGB565;
            }
        }
    }

    return &NiDevImageConverter::XBOX_RGBA8888;
}
//---------------------------------------------------------------------------
const NiPixelFormat* NiDevImageConverter::FindClosestPixelFormatNGC(
    const NiTexture::FormatPrefs& kFmtPrefs, 
    const NiPixelFormat& kSrcFmt, const NiPixelFormat& kDesiredFmt) const
{
    bool bSrcAlpha = kSrcFmt.GetPalettized() ? 
        kSrcFmt.GetPaletteHasAlpha() : 
        kSrcFmt.GetBits(NiPixelFormat::ALPHA) > 0;

    if (kSrcFmt.GetCompressed())
        bSrcAlpha = true;

    // Logic for conversion for NGC goes as follows.  Consider the format 
    // preferences first.  They override the desired file format since
    // the renderer will convert at load time anyway based off the format
    // preferences.  Once the format preferences are honored, let's try
    // to match the desired format as much as possible.  In the case of 
    // PIX_DEFAULT we honor the desired format.

    if (kFmtPrefs.m_ePixelLayout == NiTexture::FormatPrefs::TRUE_COLOR_32)
    {
        // 32-bit was requested, and we can convert anything to 32
        return &NiPixelFormat::RGBA32;
    }

    if (kFmtPrefs.m_ePixelLayout == NiTexture::FormatPrefs::HIGH_COLOR_16)
    {
        return bSrcAlpha ? &NiDevImageConverter::NGC_RGBA4443 : 
            &NiDevImageConverter::NGC_RGB565;
    }

    if (kFmtPrefs.m_ePixelLayout == NiTexture::FormatPrefs::PALETTIZED_8 ||
        kFmtPrefs.m_ePixelLayout == NiTexture::FormatPrefs::PALETTIZED_4)
    {
        return bSrcAlpha ? &NiPixelFormat::PALA8 : &NiPixelFormat::PAL8;
    }

    if (kFmtPrefs.m_ePixelLayout == NiTexture::FormatPrefs::COMPRESSED)
    {
        return &NiPixelFormat::DXT1;
    }

    if (kFmtPrefs.m_ePixelLayout == NiTexture::FormatPrefs::BUMPMAP)
    {
        // We need 32-bit to handle the NGC bump format which is HXdUdV.
        // We can't pack offsets tight to height since the indirect TEV
        // hardware needs the last two channels for inputs.
        return &NiPixelFormat::RGBA32;
    }

    if (kFmtPrefs.m_ePixelLayout == NiTexture::FormatPrefs::PIX_DEFAULT)
    {
        if (kDesiredFmt.GetPalettized())
            return bSrcAlpha ? &NiPixelFormat::PALA8 : &NiPixelFormat::PAL8;

        if (kDesiredFmt.GetBitsPerPixel() == 16)
        {
            return bSrcAlpha ? &NiDevImageConverter::NGC_RGBA4443 : 
                &NiDevImageConverter::NGC_RGB565;
        }

        if (kDesiredFmt.GetCompressed())
            return &NiPixelFormat::DXT1;

        // Fall through to 32-bit.
    }

    // NGC cannot use 24-bit images, so we'd have to go to RGBA32 on the
    // console anyway.  We might as well convert here to save the per-pixel
    // operations at runtime and reduce memory fragmentation.  It will cause
    // longer DVD load times.
    return &NiPixelFormat::RGBA32;
}
//---------------------------------------------------------------------------
NiPixelData* NiDevImageConverter::GenerateBumpMap(
    const NiPixelData& kSrc, const NiPixelFormat& kDestFmt)
{
    // This function stores up to 4 values in the bump map.  If the dest
    // ends up as BUMP16, then it stores 8 bits of dU followed by 8 bits
    // of dV.  If the foramt is BUMPLUMA32, then dU, dV, L, and H are stored
    // where L is the luma value and H is the original height map height.
    // On most platforms, these 8 bit values are stored as dU, dV, L, H.  On
    // NGC, they are stored as H, L, dU, dV to work correctly with the TEV.
    NiPixelData* pkDest = NULL;

    unsigned int uiWidth = kSrc.GetWidth();
    unsigned int uiHeight = kSrc.GetHeight();
    unsigned int uiLevels = kSrc.GetNumMipmapLevels();
    unsigned int uiSrcPixelStride;
    unsigned int uiDestPixelStride;

    unsigned int l, i, j;

    if (kSrc.GetPixelFormat() == NiPixelFormat::RGBA32)
    {
        pkDest = new NiPixelData(uiWidth, uiHeight, 
            NiPixelFormat::BUMPLUMA32, uiLevels);

        unsigned int l, i, j;

        // copy luminance to the destination
        for (l = 0; l < uiLevels; l++)
        {
            unsigned char* pucDest = pkDest->GetPixels(l);
    
            uiWidth = kSrc.GetWidth(l);
            uiHeight = kSrc.GetHeight(l);
            
            const unsigned char* pucSrc = kSrc.GetPixels(l);

            for (j = 0; j < uiHeight; j++)
            {
                for (i = 0; i < uiWidth; i++)
                {
                    // Copy the luma from the alpha and the red value to be
                    // the height.  This assumes that the RGB is a true 
                    // greyscale height map and R == G == B.  This is ifdef'd 
                    // for NGC because NGC bump formats need height in R and
                    // 255 in G instead of B and A
                    pucDest[2] = pucSrc[3];
                    pucDest[3] = pucSrc[0];

                    pucSrc += 4;
                    pucDest += 4;
                }
            }
        }

        uiSrcPixelStride = 4;
        uiDestPixelStride = 4;
    }
    else if ((kSrc.GetPixelFormat() == NiPixelFormat::RGB24) &&
        (kDestFmt == NiPixelFormat::BUMPLUMA32))
    {
        NiOutputDebugString("Warning: Creating a BUMPLUMA32 image from\n"
            "RGB24.  All luma values will be 1.\n");

        pkDest = new NiPixelData(uiWidth, uiHeight, 
            NiPixelFormat::BUMPLUMA32, uiLevels);

        unsigned int l, i, j;

        // copy luminance to the destination
        for (l = 0; l < uiLevels; l++)
        {
            unsigned char* pucDest = pkDest->GetPixels(l);
    
            uiWidth = kSrc.GetWidth(l);
            uiHeight = kSrc.GetHeight(l);
            
            const unsigned char* pucSrc = kSrc.GetPixels(l);

            for (j = 0; j < uiHeight; j++)
            {
                for (i = 0; i < uiWidth; i++)
                {
                    // No alpha in src, so we hard code in 0xff
                    pucDest[2] = 0xff;
                    pucDest[3] = pucSrc[0];

                    pucSrc += 3;
                    pucDest += 4;
                }
            }
        }

        uiSrcPixelStride = 3;
        uiDestPixelStride = 4;
    }
    else if (kSrc.GetPixelFormat() == NiPixelFormat::RGB24)
    {
        pkDest = new NiPixelData(uiWidth, uiHeight, NiPixelFormat::BUMP16, 
            uiLevels);

        uiSrcPixelStride = 3;
        uiDestPixelStride = 2;
    }
    else
    {
        return NULL;
    }
    
    for (l = 0; l < uiLevels; l++)
    {
        unsigned char* pucDest = pkDest->GetPixels(l);

        uiWidth = kSrc.GetWidth(l);
        uiHeight = kSrc.GetHeight(l);
        
        const unsigned char* pucSrc = kSrc.GetPixels(l);
        const unsigned char* pucSrcU = pucSrc + uiSrcPixelStride;
        const unsigned char* pucSrcV = pucSrc + (uiWidth * uiSrcPixelStride);

        uiWidth--;
        uiHeight--;

        for (j = 0; j < uiHeight; j++)
        {
            for (i = 0; i < uiWidth; i++)
            {
                // using first-order forward diffs
                short s00 = *pucSrc;
                short s01 = *pucSrcU;
                short s10 = *pucSrcV;

                short sDU = s01 - s00;
                short sDV = s10 - s00;

                // the values above could end up being 9 bits (-255...255)
                // but we DO NOT shift them to the right one bit before
                // assigning them to the 8-bit map.  Rather, we choose to
                // simply drop the high-order bit.  As a result, if a 
                // height-map pixel and its neighbor differ by more than 
                // 127 levels in either direction (+/-), then the 
                // resulting bump pixel will be "noise".  However, a bump
                // height discontinuity of >127 is such a spike that noise
                // is probably a reasonable value.

                pucDest[0] = (unsigned char)sDU;
                pucDest[1] = (unsigned char)sDV;

                pucSrc += uiSrcPixelStride;
                pucSrcU += uiSrcPixelStride;
                pucSrcV += uiSrcPixelStride;
                pucDest += uiDestPixelStride;
            }

            // Special-case the row-end pixel (this cannot be the 
            // lower-right corner pixel, since we are inside the j loop)
            
            if (i)
            {
                // backward first difference
                pucDest[0] = *pucSrc - *(pucSrc - uiSrcPixelStride);
            }
            else
            {
                // single column - just use 0
                pucDest[0] = 0;
            }

            pucDest[1] = *pucSrcV - *pucSrc;

            pucSrc += uiSrcPixelStride;
            pucSrcU += uiSrcPixelStride;
            pucSrcV += uiSrcPixelStride;
            pucDest += uiDestPixelStride;
        }

        // special-case the final row (note uiWidth+1 to correct for 
        // decrement of the value above)
        pucSrcV = pucSrc - (uiWidth + 1) * uiSrcPixelStride;

        for (i = 0; i < uiWidth; i++)
        {
            // using first-order forward diffs
            short s00 = *pucSrc;
            short s01 = *pucSrcU;
            short s10 = *pucSrcV;

            short sDU = s01 - s00;

            // Must flip, as s10 is a backward diff
            short sDV = s00 - s10;

            // the values above could end up being 9 bits (-255...255)
            // but we DO NOT shift them to the right one bit before
            // assigning them to the 8-bit map.  Rather, we choose to
            // simply drop the high-order bit.  As a result, if a 
            // height-map pixel and its neighbor differ by more than 
            // 127 levels in either direction (+/-), then the 
            // resulting bump pixel will be "noise".  However, a bump
            // height discontinuity of >127 is such a spike that noise
            // is probably a reasonable value.

            pucDest[0] = (unsigned char)sDU;
            pucDest[1] = (unsigned char)sDV;

            pucSrc += uiSrcPixelStride;
            pucSrcU += uiSrcPixelStride;
            pucSrcV += uiSrcPixelStride;
            pucDest += uiDestPixelStride;
        }

        // Special-case the row-end pixel (this is the 
        // lower-right corner pixel)
        
        if (i)
        {
            // backward first difference
            pucDest[0] = *pucSrc - *(pucSrc - uiSrcPixelStride);

            if (j)
            {
                // backward first difference
                pucDest[1] = *pucSrc - *pucSrcV;

            }
            else
            {
                // single row - just use 0
                pucDest[1] = 0;
            }
        }
        else
        {
            // single column - just use 0
            pucDest[0] = 0;

            if (j)
            {
                // backward first difference
                pucDest[1] = *pucSrc - *pucSrcV;

            }
            else
            {
                // single row - just use 0
                pucDest[1] = 0;
            }
        }
    }

    return pkDest;
}
//---------------------------------------------------------------------------

#define PackPixel(val, kBits, cComp) \
    (((((unsigned long)val)>> kBits. m_uc##cComp##Q) \
    << kBits. m_uc##cComp##S) & kBits. m_ui##cComp##M)

#define UnpackPixel(pS, kBits, cComp) \
    ((unsigned char)((((*pS) & kBits. m_ui##cComp##M) \
    >> kBits. m_uc##cComp##S) << kBits. m_uc##cComp##Q))

//---------------------------------------------------------------------------
void NiDevImageConverter::ConvertRGBA16ToBGRA16( unsigned int uiWidth, 
    unsigned int uiHeight, unsigned char* pucDest, const NiPalette* pkSrcPal, 
    const PixelBits& kDestBits, const unsigned char* pucSrc, 
    const PixelBits& kSrcBits) 
{
    const unsigned short* pusSrc = (const unsigned short*)pucSrc;
    unsigned short* pusW = (unsigned short*)pucDest;

    for (unsigned int y = 0; y < uiHeight; y++)
    {
        for (unsigned int x = 0; x < uiWidth; x++)
        {
            unsigned char ucR, ucG, ucB, ucA;
            ucR = UnpackPixel(pusSrc, kSrcBits, R);
            ucG = UnpackPixel(pusSrc, kSrcBits, G);
            ucB = UnpackPixel(pusSrc, kSrcBits, B);
            ucA = UnpackPixel(pusSrc, kSrcBits, A);

            *pusW = (unsigned short)(
                PackPixel(ucR, kDestBits, R) |
                PackPixel(ucG, kDestBits, G) |
                PackPixel(ucB, kDestBits, B) |
                PackPixel(ucA, kDestBits, A));

            pusW++;
            pusSrc++;
        }
    }
}
//---------------------------------------------------------------------------
void NiDevImageConverter::ConvertBGRA16ToRGBA16(unsigned int uiWidth, 
    unsigned int uiHeight, unsigned char* pucDest, const NiPalette* pkSrcPal, 
    const PixelBits& kDestBits, const unsigned char* pucSrc, 
    const PixelBits& kSrcBits) 
{
    // Function
    ConvertRGBA16ToBGRA16( uiWidth, uiHeight, pucDest, pkSrcPal, kDestBits,
        pucSrc, kSrcBits );
}
//---------------------------------------------------------------------------
void NiDevImageConverter::ConvertPAL4To24(unsigned int uiWidth, 
    unsigned int uiHeight, unsigned char* pucDest, const NiPalette* pkSrcPal, 
    const PixelBits& kDestBits, const unsigned char* pucSrc, 
    const PixelBits& kSrcBits) 
{
    assert(pkSrcPal);
    const NiPalette::PaletteEntry* pkPal = pkSrcPal->GetEntries();

    if (kDestBits.m_uiGM != 0x0000ff00)
        return;
    
    // Expand out and treat as ConvertPAL8To32
    unsigned char* pucExpanded = new unsigned char[ uiHeight * uiWidth ];
    unsigned char* pucStart = pucExpanded;

    unsigned int i;

    for (i=0; i < uiHeight*(uiWidth >> 1); i++)
    {
        *pucExpanded++ = pucSrc[i] >> 4;
        *pucExpanded++ = pucSrc[i] & 0x0f;
    }

    pucExpanded = pucStart;


    if (kDestBits.m_uiRM == 0x000000ff)
    {
        // must expand data from palettized to RGB
        for (unsigned int y = 0; y < uiHeight; y++)
        {
            // Set pointer to next row
            for (unsigned int x = 0; x < uiWidth; x++)
            {
                *(pucDest++) = pkPal[*pucExpanded].m_ucRed;
                *(pucDest++) = pkPal[*pucExpanded].m_ucGreen;
                *(pucDest++) = pkPal[*pucExpanded].m_ucBlue;

                pucExpanded++;
            }
        }
    }
    else if (kDestBits.m_uiRM == 0x00ff0000)
    {
        // must expand data from palettized to BGR
        for (unsigned int y = 0; y < uiHeight; y++)
        {
            for (unsigned int x = 0; x < uiWidth; x++)
            {
                *(pucDest++) = pkPal[*pucExpanded].m_ucBlue;
                *(pucDest++) = pkPal[*pucExpanded].m_ucGreen;
                *(pucDest++) = pkPal[*pucExpanded].m_ucRed;

                pucExpanded++;
            }
        }
    }

    delete [] pucStart;
}
//---------------------------------------------------------------------------
void NiDevImageConverter::ConvertPAL4To32(unsigned int uiWidth, 
    unsigned int uiHeight, unsigned char* pucDest, const NiPalette* pkSrcPal, 
    const PixelBits& kDestBits, const unsigned char* pucSrc, 
    const PixelBits& kSrcBits) 
{
    assert(pkSrcPal);
    const NiPalette::PaletteEntry* pkPal = pkSrcPal->GetEntries();

    // Expand out and treat as ConvertPAL8To32
    unsigned char* pucExpanded = new unsigned char[ uiHeight * uiWidth ];
    unsigned char* pucStart = pucExpanded;

    unsigned int i;

    for (i=0; i < uiHeight*(uiWidth >> 1); i++)
    {
        *pucExpanded++ = pucSrc[i] >> 4;
        *pucExpanded++ = pucSrc[i] & 0x0f;
    }

    pucExpanded = pucStart;

    unsigned long aulLut[16];
    for (i = 0; i < 16; i++)
    {
        aulLut[i] = (unsigned long)(
            PackPixel(pkPal[i].m_ucRed, kDestBits, R) |
            PackPixel(pkPal[i].m_ucGreen, kDestBits, G) |
            PackPixel(pkPal[i].m_ucBlue, kDestBits, B) |
            PackPixel(255, kDestBits, A));
    }

    unsigned int* puiDW = (unsigned int*)pucDest;
    for (unsigned int y = 0; y < uiHeight; y++)
    {
        for (unsigned int x = 0; x < uiWidth; x++)
            *(puiDW++) = aulLut[*(pucExpanded++)];
    }

    delete [] pucStart;
}
//---------------------------------------------------------------------------
void NiDevImageConverter::ConvertPALA4To24(unsigned int uiWidth, 
    unsigned int uiHeight, unsigned char* pucDest, const NiPalette* pkSrcPal, 
    const PixelBits& kDestBits, const unsigned char* pucSrc, 
    const PixelBits& kSrcBits) 
{
    assert(pkSrcPal);
    const NiPalette::PaletteEntry* pkPal = pkSrcPal->GetEntries();

    if (kDestBits.m_uiGM != 0x0000ff00)
        return;
   
    // Expand out and treat as ConvertPAL8To32
    unsigned char* pucExpanded = new unsigned char[ uiHeight * uiWidth ];
    unsigned char* pucStart = pucExpanded;

    unsigned int i;

    for (i=0; i < uiHeight*(uiWidth >> 1); i++)
    {
        *pucExpanded++ = pucSrc[i] >> 4;
        *pucExpanded++ = pucSrc[i] & 0x0f;
    }

    pucExpanded = pucStart;   
    
    if (kDestBits.m_uiRM == 0x000000ff)
    {
        // must expand data from palettized to RGB
        for (unsigned int y = 0; y < uiHeight; y++)
        {
            for (unsigned int x = 0; x < uiWidth; x++)
            {
                *(pucDest++) = pkPal[*pucExpanded].m_ucRed;
                *(pucDest++) = pkPal[*pucExpanded].m_ucGreen;
                *(pucDest++) = pkPal[*pucExpanded].m_ucBlue;

                pucExpanded++;
            }
        }
    }
    else if (kDestBits.m_uiRM == 0x00ff0000)
    {
        // must expand data from palettized to BGR
        for (unsigned int y = 0; y < uiHeight; y++)
        {
            for (unsigned int x = 0; x < uiWidth; x++)
            {
                *(pucDest++) = pkPal[*pucExpanded].m_ucBlue;
                *(pucDest++) = pkPal[*pucExpanded].m_ucGreen;
                *(pucDest++) = pkPal[*pucExpanded].m_ucRed;

                pucExpanded++;
            }
        }
    }

    delete [] pucStart;
}
//---------------------------------------------------------------------------
void NiDevImageConverter::ConvertPALA4To32(unsigned int uiWidth, 
    unsigned int uiHeight, unsigned char* pucDest, const NiPalette* pkSrcPal, 
    const PixelBits& kDestBits, const unsigned char* pucSrc, 
    const PixelBits& kSrcBits) 
{
    assert(pkSrcPal);
    const NiPalette::PaletteEntry* pkPal = pkSrcPal->GetEntries();

    // Expand out and treat as ConvertPAL8To32
    unsigned char* pucExpanded = new unsigned char[ uiHeight * uiWidth ];
    unsigned char* pucStart = pucExpanded;

    unsigned int i;

    for (i=0; i < uiHeight*(uiWidth >> 1); i++)
    {
        *pucExpanded++ = pucSrc[i] >> 4;
        *pucExpanded++ = pucSrc[i] & 0x0f;
    }

    pucExpanded = pucStart;

    unsigned long aulLut[16];
    for (i = 0; i < 16; i++)
    {
        aulLut[i] = (unsigned long)(
            PackPixel(pkPal[i].m_ucRed, kDestBits, R) |
            PackPixel(pkPal[i].m_ucGreen, kDestBits, G) |
            PackPixel(pkPal[i].m_ucBlue, kDestBits, B) |
            PackPixel(pkPal[i].m_ucAlpha, kDestBits, A));
    }

    unsigned int* puiDW = (unsigned int*)pucDest;
    for (unsigned int y = 0; y < uiHeight; y++)
    {
        for (unsigned int x = 0; x < uiWidth; x++)
            *(puiDW++) = aulLut[*(pucExpanded++)];
    }

    delete [] pucStart;
}
//---------------------------------------------------------------------------
void NiDevImageConverter::ConvertPAL8To16(unsigned int uiWidth, 
    unsigned int uiHeight, unsigned char* pucDest, const NiPalette* pkSrcPal, 
    const PixelBits& kDestBits, const unsigned char* pucSrc, 
    const PixelBits& kSrcBits) 
{
    assert(pkSrcPal);
    const NiPalette::PaletteEntry* pkPal = pkSrcPal->GetEntries();

    // must expand data from palettized to RGB
    unsigned short ausLut[256];
    for (unsigned int i = 0; i < 256; i++)
    {
        ausLut[i] = (unsigned short)(
            PackPixel(pkPal[i].m_ucRed, kDestBits, R) |
            PackPixel(pkPal[i].m_ucGreen, kDestBits, G) |
            PackPixel(pkPal[i].m_ucBlue, kDestBits, B) |
            PackPixel(255, kDestBits, A));
    }

    unsigned short* pusW = (unsigned short*)pucDest;
    for (unsigned int y = 0; y < uiHeight; y++)
    {
        // Set pointer to next row
        for (unsigned int x = 0; x < uiWidth; x++)
            *(pusW++) = ausLut[*(pucSrc++)];
    }
}
//---------------------------------------------------------------------------
void NiDevImageConverter::ConvertPAL8To24(unsigned int uiWidth, 
    unsigned int uiHeight, unsigned char* pucDest, const NiPalette* pkSrcPal, 
    const PixelBits& kDestBits, const unsigned char* pucSrc, 
    const PixelBits& kSrcBits) 
{
    assert(pkSrcPal);
    const NiPalette::PaletteEntry* pkPal = pkSrcPal->GetEntries();

    if (kDestBits.m_uiGM != 0x0000ff00)
        return;
    
    if (kDestBits.m_uiRM == 0x000000ff)
    {
        // must expand data from palettized to RGB
        for (unsigned int y = 0; y < uiHeight; y++)
        {
            // Set pointer to next row
            for (unsigned int x = 0; x < uiWidth; x++)
            {
                *(pucDest++) = pkPal[*pucSrc].m_ucRed;
                *(pucDest++) = pkPal[*pucSrc].m_ucGreen;
                *(pucDest++) = pkPal[*pucSrc].m_ucBlue;

                pucSrc++;
            }
        }
    }
    else if (kDestBits.m_uiRM == 0x00ff0000)
    {
        // must expand data from palettized to BGR
        for (unsigned int y = 0; y < uiHeight; y++)
        {
            for (unsigned int x = 0; x < uiWidth; x++)
            {
                *(pucDest++) = pkPal[*pucSrc].m_ucBlue;
                *(pucDest++) = pkPal[*pucSrc].m_ucGreen;
                *(pucDest++) = pkPal[*pucSrc].m_ucRed;

                pucSrc++;
            }
        }
    }
}
//---------------------------------------------------------------------------
void NiDevImageConverter::ConvertPAL8To32(unsigned int uiWidth, 
    unsigned int uiHeight, unsigned char* pucDest, const NiPalette* pkSrcPal, 
    const PixelBits& kDestBits, const unsigned char* pucSrc, 
    const PixelBits& kSrcBits) 
{
    assert(pkSrcPal);
    const NiPalette::PaletteEntry* pkPal = pkSrcPal->GetEntries();

    unsigned long aulLut[256];
    for (unsigned int i = 0; i < 256; i++)
    {
        aulLut[i] = (unsigned long)(
            PackPixel(pkPal[i].m_ucRed, kDestBits, R) |
            PackPixel(pkPal[i].m_ucGreen, kDestBits, G) |
            PackPixel(pkPal[i].m_ucBlue, kDestBits, B) |
            PackPixel(255, kDestBits, A));
    }

    unsigned int* puiDW = (unsigned int*)pucDest;

    for (unsigned int y = 0; y < uiHeight; y++)
    {
        for (unsigned int x = 0; x < uiWidth; x++)
            *(puiDW++) = aulLut[*(pucSrc++)];
    }
}
//---------------------------------------------------------------------------
void NiDevImageConverter::ConvertPALA8To16(unsigned int uiWidth, 
    unsigned int uiHeight, unsigned char* pucDest, const NiPalette* pkSrcPal, 
    const PixelBits& kDestBits, const unsigned char* pucSrc, 
    const PixelBits& kSrcBits) 
{
    assert(pkSrcPal);
    const NiPalette::PaletteEntry* pkPal = pkSrcPal->GetEntries();

    // must expand data from palettized to RGB
    unsigned short ausLut[256];
    for (unsigned int i = 0; i < 256; i++)
    {
        ausLut[i] = (unsigned short)(
            PackPixel(pkPal[i].m_ucRed, kDestBits, R) |
            PackPixel(pkPal[i].m_ucGreen, kDestBits, G) |
            PackPixel(pkPal[i].m_ucBlue, kDestBits, B) |
            PackPixel(pkPal[i].m_ucAlpha, kDestBits, A));
    }

    unsigned short* pusW = (unsigned short*)pucDest;
    for (unsigned int y = 0; y < uiHeight; y++)
    {
        for (unsigned int x = 0; x < uiWidth; x++)
            *(pusW++) = ausLut[*(pucSrc++)];
    }
}
//---------------------------------------------------------------------------
void NiDevImageConverter::ConvertPALA8To24(unsigned int uiWidth, 
    unsigned int uiHeight, unsigned char* pucDest, const NiPalette* pkSrcPal, 
    const PixelBits& kDestBits, const unsigned char* pucSrc, 
    const PixelBits& kSrcBits) 
{
    assert(pkSrcPal);
    const NiPalette::PaletteEntry* pkPal = pkSrcPal->GetEntries();

    if (kDestBits.m_uiGM != 0x0000ff00)
        return;
    
    if (kDestBits.m_uiRM == 0x000000ff)
    {
        // must expand data from palettized to RGB
        for (unsigned int y = 0; y < uiHeight; y++)
        {
            for (unsigned int x = 0; x < uiWidth; x++)
            {
                *(pucDest++) = pkPal[*pucSrc].m_ucRed;
                *(pucDest++) = pkPal[*pucSrc].m_ucGreen;
                *(pucDest++) = pkPal[*pucSrc].m_ucBlue;

                pucSrc++;
            }
        }
    }
    else if (kDestBits.m_uiRM == 0x00ff0000)
    {
        // must expand data from palettized to BGR
        for (unsigned int y = 0; y < uiHeight; y++)
        {
            for (unsigned int x = 0; x < uiWidth; x++)
            {
                *(pucDest++) = pkPal[*pucSrc].m_ucBlue;
                *(pucDest++) = pkPal[*pucSrc].m_ucGreen;
                *(pucDest++) = pkPal[*pucSrc].m_ucRed;

                pucSrc++;
            }
        }
    }
}
//---------------------------------------------------------------------------
void NiDevImageConverter::ConvertPALA8To32(unsigned int uiWidth, 
    unsigned int uiHeight, unsigned char* pucDest, const NiPalette* pkSrcPal, 
    const PixelBits& kDestBits, const unsigned char* pucSrc, 
    const PixelBits& kSrcBits) 
{
    assert(pkSrcPal);
    const NiPalette::PaletteEntry* pkPal = pkSrcPal->GetEntries();

    unsigned long aulLut[256];
    for (unsigned int i = 0; i < 256; i++)
    {
        aulLut[i] = (unsigned long)(
            PackPixel(pkPal[i].m_ucRed, kDestBits, R) |
            PackPixel(pkPal[i].m_ucGreen, kDestBits, G) |
            PackPixel(pkPal[i].m_ucBlue, kDestBits, B) |
            PackPixel(pkPal[i].m_ucAlpha, kDestBits, A));
    }

    unsigned int* puiDW = (unsigned int*)pucDest;
    for (unsigned int y = 0; y < uiHeight; y++)
    {
        for (unsigned int x = 0; x < uiWidth; x++)
            *(puiDW++) = aulLut[*(pucSrc++)];
    }
}
//---------------------------------------------------------------------------
void NiDevImageConverter::ConvertRGB24To16(unsigned int uiWidth, 
    unsigned int uiHeight, unsigned char* pucDest, const NiPalette* pkSrcPal, 
    const PixelBits& kDestBits, const unsigned char* pucSrc, 
    const PixelBits& kSrcBits) 
{
    unsigned short* pusW = (unsigned short*)pucDest;

    for (unsigned int y = 0; y < uiHeight; y++)
    {
        for (unsigned int x = 0; x < uiWidth; x++)
        {
            unsigned char ucR = *(pucSrc++);
            unsigned char ucG = *(pucSrc++);
            unsigned char ucB = *(pucSrc++);

            *pusW = (unsigned short)(
                PackPixel(ucR, kDestBits, R) |
                PackPixel(ucG, kDestBits, G) |
                PackPixel(ucB, kDestBits, B) |
                PackPixel(255, kDestBits, A));

            pusW++;
        }
    }
}
//---------------------------------------------------------------------------
void NiDevImageConverter::ConvertRGB24To24(unsigned int uiWidth, 
    unsigned int uiHeight, unsigned char* pucDest, const NiPalette* pkSrcPal, 
    const PixelBits& kDestBits, const unsigned char* pucSrc, 
    const PixelBits& kSrcBits) 
{
    // direct copy of 24-bit data
    if (kDestBits.m_uiGM != 0x00ff00)
        return;
    
    if (kDestBits.m_uiRM == 0x00ff0000)
    {
        // must expand data from RGB to BGR
        for (unsigned int y = 0; y < uiHeight; y++)
        {
            for (unsigned int x = 0; x < uiWidth; x++)
            {
                *(pucDest++) = *(pucSrc+2);
                *(pucDest++) = *(pucSrc+1);
                *(pucDest++) = *pucSrc;

                pucSrc+=3;
            }
        }
    }
    else if (kDestBits.m_uiRM == 0x000000ff)
    {
        memcpy(pucDest, pucSrc, 3 * uiWidth * uiHeight);
    }
}
//---------------------------------------------------------------------------
void NiDevImageConverter::ConvertRGB24To32(unsigned int uiWidth, 
    unsigned int uiHeight, unsigned char* pucDest, const NiPalette* pkSrcPal, 
    const PixelBits& kDestBits, const unsigned char* pucSrc, 
    const PixelBits& kSrcBits) 
{
    unsigned int* puiDW = (unsigned int*)pucDest;
    for (unsigned int y = 0; y < uiHeight; y++)
    {
        for (unsigned int x = 0; x < uiWidth; x++)
        {
            unsigned char ucR = *(pucSrc++);
            unsigned char ucG = *(pucSrc++);
            unsigned char ucB = *(pucSrc++);

            *puiDW = (unsigned int)(
                PackPixel(ucR, kDestBits, R) |
                PackPixel(ucG, kDestBits, G) |
                PackPixel(ucB, kDestBits, B) |
                PackPixel(255, kDestBits, A));

            puiDW++;
        }
    }
}
//---------------------------------------------------------------------------
void NiDevImageConverter::ConvertRGBA32To16(unsigned int uiWidth, 
    unsigned int uiHeight, unsigned char* pucDest, const NiPalette* pkSrcPal, 
    const PixelBits& kDestBits, const unsigned char* pucSrc, 
    const PixelBits& kSrcBits) 
{
    unsigned short* pusW = (unsigned short*)pucDest;
    for (unsigned int y = 0; y < uiHeight; y++)
    {
        for (unsigned int x = 0; x < uiWidth; x++)
        {
            unsigned char ucR = *(pucSrc++);
            unsigned char ucG = *(pucSrc++);
            unsigned char ucB = *(pucSrc++);
            unsigned char ucA = *(pucSrc++);

            *pusW = (unsigned short)(
                PackPixel(ucR, kDestBits, R) |
                PackPixel(ucG, kDestBits, G) |
                PackPixel(ucB, kDestBits, B) |
                PackPixel(ucA, kDestBits, A));

            pusW++;
        }
    }
}
//---------------------------------------------------------------------------
void NiDevImageConverter::ConvertRGBA32To24(unsigned int uiWidth, 
    unsigned int uiHeight, unsigned char* pucDest, const NiPalette* pkSrcPal, 
    const PixelBits& kDestBits, const unsigned char* pucSrc, 
    const PixelBits& kSrcBits) 
{
    if (kDestBits.m_uiGM != 0x0000ff00)
        return;

    if (kDestBits.m_uiRM == 0x00ff0000)
    {
        // convert to BGR
        for (unsigned int y = 0; y < uiHeight; y++)
        {
            for (unsigned int x = 0; x < uiWidth; x++)
            {
                *(pucDest++) = *(pucSrc+2);
                *(pucDest++) = *(pucSrc+1);
                *(pucDest++) = *pucSrc;
                pucSrc += 4; // skip the alpha component
            }
        }
    }
    else if (kDestBits.m_uiRM == 0x000000ff)
    {
        // convert to RGB
        for (unsigned int y = 0; y < uiHeight; y++)
        {
            for (unsigned int x = 0; x < uiWidth; x++)
            {
                *(pucDest++) = *(pucSrc++);
                *(pucDest++) = *(pucSrc++);
                *(pucDest++) = *(pucSrc++);
                pucSrc++; // skip the alpha component
            }
        }
    }
}
//---------------------------------------------------------------------------
void NiDevImageConverter::ConvertRGBA32To32(unsigned int uiWidth, 
    unsigned int uiHeight, unsigned char* pucDest, const NiPalette* pkSrcPal, 
    const PixelBits& kDestBits, const unsigned char* pucSrc, 
    const PixelBits& kSrcBits) 
{
    unsigned int* puiDW = (unsigned int*)pucDest;
    for (unsigned int y = 0; y < uiHeight; y++)
    {
        for (unsigned int x = 0; x < uiWidth; x++)
        {
            unsigned char ucR = *(pucSrc++);
            unsigned char ucG = *(pucSrc++);
            unsigned char ucB = *(pucSrc++);
            unsigned char ucA = *(pucSrc++);

            *puiDW = (unsigned int)(
                PackPixel(ucR, kDestBits, R) |
                PackPixel(ucG, kDestBits, G) |
                PackPixel(ucB, kDestBits, B) |
                PackPixel(ucA, kDestBits, A));

            puiDW++;
        }
    }
}
//---------------------------------------------------------------------------
void NiDevImageConverter::Convert16ToRGB24(unsigned int uiWidth, 
    unsigned int uiHeight, unsigned char* pucDest, const NiPalette* pkSrcPal, 
    const PixelBits& kDestBits, const unsigned char* pucSrc, 
    const PixelBits& kSrcBits) 
{
    const unsigned short* pusSrc = (const unsigned short*)pucSrc;
    for (unsigned int y = 0; y < uiHeight; y++)
    {
        for (unsigned int x = 0; x < uiWidth; x++)
        {
            *(pucDest++) = UnpackPixel(pusSrc, kSrcBits, R);
            *(pucDest++) = UnpackPixel(pusSrc, kSrcBits, G);
            *(pucDest++) = UnpackPixel(pusSrc, kSrcBits, B);

            pusSrc++;
        }
    }
}
//---------------------------------------------------------------------------
void NiDevImageConverter::Convert16AlphaToRGBA32(unsigned int uiWidth, 
    unsigned int uiHeight, unsigned char* pucDest, const NiPalette* pkSrcPal, 
    const PixelBits& kDestBits, const unsigned char* pucSrc, 
    const PixelBits& kSrcBits) 
{
    const unsigned short* pusSrc = (const unsigned short*)pucSrc;

    for (unsigned int y = 0; y < uiHeight; y++)
    {
        for (unsigned int x = 0; x < uiWidth; x++)
        {
            *(pucDest++) = UnpackPixel(pusSrc, kSrcBits, R);
            *(pucDest++) = UnpackPixel(pusSrc, kSrcBits, G);
            *(pucDest++) = UnpackPixel(pusSrc, kSrcBits, B);
            *(pucDest++) = UnpackPixel(pusSrc, kSrcBits, A);

            pusSrc++;
        }
    }
}
//---------------------------------------------------------------------------
void NiDevImageConverter::Convert16NoAlphaToRGBA32(unsigned int uiWidth, 
    unsigned int uiHeight, unsigned char* pucDest, const NiPalette* pkSrcPal, 
    const PixelBits& kDestBits, const unsigned char* pucSrc, 
    const PixelBits& kSrcBits) 
{
    const unsigned short* pusSrc = (const unsigned short*)pucSrc;

    for (unsigned int y = 0; y < uiHeight; y++)
    {
        for (unsigned int x = 0; x < uiWidth; x++)
        {
            *(pucDest++) = UnpackPixel(pusSrc, kSrcBits, R);
            *(pucDest++) = UnpackPixel(pusSrc, kSrcBits, G);
            *(pucDest++) = UnpackPixel(pusSrc, kSrcBits, B);
            *(pucDest++) = 255;

            pusSrc++;
        }
    }
}
//---------------------------------------------------------------------------
void NiDevImageConverter::Convert24ToRGB24(unsigned int uiWidth, 
    unsigned int uiHeight, unsigned char* pucDest, const NiPalette* pkSrcPal, 
    const PixelBits& kDestBits, const unsigned char* pucSrc, 
    const PixelBits& kSrcBits) 
{
    if (kSrcBits.m_uiGM != 0x00ff00)
        return;
    
    if (kSrcBits.m_uiRM == 0x00ff0000)
    {
        // must expand data from BGR to RGB
        for (unsigned int y = 0; y < uiHeight; y++)
        {
            for (unsigned int x = 0; x < uiWidth; x++)
            {
                *(pucDest++) = *(pucSrc+2);
                *(pucDest++) = *(pucSrc+1);
                *(pucDest++) = *pucSrc;

                pucSrc+=3;
            }
        }
    }
    else if (kSrcBits.m_uiRM == 0x000000ff)
    {
        // RGB to RGB - direct copy
        memcpy(pucDest, pucSrc, 3*uiWidth*uiHeight);
    }
}
//---------------------------------------------------------------------------
void NiDevImageConverter::Convert24ToRGBA32(unsigned int uiWidth, 
    unsigned int uiHeight, unsigned char* pucDest, const NiPalette* pkSrcPal, 
    const PixelBits& kDestBits, const unsigned char* pucSrc, 
    const PixelBits& kSrcBits) 
{
    if (kSrcBits.m_uiGM != 0x0000ff00)
        return;
   
    if (kSrcBits.m_uiRM == 0x00ff0000)
    {
        // must expand data from BGR to RGBA
        for (unsigned int y = 0; y < uiHeight; y++)
        {
            for (unsigned int x = 0; x < uiWidth; x++)
            {
                *(pucDest++) = *(pucSrc+2);
                *(pucDest++) = *(pucSrc+1);
                *(pucDest++) = *pucSrc;
                *(pucDest++) = 255;

                pucSrc+=3;
            }
        }
    }
    else
    {
        // must expand data from RGB to RGBA
        for (unsigned int y = 0; y < uiHeight; y++)
        {
            for (unsigned int x = 0; x < uiWidth; x++)
            {
                *(pucDest++) = *(pucSrc++);
                *(pucDest++) = *(pucSrc++);
                *(pucDest++) = *(pucSrc++);
                *(pucDest++) = 255;
            }
        }
    }
}
//---------------------------------------------------------------------------
void NiDevImageConverter::Convert32ToRGB24(unsigned int uiWidth, 
    unsigned int uiHeight, unsigned char* pucDest, const NiPalette* pkSrcPal, 
    const PixelBits& kDestBits, const unsigned char* pucSrc, 
    const PixelBits& kSrcBits) 
{
    const unsigned int* puiSrc = (const unsigned int*)pucSrc;

    for (unsigned int y = 0; y < uiHeight; y++)
    {
        for (unsigned int x = 0; x < uiWidth; x++)
        {
            *(pucDest++) = UnpackPixel(puiSrc, kSrcBits, R);
            *(pucDest++) = UnpackPixel(puiSrc, kSrcBits, G);
            *(pucDest++) = UnpackPixel(puiSrc, kSrcBits, B);

            puiSrc++;
        }
    }
}
//---------------------------------------------------------------------------
void NiDevImageConverter::Convert32AlphaToRGBA32(unsigned int uiWidth, 
    unsigned int uiHeight, unsigned char* pucDest, const NiPalette* pkSrcPal, 
    const PixelBits& kDestBits, const unsigned char* pucSrc, 
    const PixelBits& kSrcBits) 
{
    const unsigned int* puiSrc = (const unsigned int*)pucSrc;

    for (unsigned int y = 0; y < uiHeight; y++)
    {
        for (unsigned int x = 0; x < uiWidth; x++)
        {
            *(pucDest++) = UnpackPixel(puiSrc, kSrcBits, R);
            *(pucDest++) = UnpackPixel(puiSrc, kSrcBits, G);
            *(pucDest++) = UnpackPixel(puiSrc, kSrcBits, B);
            *(pucDest++) = UnpackPixel(puiSrc, kSrcBits, A);

            puiSrc++;
        }
    }
}
//---------------------------------------------------------------------------
void NiDevImageConverter::Convert32NoAlphaToRGBA32(unsigned int uiWidth, 
    unsigned int uiHeight, unsigned char* pucDest, const NiPalette* pkSrcPal, 
    const PixelBits& kDestBits, const unsigned char* pucSrc, 
    const PixelBits& kSrcBits) 
{
    const unsigned int* puiSrc = (const unsigned int*)pucSrc;

    for (unsigned int y = 0; y < uiHeight; y++)
    {
        for (unsigned int x = 0; x < uiWidth; x++)
        {
            *(pucDest++) = UnpackPixel(puiSrc, kSrcBits, R);
            *(pucDest++) = UnpackPixel(puiSrc, kSrcBits, G);
            *(pucDest++) = UnpackPixel(puiSrc, kSrcBits, B);
            *(pucDest++) = 255;

            puiSrc++;
        }
    }
}
//---------------------------------------------------------------------------
void NiDevImageConverter::ConvertBUMPLUMA32To32(unsigned int uiWidth, 
    unsigned int uiHeight, unsigned char* pucDest, const NiPalette* pkSrcPal, 
    const PixelBits& kDestBits, const unsigned char* pucSrc, 
    const PixelBits& kSrcBits) 
{
    unsigned int* puiDW = (unsigned int*)pucDest;
    for (unsigned int y = 0; y < uiHeight; y++)
    {
        for (unsigned int x = 0; x < uiWidth; x++)
        {
            unsigned char ucU = *(pucSrc++);
            unsigned char ucV = *(pucSrc++);
            unsigned char ucL = *(pucSrc++);
            pucSrc++;

            *puiDW = (unsigned int)(
                PackPixel(ucU, kDestBits, R) |
                PackPixel(ucV, kDestBits, G) |
                PackPixel(ucL, kDestBits, A));

            puiDW++;
        }
    }
}
//---------------------------------------------------------------------------
void NiDevImageConverter::ConvertBUMPLUMA32To16(unsigned int uiWidth, 
    unsigned int uiHeight, unsigned char* pucDest, const NiPalette* pkSrcPal, 
    const PixelBits& kDestBits, const unsigned char* pucSrc, 
    const PixelBits& kSrcBits) 
{
    unsigned short* puiW = (unsigned short*)pucDest;
    for (unsigned int y = 0; y < uiHeight; y++)
    {
        for (unsigned int x = 0; x < uiWidth; x++)
        {
            unsigned char ucU = *(pucSrc++);
            unsigned char ucV = *(pucSrc++);
            unsigned char ucL = *(pucSrc++);
            pucSrc++;

            *puiW = (unsigned short)(
                PackPixel(ucU, kDestBits, R) |
                PackPixel(ucV, kDestBits, G) |
                PackPixel(ucL, kDestBits, A));

            puiW++;
        }
    }
}
//---------------------------------------------------------------------------
void NiDevImageConverter::ConvertBUMP16To32(unsigned int uiWidth, 
    unsigned int uiHeight, unsigned char* pucDest, const NiPalette* pkSrcPal, 
    const PixelBits& kDestBits, const unsigned char* pucSrc, 
    const PixelBits& kSrcBits) 
{
    unsigned int* puiDW = (unsigned int*)pucDest;
    for (unsigned int y = 0; y < uiHeight; y++)
    {
        for (unsigned int x = 0; x < uiWidth; x++)
        {
            unsigned char ucU = *(pucSrc++);
            unsigned char ucV = *(pucSrc++);

            *puiDW = (unsigned int)(
                PackPixel(ucU, kDestBits, R) |
                PackPixel(ucV, kDestBits, G) |
                PackPixel(0xffffffff, kDestBits, A));

            puiDW++;
        }
    }
}
//---------------------------------------------------------------------------
void NiDevImageConverter::ConvertBUMP16To16(unsigned int uiWidth, 
    unsigned int uiHeight, unsigned char* pucDest, const NiPalette* pkSrcPal, 
    const PixelBits& kDestBits, const unsigned char* pucSrc, 
    const PixelBits& kSrcBits) 
{
    unsigned short* puiW = (unsigned short*)pucDest;
    for (unsigned int y = 0; y < uiHeight; y++)
    {
        for (unsigned int x = 0; x < uiWidth; x++)
        {
            unsigned char ucU = *(pucSrc++);
            unsigned char ucV = *(pucSrc++);

            *puiW = (unsigned short)(
                PackPixel(ucU, kDestBits, R) |
                PackPixel(ucV, kDestBits, G) |
                PackPixel(0xffffffff, kDestBits, A));

            puiW++;
        }
    }
}
//---------------------------------------------------------------------------
