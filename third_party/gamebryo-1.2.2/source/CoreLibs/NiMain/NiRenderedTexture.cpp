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

#include "NiRenderedTexture.h"
#include "NiRenderer.h"

NiImplementRTTI(NiRenderedTexture, NiTexture);

NiTexture::FormatPrefs NiRenderedTexture::ms_kDefaultPrefs;

//---------------------------------------------------------------------------
NiRenderedTexture* NiRenderedTexture::Create(unsigned int uiWidth, 
    unsigned int uiHeight, NiRenderer* pkRenderer, FormatPrefs& kPrefs)
{
    if (!(pkRenderer && NiIsPowerOf2(uiWidth) && NiIsPowerOf2(uiHeight)))
        return NULL;

    NiRenderedTexture* pkThis = new NiRenderedTexture;

    pkThis->m_uiWidth = uiWidth;
    pkThis->m_uiHeight = uiHeight;
    pkThis->m_kFormatPrefs = kPrefs;
    
    if (!pkRenderer->CreateRenderedTextureRendererData(pkThis))
    {
        delete pkThis;
        return NULL;
    }

    return pkThis;
}
//---------------------------------------------------------------------------
