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

#include "NiPixelFormat.h"
#include "NiStream.h"

const NiPixelFormat NiPixelFormat::PAL4(false, 4);
const NiPixelFormat NiPixelFormat::PALA4(true, 4);
const NiPixelFormat NiPixelFormat::PAL8;
const NiPixelFormat NiPixelFormat::PALA8(true);
const NiPixelFormat NiPixelFormat::RGB24(
    0x000000ff, 0x0000ff00, 0x00ff0000, 0x00000000, 24);
const NiPixelFormat NiPixelFormat::RGBA32(
    0x000000ff, 0x0000ff00, 0x00ff0000, 0xff000000, 32);
const NiPixelFormat NiPixelFormat::BUMP16(
    0x000000ff, 0x0000ff00, 0x00000000, 16);
const NiPixelFormat NiPixelFormat::BUMPLUMA32(
    0x000000ff, 0x0000ff00, 0x00ff0000, 32);
const NiPixelFormat NiPixelFormat::RGBA16(
    0x0000001f, 0x000003e0, 0x00007c00, 0x00008000, 16);
const NiPixelFormat NiPixelFormat::BGRA16(
    0x00007c00, 0x000003e0, 0x0000001f, 0x00008000, 16);
const NiPixelFormat NiPixelFormat::DXT1(NiPixelFormat::COMPRESS1);
const NiPixelFormat NiPixelFormat::DXT3(NiPixelFormat::COMPRESS3);
const NiPixelFormat NiPixelFormat::DXT5(NiPixelFormat::COMPRESS5);

// Fast compare format bits are:
// DWORD 0:
    // 0-4: Overall format (0=PAL, 1=PALA, 2=RGB, 3=RGBA, 4-6=compress, ...)
    // 5-7 : Bits per pixel 
    //      (0=compressed, 1=8bpp, 2=16bpp, 3=24bpp, 4=32bpp, 5=4bpp, 6=64bpp,
    //       7=128bpp)
    // 8-13 : Bits Red/U (0-32)
    // 14-19 : Bits Green/V (0-32)
    // 20-25 : Bits Blue (0-32)
    // 26-31 : Bits Alpha/Luma (0-32)
// DWORD 1:
    // 0-7 : Red/U LSBit (0-255)
    // 8-15 : Green/V LSBit (0-255)
    // 16-23 : Blue LSBit (0-255)
    // 24-31 : Alpha/Luma LSBit (0-255)

unsigned int NiPixelFormat::ms_uiFormatMask = 0x0000001f;
unsigned int NiPixelFormat::ms_uiFormatShift = 0x00000000;
unsigned int NiPixelFormat::ms_uiBPPMask = 0x000000e0;
unsigned int NiPixelFormat::ms_uiBPPShift = 0x00000005;
unsigned int NiPixelFormat::ms_auiColorBitsMask[NiPixelFormat::NUM_COMPS]
    = {0x00003f00, 0x000fc000, 0x03f00000, 0xfc000000};
unsigned int NiPixelFormat::ms_auiColorBitsShift[NiPixelFormat::NUM_COMPS]
    = {8, 14, 20, 26};
unsigned int NiPixelFormat::ms_auiColorOffsetMask[NiPixelFormat::NUM_COMPS]
    = {0x000000ff, 0x0000ff00, 0x00ff0000, 0xff000000};
unsigned int NiPixelFormat::ms_auiColorOffsetShift[NiPixelFormat::NUM_COMPS]
    = {0, 8, 16, 24};

