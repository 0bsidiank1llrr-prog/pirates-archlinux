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
#include "NiTexture.h"

#include "NiImageConverter.h"
#include "NiPixelData.h"

NiImplementRTTI(NiTexture, NiObjectNET);

NiTexture* NiTexture::ms_pkHead = 0;
NiTexture* NiTexture::ms_pkTail = 0;
NiCriticalSection NiTexture::ms_kTextureListCriticalSection;

bool NiTexture::ms_bMipmapByDefault = false;

NiTexture::RendererData::TEXTUREFAILUREFUNC 
    NiTexture::RendererData::ms_pfnTextureFailureCallback = 
    NiTexture::RendererData::DefaultTextureFailureCallback;

NiPixelDataPtr NiTexture::RendererData::ms_aspReplacementData[
    NiTexture::RendererData::CREATEFAIL_COUNT];

NiPixelFormat NiTexture::RendererData::ms_kReplacementFormat;

//---------------------------------------------------------------------------
void NiTexture::RendererData::_SDMInit()
{
    ms_kReplacementFormat = NiPixelFormat::RGBA32;
}
//---------------------------------------------------------------------------
void NiTexture::RendererData::_SDMShutdown()
{
    // Clear out the replacement data so that the object report is correct
    // at exit.
    for (unsigned int ui = 0; 
        ui < NiTexture::RendererData::CREATEFAIL_COUNT; ui++)
    {
        ms_aspReplacementData[ui] = 0;
    }
}
//---------------------------------------------------------------------------
NiPixelData* NiTexture::RendererData::GetReplacementData(
    NiTexture* pkTexture, NiTexture::RendererData::CreationFailure eFailure, 
    bool bReport)
{
#if defined(_DEBUG)
    if (bReport)
        ReportDataCreationError(eFailure);
#endif

    if ((eFailure & 0x80000000) == 0)
        return 0;

    if (ms_pfnTextureFailureCallback == NULL)
        SetTextureFailureCallback(DefaultTextureFailureCallback);

    assert (ms_pfnTextureFailureCallback);
    return (*ms_pfnTextureFailureCallback)(pkTexture, eFailure);
}
//---------------------------------------------------------------------------
NiPixelData* NiTexture::RendererData::DefaultTextureFailureCallback(
    NiTexture* pkTexture, NiTexture::RendererData::CreationFailure eFailure)
{
    unsigned int uiIndex = (eFailure & 0x7fffffff);
    if (uiIndex >= CREATEFAIL_COUNT)
        return 0;

    if (ms_aspReplacementData[uiIndex] == 0)
    {
        NiColorA kTopLeft, kBottomLeft;

        switch (eFailure)
        {
        case NO2DMATCH:
            // Blue & yellow
            kTopLeft = NiColorA(0.0f, 0.0f, 1.0f, 1.0f);
            kBottomLeft = NiColorA(1.0f, 1.0f, 0.0f, 1.0f);
            break;
        case NOCUBEMAPMATCH:
            // Green & red
            kTopLeft = NiColorA(0.0f, 1.0f, 0.0f, 1.0f);
            kBottomLeft = NiColorA(1.0f, 0.0f, 0.0f, 1.0f);
            break;
        case NOCONVERTER:
            // Cyan & yellow
            kTopLeft = NiColorA(0.0f, 1.0f, 1.0f, 1.0f);
            kBottomLeft = NiColorA(1.0f, 1.0f, 0.0f, 1.0f);
            break;
        case FAILEDCONVERT:
            // Red & yellow
            kTopLeft = NiColorA(1.0f, 0.0f, 0.0f, 1.0f);
            kBottomLeft = NiColorA(1.0f, 1.0f, 0.0f, 1.0f);
            break;
        case BADDIMENSIONS:
            // Cyan
            kTopLeft = NiColorA(0.0f, 1.0f, 1.0f, 1.0f);
            kBottomLeft = NiColorA(0.0f, 1.0f, 1.0f, 1.0f);
            break;
        case FILENOTFOUND:
        case GENERIC:
        default:
            // Magenta
            kTopLeft = NiColorA(1.0f, 0.0f, 1.0f, 1.0f);
            kBottomLeft = NiColorA(1.0f, 0.0f, 1.0f, 1.0f);
            break;
        }
            
        ms_aspReplacementData[uiIndex] = MakeDataFromColors(kTopLeft, 
            kBottomLeft, ms_kReplacementFormat);
    }

    return ms_aspReplacementData[uiIndex];
}
//---------------------------------------------------------------------------
void NiTexture::RendererData::SetTextureReplacementFormat(
    const NiPixelFormat& kFormat)
{
    ms_kReplacementFormat = kFormat;

    // Clear any existing data objects
    for (unsigned int ui = 0; 
        ui < NiTexture::RendererData::CREATEFAIL_COUNT; ui++)
    {
        ms_aspReplacementData[ui] = 0;
    }
}
//---------------------------------------------------------------------------
NiPixelData* NiTexture::RendererData::MakeDataFromColors(
    const NiColorA& kTopLeftColor, const NiColorA& kBottomLeftColor,
    const NiPixelFormat& kDesc)
{
    assert (kDesc.GetFormat() == NiPixelFormat::RGBA || 
        kDesc.GetFormat() == NiPixelFormat::RGB);

    enum
    {
        ERR_WIDTH = 8,
        ERR_HEIGHT = 8
    };

    NiPixelData* pkData = new NiPixelData(ERR_WIDTH, ERR_HEIGHT,
        kDesc);
    assert(pkData);

    unsigned int auiColors[2];
    auiColors[0] = (((int)(255.0f * kTopLeftColor.r) << 
        kDesc.GetShift(NiPixelFormat::RED)) & 
        kDesc.GetMask(NiPixelFormat::RED));
    auiColors[0] |= (((int)(255.0f * kTopLeftColor.g) << 
        kDesc.GetShift(NiPixelFormat::GREEN)) & 
        kDesc.GetMask(NiPixelFormat::GREEN));
    auiColors[0] |= (((int)(255.0f * kTopLeftColor.b) << 
        kDesc.GetShift(NiPixelFormat::BLUE)) & 
        kDesc.GetMask(NiPixelFormat::BLUE));
    auiColors[0] |= (((int)(255.0f * kTopLeftColor.a) << 
        kDesc.GetShift(NiPixelFormat::ALPHA)) & 
        kDesc.GetMask(NiPixelFormat::ALPHA));

    auiColors[1] = (((int)(255.0f * kBottomLeftColor.r) << 
        kDesc.GetShift(NiPixelFormat::RED)) & 
        kDesc.GetMask(NiPixelFormat::RED));
    auiColors[1] |= (((int)(255.0f * kBottomLeftColor.g) << 
        kDesc.GetShift(NiPixelFormat::GREEN)) & 
        kDesc.GetMask(NiPixelFormat::GREEN));
    auiColors[1] |= (((int)(255.0f * kBottomLeftColor.b) << 
        kDesc.GetShift(NiPixelFormat::BLUE)) & 
        kDesc.GetMask(NiPixelFormat::BLUE));
    auiColors[1] |= (((int)(255.0f * kBottomLeftColor.a) << 
        kDesc.GetShift(NiPixelFormat::ALPHA)) & 
        kDesc.GetMask(NiPixelFormat::ALPHA));

#if defined(NGC)
    //Because of endian issues, these colors must be byte-swapped here.
    _NiSwap32((char*)auiColors);
    _NiSwap32((char*)(auiColors + 1));
#endif

    unsigned char* pucPixels = pkData->GetPixels();

    unsigned char ucBytesPP = kDesc.GetBitsPerPixel() / 8;

    for (unsigned int i = 0; i < ERR_HEIGHT; i++)
    {
        unsigned int uiQuadrantI = i / (ERR_HEIGHT / 2);

        for (unsigned int j = 0; j < ERR_WIDTH; j++)
        {
            unsigned int uiQuadrantJ = j / (ERR_WIDTH / 2);

            unsigned int uiColor = (uiQuadrantI == uiQuadrantJ ? 0 : 1);

            memcpy(pucPixels, auiColors + uiColor, ucBytesPP);
            
            pucPixels += ucBytesPP;
        }
    }

    return pkData;
}
//---------------------------------------------------------------------------
void NiTexture::RendererData::ReportDataCreationError(
    NiTexture::RendererData::CreationFailure eFailure)
{
    char* pacError;
    char* pacColor;

    switch (eFailure)
    {
    case GENERIC:
        pacError = "Generic";
        pacColor = "Magenta";
        break;
    case NO2DMATCH:
        pacError = "No 2D match";
        pacColor = "Blue & Yellow";
        break;
    case NOCUBEMAPMATCH:
        pacError = "No CubeMap match";
        pacColor = "Green & Red";
        break;
    case NOCONVERTER:
        pacError = "No converter";
        pacColor = "Cyan & Yellow";
        break;
    case FAILEDCONVERT:
        pacError = "Failed convert";
        pacColor = "Red & Yellow";
        break;
    case FILENOTFOUND:
        pacError = "File not found";
        pacColor = "Magenta";
        break;
    case BADDIMENSIONS:
        pacError = "Bad dimensions";
        pacColor = "Cyan";
        break;
    default:
        pacError = "UNKNOWN";
        pacColor = "Magenta";
        break;
    }

    NiOutputDebugString("TextureRendererData error> ");
    NiOutputDebugString(pacError);
    NiOutputDebugString(" - Using ");
    NiOutputDebugString(pacColor);
    NiOutputDebugString(" texture.\n");
}
//---------------------------------------------------------------------------
void NiTexture::RendererData::SetTextureFailureCallback(
    NiTexture::RendererData::TEXTUREFAILUREFUNC pfnFunc)
{
    ms_pfnTextureFailureCallback = pfnFunc;
}
//---------------------------------------------------------------------------
// streaming
//---------------------------------------------------------------------------
void NiTexture::LoadBinary(NiStream& kStream)
{
    NiObjectNET::LoadBinary(kStream);
}
//---------------------------------------------------------------------------
void NiTexture::LinkObject(NiStream& kStream)
{
    NiObjectNET::LinkObject(kStream);
}
//---------------------------------------------------------------------------
bool NiTexture::RegisterStreamables(NiStream& kStream)
{
    return NiObjectNET::RegisterStreamables(kStream);
}
//---------------------------------------------------------------------------
void NiTexture::SaveBinary(NiStream& kStream)
{
    NiObjectNET::SaveBinary(kStream);
}
//---------------------------------------------------------------------------
bool NiTexture::IsEqual(NiObject* pkObject)
{
    return NiObjectNET::IsEqual(pkObject);
}
//---------------------------------------------------------------------------
void NiTexture::GetViewerStrings(NiTArray<char*>* pkStrings)
{
    NiObjectNET::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiTexture::m_RTTI.GetName()));
}
//---------------------------------------------------------------------------
