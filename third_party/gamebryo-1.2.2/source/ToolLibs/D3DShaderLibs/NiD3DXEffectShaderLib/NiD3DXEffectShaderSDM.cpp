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
//---------------------------------------------------------------------------
// Precompiled Header
#include "NiD3DXEffectShaderLibPCH.h"

#include "NiD3DXEffectFactory.h"
#include "NiD3DXEffectLoader.h"
#include "NiD3DXEffectParameter.h"
#include "NiD3DXEffectShaderLibrary.h"
#include "NiD3DXEffectShaderSDM.h"

NiImplementSDMConstructor(NiD3DXEffectShader);

//---------------------------------------------------------------------------
void NiD3DXEffectShaderSDM::Init()
{
    NiImplementSDMInitCheck();
}
//---------------------------------------------------------------------------
void NiD3DXEffectShaderSDM::Shutdown()
{
    NiImplementSDMShutdownCheck();

    NiD3DXEffectParameter::ReleaseBoneArray();
    NiD3DXEffectShaderLibrary::SetDirectoryInfo(0);
    NiD3DXEffectLoader::Destroy();
    
    NiD3DXEffectFactory::_SDMShutdown();
}
//---------------------------------------------------------------------------
