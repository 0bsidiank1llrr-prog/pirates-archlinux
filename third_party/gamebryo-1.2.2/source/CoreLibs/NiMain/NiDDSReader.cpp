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

#include "NiBinaryStream.h"
#include "NiDevImageConverter.h"
#include "NiPixelData.h"
#include "NiDDSReader.h"
#include "NiTextureCodec.h"
#include <NiFile.h>
#include <NiSystem.h>

//---------------------------------------------------------------------------
NiDDSReader::NiDDSReader()
{
    m_uiHeight = 0;
    m_uiWidth = 0;

    m_kFormat = NiPixelFormat(NiPixelFormat::COMPRESS1);
}
//---------------------------------------------------------------------------
NiDDSReader::~NiDDSReader()
{
    /* */
}
//---------------------------------------------------------------------------
bool NiDDSReader::ReadHeader(NiFile& kIst, unsigned int& uiWidth, 
    unsigned int& uiHeight, NiPixelFormat& kFormat, bool& bMipmap)
{
    // Since the reader is usually owned by a static image converter class,
    // we lock for safety.
    m_kReadCriticalSection.Lock();

    unsigned int uiTemp;

    unsigned int uiMagicNumber;
    NiStreamLoadBinary(kIst, uiMagicNumber);
    if (uiMagicNumber != NI_DDS) // "DDS" is the header for all DDS files
    {
        m_kReadCriticalSection.Unlock();
        return false;
    }

    // surface description header
    unsigned int uiSize;
    NiStreamLoadBinary(kIst, uiSize); // size
    if (uiSize != 124)
    {
        m_kReadCriticalSection.Unlock();
        return false;
    }

    // Value validity flags
    unsigned int uiFlags;
    NiStreamLoadBinary(kIst, uiFlags); // flags

    // We ignore the following flags:
    // DDSD_ALPHABITDEPTH 
    // DDSD_CKDESTBLT 
    // DDSD_CKDESTOVERLAY 
    // DDSD_CKSRCBLT 
    // DDSD_CKSRCOVERLAY 
    // DDSD_LPSURFACE ???
    // DDSD_REFRESHRATE 
    // DDSD_TEXTURESTAGE 
    // DDSD_ZBUFFERBITDEPTH 
    // DDSD_PITCH

    // We need the following flags
    // DDSD_CAPS 
    // DDSD_HEIGHT 
    // DDSD_PIXELFORMAT 
    // DDSD_WIDTH
    const unsigned int uiRequiredFlags = NI_DDSD_CAPS | NI_DDSD_HEIGHT | 
        NI_DDSD_PIXELFORMAT | NI_DDSD_WIDTH;

    if ((uiFlags & uiRequiredFlags) != uiRequiredFlags)
    {
        m_kReadCriticalSection.Unlock();
        return false;
    }

    // We can handle the following flags
    // DDSD_MIPMAPCOUNT 
    
    // We do not want to see the following flags
    // DDSD_BACKBUFFERCOUNT - unless the count is 0

    NiStreamLoadBinary(kIst, m_uiHeight);
    NiStreamLoadBinary(kIst, m_uiWidth);

    // Data size
    NiStreamLoadBinary(kIst, uiTemp);

    // dwDepth
    NiStreamLoadBinary(kIst, uiTemp);

    // Cannot handle volume textures in file
    if ((uiFlags & NI_DDSD_DEPTH) && uiTemp)
    {
        m_kReadCriticalSection.Unlock();
        return false;
    }

    // dwMipMapCount
    unsigned int uiMipmapCount;
    NiStreamLoadBinary(kIst, uiMipmapCount);

    // dwReserved
    kIst.Seek(4*11,NiFile::ms_iSeekCur);

    ////////////////
    // pixel format
    NiStreamLoadBinary(kIst, uiTemp); // dwSize

    unsigned int uiFormatFlags;
    NiStreamLoadBinary(kIst, uiFormatFlags); // dwFlags

    unsigned int uiCompressionCode;
    NiStreamLoadBinary(kIst, uiCompressionCode); // dwFourCC

    if ((uiFormatFlags & NI_FOURCC))
    {
        // can only handle DXT1, DXT3, or DXT5 files for now
        switch (uiCompressionCode)
        {
            case NI_DXTC1:
                m_kFormat = NiPixelFormat(NiPixelFormat::COMPRESS1);
                break;
            case NI_DXTC3:
                m_kFormat = NiPixelFormat(NiPixelFormat::COMPRESS3);
                break;
            case NI_DXTC5:
                m_kFormat = NiPixelFormat(NiPixelFormat::COMPRESS5);
                break;
            default:
                m_kReadCriticalSection.Unlock();
                return false;
                break;
        }

        kFormat = m_kFormat;
        // Ignore the following fields for compressed textures:
        //  dwRGBBitCount
        //  dwRBitMask
        //  dwGBitMask
        //  dwBBitMask
        //  dwRGBAlphaBitMask

        kIst.Seek(4*5,NiFile::ms_iSeekCur);
    }
    else if ((uiFormatFlags & NI_RGB))
    {
        unsigned int uiBitsPerPixel;
        NiStreamLoadBinary(kIst, uiBitsPerPixel); // dwRGBBitCount

        unsigned int uiRedMask;
        NiStreamLoadBinary(kIst, uiRedMask);    // dwRBitMask

        unsigned int uiGreenMask;
        NiStreamLoadBinary(kIst, uiGreenMask);    // dwGBitMask

        unsigned int uiBlueMask;
        NiStreamLoadBinary(kIst, uiBlueMask);    // dwBBitMask

        unsigned int uiAlphaMask;
        NiStreamLoadBinary(kIst, uiAlphaMask);    // dwRGBAlphaBitMask
        
        if (!(uiFormatFlags & NI_ALPHAPIXELS))
            uiAlphaMask = 0x00000000;

        if (!ValidateRGBABitmasks(uiRedMask, uiGreenMask, 
                uiBlueMask, uiAlphaMask, uiBitsPerPixel))
        {
            m_kReadCriticalSection.Unlock();
            return false;
        }

        kFormat = NiPixelFormat(uiRedMask, uiGreenMask, 
            uiBlueMask, uiAlphaMask, uiBitsPerPixel);

        m_kFormat = ComputeFinalFormat(kFormat);

    }
    else
    {
        m_kReadCriticalSection.Unlock();
        return false;
    }
    
    
    ///////////////////////
    // surface description

    // dwCaps
    unsigned int uiCaps1;
    NiStreamLoadBinary(kIst, uiCaps1);

    // The following caps are allowed
    // DDSCAPS_COMPLEX - we can handle mipmaps
    // DDSCAPS_TEXTURE - we want to deal with textures only
    // DDSCAPS_MIPMAP - we can handle mipmaps

    if ((uiCaps1 & NI_DDSCAPS_COMPLEX) ||
        (uiCaps1 & NI_DDSCAPS_TEXTURE) ||
        (uiCaps1 & NI_DDSCAPS_MIPMAP))
    {
        // we can support these flags
    }
    else
    {
        m_kReadCriticalSection.Unlock();
        return false;
    }

    // dwCaps2
    unsigned int uiCaps2;
    NiStreamLoadBinary(kIst, uiCaps2);

    // We cannot handle cubemaps or volume maps
    if ((uiCaps2 & (NI_DDSCAPS2_CUBEMAP | NI_DDSCAPS2_VOLUME)) != 0)
    {
        m_kReadCriticalSection.Unlock();
        return false;
    }

    // dwReserved[2]
    // dwReserved2
    kIst.Seek(4*3,NiFile::ms_iSeekCur);

    // file pointer now points to data start

    uiWidth = m_uiWidth;
    uiHeight = m_uiHeight;

    if ((uiCaps1 & NI_DDSCAPS_COMPLEX) && (uiCaps1 & NI_DDSCAPS_MIPMAP) &&
        (uiMipmapCount != 1))
    {
        bMipmap = true;
        m_uiMipmapLevels = uiMipmapCount;
    }
    else
    {
        bMipmap = false;
        m_uiMipmapLevels = 1;
    }

    m_kReadCriticalSection.Unlock();
    return true;
}
//---------------------------------------------------------------------------
bool NiDDSReader::CanReadFile(const char* pcFileExtension) const
{
    if (!NiStricmp(pcFileExtension, ".dds"))
        return true;
    else
        return false;
}

