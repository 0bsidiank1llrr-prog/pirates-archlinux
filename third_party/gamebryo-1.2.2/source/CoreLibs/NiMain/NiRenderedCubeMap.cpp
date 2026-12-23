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

#include "NiRenderedCubeMap.h"
#include "NiRenderer.h"

NiImplementRTTI(NiRenderedCubeMap, NiRenderedTexture);

//---------------------------------------------------------------------------
NiRenderedCubeMap::NiRenderedCubeMap()
{
    m_eFace = FACE_POS_X;
}
//---------------------------------------------------------------------------
NiRenderedCubeMap* NiRenderedCubeMap::Create(unsigned int uiSize,
    NiRenderer* pkRenderer, FormatPrefs& kPrefs)
{
    if (!(pkRenderer && NiIsPowerOf2(uiSize)))
        return NULL;

    NiRenderedCubeMap* pkThis = new NiRenderedCubeMap;

    pkThis->m_uiWidth = uiSize;
    pkThis->m_uiHeight = uiSize;
    pkThis->m_kFormatPrefs = kPrefs;
    
    if (!pkRenderer->CreateRenderedCubeMapRendererData(pkThis))
    {
        delete pkThis;
        return NULL;
    }

    return pkThis;
}
//---------------------------------------------------------------------------
