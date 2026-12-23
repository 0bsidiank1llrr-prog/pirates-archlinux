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
#include "NiD3DXEffectShaderLibPCH.h"

#include "NiD3DXEffectTechniqueDesc.h"
#include <NiRTLib.h>

NiD3DXEffectTechniqueDesc NiD3DXEffectTechniqueDesc::ms_kTechniqueDesc;

//---------------------------------------------------------------------------
NiD3DXEffectTechniqueDesc* NiD3DXEffectTechniqueDesc::GetDesc()
{
    memset(&ms_kTechniqueDesc, 0, sizeof(ms_kTechniqueDesc));
    return &ms_kTechniqueDesc;
}
//---------------------------------------------------------------------------