//---------------------------------------------------------------------------
bool NiDDSReader::ValidateRGBABitmasks(unsigned int uiRedMask, 
    unsigned int uiGreenMask, unsigned int uiBlueMask, 
    unsigned int uiAlphaMask, unsigned int uiBitsPerPixel)
{
    switch (uiBitsPerPixel)
    {
        case 32:
        case 24:
        case 16:
            {
                return true;
            }
        
    };

    return false;
}

//---------------------------------------------------------------------------
unsigned int NiDDSReader::CalcMaskSize(unsigned int uiMask)
{
    unsigned int uiTotal = 0;
    while (uiMask != 0)
    {
        uiTotal += (uiMask & 1);
        uiMask = uiMask >> 1;
    }
    return uiTotal;
    
}
//---------------------------------------------------------------------------
void NiDDSReader::Read24Bit(NiFile& kIst, NiPixelData* pkDest,
    NiPixelFormat kSrcFmt, NiPixelFormat kDestFmt, unsigned int uiMipMapIdx)
{
    unsigned char* pucDest = pkDest->GetPixels(uiMipMapIdx);
    unsigned int uiSize = pkDest->GetSizeInBytes(uiMipMapIdx);

    NiStreamLoadBinary(kIst, pucDest, uiSize);

    NiDevImageConverter::PixelBits kSrcBits(kSrcFmt);

    unsigned int uiWidth = pkDest->GetWidth(uiMipMapIdx);
    unsigned int uiHeight = pkDest->GetHeight(uiMipMapIdx);
    if (kSrcFmt != kDestFmt)
    {
        if (kSrcBits.m_uiRM == 0x00ff0000)
        {
            const unsigned char* pucSrc = pucDest;
            // must expand data from BGR to RGB
            for (unsigned int y = 0; y < uiHeight; y++)
            {
                for (unsigned int x = 0; x < uiWidth; x++)
                {
                    unsigned char ucR = *(pucSrc+2);
                    unsigned char ucG = *(pucSrc+1);
                    unsigned char ucB = *pucSrc;
                    *(pucDest++) = ucR;
                    *(pucDest++) = ucG;
                    *(pucDest++) = ucB;

                    pucSrc+=3;
                }
            }
        }
    }
}
//---------------------------------------------------------------------------
#define PackPixel(val, kBits, cComp) \
    (((((unsigned long)val)>> kBits. m_uc##cComp##Q) \
    << kBits. m_uc##cComp##S) & kBits. m_ui##cComp##M)

#define UnpackPixel(pS, kBits, cComp) \
    ((unsigned char)((((*pS) & kBits. m_ui##cComp##M) \
    >> kBits. m_uc##cComp##S) << kBits. m_uc##cComp##Q))

//---------------------------------------------------------------------------
void NiDDSReader::Read32Bit(NiFile& kIst, NiPixelData* pkDest,
    NiPixelFormat kSrcFmt, NiPixelFormat kDestFmt, unsigned int uiMipMapIdx)
{
    unsigned char* pucDest = pkDest->GetPixels(uiMipMapIdx);
    unsigned int uiSize = pkDest->GetSizeInBytes(uiMipMapIdx);

    NiStreamLoadBinary(kIst, pucDest, uiSize);

    NiDevImageConverter::PixelBits kSrcBits(kSrcFmt);

    unsigned int uiWidth = pkDest->GetWidth(uiMipMapIdx);
    unsigned int uiHeight = pkDest->GetHeight(uiMipMapIdx);
    if (kSrcFmt != kDestFmt)
    {
        unsigned int* puiSrc = (unsigned int*) pucDest;   
        if (kSrcFmt.GetBits(NiPixelFormat::ALPHA) != 0)
        {
            for (unsigned int y = 0; y < uiHeight; y++)
            {
                for (unsigned int x = 0; x < uiWidth; x++)
                {
                    unsigned char R = 
                        NiDevImageConverter::UnpackRedChannel(*puiSrc, kSrcBits);
                    unsigned char G = 
                        NiDevImageConverter::UnpackGreenChannel(*puiSrc, kSrcBits);
                    unsigned char B = 
                        NiDevImageConverter::UnpackBlueChannel(*puiSrc, kSrcBits);
                    unsigned char A = 
                        NiDevImageConverter::UnpackAlphaChannel(*puiSrc, kSrcBits);
                    *(pucDest++) = R;
                    *(pucDest++) = G;
                    *(pucDest++) = B;
                    *(pucDest++) = A;

                    puiSrc++;
                }
            }
        }
        else
        {
            for (unsigned int y = 0; y < uiHeight; y++)
            {
                for (unsigned int x = 0; x < uiWidth; x++)
                {
                    unsigned char R = 
                        NiDevImageConverter::UnpackRedChannel(*puiSrc, kSrcBits);
                    unsigned char G = 
                        NiDevImageConverter::UnpackGreenChannel(*puiSrc, kSrcBits);
                    unsigned char B = 
                        NiDevImageConverter::UnpackBlueChannel(*puiSrc, kSrcBits);
                    unsigned char A = 255;
                    *(pucDest++) = R;
                    *(pucDest++) = G;
                    *(pucDest++) = B;
                    *(pucDest++) = A;

                    puiSrc++;
                }
            }
        }
    }
}
//---------------------------------------------------------------------------
void NiDDSReader::Read16Bit(NiFile& kIst, NiPixelData* pkDest,
    NiPixelFormat kSrcFmt, NiPixelFormat kDestFmt, unsigned int uiMipMapIdx)
{
    unsigned char pucSrc[512];
    unsigned char* pucDest = pkDest->GetPixels(uiMipMapIdx);
    unsigned int uiSize = pkDest->GetWidth(uiMipMapIdx) * 
        pkDest->GetHeight(uiMipMapIdx) * 2;

    NiDevImageConverter::PixelBits kSrcBits(kSrcFmt);

    for (unsigned int uiBytesWritten = 0; uiBytesWritten < uiSize; )
    {
        unsigned int uiBuffSize = 512;
        if (uiBuffSize > uiSize - uiBytesWritten)
            uiBuffSize = uiSize - uiBytesWritten;

        NiStreamLoadBinary(kIst, pucSrc, uiBuffSize);

        if (kDestFmt == NiPixelFormat::RGBA32)
        {
            const unsigned short* pusSrc = (const unsigned short*)pucSrc;
            for (unsigned int y = 0; y < uiBuffSize/2; y++)
            {
                *(pucDest++) = 
                    NiDevImageConverter::UnpackRedChannel(*pusSrc, kSrcBits);
                *(pucDest++) = 
                    NiDevImageConverter::UnpackGreenChannel(*pusSrc, kSrcBits);
                *(pucDest++) = 
                    NiDevImageConverter::UnpackBlueChannel(*pusSrc, kSrcBits);
                *(pucDest++) = 
                    NiDevImageConverter::UnpackAlphaChannel(*pusSrc, kSrcBits);
                pusSrc++;
            }
        }
        else if (kDestFmt == NiPixelFormat::RGB24)
        {
            const unsigned short* pusSrc = (const unsigned short*)pucSrc;
            for (unsigned int y = 0; y < uiBuffSize/2; y++)
            {
                *(pucDest++) = 
                    NiDevImageConverter::UnpackRedChannel(*pusSrc, kSrcBits);
                *(pucDest++) = 
                    NiDevImageConverter::UnpackGreenChannel(*pusSrc, kSrcBits);
                *(pucDest++) = 
                    NiDevImageConverter::UnpackBlueChannel(*pusSrc, kSrcBits);
                pusSrc++;
            }
        }
        else
        {
            assert(0);
            return;
        }
        uiBytesWritten += uiBuffSize;
    }
}
//---------------------------------------------------------------------------
NiPixelData* NiDDSReader::ReadFile(NiFile& kIst, NiPixelData* pkOptDest)
{
    bool bMipmap;
    unsigned int uiW, uiH, uiMipmapLevels;
    NiPixelFormat kFmt;

    // Since the reader is usually owned by a static image converter class,
    // we lock for safety.
    m_kReadCriticalSection.Lock();

    if (!ReadHeader(kIst, uiW, uiH, kFmt, bMipmap))
    {
        m_kReadCriticalSection.Unlock();
        return NULL;
    }

    NiPixelData* pkDest;

    if (pkOptDest && (pkOptDest->GetWidth() == m_uiWidth) && 
        (pkOptDest->GetHeight() == m_uiHeight) &&
        (pkOptDest->GetPixelFormat() == m_kFormat) &&
        (pkOptDest->GetNumMipmapLevels() == m_uiMipmapLevels))
    {
        pkDest = pkOptDest;
    }
    else
    {
        pkDest = new NiPixelData(m_uiWidth, m_uiHeight, m_kFormat, 
            m_uiMipmapLevels);
    }

    uiMipmapLevels = pkDest->GetNumMipmapLevels();

    if (kFmt == m_kFormat)
    {
        // The data for the mipmap levels follows directly, one mipmap level
        // after another
        unsigned int i;
        
        for (i = 0; i < uiMipmapLevels; i++)
        {
            unsigned char* pucDest = pkDest->GetPixels(i);
            unsigned int uiSize = pkDest->GetSizeInBytes(i);

            NiStreamLoadBinary(kIst, pucDest, uiSize);
        }
    }
    else 
    {
        for (unsigned int i = 0; i < uiMipmapLevels; i++)
        {
            switch(kFmt.GetBitsPerPixel())
            {
                case 32:
                    Read32Bit(kIst, pkDest, kFmt, m_kFormat, i);
                    break;
                case 16:
                    Read16Bit(kIst, pkDest, kFmt, m_kFormat, i);
                    break;
                case 24:
                    Read24Bit(kIst, pkDest, kFmt, m_kFormat, i);
                    break;
            }
        }
    }

    m_kReadCriticalSection.Unlock();
    return pkDest;
}
//---------------------------------------------------------------------------
NiPixelFormat NiDDSReader::ComputeFinalFormat(const NiPixelFormat kSrcFormat)
{
    switch(kSrcFormat.GetBitsPerPixel())
    {
        case 32:
            return NiPixelFormat::RGBA32;
            break;
        case 16:
            if (kSrcFormat.GetMask(NiPixelFormat::ALPHA) != 0)
                return NiPixelFormat::RGBA32;
            else
                return NiPixelFormat::RGB24;
            break;
        case 24:
            return NiPixelFormat::RGB24;
            break;
    }
    return kSrcFormat;
}
//---------------------------------------------------------------------------
    