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

#include "NiD3DXEffectParameterDesc.h"
#include <NiRTLib.h>

NiD3DXEffectParameterMatrixDesc NiD3DXEffectParameterDesc::ms_kMatrixDesc;
NiD3DXEffectParameterVectorDesc NiD3DXEffectParameterDesc::ms_kVectorDesc;
NiD3DXEffectParameterFloatDesc NiD3DXEffectParameterDesc::ms_kFloatDesc;
NiD3DXEffectParameterBooleanDesc NiD3DXEffectParameterDesc::ms_kBooleanDesc;
NiD3DXEffectParameterIntegerDesc NiD3DXEffectParameterDesc::ms_kIntegerDesc;
NiD3DXEffectParameterTextureDesc NiD3DXEffectParameterDesc::ms_kTextureDesc;
NiD3DXEffectParameterPredefinedDesc NiD3DXEffectParameterDesc::ms_kPredefinedDesc;

//---------------------------------------------------------------------------
NiD3DXEffectParameterMatrixDesc* NiD3DXEffectParameterDesc::GetMatrixDesc()
{
    memset(&ms_kMatrixDesc, 0, sizeof(ms_kMatrixDesc));
    ms_kMatrixDesc.m_eParamType = PT_MATRIX;
    return &ms_kMatrixDesc;
}
//---------------------------------------------------------------------------
NiD3DXEffectParameterVectorDesc* NiD3DXEffectParameterDesc::GetVectorDesc()
{
    memset(&ms_kVectorDesc, 0, sizeof(ms_kVectorDesc));
    ms_kVectorDesc.m_eParamType = PT_VECTOR;
    return &ms_kVectorDesc;
}
//---------------------------------------------------------------------------
NiD3DXEffectParameterFloatDesc* NiD3DXEffectParameterDesc::GetFloatDesc()
{
    memset(&ms_kFloatDesc, 0, sizeof(ms_kFloatDesc));
    ms_kFloatDesc.m_eParamType = PT_FLOAT;
    return &ms_kFloatDesc;
}
//---------------------------------------------------------------------------
NiD3DXEffectParameterBooleanDesc* NiD3DXEffectParameterDesc::GetBooleanDesc()
{
    memset(&ms_kBooleanDesc, 0, sizeof(ms_kBooleanDesc));
    ms_kBooleanDesc.m_eParamType = PT_BOOL;
    return &ms_kBooleanDesc;
}
//---------------------------------------------------------------------------
NiD3DXEffectParameterIntegerDesc* NiD3DXEffectParameterDesc::GetIntegerDesc()
{
    memset(&ms_kIntegerDesc, 0, sizeof(ms_kIntegerDesc));
    ms_kIntegerDesc.m_eParamType = PT_UINT;
    return &ms_kIntegerDesc;
}
//---------------------------------------------------------------------------
NiD3DXEffectParameterTextureDesc* NiD3DXEffectParameterDesc::GetTextureDesc()
{
    memset(&ms_kTextureDesc, 0, sizeof(ms_kTextureDesc));
    ms_kTextureDesc.m_eParamType = PT_TEXTURE;
    return &ms_kTextureDesc;
}
//---------------------------------------------------------------------------
NiD3DXEffectParameterPredefinedDesc* NiD3DXEffectParameterDesc::GetPredefinedDesc()
{
    memset(&ms_kPredefinedDesc, 0, sizeof(ms_kPredefinedDesc));
    ms_kPredefinedDesc.m_eParamType = PT_PREDEFINED;
    return &ms_kPredefinedDesc;
}
//---------------------------------------------------------------------------
