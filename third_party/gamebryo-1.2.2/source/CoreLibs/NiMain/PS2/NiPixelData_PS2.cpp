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

#include "NiPixelData.h"
#include <NiRTLib.h>

// FAQ on Sony web page claims: "When transferring large amounts of data such
// as image data, the starting address should be aligned to an 8 quad word
// boundary. This can provide a tranfer performance increase of up to 30%.
//---------------------------------------------------------------------------
void NiPixelData::AllocateData(unsigned int uiLevels, 
    unsigned int uiBytes)
{
    assert(uiLevels > 0);

    // Rounding up for multiple of 4 for pointer allignment.
    uiBytes = (uiBytes + 3) & ~3;

    // uiLevels * 3     (Levels for each: Width,Height,OffsetInBytes)
    // << 2             ( * 4 to make room for unsigned int )
    // + uiBytes        (plus the space allocated for pixels)
    m_pucPixels = (unsigned char *) NiPS2Allocator::GetAllocator()->MemAlign(
        128, ((uiLevels * 3 + 1) << 2) + uiBytes);

    m_puiWidth = (unsigned int*)(m_pucPixels + uiBytes);
    m_puiHeight = m_puiWidth + uiLevels;
    m_puiOffsetInBytes = m_puiHeight + uiLevels;
    assert(m_pucPixels != NULL);
}
//---------------------------------------------------------------------------
void NiPixelData::FreeData()
{
    NiPS2Allocator::GetAllocator()->Free(m_pucPixels);
    m_puiWidth = m_puiHeight = m_puiOffsetInBytes = 0;
    m_pucPixels = 0;
}
//---------------------------------------------------------------------------
