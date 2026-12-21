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

#ifndef NiD3DXEffectCreation_H
#define NiD3DXEffectCreation_H

#include "NiD3DXEffectShaderLibType.h"

class NID3DXEFFECTSHADER_ENTRY NiD3DXEffectCreation
{
public:
    static void* CreateEffectFromFile(void* pvD3DDevice, const char* pcShaderPath, 
        unsigned int uiCreationFlags, char*& pcError);

    static void* CreateEffectFromCode(void* pvD3DDevice, void* pvCode, 
        unsigned int uiCodeSize, unsigned int uiCreationFlags, char*& pcError);
};

#endif // NiD3DXEffectCreation_H