//---------------------------------------------------------------------------
void NiPixelFormat::InitRGBA(unsigned int uiRedMask, unsigned int uiGreenMask, 
    unsigned int uiBlueMask, unsigned int uiAlphaMask, 
    unsigned int uiBitsPerPixel)
{
    m_auiColorMasks[RED] = uiRedMask;
    m_auiColorMasks[GREEN] = uiGreenMask;
    m_auiColorMasks[BLUE] = uiBlueMask;
    m_auiColorMasks[ALPHA] = uiAlphaMask;

    m_uiBitsPerPixel = uiBitsPerPixel;

    m_auiFastCompare[0] = m_auiFastCompare[1] = 0;

    unsigned int uiBits, uiShift;
    ComputeFlagsFromMask(uiRedMask, RED, uiBits, uiShift);
    m_auiFastCompare[0] |= uiBits;
    m_auiFastCompare[1] |= uiShift;
    ComputeFlagsFromMask(uiGreenMask, GREEN, uiBits, uiShift);
    m_auiFastCompare[0] |= uiBits;
    m_auiFastCompare[1] |= uiShift;
    ComputeFlagsFromMask(uiBlueMask, BLUE, uiBits, uiShift);
    m_auiFastCompare[0] |= uiBits;
    m_auiFastCompare[1] |= uiShift;

    if(uiAlphaMask)
    {
        ComputeFlagsFromMask(uiAlphaMask, ALPHA, uiBits, uiShift);
        m_auiFastCompare[0] |= uiBits;
        m_auiFastCompare[1] |= uiShift;

        m_eFormat = NiPixelFormat::RGBA;

        m_auiFastCompare[0] |= (NiPixelFormat::RGBA << ms_uiFormatShift) 
            & ms_uiFormatMask;
    }
    else
    {
        m_eFormat = NiPixelFormat::RGB;

        m_auiFastCompare[0] |= (NiPixelFormat::RGB << ms_uiFormatShift) 
            & ms_uiFormatMask;
    }

    switch(uiBitsPerPixel)
    {
    case 4:
        // 5=4 bit
        m_auiFastCompare[0] |= (5 << ms_uiBPPShift) & ms_uiBPPMask;
        break;
    case 8:
        m_auiFastCompare[0] |= (1 << ms_uiBPPShift) & ms_uiBPPMask;
        break;
    case 16:
        m_auiFastCompare[0] |= (2 << ms_uiBPPShift) & ms_uiBPPMask;
        break;
    case 24:
        m_auiFastCompare[0] |= (3 << ms_uiBPPShift) & ms_uiBPPMask;
        break;
    case 32:
        m_auiFastCompare[0] |= (4 << ms_uiBPPShift) & ms_uiBPPMask;
        break;
    case 64:
        m_auiFastCompare[0] |= (6 << ms_uiBPPShift) & ms_uiBPPMask;
        break;
    case 128:
        m_auiFastCompare[0] |= (7 << ms_uiBPPShift) & ms_uiBPPMask;
        break;
    default:
        break;
    };
}
//---------------------------------------------------------------------------
void NiPixelFormat::InitPalettized(bool bPaletteHasAlpha, 
    unsigned int uiBitsPerPixel)
{
    // 4 bits or 8 bits are our only choices for pal formats
    if (uiBitsPerPixel != 4)
        uiBitsPerPixel = 8;

    m_uiBitsPerPixel = uiBitsPerPixel;

    // (0=compressed, 1=8bpp, 2=16bpp, 3=24bpp, 4=32bpp, 5=4bpp)
    unsigned int uiBitCode;
    switch( uiBitsPerPixel )
    {
    case 4: uiBitCode = 5; break;
    case 8:
    default: uiBitCode = 1; break;
    }

    m_auiColorMasks[RED] = m_auiColorMasks[GREEN] = m_auiColorMasks[BLUE] 
        = m_auiColorMasks[ALPHA] = 0;

    if(bPaletteHasAlpha)
    {
        m_eFormat = PALALPHA;

        m_auiFastCompare[0] = (ms_uiBPPMask & (uiBitCode << ms_uiBPPShift)) |
             (ms_uiFormatMask & (PALALPHA << ms_uiFormatShift));

        m_auiFastCompare[1] = 0;
    }
    else
    {
        m_eFormat = PAL;

        m_auiFastCompare[0] = (ms_uiBPPMask & (uiBitCode << ms_uiBPPShift)) |
            (ms_uiFormatMask & (PAL << ms_uiFormatShift));
        m_auiFastCompare[1] = 0;
    }
}
//---------------------------------------------------------------------------
void NiPixelFormat::InitFromFormatEnum(Format eFmt, unsigned int uiBPP)
{
    switch (eFmt)
    {
    case COMPRESS1:
    case COMPRESS3:
    case COMPRESS5:
        // COMPRESSED
        m_eFormat = eFmt;

        m_auiColorMasks[RED] = m_auiColorMasks[GREEN] = 
            m_auiColorMasks[BLUE] = m_auiColorMasks[ALPHA] = 0;

        m_uiBitsPerPixel = 0;
        m_auiFastCompare[0] = (eFmt << ms_uiFormatShift) & ms_uiFormatMask;
        m_auiFastCompare[1] = 0;

        break;

    case RGB24NONINTERLEAVED:
        // Non-interleaved pixels
        m_eFormat = RGB24NONINTERLEAVED;

        m_auiColorMasks[RED] = m_auiColorMasks[GREEN] = 
            m_auiColorMasks[BLUE] = m_auiColorMasks[ALPHA] = 0;

        m_uiBitsPerPixel = 24;
        m_auiFastCompare[0] = (ms_uiBPPMask & (3 << ms_uiBPPShift)) |
            (eFmt << ms_uiFormatShift) & ms_uiFormatMask;
        m_auiFastCompare[1] = 0;

        break;

    case RGB:
        *this = RGB24;

        break;

    case RGBA:
        *this = RGBA32;

        break;

    case PAL:
        *this = PAL8;

        break;

    case PALALPHA:
        *this = PALA8;
    
        break;

    case BUMP:
        *this = BUMP16;
    
        break;

    case BUMPLUMA:
        *this = BUMPLUMA32;
    
        break;
    case RENDERERSPECIFIC:
        // Texture format not understood by the main engine
        // Code that creates a pixel format of this type must
        // fill in the data manually!
        m_eFormat = RENDERERSPECIFIC;
        m_auiColorMasks[RED] = m_auiColorMasks[GREEN] = 
            m_auiColorMasks[BLUE] = m_auiColorMasks[ALPHA] = 0;

        m_uiBitsPerPixel = uiBPP;
        m_auiFastCompare[0] = 
            (eFmt << ms_uiFormatShift) & ms_uiFormatMask;
        unsigned int uiBPPFlag = 0;
        switch (uiBPP)
        {
        case 8:
            uiBPPFlag = 1;
            break;
        case 16:
            uiBPPFlag = 2;
            break;
        case 24:
            uiBPPFlag = 3;
            break;
        case 32:
            uiBPPFlag = 4;
            break;
        case 4:
            uiBPPFlag = 5;
            break;
        case 64:
            uiBPPFlag = 6;
            break;
        case 128:
            uiBPPFlag = 7;
            break;
        }
        m_auiFastCompare[0] |= (ms_uiBPPMask & (uiBPPFlag << ms_uiBPPShift));
        m_auiFastCompare[1] = 0;
        break;
    };
}
//---------------------------------------------------------------------------
void NiPixelFormat::InitBump(unsigned int uiUMask, unsigned int uiVMask, 
    unsigned int uiLumaMask, unsigned int uiBitsPerPixel)
{
    m_auiColorMasks[BUMP_U] = uiUMask;
    m_auiColorMasks[BUMP_V] = uiVMask;
    m_auiColorMasks[BLUE] = 0;
    m_auiColorMasks[BUMP_L] = uiLumaMask;

    m_uiBitsPerPixel = uiBitsPerPixel;

    m_auiFastCompare[0] = m_auiFastCompare[1] = 0;

    unsigned int uiBits, uiShift;
    ComputeFlagsFromMask(uiUMask, BUMP_U, uiBits, uiShift);
    m_auiFastCompare[0] |= uiBits;
    m_auiFastCompare[1] |= uiShift;
    ComputeFlagsFromMask(uiVMask, BUMP_V, uiBits, uiShift);
    m_auiFastCompare[0] |= uiBits;
    m_auiFastCompare[1] |= uiShift;

    if(uiLumaMask)
    {
        ComputeFlagsFromMask(uiLumaMask, BUMP_L, uiBits, uiShift);
        m_auiFastCompare[0] |= uiBits;
        m_auiFastCompare[1] |= uiShift;

        m_eFormat = NiPixelFormat::BUMPLUMA;

        m_auiFastCompare[0] |= (NiPixelFormat::BUMPLUMA << ms_uiFormatShift) 
            & ms_uiFormatMask;
    }
    else
    {
        m_eFormat = NiPixelFormat::BUMP;

        m_auiFastCompare[0] |= (NiPixelFormat::BUMP << ms_uiFormatShift) 
            & ms_uiFormatMask;
    }

    switch(uiBitsPerPixel)
    {
    case 4:
        m_auiFastCompare[0] |= (5 << ms_uiBPPShift) & ms_uiBPPMask;
        break;
    case 8:
        break;
    case 16:
        m_auiFastCompare[0] |= (2 << ms_uiBPPShift) & ms_uiBPPMask;
        break;
    case 24:
        m_auiFastCompare[0] |= (3 << ms_uiBPPShift) & ms_uiBPPMask;
        break;
    case 32:
        m_auiFastCompare[0] |= (4 << ms_uiBPPShift) & ms_uiBPPMask;
        break;
    default:
        break;
    };
}
//---------------------------------------------------------------------------
NiPixelFormat::NiPixelFormat(unsigned int uiRedMask, 
    unsigned int uiGreenMask, unsigned int uiBlueMask, 
    unsigned int uiAlphaMask, unsigned int uiBitsPerPixel)
{
    InitRGBA(uiRedMask, uiGreenMask, uiBlueMask, uiAlphaMask, uiBitsPerPixel);
    m_eSwizzle = SWIZZLE_NONE;
}
//---------------------------------------------------------------------------
NiPixelFormat::NiPixelFormat(bool bPaletteHasAlpha,
    unsigned int uiBitsPerPixel)
{
    InitPalettized(bPaletteHasAlpha, uiBitsPerPixel);
    m_eSwizzle = SWIZZLE_NONE;
}
//---------------------------------------------------------------------------
NiPixelFormat::NiPixelFormat(unsigned int uiUMask, unsigned int uiVMask, 
    unsigned int uiLumaMask, unsigned int uiBitsPerPixel)
{
    InitBump(uiUMask, uiVMask, uiLumaMask, uiBitsPerPixel);
    m_eSwizzle = SWIZZLE_NONE;
}
//---------------------------------------------------------------------------
void NiPixelFormat::LoadBinary(NiStream& kStream)
{
    NiStreamLoadEnum(kStream, m_eFormat);

    for(unsigned int i = 0; i < NUM_COMPS; i++)
    {
        NiStreamLoadBinary(kStream, m_auiColorMasks[i]);
    }

    NiStreamLoadBinary(kStream, m_uiBitsPerPixel);
    NiStreamLoadBinary(kStream, m_auiFastCompare[0]);
    NiStreamLoadBinary(kStream, m_auiFastCompare[1]);

    if (kStream.GetFileVersion() >= NiStream::GetVersion(10, 0, 1, 11))
    {
        NiStreamLoadEnum(kStream, m_eSwizzle);
    }
    else if (kStream.GetFileVersion() == NiStream::GetVersion(10, 0, 1, 0))
    {
        if (m_eFormat & 0x10000)
        {
            m_eSwizzle = SWIZZLE_PS2;
            (int &) m_eFormat &= ~0x10000;
        }
    }

    if (kStream.GetFileVersion() < NiStream::GetVersion(10, 1, 0, 103))
    {
        // m_auiFastCompare[1] was re-factored after this version
        unsigned int uiR = (m_auiFastCompare[1] >> 0) & 0x001f;
        unsigned int uiG = (m_auiFastCompare[1] >> 5) & 0x001f;
        unsigned int uiB = (m_auiFastCompare[1] >> 10) & 0x001f;
        unsigned int uiA = (m_auiFastCompare[1] >> 15) & 0x001f;

        m_auiFastCompare[1] = 
            (uiR << 0) | (uiG << 8) | (uiB << 16) | (uiA << 24);
    }
}
//---------------------------------------------------------------------------
void NiPixelFormat::SaveBinary(NiStream& kStream)
{
    NiStreamSaveEnum(kStream, m_eFormat);

    for(unsigned int i = 0; i < NUM_COMPS; i++)
    {
        NiStreamSaveBinary(kStream, m_auiColorMasks[i]);
    }

    NiStreamSaveBinary(kStream, m_uiBitsPerPixel);
    NiStreamSaveBinary(kStream, m_auiFastCompare[0]);
    NiStreamSaveBinary(kStream, m_auiFastCompare[1]);
    NiStreamSaveEnum(kStream, m_eSwizzle);
}
//---------------------------------------------------------------------------
