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

#ifndef NID3DXEFFECTPARAMETERDESC_H
#define NID3DXEFFECTPARAMETERDESC_H

#include "NiD3DXEffectShaderLibType.h"

class NiD3DXEffectParameterMatrixDesc;
class NiD3DXEffectParameterVectorDesc;
class NiD3DXEffectParameterFloatDesc;
class NiD3DXEffectParameterBooleanDesc;
class NiD3DXEffectParameterIntegerDesc;
class NiD3DXEffectParameterTextureDesc;
class NiD3DXEffectParameterPredefinedDesc;

//---------------------------------------------------------------------------
class NID3DXEFFECTSHADER_ENTRY NiD3DXEffectParameterDesc
{
public:
    static NiD3DXEffectParameterMatrixDesc* GetMatrixDesc();
    static NiD3DXEffectParameterVectorDesc* GetVectorDesc();
    static NiD3DXEffectParameterFloatDesc* GetFloatDesc();
    static NiD3DXEffectParameterBooleanDesc* GetBooleanDesc();
    static NiD3DXEffectParameterIntegerDesc* GetIntegerDesc();
    static NiD3DXEffectParameterTextureDesc* GetTextureDesc();
    static NiD3DXEffectParameterPredefinedDesc* GetPredefinedDesc();

    enum ParameterType
    {
        PT_NONE,
        PT_MATRIX,
        PT_VECTOR,
        PT_FLOAT,
        PT_BOOL,
        PT_UINT,
        PT_TEXTURE,
        PT_PREDEFINED
    };

    ParameterType m_eParamType;
    bool m_bGlobal;

    const char* m_pcName;
protected:
    static NiD3DXEffectParameterMatrixDesc ms_kMatrixDesc;
    static NiD3DXEffectParameterVectorDesc ms_kVectorDesc;
    static NiD3DXEffectParameterFloatDesc ms_kFloatDesc;
    static NiD3DXEffectParameterBooleanDesc ms_kBooleanDesc;
    static NiD3DXEffectParameterIntegerDesc ms_kIntegerDesc;
    static NiD3DXEffectParameterTextureDesc ms_kTextureDesc;
    static NiD3DXEffectParameterPredefinedDesc ms_kPredefinedDesc;
};
//---------------------------------------------------------------------------
class NID3DXEFFECTSHADER_ENTRY NiD3DXEffectParameterMatrixDesc : 
    public NiD3DXEffectParameterDesc
{
public:
    const char* m_pcDesc;

    float m_afInitValue[16];
    unsigned int m_uiNumRows;
    unsigned int m_uiNumCols;

    bool m_bHidden;
};
//---------------------------------------------------------------------------
class NID3DXEFFECTSHADER_ENTRY NiD3DXEffectParameterVectorDesc : 
    public NiD3DXEffectParameterDesc
{
public:
    const char* m_pcDesc;

    float m_afInitValue[4];
    float m_afMaxValue[4];
    float m_afMinValue[4];
    unsigned int m_uiNumElements;

    bool m_bHidden;
    bool m_bColor;
};
//---------------------------------------------------------------------------
class NID3DXEFFECTSHADER_ENTRY NiD3DXEffectParameterFloatDesc : 
    public NiD3DXEffectParameterDesc
{
public:
    const char* m_pcDesc;

    float m_fInitValue;
    float m_fMaxValue;
    float m_fMinValue;

    bool m_bHidden;
};
//---------------------------------------------------------------------------
class NID3DXEFFECTSHADER_ENTRY NiD3DXEffectParameterBooleanDesc : 
    public NiD3DXEffectParameterDesc
{
public:
    const char* m_pcDesc;

    bool m_bInitValue;

    bool m_bHidden;
};
//---------------------------------------------------------------------------
class NID3DXEFFECTSHADER_ENTRY NiD3DXEffectParameterIntegerDesc : 
    public NiD3DXEffectParameterDesc
{
public:
    const char* m_pcDesc;

    unsigned int m_uiInitValue;
    unsigned int m_uiMaxValue;
    unsigned int m_uiMinValue;

    bool m_bHidden;
};
//---------------------------------------------------------------------------
class NID3DXEFFECTSHADER_ENTRY NiD3DXEffectParameterTextureDesc : 
    public NiD3DXEffectParameterDesc
{
public:
    const char* m_pcDesc;

    void* m_pvInitValue;

    bool m_bHidden;

    enum TextureType
    {
        TT_NONE,
        TT_2D,
        TT_3D,
        TT_CUBE
    };

    TextureType m_eTextureType;

    const char* m_pcTextureName;
    const char* m_pcTextureFunction;
    const char* m_pcTextureTarget;

    const char* m_pcTextureType;
    unsigned int m_uiTextureWidth;
    unsigned int m_uiTextureHeight;
    unsigned int m_uiTextureDepth;
    const char* m_pcTextureMap;
    unsigned int m_uiTextureIndex;
};
//---------------------------------------------------------------------------
class NID3DXEFFECTSHADER_ENTRY NiD3DXEffectParameterPredefinedDesc : 
    public NiD3DXEffectParameterDesc
{
public:
    const char* m_pcPredefined;
    unsigned int m_uiMapping;
    unsigned int m_uiArrayCount;
    unsigned int m_uiExtraData;
};
//---------------------------------------------------------------------------

#endif //NID3DXEFFECTPARAMETERDESC_H
