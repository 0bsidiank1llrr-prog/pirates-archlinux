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

#ifndef NID3DXEFFECTPARAMETER_H
#define NID3DXEFFECTPARAMETER_H

#include "NiD3DXEffectShaderLibType.h"
#include "NiD3DXEffectParameterDesc.h"

#include <NiD3DXEffectHeaders.h>
#include <NiD3DSCM_Vertex.h>
#include <NiD3DTextureStage.h>

class NiD3DXEffectAttributeTable;

class NID3DXEFFECTSHADER_ENTRY NiD3DXEffectParameter
{
public:
    NiD3DXEffectParameter();
    ~NiD3DXEffectParameter();

    bool Initialize(NiD3DXEffectParameterDesc* pkParamDesc, 
        NiD3DXEffectAttributeTable* pkAttribTable);

    bool SetParameter(LPD3DXEFFECT pkEffect, NiGeometry* pkGeometry, 
        const NiSkinInstance* pkSkin, 
        const NiSkinPartition::Partition* pkPartition, 
        NiGeometryBufferData* pkBuffData, const NiPropertyState* pkState, 
        const NiDynamicEffectState* pkEffects, const NiTransform& kWorld, 
        const NiBound& kWorldBound, unsigned int uiPass);

    // *** begin NDL internal use only ***

    const char* GetName() const;

    void SetParameterPtr(D3DXParameterPtr pkParam);
    D3DXParameterPtr GetParameterPtr() const;

    void LinkHandle(LPD3DXEFFECT pkEffect);

    bool RequiresTime() const;

    void DestroyRendererData();

    void SetUsed(bool bUsed);
    bool GetUsed() const;

    NiD3DSCM_Vertex::Vertex_DefinedMappings GetMapping() const;
    unsigned int GetArrayCount() const;

    static void ReleaseBoneArray();

    // *** end NDL internal use only ***

protected:
#if defined(_DX9)
    void LinkHandle_DX9(LPD3DXEFFECT pkEffect);

    bool SetParameter_DX9(LPD3DXEFFECT pkEffect, NiGeometry* pkGeometry, 
        const NiSkinInstance* pkSkin, 
        const NiSkinPartition::Partition* pkPartition, 
        NiGeometryBufferData* pkBuffData, const NiPropertyState* pkState, 
        const NiDynamicEffectState* pkEffects, const NiTransform& kWorld, 
        const NiBound& kWorldBound, unsigned int uiPass);

    void Construct2DTexture();
    void Construct3DTexture();
    void ConstructCubeTexture();
#endif //#if defined(_DX9)

    bool FillConstantValue(LPD3DXEFFECT pkEffect, 
        NiGeometry* pkGeometry, const NiSkinInstance* pkSkin, 
        const NiSkinPartition::Partition* pkPartition, 
        NiGeometryBufferData* pkBuffData, const NiPropertyState* pkState, 
        const NiDynamicEffectState* pkEffects, const NiTransform& kWorld, 
        const NiBound& kWorldBound, unsigned int uiPass);
    D3DBaseTexturePtr GetNiTexture(NiTexturingProperty* pkTexProp, 
        unsigned int uiTextureFlags);

    D3DXParameterPtr m_pkParam;
    char* m_pcName;
    bool m_bGlobal;

    NiD3DSCM_Vertex::Vertex_DefinedMappings m_eMapping;
    NiD3DXEffectParameterDesc::ParameterType m_eParameterType;
    NiD3DXEffectParameterTextureDesc::TextureType m_eTextureType;
    unsigned int m_uiParameterCount;
    unsigned int m_uiArrayCount;

    unsigned int m_uiExtraData;

    // Texture-specific variables
    char* m_pcTextureSource;
    char* m_pcTextureTarget;
    unsigned int m_uiTextureFlags;
    D3DBaseTexturePtr m_pkTexture;
    unsigned int m_uiWidth;
    unsigned int m_uiHeight;
    unsigned int m_uiDepth;

    bool m_bUsed;

#if defined(_DX9)
    static D3DXMATRIX* ms_pkMatrixArray;
    static unsigned int ms_uiMatrixArraySize;
#endif //#if defined(_DX9)
};

#include "NiD3DXEffectParameter.inl"

#endif //NID3DXEFFECTPARAMETER_H
