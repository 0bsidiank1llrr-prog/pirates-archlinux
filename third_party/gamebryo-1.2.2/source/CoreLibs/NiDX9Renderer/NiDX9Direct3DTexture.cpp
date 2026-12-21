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
#include "NiD3DRendererPCH.h"

#include "NiDX9Direct3DTexture.h"

NiImplementRTTI(NiDX9Direct3DTexture, NiTexture);

//---------------------------------------------------------------------------
NiDX9Direct3DTexture* NiDX9Direct3DTexture::Create(NiRenderer* pkRenderer)
{
    if (!pkRenderer)
        return NULL;

    NiDX9Direct3DTexture* pkThis = new NiDX9Direct3DTexture;
    
    return pkThis;
}
//---------------------------------------------------------------------------
