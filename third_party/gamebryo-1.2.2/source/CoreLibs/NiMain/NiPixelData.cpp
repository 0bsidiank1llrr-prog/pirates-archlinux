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

#include "NiPixelData.h"

NiImplementRTTI(NiPixelData, NiObject);

//---------------------------------------------------------------------------
NiPixelData::NiPixelData()
{
    m_pucPixels = 0;
    m_puiWidth = 0;
    m_puiHeight = 0;
    m_puiOffsetInBytes = 0;
    m_uiMipmapLevels = 0;

    m_uiPixelStride = 0;

    // RevID's of 0 are reserved for use in the renderers, so we must 
    // initialize the RevID to 1
    m_uiRevID = 1;
}
//---------------------------------------------------------------------------
NiPixelData::NiPixelData(const NiPixelData& kSrc)
{
    m_kPixelFormat = kSrc.m_kPixelFormat;

    if (kSrc.m_spPalette)
        m_spPalette = new NiPalette(*kSrc.m_spPalette);

    m_uiMipmapLevels = kSrc.m_uiMipmapLevels;
    m_uiPixelStride = kSrc.m_uiPixelStride;

    unsigned int auiWidth[16], auiHeight[16], auiOffsetInBytes[16];

    for (unsigned int i = 0; i < m_uiMipmapLevels; i++)
    {
        auiWidth[i] = kSrc.m_puiWidth[i];
        auiHeight[i] = kSrc.m_puiHeight[i];
        auiOffsetInBytes[i] = kSrc.m_puiOffsetInBytes[i];
    }

    unsigned int uiSizeInBytes = kSrc.m_puiOffsetInBytes[m_uiMipmapLevels];

    auiOffsetInBytes[m_uiMipmapLevels] = uiSizeInBytes;

    AllocateData(m_uiMipmapLevels, uiSizeInBytes);

    memcpy(m_puiWidth,&auiWidth,m_uiMipmapLevels << 2);
    memcpy(m_puiHeight,&auiHeight,m_uiMipmapLevels << 2);
    memcpy(m_puiOffsetInBytes,&auiOffsetInBytes,(m_uiMipmapLevels + 1) << 2);

    memcpy(m_pucPixels, kSrc.m_pucPixels, uiSizeInBytes);

    // RevID's of 0 are reserved for use in the renderers, so we must 
    // initialize the RevID to 1
    m_uiRevID = 1;
}
//---------------------------------------------------------------------------
NiPixelData::NiPixelData(unsigned int uiWidth, unsigned int uiHeight,
    const NiPixelFormat& kFormat, unsigned int uiMipmapLevels)
{
    m_kPixelFormat = kFormat;

    assert(uiMipmapLevels <= ComputeMipmapLevels(uiWidth, uiHeight));

    if (uiMipmapLevels == 0)
        m_uiMipmapLevels = ComputeMipmapLevels(uiWidth, uiHeight);
    else
        m_uiMipmapLevels = uiMipmapLevels;

    unsigned int auiWidth[16], auiHeight[16], auiOffsetInBytes[16];
    
    auiOffsetInBytes[0] = 0;

    unsigned int i;
    if (!kFormat.GetCompressed())
    {
        m_uiPixelStride = kFormat.GetBitsPerPixel() >> 3;

        if (m_uiPixelStride)
        {
            for (i = 0; i < m_uiMipmapLevels; i++)
            {
                auiWidth[i] = uiWidth ? uiWidth : 1;
                auiHeight[i] = uiHeight ? uiHeight : 1;
                auiOffsetInBytes[i + 1] = auiOffsetInBytes[i] + 
                    m_uiPixelStride * auiWidth[i] * auiHeight[i];

                uiWidth >>= 1;
                uiHeight >>= 1;
            }
        }
        else
        {
            // Assume this is a 4 bit representation
            // since pixel stride came out to be zero.
            for (i = 0; i < m_uiMipmapLevels; i++)
            {
                auiWidth[i] = uiWidth ? uiWidth : 1;
                auiHeight[i] = uiHeight ? uiHeight : 1;
                auiOffsetInBytes[i + 1] = auiOffsetInBytes[i] + 
                    (auiWidth[i] * auiHeight[i] >> 1);

                uiWidth >>= 1;
                uiHeight >>= 1;
            }
        }

    }
    else
    {
        m_uiPixelStride = 0;

        // bytes per block
        unsigned int uiBPB;
        if (kFormat.GetFormat() == NiPixelFormat::COMPRESS1)
            uiBPB = 8; // format uses 64 bits per 4x4 pixel block
        else
            uiBPB = 16; // format uses 128 bits per 4x4 pixel block

        for (i = 0; i < m_uiMipmapLevels; i++)
        {
            auiWidth[i] = uiWidth ? uiWidth : 1;
            auiHeight[i] = uiHeight ? uiHeight : 1;

            // Size of mipmap level is width rounded up to 4 times height
            // rounded up to 4 divided by 16 pixels per block times bits per 
            // block
            auiOffsetInBytes[i + 1] = auiOffsetInBytes[i] + 
                (((((auiWidth[i] + 3) & ~0x3) 
                * ((auiHeight[i] + 3) & ~0x3)) >> 4) * uiBPB);

            uiWidth >>= 1;
            uiHeight >>= 1;
        }
    }

    AllocateData(m_uiMipmapLevels, auiOffsetInBytes[m_uiMipmapLevels]);

    memcpy(m_puiWidth,&auiWidth,m_uiMipmapLevels << 2);
    memcpy(m_puiHeight,&auiHeight,m_uiMipmapLevels << 2);
    memcpy(m_puiOffsetInBytes,&auiOffsetInBytes,(m_uiMipmapLevels + 1) << 2);

    // RevID's of 0 are reserved for use in the renderers, so we must 
    // initialize the RevID to 1
    m_uiRevID = 1;
}
//---------------------------------------------------------------------------
NiPixelData::~NiPixelData()
{
    m_spPalette = 0;
    FreeData();
}
//---------------------------------------------------------------------------
const unsigned char* NiPixelData::operator()(unsigned int uiX, 
    unsigned int uiY, unsigned int uiMipmapLevel) const
{
    assert(uiMipmapLevel < m_uiMipmapLevels);
    if (m_kPixelFormat.GetCompressed())
    {
        return 0;
    }
    else
    {
        return m_pucPixels + m_puiOffsetInBytes[uiMipmapLevel] +
            uiY * m_puiWidth[uiMipmapLevel] * m_uiPixelStride +
            uiX * m_uiPixelStride;
    }
}
//---------------------------------------------------------------------------
unsigned char* NiPixelData::operator()(unsigned int uiX, unsigned int uiY, 
    unsigned int uiMipmapLevel)
{
    assert(uiMipmapLevel < m_uiMipmapLevels);
    if (m_kPixelFormat.GetCompressed())
    {
        return 0;
    }
    else
    {
        return m_pucPixels + m_puiOffsetInBytes[uiMipmapLevel] +
            uiY * m_puiWidth[uiMipmapLevel] * m_uiPixelStride +
            uiX * m_uiPixelStride;
    }
}
//---------------------------------------------------------------------------
unsigned int NiPixelData::ComputeMipmapLevels(unsigned int uiWidth, 
    unsigned int uiHeight)
{
    // Returns 1 if the size cannot be mipmapped
    // Returns 0 if the size is not a valid image (zeros)

    if (!uiWidth || !uiHeight)
        return 0;

    // cannot have a mipmap with non-power-of-two dimensions
    unsigned int uiWidthMipmapLevels = 1;
    while (!(uiWidth & 0x1))
    {
        uiWidth >>= 1;
        uiWidthMipmapLevels++;
    }

    // if the dimension is not a power of two, then only allow one mipmap 
    // level
    if (uiWidth >> 1)
        return 1;

    unsigned int uiHeightMipmapLevels = 1;
    while (!(uiHeight & 0x1))
    {
        uiHeight >>= 1;
        uiHeightMipmapLevels++;
    }

    // if the dimension is not a power of two, then only allow one mipmap 
    // level
    if (uiHeight >> 1)
        return 1;

    return (uiHeightMipmapLevels < uiWidthMipmapLevels) ? 
        uiWidthMipmapLevels : uiHeightMipmapLevels;
}
//---------------------------------------------------------------------------
// streaming
//---------------------------------------------------------------------------
NiObject* NiPixelData::CreateObject()
{
    return new NiPixelData;
}
//---------------------------------------------------------------------------
void NiPixelData::LoadBinary(NiStream& kStream)
{
    NiObject::LoadBinary(kStream);

    m_kPixelFormat.LoadBinary(kStream);

    kStream.ReadLinkID();   // m_spPalette
    NiStreamLoadBinary(kStream, m_uiMipmapLevels);
    NiStreamLoadBinary(kStream, m_uiPixelStride);

    unsigned int auiWidth[16], auiHeight[16], auiOffsetInBytes[16];

    for (unsigned int i = 0; i < m_uiMipmapLevels; i++)
    {
        NiStreamLoadBinary(kStream, auiWidth[i]);
        NiStreamLoadBinary(kStream, auiHeight[i]);
        NiStreamLoadBinary(kStream, auiOffsetInBytes[i]);
    }

    NiStreamLoadBinary(kStream, auiOffsetInBytes[m_uiMipmapLevels]);

    AllocateData(m_uiMipmapLevels, auiOffsetInBytes[m_uiMipmapLevels]);
    
    memcpy(m_puiWidth, &auiWidth, m_uiMipmapLevels << 2);
    memcpy(m_puiHeight, &auiHeight, m_uiMipmapLevels << 2);
    memcpy(m_puiOffsetInBytes, &auiOffsetInBytes, 
        (m_uiMipmapLevels + 1) << 2);

    NiStreamLoadBinary(kStream, m_pucPixels, 
        m_puiOffsetInBytes[m_uiMipmapLevels]);

#if defined(NGC)
    if (m_kPixelFormat.GetBitsPerPixel() == 16)
        ByteSwap16();
#endif
}
//---------------------------------------------------------------------------
void NiPixelData::LinkObject(NiStream& kStream)
{
    NiObject::LinkObject(kStream);

    m_spPalette = (NiPalette*) kStream.GetObjectFromLinkID();
}
//---------------------------------------------------------------------------
bool NiPixelData::RegisterStreamables(NiStream& kStream)
{
    if (!NiObject::RegisterStreamables(kStream))
        return false;

    if (m_spPalette)
        m_spPalette->RegisterStreamables(kStream);

    return true;
}
//---------------------------------------------------------------------------
void NiPixelData::SaveBinary(NiStream& kStream)
{
    NiObject::SaveBinary(kStream);
    
    m_kPixelFormat.SaveBinary(kStream);

    kStream.SaveLinkID(m_spPalette);
    NiStreamSaveBinary(kStream, m_uiMipmapLevels);
    NiStreamSaveBinary(kStream, m_uiPixelStride);

    for (unsigned int i = 0; i < m_uiMipmapLevels; i++)
    {
        NiStreamSaveBinary(kStream, m_puiWidth[i]);
        NiStreamSaveBinary(kStream, m_puiHeight[i]);
        NiStreamSaveBinary(kStream, m_puiOffsetInBytes[i]);
    }

    NiStreamSaveBinary(kStream, m_puiOffsetInBytes[m_uiMipmapLevels]);

    NiStreamSaveBinary(kStream, m_pucPixels, 
        m_puiOffsetInBytes[m_uiMipmapLevels]);
}
//---------------------------------------------------------------------------
bool NiPixelData::IsEqual(NiObject* pkObject)
{
    if (!NiObject::IsEqual(pkObject))
        return false;

    NiPixelData* pkPixelData = (NiPixelData*)pkObject;

    if (m_kPixelFormat != pkPixelData->m_kPixelFormat)
        return false;

    if (m_spPalette && !m_spPalette->IsEqual(pkPixelData->m_spPalette))
        return false;

    if ((m_uiMipmapLevels != pkPixelData->m_uiMipmapLevels) ||
        (m_uiPixelStride != pkPixelData->m_uiPixelStride))
    {
        return false;
    }

    for (unsigned int i = 0; i < m_uiMipmapLevels; i++)
    {
        if ((m_puiWidth[i] != pkPixelData->m_puiWidth[i]) ||
            (m_puiHeight[i] != pkPixelData->m_puiHeight[i]) ||
            (m_puiOffsetInBytes[i] != pkPixelData->m_puiOffsetInBytes[i]))
        {
            return false;
        }

    }

    if (m_puiOffsetInBytes[m_uiMipmapLevels] != 
        pkPixelData->m_puiOffsetInBytes[m_uiMipmapLevels]) 
    {
        return false;
    }

    if (memcmp(m_pucPixels, pkPixelData->m_pucPixels, 
        m_puiOffsetInBytes[m_uiMipmapLevels]) != 0)
    {
        return false;
    }

    return true;
}
//---------------------------------------------------------------------------
void NiPixelData::GetViewerStrings(NiTArray<char*>* pkStrings)
{
    NiObject::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiPixelData::m_RTTI.GetName()));
}
//---------------------------------------------------------------------------
