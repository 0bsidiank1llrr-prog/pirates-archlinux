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

#include "NiD3DXEffectParameter.h"
#include "NiD3DXEffectAttributeTable.h"
#include "NiD3DXEffectParameterDesc.h"

#include <NiD3DShaderFactory.h>
#include <NiBooleanExtraData.h>
#include <NiFloatExtraData.h>
#include <NiFloatsExtraData.h>
#include <NiIntegerExtraData.h>
#include <NiMaterialProperty.h>

#if defined(_DX9)
D3DXMATRIX* NiD3DXEffectParameter::ms_pkMatrixArray = NULL;
unsigned int NiD3DXEffectParameter::ms_uiMatrixArraySize = 0;
#endif  //#if defined(_DX9)

//---------------------------------------------------------------------------
NiD3DXEffectParameter::NiD3DXEffectParameter() :
    m_pkParam(NULL),
    m_eMapping(NiD3DSCM_Vertex::SCMV_DEF_INVALID),
    m_eParameterType(NiD3DXEffectParameterDesc::PT_NONE),
    m_eTextureType(NiD3DXEffectParameterTextureDesc::TT_NONE),
    m_uiParameterCount(0),
    m_uiArrayCount(0),
    m_uiExtraData(0),
    m_uiTextureFlags(NiD3DTextureStage::TSTF_IGNORE),
    m_pkTexture(NULL),
    m_pcName(NULL),
    m_bGlobal(false),
    m_pcTextureSource(NULL),
    m_pcTextureTarget(NULL),
    m_uiWidth(0),
    m_uiHeight(0),
    m_uiDepth(0)
{ /* */ }
//---------------------------------------------------------------------------
NiD3DXEffectParameter::~NiD3DXEffectParameter()
{
    DestroyRendererData();

    if (m_bGlobal)
        NiD3DShaderFactory::ReleaseGlobalShaderConstant(m_pcName);

    delete[] m_pcName;
    delete[] m_pcTextureSource;
    delete[] m_pcTextureTarget;
}
//---------------------------------------------------------------------------
bool NiD3DXEffectParameter::Initialize(NiD3DXEffectParameterDesc* pkParamDesc, 
    NiD3DXEffectAttributeTable* pkAttribTable)
{
    if (pkParamDesc == NULL)
        return false;

    m_eParameterType = pkParamDesc->m_eParamType;
    m_bGlobal = pkParamDesc->m_bGlobal;

    switch (m_eParameterType)
    {
    case NiD3DXEffectParameterDesc::PT_MATRIX:
        {
            NiD3DXEffectParameterMatrixDesc* pkMatrixDesc = 
                (NiD3DXEffectParameterMatrixDesc*)pkParamDesc;

            char* pcName = NULL;
            NiD3DUtility::SetString(pcName, pkParamDesc->m_pcName);
            m_pcName = pcName;

            m_uiWidth = pkMatrixDesc->m_uiNumCols;
            m_uiHeight = pkMatrixDesc->m_uiNumRows;
            m_uiParameterCount = m_uiWidth * m_uiHeight;

            if (pkMatrixDesc->m_uiNumRows == 3 && 
                pkMatrixDesc->m_uiNumCols == 3)
            {
                if (m_bGlobal)
                {
                    NiD3DShaderFactory::RegisterGlobalShaderConstant(m_pcName, 
                        NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3,
                        12 * sizeof(float), &pkMatrixDesc->m_afInitValue);
                }
                else
                {
                    // Only add non-global attributes

                    pkAttribTable->AddAttribDesc_Matrix3(m_pcName, 
                        pkMatrixDesc->m_bHidden,
                        pkMatrixDesc->m_afInitValue);
                }
            }
            else
            {
                if (m_bGlobal)
                {
                    NiD3DShaderFactory::RegisterGlobalShaderConstant(m_pcName, 
                        NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4,
                        16 * sizeof(float), &pkMatrixDesc->m_afInitValue);
                }
                else
                {
                    // Only add non-global attributes

                    pkAttribTable->AddAttribDesc_Matrix4(m_pcName, 
                        pkMatrixDesc->m_bHidden,
                        pkMatrixDesc->m_afInitValue);
                }
            }
            return true;
        }
        break;
    case NiD3DXEffectParameterDesc::PT_VECTOR:
        {
            NiD3DXEffectParameterVectorDesc* pkVectorDesc = 
                (NiD3DXEffectParameterVectorDesc*)pkParamDesc;

            char* pcName = NULL;
            NiD3DUtility::SetString(pcName, pkParamDesc->m_pcName);
            m_pcName = pcName;

            m_uiParameterCount = pkVectorDesc->m_uiNumElements;

            // Check for valid range
            float* pfMin = pkVectorDesc->m_afMinValue;
            float* pfMax = pkVectorDesc->m_afMaxValue;
            bool bEqual = true;
            unsigned int i = 0;
            for (; i < pkVectorDesc->m_uiNumElements; i++)
            {
                if (pfMin[i] > pfMax[i])
                    break;
                else if (pfMin[i] < pfMax[i])
                    bEqual = false;
            }
            if (bEqual || i < pkVectorDesc->m_uiNumElements)
            {
                pfMin = NULL;
                pfMax = NULL;
            }

            if (pkVectorDesc->m_bColor)
            {
                assert (pkVectorDesc->m_uiNumElements == 3 || 
                    pkVectorDesc->m_uiNumElements == 4);

                if (m_bGlobal)
                {
                    NiD3DShaderFactory::RegisterGlobalShaderConstant(m_pcName, 
                        NiShaderAttributeDesc::ATTRIB_TYPE_COLOR,
                        pkVectorDesc->m_uiNumElements * sizeof(float), 
                        &pkVectorDesc->m_afInitValue);
                }
                else
                {
                    // Only add non-global attributes

                    if (pkVectorDesc->m_uiNumElements == 3)
                    {
                        pkAttribTable->AddAttribDesc_Color(m_pcName, 
                            pkVectorDesc->m_bHidden, 
                            pkVectorDesc->m_afInitValue, pfMin, pfMax);
                    }
                    else //(pkVectorDesc->m_uiNumElements == 4)
                    {
                        pkAttribTable->AddAttribDesc_ColorA(m_pcName, 
                            pkVectorDesc->m_bHidden, 
                            pkVectorDesc->m_afInitValue, pfMin, pfMax);
                    }
                }
            }
            else
            {
                assert (pkVectorDesc->m_uiNumElements == 2 || 
                    pkVectorDesc->m_uiNumElements == 3 || 
                    pkVectorDesc->m_uiNumElements == 4);

                if (pkVectorDesc->m_uiNumElements == 2)
                {
                    if (m_bGlobal)
                    {
                        NiD3DShaderFactory::RegisterGlobalShaderConstant(
                            m_pcName, 
                            NiShaderAttributeDesc::ATTRIB_TYPE_POINT2, 
                            2 * sizeof(float), 
                            &pkVectorDesc->m_afInitValue);
                    }
                    else
                    {
                        // Only add non-global attributes

                        pkAttribTable->AddAttribDesc_Point2(m_pcName, 
                            pkVectorDesc->m_bHidden, 
                            pkVectorDesc->m_afInitValue, pfMin, pfMax);
                    }
                }
                else if (pkVectorDesc->m_uiNumElements == 3)
                {
                    if (m_bGlobal)
                    {
                        NiD3DShaderFactory::RegisterGlobalShaderConstant(
                            m_pcName, 
                            NiShaderAttributeDesc::ATTRIB_TYPE_POINT3, 
                            3 * sizeof(float), 
                            &pkVectorDesc->m_afInitValue);
                    }
                    else
                    {
                        // Only add non-global attributes

                        pkAttribTable->AddAttribDesc_Point3(m_pcName, 
                            pkVectorDesc->m_bHidden, 
                            pkVectorDesc->m_afInitValue, pfMin, pfMax);
                    }
                }
                else //(pkVectorDesc->m_uiNumElements == 4)
                {
                    if (m_bGlobal)
                    {
                        NiD3DShaderFactory::RegisterGlobalShaderConstant(
                            m_pcName, 
                            NiShaderAttributeDesc::ATTRIB_TYPE_POINT4, 
                            4 * sizeof(float), 
                            &pkVectorDesc->m_afInitValue);
                    }
                    else
                    {
                        // Only add non-global attributes

                        pkAttribTable->AddAttribDesc_Point4(m_pcName, 
                            pkVectorDesc->m_bHidden, 
                            pkVectorDesc->m_afInitValue, pfMin, pfMax);
                    }
                }
            }
            return true;
        }
        break;
    case NiD3DXEffectParameterDesc::PT_FLOAT:
        {
            NiD3DXEffectParameterFloatDesc* pkFloatDesc = 
                (NiD3DXEffectParameterFloatDesc*)pkParamDesc;

            char* pcName = NULL;
            NiD3DUtility::SetString(pcName, pkParamDesc->m_pcName);
            m_pcName = pcName;

            m_uiParameterCount = 1;

            if (m_bGlobal)
            {
                NiD3DShaderFactory::RegisterGlobalShaderConstant(m_pcName, 
                    NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT,
                    sizeof(pkFloatDesc->m_fInitValue), 
                    &pkFloatDesc->m_fInitValue);
            }
            else
            {
                // Only add non-global attributes

                if (pkFloatDesc->m_fMinValue == pkFloatDesc->m_fMaxValue)
                {
                    pkAttribTable->AddAttribDesc_Float(m_pcName, 
                        pkFloatDesc->m_bHidden, 
                        pkFloatDesc->m_fInitValue);
                }
                else
                {
                    pkAttribTable->AddAttribDesc_Float(m_pcName, 
                        pkFloatDesc->m_bHidden, 
                        pkFloatDesc->m_fInitValue, pkFloatDesc->m_fMinValue, 
                        pkFloatDesc->m_fMaxValue);
                }
            }
            return true;
        }
        break;
    case NiD3DXEffectParameterDesc::PT_BOOL:
        {
            NiD3DXEffectParameterBooleanDesc* pkBooleanDesc = 
                (NiD3DXEffectParameterBooleanDesc*)pkParamDesc;

            char* pcName = NULL;
            NiD3DUtility::SetString(pcName, pkParamDesc->m_pcName);
            m_pcName = pcName;

            m_uiParameterCount = 1;

            if (m_bGlobal)
            {
                NiD3DShaderFactory::RegisterGlobalShaderConstant(m_pcName, 
                    NiShaderAttributeDesc::ATTRIB_TYPE_BOOL,
                    sizeof(pkBooleanDesc->m_bInitValue), 
                    &pkBooleanDesc->m_bInitValue);
            }
            else
            {
                // Only add non-global attributes

                pkAttribTable->AddAttribDesc_Bool(m_pcName, 
                    pkBooleanDesc->m_bHidden,
                    pkBooleanDesc->m_bInitValue);
            }
            return true;
        }
        break;
    case NiD3DXEffectParameterDesc::PT_UINT:
        {
            NiD3DXEffectParameterIntegerDesc* pkIntegerDesc = 
                (NiD3DXEffectParameterIntegerDesc*)pkParamDesc;

            char* pcName = NULL;
            NiD3DUtility::SetString(pcName, pkParamDesc->m_pcName);
            m_pcName = pcName;

            m_uiParameterCount = 1;

            if (m_bGlobal)
            {
                NiD3DShaderFactory::RegisterGlobalShaderConstant(m_pcName, 
                    NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT,
                    sizeof(pkIntegerDesc->m_uiInitValue), 
                    &pkIntegerDesc->m_uiInitValue);
            }
            else
            {
                // Only add non-global attributes

                if (pkIntegerDesc->m_uiMinValue == 
                    pkIntegerDesc->m_uiMaxValue)
                {
                    pkAttribTable->AddAttribDesc_UnsignedInt(m_pcName, 
                        pkIntegerDesc->m_bHidden, 
                        pkIntegerDesc->m_uiInitValue);
                }
                else
                {
                    pkAttribTable->AddAttribDesc_UnsignedInt(m_pcName, 
                        pkIntegerDesc->m_bHidden, 
                        pkIntegerDesc->m_uiInitValue, 
                        pkIntegerDesc->m_uiMinValue, 
                        pkIntegerDesc->m_uiMaxValue);
                }
            }
            return true;
        }
        break;
    case NiD3DXEffectParameterDesc::PT_TEXTURE:
        {
            NiD3DXEffectParameterTextureDesc* pkTextureDesc = 
                (NiD3DXEffectParameterTextureDesc*)pkParamDesc;

            char* pcName = NULL;
            NiD3DUtility::SetString(pcName, pkParamDesc->m_pcName);
            m_pcName = pcName;

            m_uiParameterCount = 1;

            if (m_bGlobal)
            {
                NiD3DShaderFactory::RegisterGlobalShaderConstant(m_pcName, 
                    NiShaderAttributeDesc::ATTRIB_TYPE_TEXTURE,
                    sizeof(pkTextureDesc->m_pvInitValue), 
                    pkTextureDesc->m_pvInitValue);
            }

            // Check for Gamebryo texture request
            if (pkTextureDesc->m_pcTextureMap != NULL)
            {
                if (strcmpi(pkTextureDesc->m_pcTextureMap, "base") == 0)
                    m_uiTextureFlags = NiD3DTextureStage::TSTF_NDL_BASE;
                else if (strcmpi(pkTextureDesc->m_pcTextureMap, "dark") == 0)
                    m_uiTextureFlags = NiD3DTextureStage::TSTF_NDL_DARK;
                else if (strcmpi(pkTextureDesc->m_pcTextureMap, "detail") == 0)
                    m_uiTextureFlags = NiD3DTextureStage::TSTF_NDL_DETAIL;
                else if (strcmpi(pkTextureDesc->m_pcTextureMap, "gloss") == 0)
                    m_uiTextureFlags = NiD3DTextureStage::TSTF_NDL_GLOSS;
                else if (strcmpi(pkTextureDesc->m_pcTextureMap, "glow") == 0)
                    m_uiTextureFlags = NiD3DTextureStage::TSTF_NDL_GLOW;
                else if (strcmpi(pkTextureDesc->m_pcTextureMap, "bump") == 0)
                    m_uiTextureFlags = NiD3DTextureStage::TSTF_NDL_BUMP;
                else if (strcmpi(pkTextureDesc->m_pcTextureMap, "decal") == 0)
                {
                    if (pkTextureDesc->m_uiTextureIndex < 0)
                        pkTextureDesc->m_uiTextureIndex = 0;
                    m_uiTextureFlags = NiD3DTextureStage::TSTF_MAP_DECAL | 
                        pkTextureDesc->m_uiTextureIndex;
                }
                else // shader maps
                {
                    m_uiTextureFlags = NiD3DTextureStage::TSTF_MAP_SHADER | 
                        pkTextureDesc->m_uiTextureIndex;

                    // Only add shader map attributes
                    pkAttribTable->AddAttribDesc_Texture(m_pcName, 
                        pkTextureDesc->m_bHidden, 
                        pkTextureDesc->m_uiTextureIndex, 
                        pkTextureDesc->m_pcTextureName);
                }

                return true;
            }

            // Check for texture file
            if (pkTextureDesc->m_pcTextureName != NULL)
            {
                char* pcTextureSource = NULL;
                NiD3DUtility::SetString(pcTextureSource, 
                    pkTextureDesc->m_pcTextureName);
                m_pcTextureSource = pcTextureSource;
                m_eTextureType = pkTextureDesc->m_eTextureType;

                return true;
            }
            
            // Check for procedural texture
            if (pkTextureDesc->m_pcTextureFunction != NULL)
            {
                char* pcTextureSource = NULL;
                NiD3DUtility::SetString(pcTextureSource, 
                    pkTextureDesc->m_pcTextureFunction);
                m_pcTextureSource = pcTextureSource;

                char* pcTextureTarget = NULL;
                if (pkTextureDesc->m_pcTextureTarget)
                {
                    NiD3DUtility::SetString(pcTextureTarget, 
                        pkTextureDesc->m_pcTextureTarget);
                }
                else
                {
                    NiD3DUtility::SetString(pcTextureTarget, "tx_1_0");
                }
                m_pcTextureTarget = pcTextureTarget;
                m_eTextureType = pkTextureDesc->m_eTextureType;
                return true;
            }
        }
        break;
    case NiD3DXEffectParameterDesc::PT_PREDEFINED:
        {
            NiD3DXEffectParameterPredefinedDesc* pkPredefinedDesc = 
                (NiD3DXEffectParameterPredefinedDesc*)pkParamDesc;

            char* pcName = NULL;
            NiD3DUtility::SetString(pcName, pkParamDesc->m_pcName);
            m_pcName = pcName;

            m_uiParameterCount = 1;
            m_uiArrayCount = pkPredefinedDesc->m_uiArrayCount;

            m_eMapping = (NiD3DSCM_Vertex::Vertex_DefinedMappings)
                pkPredefinedDesc->m_uiMapping;

            m_uiExtraData = pkPredefinedDesc->m_uiExtraData;
            return true;
        }
        break;
    }
    return false;
}
//---------------------------------------------------------------------------
bool NiD3DXEffectParameter::SetParameter(LPD3DXEFFECT pkEffect, 
    NiGeometry* pkGeometry, const NiSkinInstance* pkSkin, 
    const NiSkinPartition::Partition* pkPartition, 
    NiGeometryBufferData* pkBuffData, const NiPropertyState* pkState, 
    const NiDynamicEffectState* pkEffects, const NiTransform& kWorld, 
    const NiBound& kWorldBound, unsigned int uiPass)
{
#if defined(_DX9)
    return SetParameter_DX9(pkEffect, pkGeometry, pkSkin, pkPartition, 
        pkBuffData, pkState, pkEffects, kWorld, kWorldBound, uiPass);
#else //#if defined(_DX9)
    return false;
#endif //#if defined(_DX9)
}
//---------------------------------------------------------------------------
void NiD3DXEffectParameter::LinkHandle(LPD3DXEFFECT pkEffect)
{
#if defined(_DX9)
    LinkHandle_DX9(pkEffect);
#endif //#if defined(_DX9)
}
//---------------------------------------------------------------------------
void NiD3DXEffectParameter::DestroyRendererData()
{
    if (m_pkTexture)
    {
        m_pkTexture->Release();
        m_pkTexture = NULL;
    }
}
//---------------------------------------------------------------------------
void NiD3DXEffectParameter::ReleaseBoneArray()
{
#if defined(_DX9)
    delete[] ms_pkMatrixArray;
    ms_pkMatrixArray = NULL;
#endif //if defined(_DX9)
}
//---------------------------------------------------------------------------
bool NiD3DXEffectParameter::FillConstantValue(LPD3DXEFFECT pkEffect, 
    NiGeometry* pkGeometry, const NiSkinInstance* pkSkin, 
    const NiSkinPartition::Partition* pkPartition, 
    NiGeometryBufferData* pkBuffData, const NiPropertyState* pkState, 
    const NiDynamicEffectState* pkEffects, const NiTransform& kWorld, 
    const NiBound& kWorldBound, unsigned int uiPass)
{
    NiD3DRenderer* pkD3DRenderer = (NiD3DRenderer*)NiRenderer::GetRenderer();
    switch (m_eMapping)
    {
    case NiD3DSCM_Vertex::SCMV_DEF_PROJ:
    case NiD3DSCM_Vertex::SCMV_DEF_INVPROJ:
    case NiD3DSCM_Vertex::SCMV_DEF_PROJ_T:
    case NiD3DSCM_Vertex::SCMV_DEF_INVPROJ_T:
        {
            bool bInv = false;
            bool bTrans = false;

            if ((m_eMapping == NiD3DSCM_Vertex::SCMV_DEF_INVPROJ) ||
                (m_eMapping == NiD3DSCM_Vertex::SCMV_DEF_INVPROJ_T))
            {
                bInv = true;
            }
            if ((m_eMapping == NiD3DSCM_Vertex::SCMV_DEF_PROJ_T) ||
                (m_eMapping == NiD3DSCM_Vertex::SCMV_DEF_INVPROJ_T))
            {
                bTrans = true;
            }
            
            D3DXALIGNEDMATRIX kD3DMat = pkD3DRenderer->GetD3DProj();

            if (bInv)
                D3DXMatrixInverse(&kD3DMat, 0, &kD3DMat);

            if (bTrans)
            {
#if defined(_DX8)
                D3DXMatrixTranspose(&kD3DMat, &kD3DMat);
                pkEffect->SetMatrix(m_pkParam, &kD3DMat);
#elif defined(_DX9)
                pkEffect->SetMatrixTranspose(m_pkParam, &kD3DMat);
#endif
            }
            else
            {
                pkEffect->SetMatrix(m_pkParam, &kD3DMat);
            }
        }
        break;
    case NiD3DSCM_Vertex::SCMV_DEF_VIEW:
    case NiD3DSCM_Vertex::SCMV_DEF_INVVIEW:
    case NiD3DSCM_Vertex::SCMV_DEF_VIEW_T:
    case NiD3DSCM_Vertex::SCMV_DEF_INVVIEW_T:
        {
            bool bInv = false;
            bool bTrans = false;

            if ((m_eMapping == NiD3DSCM_Vertex::SCMV_DEF_INVVIEW) ||
                (m_eMapping == NiD3DSCM_Vertex::SCMV_DEF_INVVIEW_T))
            {
                bInv = true;
            }
            if ((m_eMapping == NiD3DSCM_Vertex::SCMV_DEF_VIEW_T) ||
                (m_eMapping == NiD3DSCM_Vertex::SCMV_DEF_INVVIEW_T))
            {
                bTrans = true;
            }
            
            D3DXALIGNEDMATRIX kD3DMat = pkD3DRenderer->GetD3DView();

            if (bInv)
                D3DXMatrixInverse(&kD3DMat, 0, &kD3DMat);

            if (bTrans)
            {
#if defined(_DX8)
                D3DXMatrixTranspose(&kD3DMat, &kD3DMat);
                pkEffect->SetMatrix(m_pkParam, &kD3DMat);
#elif defined(_DX9)
                pkEffect->SetMatrixTranspose(m_pkParam, &kD3DMat);
#endif
            }
            else
            {
                pkEffect->SetMatrix(m_pkParam, &kD3DMat);
            }
        }
        break;
    case NiD3DSCM_Vertex::SCMV_DEF_WORLD:
    case NiD3DSCM_Vertex::SCMV_DEF_INVWORLD:
    case NiD3DSCM_Vertex::SCMV_DEF_WORLD_T:
    case NiD3DSCM_Vertex::SCMV_DEF_INVWORLD_T:
        {
            bool bInv = false;
            bool bTrans = false;

            if ((m_eMapping == NiD3DSCM_Vertex::SCMV_DEF_INVWORLD) ||
                (m_eMapping == NiD3DSCM_Vertex::SCMV_DEF_INVWORLD_T))
            {
                bInv = true;
            }
            if ((m_eMapping == NiD3DSCM_Vertex::SCMV_DEF_WORLD_T) ||
                (m_eMapping == NiD3DSCM_Vertex::SCMV_DEF_INVWORLD_T))
            {
                bTrans = true;
            }
            
            D3DXALIGNEDMATRIX kD3DMat = *(pkD3DRenderer->GetD3DWorld());

            if (bInv)
                D3DXMatrixInverse(&kD3DMat, 0, &kD3DMat);

            if (bTrans)
            {
#if defined(_DX8)
                D3DXMatrixTranspose(&kD3DMat, &kD3DMat);
                pkEffect->SetMatrix(m_pkParam, &kD3DMat);
#elif defined(_DX9)
                pkEffect->SetMatrixTranspose(m_pkParam, &kD3DMat);
#endif
            }
            else
            {
                pkEffect->SetMatrix(m_pkParam, &kD3DMat);
            }
        }
        break;
    case NiD3DSCM_Vertex::SCMV_DEF_WORLDVIEW:
    case NiD3DSCM_Vertex::SCMV_DEF_INVWORLDVIEW:
    case NiD3DSCM_Vertex::SCMV_DEF_WORLDVIEW_T:
    case NiD3DSCM_Vertex::SCMV_DEF_INVWORLDVIEW_T:
        {
            bool bInv = false;
            bool bTrans = false;

            if ((m_eMapping == NiD3DSCM_Vertex::SCMV_DEF_INVWORLDVIEW) ||
                (m_eMapping == NiD3DSCM_Vertex::SCMV_DEF_INVWORLDVIEW_T))
            {
                bInv = true;
            }
            if ((m_eMapping == NiD3DSCM_Vertex::SCMV_DEF_WORLDVIEW_T) ||
                (m_eMapping == NiD3DSCM_Vertex::SCMV_DEF_INVWORLDVIEW_T))
            {
                bTrans = true;
            }
            
            D3DXALIGNEDMATRIX kD3DWorld = *(pkD3DRenderer->GetD3DWorld());
            D3DXALIGNEDMATRIX kD3DView = pkD3DRenderer->GetD3DView();
            D3DXALIGNEDMATRIX kD3DMat = kD3DWorld * kD3DView;

            if (bInv)
                D3DXMatrixInverse(&kD3DMat, 0, &kD3DMat);

            if (bTrans)
            {
#if defined(_DX8)
                D3DXMatrixTranspose(&kD3DMat, &kD3DMat);
                pkEffect->SetMatrix(m_pkParam, &kD3DMat);
#elif defined(_DX9)
                pkEffect->SetMatrixTranspose(m_pkParam, &kD3DMat);
#endif
            }
            else
            {
                pkEffect->SetMatrix(m_pkParam, &kD3DMat);
            }
        }
        break;
    case NiD3DSCM_Vertex::SCMV_DEF_VIEWPROJ:
    case NiD3DSCM_Vertex::SCMV_DEF_INVVIEWPROJ:
    case NiD3DSCM_Vertex::SCMV_DEF_VIEWPROJ_T:
    case NiD3DSCM_Vertex::SCMV_DEF_INVVIEWPROJ_T:
        {
            bool bInv = false;
            bool bTrans = false;

            if ((m_eMapping == NiD3DSCM_Vertex::SCMV_DEF_INVVIEWPROJ) ||
                (m_eMapping == NiD3DSCM_Vertex::SCMV_DEF_INVVIEWPROJ_T))
            {
                bInv = true;
            }
            if ((m_eMapping == NiD3DSCM_Vertex::SCMV_DEF_VIEWPROJ_T) ||
                (m_eMapping == NiD3DSCM_Vertex::SCMV_DEF_INVVIEWPROJ_T))
            {
                bTrans = true;
            }
            
            D3DXALIGNEDMATRIX kD3DView = pkD3DRenderer->GetD3DView();
            D3DXALIGNEDMATRIX kD3DProj = pkD3DRenderer->GetD3DProj();
            D3DXALIGNEDMATRIX kD3DMat = kD3DView * kD3DProj;

            if (bInv)
                D3DXMatrixInverse(&kD3DMat, 0, &kD3DMat);

            if (bTrans)
            {
#if defined(_DX8)
                D3DXMatrixTranspose(&kD3DMat, &kD3DMat);
                pkEffect->SetMatrix(m_pkParam, &kD3DMat);
#elif defined(_DX9)
                pkEffect->SetMatrixTranspose(m_pkParam, &kD3DMat);
#endif
            }
            else
            {
                pkEffect->SetMatrix(m_pkParam, &kD3DMat);
            }
        }
        break;
    case NiD3DSCM_Vertex::SCMV_DEF_WORLDVIEWPROJ:
    case NiD3DSCM_Vertex::SCMV_DEF_INVWORLDVIEWPROJ:
    case NiD3DSCM_Vertex::SCMV_DEF_WORLDVIEWPROJ_T:
    case NiD3DSCM_Vertex::SCMV_DEF_INVWORLDVIEWPROJ_T:
        {
            bool bInv = false;
            bool bTrans = false;

            if ((m_eMapping == NiD3DSCM_Vertex::SCMV_DEF_INVWORLDVIEWPROJ) ||
                (m_eMapping == NiD3DSCM_Vertex::SCMV_DEF_INVWORLDVIEWPROJ_T))
            {
                bInv = true;
            }
            if ((m_eMapping == NiD3DSCM_Vertex::SCMV_DEF_WORLDVIEWPROJ_T) ||
                (m_eMapping == NiD3DSCM_Vertex::SCMV_DEF_INVWORLDVIEWPROJ_T))
            {
                bTrans = true;
            }
            
            D3DXALIGNEDMATRIX kD3DWorld = *(pkD3DRenderer->GetD3DWorld());
            D3DXALIGNEDMATRIX kD3DView = pkD3DRenderer->GetD3DView();
            D3DXALIGNEDMATRIX kD3DProj = pkD3DRenderer->GetD3DProj();
            D3DXALIGNEDMATRIX kD3DWorldView = kD3DWorld * kD3DView;
            D3DXALIGNEDMATRIX kD3DMat = kD3DWorldView * kD3DProj;

            if (bInv)
                D3DXMatrixInverse(&kD3DMat, 0, &kD3DMat);

            if (bTrans)
            {
#if defined(_DX8)
                D3DXMatrixTranspose(&kD3DMat, &kD3DMat);
                pkEffect->SetMatrix(m_pkParam, &kD3DMat);
#elif defined(_DX9)
                pkEffect->SetMatrixTranspose(m_pkParam, &kD3DMat);
#endif
            }
            else
            {
                pkEffect->SetMatrix(m_pkParam, &kD3DMat);
            }
        }
        break;
        // Bone matrices
    case NiD3DSCM_Vertex::SCMV_DEF_SKINWORLDVIEW:
    case NiD3DSCM_Vertex::SCMV_DEF_INVSKINWORLDVIEW:
    case NiD3DSCM_Vertex::SCMV_DEF_SKINWORLDVIEW_T:
    case NiD3DSCM_Vertex::SCMV_DEF_INVSKINWORLDVIEW_T:
        {
            if (!pkSkin)
                break;

            D3DMATRIX* pkD3DS2WW2S = 
                (D3DMATRIX*)(pkSkin->GetSkinToWorldWorldToSkinMatrix());
            assert(pkD3DS2WW2S);

            D3DXALIGNEDMATRIX kD3DMat = *pkD3DS2WW2S;

            bool bInv = false;
            bool bTrans = false;

            if ((m_eMapping == NiD3DSCM_Vertex::SCMV_DEF_INVSKINWORLDVIEW) ||
                (m_eMapping == NiD3DSCM_Vertex::SCMV_DEF_INVSKINWORLDVIEW_T))
            {
                bInv = true;
            }
            if ((m_eMapping == NiD3DSCM_Vertex::SCMV_DEF_SKINWORLDVIEW_T) ||
                (m_eMapping == NiD3DSCM_Vertex::SCMV_DEF_INVSKINWORLDVIEW_T))
            {
                bTrans = true;
            }

            // Calculate the skin-world-view-projection matrix
            // Setup the View part of the concatenation
            D3DXALIGNEDMATRIX kD3DView = pkD3DRenderer->GetD3DView();

            D3DXMatrixMultiply(&kD3DMat, &kD3DMat, &kD3DView);

            if (bInv)
                D3DXMatrixInverse(&kD3DMat, 0, &kD3DMat);

            if (bTrans)
            {
#if defined(_DX8)
                D3DXMatrixTranspose(&kD3DMat, &kD3DMat);
                pkEffect->SetMatrix(m_pkParam, &kD3DMat);
#elif defined(_DX9)
                pkEffect->SetMatrixTranspose(m_pkParam, &kD3DMat);
#endif
            }
            else
            {
                pkEffect->SetMatrix(m_pkParam, &kD3DMat);
            }
        }
        break;
    case NiD3DSCM_Vertex::SCMV_DEF_SKINWORLDVIEWPROJ:
    case NiD3DSCM_Vertex::SCMV_DEF_INVSKINWORLDVIEWPROJ:
    case NiD3DSCM_Vertex::SCMV_DEF_SKINWORLDVIEWPROJ_T:
    case NiD3DSCM_Vertex::SCMV_DEF_INVSKINWORLDVIEWPROJ_T:
        {
            if (!pkSkin)
                break;

            D3DMATRIX* pkD3DS2WW2S = 
                (D3DMATRIX*)(pkSkin->GetSkinToWorldWorldToSkinMatrix());
            assert(pkD3DS2WW2S);

            D3DXALIGNEDMATRIX kD3DMat = *pkD3DS2WW2S;

            bool bInv = false;
            bool bTrans = false;

            if ((m_eMapping == 
                NiD3DSCM_Vertex::SCMV_DEF_INVSKINWORLDVIEWPROJ) ||
                (m_eMapping == 
                NiD3DSCM_Vertex::SCMV_DEF_INVSKINWORLDVIEWPROJ_T))
            {
                bInv = true;
            }
            if ((m_eMapping == 
                NiD3DSCM_Vertex::SCMV_DEF_SKINWORLDVIEWPROJ_T) ||
                (m_eMapping == 
                NiD3DSCM_Vertex::SCMV_DEF_INVSKINWORLDVIEWPROJ_T))
            {
                bTrans = true;
            }

            // Calculate the skin-world-view-projection matrix
            // Setup the ViewProjection part of the concatenation
            D3DXALIGNEDMATRIX kD3DView = pkD3DRenderer->GetD3DView();
            D3DXALIGNEDMATRIX kD3DProj = pkD3DRenderer->GetD3DProj();

            D3DXMatrixMultiply(&kD3DMat, &kD3DMat, &kD3DView);
            D3DXMatrixMultiply(&kD3DMat, &kD3DMat, &kD3DProj);

            if (bInv)
                D3DXMatrixInverse(&kD3DMat, 0, &kD3DMat);

            if (bTrans)
            {
#if defined(_DX8)
                D3DXMatrixTranspose(&kD3DMat, &kD3DMat);
                pkEffect->SetMatrix(m_pkParam, &kD3DMat);
#elif defined(_DX9)
                pkEffect->SetMatrixTranspose(m_pkParam, &kD3DMat);
#endif
            }
            else
            {
                pkEffect->SetMatrix(m_pkParam, &kD3DMat);
            }
        }
        break;
    case NiD3DSCM_Vertex::SCMV_DEF_BONE_MATRIX_3:
    case NiD3DSCM_Vertex::SCMV_DEF_SKINBONE_MATRIX_3:
        {
            // Set the bone matrices - we are assuming they were already
            // updated in the PreProcessPipeline or UpdatePipeline call.
            if (!pkSkin)
                break;

            assert(pkPartition);

            float* pfBoneMatrices = (float*)(pkSkin->GetBoneMatrices());
            assert(pfBoneMatrices);

            // We need to re-map the bone matrices here.
            unsigned int uiBMRegs = pkSkin->GetBoneMatrixRegisters();
            assert(uiBMRegs == 3);

#if defined(_DX9)
            unsigned short us;
            unsigned short usBoneIndex;

            if (ms_uiMatrixArraySize < m_uiArrayCount)
            {
                delete[] ms_pkMatrixArray;
                ms_pkMatrixArray = new D3DXMATRIX[m_uiArrayCount];
                ms_uiMatrixArraySize = m_uiArrayCount;
            }                

            assert (m_uiArrayCount >= pkPartition->m_usBones);
            for (us = 0; us < pkPartition->m_usBones; us++)
            {
                usBoneIndex = pkPartition->m_pusBones[us];
                float* pfTemp = &pfBoneMatrices[usBoneIndex * uiBMRegs * 4];

                ms_pkMatrixArray[us]._11 = *pfTemp++;
                ms_pkMatrixArray[us]._12 = *pfTemp++;
                ms_pkMatrixArray[us]._13 = *pfTemp++;
                ms_pkMatrixArray[us]._14 = *pfTemp++;
                ms_pkMatrixArray[us]._21 = *pfTemp++;
                ms_pkMatrixArray[us]._22 = *pfTemp++;
                ms_pkMatrixArray[us]._23 = *pfTemp++;
                ms_pkMatrixArray[us]._24 = *pfTemp++;
                ms_pkMatrixArray[us]._31 = *pfTemp++;
                ms_pkMatrixArray[us]._32 = *pfTemp++;
                ms_pkMatrixArray[us]._33 = *pfTemp++;
                ms_pkMatrixArray[us]._34 = *pfTemp++;
                ms_pkMatrixArray[us]._41 = 0.0f;
                ms_pkMatrixArray[us]._42 = 0.0f;
                ms_pkMatrixArray[us]._43 = 0.0f;
                ms_pkMatrixArray[us]._44 = 1.0f;
            }

            // Gamebryo bone matrices are naturally transposed
            pkEffect->SetMatrixTransposeArray(m_pkParam, ms_pkMatrixArray, 
                us);
#endif //#if defined(_DX9)
        }
        break;
    case NiD3DSCM_Vertex::SCMV_DEF_BONE_MATRIX_4:
    case NiD3DSCM_Vertex::SCMV_DEF_SKINBONE_MATRIX_4:
        {
            // Set the bone matrices - we are assuming they were already
            // updated in the PreProcessPipeline or UpdatePipeline call.
            // We are going to set them in one fell swoop
            if (!pkSkin)
                break;

            assert(pkPartition);

            float* pfBoneMatrices = (float*)(pkSkin->GetBoneMatrices());
            assert(pfBoneMatrices);

            // We need to re-map the bone matrices here.
            // This will be more costly than the 1 partition case!
            unsigned int uiBMRegs = pkSkin->GetBoneMatrixRegisters();
            assert(uiBMRegs == 4);

#if defined(_DX9)
            unsigned short us;
            unsigned short usBoneIndex;

            if (ms_uiMatrixArraySize < m_uiArrayCount)
            {
                delete[] ms_pkMatrixArray;
                ms_pkMatrixArray = new D3DXMATRIX[m_uiArrayCount];
                ms_uiMatrixArraySize = m_uiArrayCount;
            }                

            assert (m_uiArrayCount >= pkPartition->m_usBones);
            for (us = 0; us < pkPartition->m_usBones; us++)
            {
                usBoneIndex = pkPartition->m_pusBones[us];

                ms_pkMatrixArray[us] = 
                    D3DXMATRIX(&pfBoneMatrices[usBoneIndex * uiBMRegs * 4]);
            }

            // Gamebryo bone matrices are naturally transposed
            pkEffect->SetMatrixTransposeArray(m_pkParam, ms_pkMatrixArray, 
                us);
#endif //#if defined(_DX9)
        }
        break;
    case NiD3DSCM_Vertex::SCMV_DEF_TEXTRANSFORMBASE:
    case NiD3DSCM_Vertex::SCMV_DEF_INVTEXTRANSFORMBASE:
    case NiD3DSCM_Vertex::SCMV_DEF_TEXTRANSFORMBASE_T:
    case NiD3DSCM_Vertex::SCMV_DEF_INVTEXTRANSFORMBASE_T:
        {
            const NiMatrix3* pkMatrix = NULL;

            bool bInv = false;
            bool bTrans = false;

            const NiTexturingProperty* pkTexProp = pkState->GetTexturing();
            if (pkTexProp)
            {
                const NiTexturingProperty::Map* pkMap = 
                    pkTexProp->GetBaseMap();
                if (pkMap)
                {
                    const NiTextureTransform* pkTextureTransform = 
                        pkMap->GetTextureTransform();

                    if (pkTextureTransform)
                    {
                        pkMatrix = pkTextureTransform->GetMatrix();

                        if ((m_eMapping == 
                            NiD3DSCM_Vertex::SCMV_DEF_INVTEXTRANSFORMBASE) ||
                            (m_eMapping == 
                            NiD3DSCM_Vertex::SCMV_DEF_INVTEXTRANSFORMBASE_T))
                        {
                            bInv = true;
                        }
                        if ((m_eMapping == 
                            NiD3DSCM_Vertex::SCMV_DEF_TEXTRANSFORMBASE_T) ||
                            (m_eMapping == 
                            NiD3DSCM_Vertex::SCMV_DEF_INVTEXTRANSFORMBASE_T))
                        {
                            bTrans = true;
                        }
                    }
                }
            }

            D3DXALIGNEDMATRIX kD3DMat;
            NiD3DSCM_Vertex::SetupTextureTransformMatrix(kD3DMat, pkMatrix, 
                bInv);

            if (bTrans)
            {
#if defined(_DX8)
                D3DXMatrixTranspose(&kD3DMat, &kD3DMat);
                pkEffect->SetMatrix(m_pkParam, &kD3DMat);
#elif defined(_DX9)
                pkEffect->SetMatrixTranspose(m_pkParam, &kD3DMat);
#endif
            }
            else
            {
                pkEffect->SetMatrix(m_pkParam, &kD3DMat);
            }
        }
        break;
    case NiD3DSCM_Vertex::SCMV_DEF_TEXTRANSFORMDARK:
    case NiD3DSCM_Vertex::SCMV_DEF_INVTEXTRANSFORMDARK:
    case NiD3DSCM_Vertex::SCMV_DEF_TEXTRANSFORMDARK_T:
    case NiD3DSCM_Vertex::SCMV_DEF_INVTEXTRANSFORMDARK_T:
        {
            const NiMatrix3* pkMatrix = NULL;

            bool bInv = false;
            bool bTrans = false;

            const NiTexturingProperty* pkTexProp = pkState->GetTexturing();
            if (pkTexProp)
            {
                const NiTexturingProperty::Map* pkMap = 
                    pkTexProp->GetBumpMap();
                if (pkMap)
                {
                    const NiTextureTransform* pkTextureTransform = 
                        pkMap->GetTextureTransform();

                    if (pkTextureTransform)
                    {
                        pkMatrix = pkTextureTransform->GetMatrix();

                        if ((m_eMapping == 
                            NiD3DSCM_Vertex::SCMV_DEF_INVTEXTRANSFORMDARK) ||
                            (m_eMapping == 
                            NiD3DSCM_Vertex::SCMV_DEF_INVTEXTRANSFORMDARK_T))
                        {
                            bInv = true;
                        }
                        if ((m_eMapping == 
                            NiD3DSCM_Vertex::SCMV_DEF_TEXTRANSFORMDARK_T) ||
                            (m_eMapping == 
                            NiD3DSCM_Vertex::SCMV_DEF_INVTEXTRANSFORMDARK_T))
                        {
                            bTrans = true;
                        }
                    }
                }
            }

            D3DXALIGNEDMATRIX kD3DMat;
            NiD3DSCM_Vertex::SetupTextureTransformMatrix(kD3DMat, pkMatrix, 
                bInv);

            if (bTrans)
            {
#if defined(_DX8)
                D3DXMatrixTranspose(&kD3DMat, &kD3DMat);
                pkEffect->SetMatrix(m_pkParam, &kD3DMat);
#elif defined(_DX9)
                pkEffect->SetMatrixTranspose(m_pkParam, &kD3DMat);
#endif
            }
            else
            {
                pkEffect->SetMatrix(m_pkParam, &kD3DMat);
            }
        }
        break;
    case NiD3DSCM_Vertex::SCMV_DEF_TEXTRANSFORMDETAIL:
    case NiD3DSCM_Vertex::SCMV_DEF_INVTEXTRANSFORMDETAIL:
    case NiD3DSCM_Vertex::SCMV_DEF_TEXTRANSFORMDETAIL_T:
    case NiD3DSCM_Vertex::SCMV_DEF_INVTEXTRANSFORMDETAIL_T:
        {
            const NiMatrix3* pkMatrix = NULL;

            bool bInv = false;
            bool bTrans = false;

            const NiTexturingProperty* pkTexProp = pkState->GetTexturing();
            if (pkTexProp)
            {
                const NiTexturingProperty::Map* pkMap = 
                    pkTexProp->GetDetailMap();
                if (pkMap)
                {
                    const NiTextureTransform* pkTextureTransform = 
                        pkMap->GetTextureTransform();

                    if (pkTextureTransform)
                    {
                        pkMatrix = pkTextureTransform->GetMatrix();

                        if ((m_eMapping == 
                            NiD3DSCM_Vertex::SCMV_DEF_INVTEXTRANSFORMDETAIL) ||
                            (m_eMapping == 
                            NiD3DSCM_Vertex::SCMV_DEF_INVTEXTRANSFORMDETAIL_T))
                        {
                            bInv = true;
                        }
                        if ((m_eMapping == 
                            NiD3DSCM_Vertex::SCMV_DEF_TEXTRANSFORMDETAIL_T) ||
                            (m_eMapping == 
                            NiD3DSCM_Vertex::SCMV_DEF_INVTEXTRANSFORMDETAIL_T))
                        {
                            bTrans = true;
                        }
                    }
                }
            }

            D3DXALIGNEDMATRIX kD3DMat;
            NiD3DSCM_Vertex::SetupTextureTransformMatrix(kD3DMat, pkMatrix, 
                bInv);

            if (bTrans)
            {
#if defined(_DX8)
                D3DXMatrixTranspose(&kD3DMat, &kD3DMat);
                pkEffect->SetMatrix(m_pkParam, &kD3DMat);
#elif defined(_DX9)
                pkEffect->SetMatrixTranspose(m_pkParam, &kD3DMat);
#endif
            }
            else
            {
                pkEffect->SetMatrix(m_pkParam, &kD3DMat);
            }
        }
        break;
    case NiD3DSCM_Vertex::SCMV_DEF_TEXTRANSFORMGLOSS:
    case NiD3DSCM_Vertex::SCMV_DEF_INVTEXTRANSFORMGLOSS:
    case NiD3DSCM_Vertex::SCMV_DEF_TEXTRANSFORMGLOSS_T:
    case NiD3DSCM_Vertex::SCMV_DEF_INVTEXTRANSFORMGLOSS_T:
        {
            const NiMatrix3* pkMatrix = NULL;

            bool bInv = false;
            bool bTrans = false;

            const NiTexturingProperty* pkTexProp = pkState->GetTexturing();
            if (pkTexProp)
            {
                const NiTexturingProperty::Map* pkMap = 
                    pkTexProp->GetGlossMap();
                if (pkMap)
                {
                    const NiTextureTransform* pkTextureTransform = 
                        pkMap->GetTextureTransform();

                    if (pkTextureTransform)
                    {
                        pkMatrix = pkTextureTransform->GetMatrix();

                        if ((m_eMapping == 
                            NiD3DSCM_Vertex::SCMV_DEF_INVTEXTRANSFORMGLOSS) ||
                            (m_eMapping == 
                            NiD3DSCM_Vertex::SCMV_DEF_INVTEXTRANSFORMGLOSS_T))
                        {
                            bInv = true;
                        }
                        if ((m_eMapping == 
                            NiD3DSCM_Vertex::SCMV_DEF_TEXTRANSFORMGLOSS_T) ||
                            (m_eMapping == 
                            NiD3DSCM_Vertex::SCMV_DEF_INVTEXTRANSFORMGLOSS_T))
                        {
                            bTrans = true;
                        }
                    }
                }
            }

            D3DXALIGNEDMATRIX kD3DMat;
            NiD3DSCM_Vertex::SetupTextureTransformMatrix(kD3DMat, pkMatrix, 
                bInv);

            if (bTrans)
            {
#if defined(_DX8)
                D3DXMatrixTranspose(&kD3DMat, &kD3DMat);
                pkEffect->SetMatrix(m_pkParam, &kD3DMat);
#elif defined(_DX9)
                pkEffect->SetMatrixTranspose(m_pkParam, &kD3DMat);
#endif
            }
            else
            {
                pkEffect->SetMatrix(m_pkParam, &kD3DMat);
            }
        }
        break;
    case NiD3DSCM_Vertex::SCMV_DEF_TEXTRANSFORMGLOW:
    case NiD3DSCM_Vertex::SCMV_DEF_INVTEXTRANSFORMGLOW:
    case NiD3DSCM_Vertex::SCMV_DEF_TEXTRANSFORMGLOW_T:
    case NiD3DSCM_Vertex::SCMV_DEF_INVTEXTRANSFORMGLOW_T:
        {
            const NiMatrix3* pkMatrix = NULL;

            bool bInv = false;
            bool bTrans = false;

            const NiTexturingProperty* pkTexProp = pkState->GetTexturing();
            if (pkTexProp)
            {
                const NiTexturingProperty::Map* pkMap = 
                    pkTexProp->GetGlowMap();
                if (pkMap)
                {
                    const NiTextureTransform* pkTextureTransform = 
                        pkMap->GetTextureTransform();

                    if (pkTextureTransform)
                    {
                        pkMatrix = pkTextureTransform->GetMatrix();

                        if ((m_eMapping == 
                            NiD3DSCM_Vertex::SCMV_DEF_INVTEXTRANSFORMGLOW) ||
                            (m_eMapping == 
                            NiD3DSCM_Vertex::SCMV_DEF_INVTEXTRANSFORMGLOW_T))
                        {
                            bInv = true;
                        }
                        if ((m_eMapping == 
                            NiD3DSCM_Vertex::SCMV_DEF_TEXTRANSFORMGLOW_T) ||
                            (m_eMapping == 
                            NiD3DSCM_Vertex::SCMV_DEF_INVTEXTRANSFORMGLOW_T))
                        {
                            bTrans = true;
                        }
                    }
                }
            }

            D3DXALIGNEDMATRIX kD3DMat;
            NiD3DSCM_Vertex::SetupTextureTransformMatrix(kD3DMat, pkMatrix, 
                bInv);

            if (bTrans)
            {
#if defined(_DX8)
                D3DXMatrixTranspose(&kD3DMat, &kD3DMat);
                pkEffect->SetMatrix(m_pkParam, &kD3DMat);
#elif defined(_DX9)
                pkEffect->SetMatrixTranspose(m_pkParam, &kD3DMat);
#endif
            }
            else
            {
                pkEffect->SetMatrix(m_pkParam, &kD3DMat);
            }
        }
        break;
    case NiD3DSCM_Vertex::SCMV_DEF_TEXTRANSFORMBUMP:
    case NiD3DSCM_Vertex::SCMV_DEF_INVTEXTRANSFORMBUMP:
    case NiD3DSCM_Vertex::SCMV_DEF_TEXTRANSFORMBUMP_T:
    case NiD3DSCM_Vertex::SCMV_DEF_INVTEXTRANSFORMBUMP_T:
        {
            const NiMatrix3* pkMatrix = NULL;

            bool bInv = false;
            bool bTrans = false;

            const NiTexturingProperty* pkTexProp = pkState->GetTexturing();
            if (pkTexProp)
            {
                const NiTexturingProperty::Map* pkMap = 
                    pkTexProp->GetBumpMap();
                if (pkMap)
                {
                    const NiTextureTransform* pkTextureTransform = 
                        pkMap->GetTextureTransform();

                    if (pkTextureTransform)
                    {
                        pkMatrix = pkTextureTransform->GetMatrix();

                        if ((m_eMapping == 
                            NiD3DSCM_Vertex::SCMV_DEF_INVTEXTRANSFORMBUMP) ||
                            (m_eMapping == 
                            NiD3DSCM_Vertex::SCMV_DEF_INVTEXTRANSFORMBUMP_T))
                        {
                            bInv = true;
                        }
                        if ((m_eMapping == 
                            NiD3DSCM_Vertex::SCMV_DEF_TEXTRANSFORMBUMP_T) ||
                            (m_eMapping == 
                            NiD3DSCM_Vertex::SCMV_DEF_INVTEXTRANSFORMBUMP_T))
                        {
                            bTrans = true;
                        }
                    }
                }
            }

            D3DXALIGNEDMATRIX kD3DMat;
            NiD3DSCM_Vertex::SetupTextureTransformMatrix(kD3DMat, pkMatrix, 
                bInv);

            if (bTrans)
            {
#if defined(_DX8)
                D3DXMatrixTranspose(&kD3DMat, &kD3DMat);
                pkEffect->SetMatrix(m_pkParam, &kD3DMat);
#elif defined(_DX9)
                pkEffect->SetMatrixTranspose(m_pkParam, &kD3DMat);
#endif
            }
            else
            {
                pkEffect->SetMatrix(m_pkParam, &kD3DMat);
            }
        }
        break;
    case NiD3DSCM_Vertex::SCMV_DEF_TEXTRANSFORMDECAL:
    case NiD3DSCM_Vertex::SCMV_DEF_INVTEXTRANSFORMDECAL:
    case NiD3DSCM_Vertex::SCMV_DEF_TEXTRANSFORMDECAL_T:
    case NiD3DSCM_Vertex::SCMV_DEF_INVTEXTRANSFORMDECAL_T:
        {
            const NiMatrix3* pkMatrix = NULL;

            bool bInv = false;
            bool bTrans = false;

            const NiTexturingProperty* pkTexProp = pkState->GetTexturing();
            if (pkTexProp)
            {
                const NiTexturingProperty::Map* pkMap = 
                    pkTexProp->GetDecalMap(m_uiExtraData);
                if (pkMap)
                {
                    const NiTextureTransform* pkTextureTransform = 
                        pkMap->GetTextureTransform();

                    if (pkTextureTransform)
                    {
                        pkMatrix = pkTextureTransform->GetMatrix();

                        if ((m_eMapping == 
                            NiD3DSCM_Vertex::SCMV_DEF_INVTEXTRANSFORMDECAL) ||
                            (m_eMapping == 
                            NiD3DSCM_Vertex::SCMV_DEF_INVTEXTRANSFORMDECAL_T))
                        {
                            bInv = true;
                        }
                        if ((m_eMapping == 
                            NiD3DSCM_Vertex::SCMV_DEF_TEXTRANSFORMDECAL_T) ||
                            (m_eMapping == 
                            NiD3DSCM_Vertex::SCMV_DEF_INVTEXTRANSFORMDECAL_T))
                        {
                            bTrans = true;
                        }
                    }
                }
            }

            D3DXALIGNEDMATRIX kD3DMat;
            NiD3DSCM_Vertex::SetupTextureTransformMatrix(kD3DMat, pkMatrix, 
                bInv);

            if (bTrans)
            {
#if defined(_DX8)
                D3DXMatrixTranspose(&kD3DMat, &kD3DMat);
                pkEffect->SetMatrix(m_pkParam, &kD3DMat);
#elif defined(_DX9)
                pkEffect->SetMatrixTranspose(m_pkParam, &kD3DMat);
#endif
            }
            else
            {
                pkEffect->SetMatrix(m_pkParam, &kD3DMat);
            }
        }
        break;
    case NiD3DSCM_Vertex::SCMV_DEF_TEXTRANSFORMSHADER:
    case NiD3DSCM_Vertex::SCMV_DEF_INVTEXTRANSFORMSHADER:
    case NiD3DSCM_Vertex::SCMV_DEF_TEXTRANSFORMSHADER_T:
    case NiD3DSCM_Vertex::SCMV_DEF_INVTEXTRANSFORMSHADER_T:
        {
            const NiMatrix3* pkMatrix = NULL;

            bool bInv = false;
            bool bTrans = false;

            NiTexturingProperty* pkTexProp = pkState->GetTexturing();
            if (pkTexProp)
            {
                NiTexturingProperty::Map* pkShaderMap = 
                    pkTexProp->GetShaderMap(m_uiExtraData);
                if (pkShaderMap)
                {
                    NiTextureTransform* pkTextureTransform = 
                        pkShaderMap->GetTextureTransform();

                    if (pkTextureTransform)
                    {
                        pkMatrix = pkTextureTransform->GetMatrix();

                        if ((m_eMapping == 
                            NiD3DSCM_Vertex::SCMV_DEF_INVTEXTRANSFORMSHADER) ||
                            (m_eMapping == 
                            NiD3DSCM_Vertex::SCMV_DEF_INVTEXTRANSFORMSHADER_T))
                        {
                            bInv = true;
                        }
                        if ((m_eMapping == 
                            NiD3DSCM_Vertex::SCMV_DEF_TEXTRANSFORMSHADER_T) ||
                            (m_eMapping == 
                            NiD3DSCM_Vertex::SCMV_DEF_INVTEXTRANSFORMSHADER_T))
                        {
                            bTrans = true;
                        }
                    }
                }
            }

            D3DXALIGNEDMATRIX kD3DMat;
            NiD3DSCM_Vertex::SetupTextureTransformMatrix(kD3DMat, pkMatrix, 
                bInv);

            if (bTrans)
            {
#if defined(_DX8)
                D3DXMatrixTranspose(&kD3DMat, &kD3DMat);
                pkEffect->SetMatrix(m_pkParam, &kD3DMat);
#elif defined(_DX9)
                pkEffect->SetMatrixTranspose(m_pkParam, &kD3DMat);
#endif
            }
            else
            {
                pkEffect->SetMatrix(m_pkParam, &kD3DMat);
            }
        }
        break;
        // Lighting
    case NiD3DSCM_Vertex::SCMV_DEF_LIGHT_POS_WS:
    case NiD3DSCM_Vertex::SCMV_DEF_LIGHT_DIR_WS:
    case NiD3DSCM_Vertex::SCMV_DEF_LIGHT_POS_OS:
    case NiD3DSCM_Vertex::SCMV_DEF_LIGHT_DIR_OS:
        break;
        // Materials
    case NiD3DSCM_Vertex::SCMV_DEF_MATERIAL_DIFFUSE:
        {
            NiMaterialProperty* pkMaterial = pkState->GetMaterial();
            if (pkMaterial)
            {
                D3DXVECTOR4 kColor;

                kColor.x = pkMaterial->GetDiffuseColor().r;
                kColor.y = pkMaterial->GetDiffuseColor().g;
                kColor.z = pkMaterial->GetDiffuseColor().b;
                kColor.w = pkMaterial->GetAlpha();

                pkEffect->SetVector(m_pkParam, &kColor);
            }
        }
        break;
    case NiD3DSCM_Vertex::SCMV_DEF_MATERIAL_AMBIENT:
        {
            NiMaterialProperty* pkMaterial = pkState->GetMaterial();
            if (pkMaterial)
            {
                D3DXVECTOR4 kColor;

                kColor.x = pkMaterial->GetAmbientColor().r;
                kColor.y = pkMaterial->GetAmbientColor().g;
                kColor.z = pkMaterial->GetAmbientColor().b;
                kColor.w = pkMaterial->GetAlpha();

                pkEffect->SetVector(m_pkParam, &kColor);
            }
        }
        break;
    case NiD3DSCM_Vertex::SCMV_DEF_MATERIAL_SPECULAR:
        {
            NiMaterialProperty* pkMaterial = pkState->GetMaterial();
            if (pkMaterial)
            {
                D3DXVECTOR4 kColor;

                kColor.x = pkMaterial->GetSpecularColor().r;
                kColor.y = pkMaterial->GetSpecularColor().g;
                kColor.z = pkMaterial->GetSpecularColor().b;
                kColor.w = pkMaterial->GetAlpha();

                pkEffect->SetVector(m_pkParam, &kColor);
            }
        }
        break;
    case NiD3DSCM_Vertex::SCMV_DEF_MATERIAL_EMISSIVE:
        {
            NiMaterialProperty* pkMaterial = pkState->GetMaterial();
            if (pkMaterial)
            {
                D3DXVECTOR4 kColor;

                kColor.x = pkMaterial->GetEmittance().r;
                kColor.y = pkMaterial->GetEmittance().g;
                kColor.z = pkMaterial->GetEmittance().b;
                kColor.w = pkMaterial->GetAlpha();

                pkEffect->SetVector(m_pkParam, &kColor);
            }
        }
        break;
    case NiD3DSCM_Vertex::SCMV_DEF_MATERIAL_POWER:
        {
            NiMaterialProperty* pkMaterial = pkState->GetMaterial();
            if (pkMaterial)
            {
                float fPower = pkMaterial->GetShineness();

                pkEffect->SetFloat(m_pkParam, fPower);
            }
        }
        break;
        // Eye
    case NiD3DSCM_Vertex::SCMV_DEF_EYE_POS:
    case NiD3DSCM_Vertex::SCMV_DEF_EYE_DIR:
        break;
        // Constants
    case NiD3DSCM_Vertex::SCMV_DEF_CONSTS_TAYLOR_SIN:
        {
            D3DXVECTOR4 kConst(
                1.0f, -0.16161616f, 0.0083333f, -0.00019841f);
            pkEffect->SetVector(m_pkParam, &kConst);
        }
    case NiD3DSCM_Vertex::SCMV_DEF_CONSTS_TAYLOR_COS:
        {
            D3DXVECTOR4 kConst(
                -0.5f, -0.041666666f, -0.0013888889f, 0.000024801587f);
            pkEffect->SetVector(m_pkParam, &kConst);
        }
        break;
        // Time
    case NiD3DSCM_Vertex::SCMV_DEF_CONSTS_TIME:
    case NiD3DSCM_Vertex::SCMV_DEF_CONSTS_SINTIME:
    case NiD3DSCM_Vertex::SCMV_DEF_CONSTS_COSTIME:
    case NiD3DSCM_Vertex::SCMV_DEF_CONSTS_TANTIME:
    case NiD3DSCM_Vertex::SCMV_DEF_CONSTS_TIME_SINTIME_COSTIME_TANTIME:
        {
            // Grab the attribute from the geometry and set it
            NiFloatExtraData* pkFloatED = 
                (NiFloatExtraData*)pkGeometry->GetExtraData(
                    NiD3DShaderConstantMap::GetTimeExtraDataName());
            if (!pkFloatED)
            {
                // Flag this error
                return false;
            }

            float fTime = pkFloatED->GetValue();

            switch (m_eMapping)
            {
            case NiD3DSCM_Vertex::SCMV_DEF_CONSTS_TIME:
                pkEffect->SetFloat(m_pkParam, fTime);
                break;
            case NiD3DSCM_Vertex::SCMV_DEF_CONSTS_SINTIME:
                pkEffect->SetFloat(m_pkParam, sinf(fTime));
                break;
            case NiD3DSCM_Vertex::SCMV_DEF_CONSTS_COSTIME:
                pkEffect->SetFloat(m_pkParam, cosf(fTime));
                break;
            case NiD3DSCM_Vertex::SCMV_DEF_CONSTS_TANTIME:
                pkEffect->SetFloat(m_pkParam, tanf(fTime));
                break;
            case NiD3DSCM_Vertex::SCMV_DEF_CONSTS_TIME_SINTIME_COSTIME_TANTIME:
                {
                    D3DXVECTOR4 kTime(
                        fTime, sinf(fTime), cosf(fTime), tanf(fTime));
                    pkEffect->SetVector(m_pkParam, &kTime);
                }
                break;
            default:
                assert(!"Time set --> Invalid case!");
                return false;
            }
        }
        break;
    }
    return true;
}
//---------------------------------------------------------------------------
D3DBaseTexturePtr NiD3DXEffectParameter::GetNiTexture(
    NiTexturingProperty* pkTexProp, unsigned int uiTextureFlags)
{
    const NiTexturingProperty::Map* pkMap = NULL;

    if ((uiTextureFlags & NiD3DTextureStage::TSTF_MAP_MASK) == 0)
    {
        switch (uiTextureFlags & NiD3DTextureStage::TSTF_NDL_TYPEMASK)
        {
        case NiD3DTextureStage::TSTF_NONE:
            break;
        case NiD3DTextureStage::TSTF_NDL_BASE:
            pkMap = pkTexProp->GetBaseMap();
            break;
        case NiD3DTextureStage::TSTF_NDL_DARK:
            pkMap = pkTexProp->GetDarkMap();
            break;
        case NiD3DTextureStage::TSTF_NDL_DETAIL:
            pkMap = pkTexProp->GetDetailMap();
            break;
        case NiD3DTextureStage::TSTF_NDL_GLOSS:
            pkMap = pkTexProp->GetGlossMap();
            break;
        case NiD3DTextureStage::TSTF_NDL_GLOW:
            pkMap = pkTexProp->GetGlowMap();
            break;
        case NiD3DTextureStage::TSTF_NDL_BUMP:
            pkMap = pkTexProp->GetBumpMap();
            break;
        }
    }
    else if ((uiTextureFlags & NiD3DTextureStage::TSTF_MAP_MASK) == 
        NiD3DTextureStage::TSTF_MAP_DECAL)
    {
        unsigned int uiIndex = 
            uiTextureFlags & NiD3DTextureStage::TSTF_INDEX_MASK;
        if (uiIndex < pkTexProp->GetDecalArrayCount())
            pkMap = pkTexProp->GetDecalMap(uiIndex);
    }
    else if ((uiTextureFlags & NiD3DTextureStage::TSTF_MAP_MASK) == 
        NiD3DTextureStage::TSTF_MAP_SHADER)
    {
        unsigned int uiIndex = 
            uiTextureFlags & NiD3DTextureStage::TSTF_INDEX_MASK;
        if (uiIndex < pkTexProp->GetShaderArrayCount())
        {
            pkMap = pkTexProp->GetShaderMap(uiIndex);
            // Ignore texture map, since 
        }
    }

    if (!pkMap)
        return NULL;

    NiTexture* pkTexture = pkMap->GetTexture();
    if (!pkTexture)
        return NULL;

    // This comes from NiD3DTextureStage::ApplyTexture
    bool bS0Mipmap;
    bool bChanged; 
    NiD3DRenderer* pkD3DRenderer = (NiD3DRenderer*)NiRenderer::GetRenderer();
    D3DBaseTexturePtr pkD3DTexture = pkD3DRenderer->GetTextureManager()->
        PrepareTextureForRendering(pkTexture, bChanged, bS0Mipmap);

    return pkD3DTexture;
}
//---------------------------------------------------------------------------
