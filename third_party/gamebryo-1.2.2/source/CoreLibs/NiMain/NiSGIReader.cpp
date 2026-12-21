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

#include "NiSGIReader.h"
#include "NiPixelData.h"
#include <NiFile.h>
#include <NiSystem.h>

//---------------------------------------------------------------------------
NiSGIReader::NiSGIReader()
{
    m_usWidth = 0;
    m_usHeight = 0;
    m_usDepth = 0;
    m_ucBytesPerComponent = 0;
    m_bRLE = false;
    m_kFormat = NiPixelFormat::RGB24;
}
//---------------------------------------------------------------------------
NiSGIReader::~NiSGIReader()
{
    /* */
}
//---------------------------------------------------------------------------
unsigned char NiSGIReader::GetRevByte(NiFile& kIst)
{
    unsigned char ucBuf;
    
    NiStreamLoadBinary(kIst, ucBuf);

    return ucBuf;
}
//---------------------------------------------------------------------------
unsigned short NiSGIReader::GetRevWord(NiFile& kIst)
{
    unsigned char aucBuf[2];
    
    NiStreamLoadBinary(kIst, aucBuf, 2);

    return ( ((unsigned short)aucBuf[0] << 8) +
        ((unsigned short)aucBuf[1] << 0) );
}                                     
//---------------------------------------------------------------------------
unsigned long NiSGIReader::GetRevDWord(NiFile& kIst)
{
    unsigned char aucBuf[4];

    NiStreamLoadBinary(kIst, aucBuf, 4);

    return ((unsigned long)aucBuf[0] << 24) + 
        ((unsigned long)aucBuf[1] << 16) + 
        ((unsigned long)aucBuf[2] << 8)  + (unsigned long)aucBuf[3];
}
//---------------------------------------------------------------------------
void NiSGIReader::ProcessRLERowByte (unsigned char* pucOutputImageData, 
    unsigned char* pucInputImageData, int iImageStep)
{
    unsigned short usCol = 0;

    while(1)
    {
        unsigned char ucKey = *pucInputImageData;
        if ((ucKey == 0) || (usCol == m_usWidth))
            break;

        pucInputImageData++;
        
        unsigned char ucCount = ucKey & 0x7f;
        
        if (ucKey & 0x80) // normal case - block of different pixels
        {
            while (ucCount--) 
            {
                *pucOutputImageData = *(pucInputImageData++);
                pucOutputImageData += iImageStep;
            }

            usCol += ucCount;
        } 
        else // "run" - block of equal pixels
        {
            unsigned char ucPixel = *(pucInputImageData++);

            while (ucCount--) 
            {
                *pucOutputImageData = ucPixel;
                pucOutputImageData += iImageStep;
            }

            usCol += ucCount;
        }
    }
}
//---------------------------------------------------------------------------
void NiSGIReader::ProcessRLERowWord (unsigned char* pucOutputImageData, 
    unsigned char* pucInputImageData, int iImageStep)
{
    unsigned short usCol = 0;

    while(1)
    {
        unsigned char ucKey = *pucInputImageData;
        if ((ucKey == 0) || (usCol == m_usWidth))
            break;

        pucInputImageData++;
        
        unsigned char ucCount = ucKey & 0x7f;
        
        if (ucKey & 0x80) // normal case - block of different pixels
        {
            while (ucCount--) 
            {
                *pucOutputImageData = *pucInputImageData;
                pucInputImageData += 2;
                pucOutputImageData += iImageStep;
            }

            usCol += ucCount;
        } 
        else // "run" - block of equal pixels
        {
            unsigned char ucPixel = *pucInputImageData;
            pucInputImageData += 2;

            while (ucCount--) 
            {
                *pucOutputImageData = ucPixel;
                pucOutputImageData += iImageStep;
            }

            usCol += ucCount;
        }
    }
}
//---------------------------------------------------------------------------
bool NiSGIReader::ReadHeader(NiFile& kIst, unsigned int& uiWidth, 
    unsigned int& uiHeight, NiPixelFormat& kFormat, bool& bMipmap)
{

    unsigned short usTemp;
    unsigned int uiTemp;

    if (SGI_MAGIC != GetRevWord(kIst)) 
        return false;

    unsigned char ucStorage = GetRevByte (kIst); // Storage format

    // Since the reader is usually owned by a static image converter class,
    // we lock for safety.  We wait as long as possible since locals will
    // be in thread context.
    m_kReadCriticalSection.Lock();
    m_ucBytesPerComponent = GetRevByte(kIst);
    
    usTemp = GetRevWord(kIst); // Dimension (UNUSED)

    m_usWidth = GetRevWord(kIst);
    m_usHeight = GetRevWord(kIst);
    m_usDepth = GetRevWord (kIst);
    
    uiTemp = GetRevDWord(kIst); // Min pixel (UNUSED)
    uiTemp = GetRevDWord(kIst); // Max pixel (UNUSED)

    // skip file name and dummy field   
    kIst.Seek(4 + 80, NiFile::ms_iSeekCur); 
    
    uiTemp = GetRevDWord(kIst); // ColorMap (UNUSED)

    // Move to end of header (512 bytes from start of file)
    kIst.Seek(404, NiFile::ms_iSeekCur); 

    if (ucStorage == SGI_RLE)
    {
        m_bRLE = true;        
    }
    else if (ucStorage == SGI_VERBATIM)
    {
        m_bRLE = false;        
    }
    else
    {
        m_kReadCriticalSection.Unlock();
        return false;
    }

    if(m_usDepth > 4)
    {
        m_kReadCriticalSection.Unlock();
        return false;
    }

    if((m_ucBytesPerComponent > 2) || !m_ucBytesPerComponent)
    {
        m_kReadCriticalSection.Unlock();
        return false;
    }

    m_kFormat = (m_usDepth == 4 || m_usDepth == 2) 
        ? NiPixelFormat::RGBA32 : NiPixelFormat::RGB24;

    uiWidth = m_usWidth;
    uiHeight = m_usHeight;
    kFormat = m_kFormat;
    bMipmap = false;

    m_kReadCriticalSection.Unlock();
    return true;
}
//---------------------------------------------------------------------------
bool NiSGIReader::CanReadFile(const char* pcFileExtension) const
{
    if(!NiStricmp(pcFileExtension, ".sgi") 
        || !NiStricmp(pcFileExtension, ".rgb")
        || !NiStricmp(pcFileExtension, ".rgba")
        || !NiStricmp(pcFileExtension, ".int")
        || !NiStricmp(pcFileExtension, ".inta"))
    {
        return true;
    }
    else
    {
        return false;
    }
}
//---------------------------------------------------------------------------
NiPixelData* NiSGIReader::ReadFile(NiFile &kIst, NiPixelData* pkOptDest)
{
    bool bMipmap;
    unsigned int uiW, uiH;
    NiPixelFormat kFmt;

    // Since the reader is usually owned by a static image converter class,
    // we lock for safety.  We wait as long as possible since locals will
    // be in thread context.
    m_kReadCriticalSection.Lock();
    if(!ReadHeader(kIst, uiW, uiH, kFmt, bMipmap))
    {
        m_kReadCriticalSection.Unlock();
        return NULL;
    }

    NiPixelData* pkDest;

    if(pkOptDest && (pkOptDest->GetWidth() == m_usWidth) && 
        (pkOptDest->GetHeight() == m_usHeight) &&
        (pkOptDest->GetPixelFormat() == m_kFormat))
    {
        pkDest = pkOptDest;
    }
    else
    {
        pkDest = new NiPixelData(m_usWidth, m_usHeight, m_kFormat);
    }

    unsigned int uiDataSize;
    unsigned long* pulSGIStartTable = NULL;

    if (m_bRLE) 
    {
        unsigned int i;
        
        unsigned int uiTableSize = m_usHeight * m_usDepth;

        pulSGIStartTable = new unsigned long[uiTableSize];
        
        if (pulSGIStartTable == NULL)
        {
            m_kReadCriticalSection.Unlock();
            return false;
        }

        unsigned long* pulPtr = pulSGIStartTable;

        for (i = 0; i < uiTableSize; i++) 
        {
            *pulPtr = GetRevDWord (kIst);
            pulPtr++;
        }

        // compute the remaining file length using the table
        uiDataSize = 0;
        for (i = 0; i < uiTableSize; i++) 
        {
            uiDataSize += GetRevDWord (kIst);
        }
    }
    else 
    {
        uiDataSize = m_usWidth * m_usHeight 
            * m_usDepth * m_ucBytesPerComponent;
    }
    
    unsigned char* pucSGIImageData = new unsigned char[uiDataSize];
    if (pucSGIImageData == NULL)
    {
        m_kReadCriticalSection.Unlock();
        return NULL;
    }

    // read the entire pixel data into a block
    NiStreamLoadBinary(kIst, pucSGIImageData, uiDataSize);

    unsigned int uiDestPixelStride = pkDest->GetPixelStride();

    unsigned int uiDestRowStride = pkDest->GetWidth() * uiDestPixelStride;
    
    unsigned char* pucDestImageData = pkDest->GetPixels(0);

    if (m_bRLE)
    {
        int iDataOffest 
            = 512 + m_usHeight * m_usDepth * sizeof(unsigned int) * 2;

        if (m_ucBytesPerComponent == 1)
        {
            for (unsigned int i = 0; i < m_usDepth; i++) 
            {
                unsigned char *pucOut = pucDestImageData 
                    + uiDestRowStride*(m_usHeight - 1) + i;

                for (unsigned int j = 0; j < m_usHeight; j++) 
                {
                    int iIndex = pulSGIStartTable[j + i * m_usHeight] 
                        - iDataOffest;

                    ProcessRLERowByte(pucOut, pucSGIImageData + iIndex, 
                        uiDestPixelStride);

                    pucOut -= uiDestRowStride;
                }
            }
        }
        else
        {
            for (unsigned int i = 0; i < m_usDepth; i++) 
            {
                unsigned char *pucOut = pucDestImageData 
                    + uiDestRowStride*(m_usHeight - 1) + i;

                for (unsigned int j = 0; j < m_usHeight; j++) 
                {
                    int iIndex = pulSGIStartTable[j + i * m_usHeight] 
                        - iDataOffest;

                    ProcessRLERowWord(pucOut, pucSGIImageData + iIndex, 
                        uiDestPixelStride);

                    pucOut -= uiDestRowStride;
                }
            }
        }
    }
    else
    {
        unsigned char* pucSGIImagePtr = pucSGIImageData;

        if(m_ucBytesPerComponent == 1)
        {
            for (unsigned int i = 0; i < m_usDepth; i++) 
            {
                unsigned char *pucOut = pucDestImageData 
                    + uiDestRowStride*(m_usHeight - 1) + i;

                for (unsigned int j = 0; j < m_usHeight; j++) 
                {
                    for (unsigned short k = 0; k < m_usWidth; k++) 
                    {
                        *pucOut = *(pucSGIImagePtr++);
                        pucOut += uiDestPixelStride;
                    }

                    // skip back over scanline just written and the one before
                    pucOut -= 2*uiDestRowStride;
                }
            }
        }
        else
        {
            for (unsigned int i = 0; i < m_usDepth; i++) 
            {
                unsigned char *pucOut = pucDestImageData 
                    + uiDestRowStride*(m_usHeight - 1) + i;

                for (unsigned int j = 0; j < m_usHeight; j++) 
                {
                    for (unsigned short k = 0; k < m_usWidth; k++) 
                    {
                        *pucOut = *pucSGIImagePtr;
                        pucSGIImagePtr += 2;
                        pucOut += uiDestPixelStride;
                    }

                    // skip back over scanline just written and the one before
                    pucOut -= 2*uiDestRowStride;
                }
            }
        }
    }

    delete[] pucSGIImageData;
    delete[] pulSGIStartTable;

    // If the image is gray or gray+alpha, we must reformat the initially-
    // read pixels into the correct format
    if (m_usDepth == 1)
    {
        unsigned int uiPixels = m_usWidth*m_usHeight;
        unsigned char* pucData = pkDest->GetPixels(0);

        for(unsigned int i = 0; i < uiPixels; i++)
        {
            // replicate gray
            *(pucData+1) = *(pucData+2) = *pucData;
            pucData += 3;
        }
    }
    else if (m_usDepth == 2)
    {
        unsigned int uiPixels = m_usWidth*m_usHeight;
        unsigned char* pucData = pkDest->GetPixels(0);

        for(unsigned int i = 0; i < uiPixels; i++)
        {
            // move alpha
            *(pucData+3) = *(pucData+1);

            // replicate gray
            *(pucData+1) = *(pucData+2) = *pucData;
            pucData += 4;
        }
    }

    m_kReadCriticalSection.Unlock();
    return pkDest;
}
//---------------------------------------------------------------------------
