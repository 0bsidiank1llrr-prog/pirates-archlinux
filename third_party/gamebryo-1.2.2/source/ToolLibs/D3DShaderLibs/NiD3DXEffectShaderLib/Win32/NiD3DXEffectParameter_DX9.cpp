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

// Only include this file if it's a DX9 build!
#if defined(_DX9)

#include "NiD3DXEffectParameter.h"
#include "NiD3DXEffectAttributeTable.h"

#include <NiD3DShaderFactory.h>
#include <NiBooleanExtraData.h>
#include <NiColorExtraData.h>
#include <NiFloatExtraData.h>
#include <NiFloatsExtraData.h>
#include <NiIntegerExtraData.h>
#include <NiMaterialProperty.h>

//---------------------------------------------------------------------------
void NiD3DXEffectParameter::LinkHandle_DX9(LPD3DXEFFECT pkEffect)
{
    m_pkParam = pkEffect->GetParameterByName(NULL, m_pcName);
}
//---------------------------------------------------------------------------
bool NiD3DXEffectParameter::SetParameter_DX9(LPD3DXEFFECT pkEffect, 
    NiGeometry* pkGeometry, const NiSkinInstance* pkSkin, 
    const NiSkinPartition::Partition* pkPartition, 
    NiGeometryBufferData* pkBuffData, const NiPropertyState* pkState, 
    const NiDynamicEffectState* pkEffects, const NiTransform& kWorld, 
    const NiBound& kWorldBound, unsigned int uiPass)
{
    assert (pkEffect);

    // Check for Constant mapping
    if (m_eMapping != NiD3DSCM_Vertex::SCMV_DEF_INVALID)
    {
        return FillConstantValue(pkEffect, pkGeometry, pkSkin, pkPartition, 
            pkBuffData, pkState, pkEffects, kWorld, kWorldBound, uiPass);
    }

    // Check for Gamebryo texture
    if (m_uiTextureFlags != NiD3DTextureStage::TSTF_IGNORE)
    {
        NiTexturingProperty* pkTexProp = pkState->GetTexturing();
        assert (pkTexProp);
        D3DBaseTexturePtr pkD3DTexture = 
            GetNiTexture(pkTexProp, m_uiTextureFlags);
        if (pkD3DTexture)
        {
            pkEffect->SetTexture(m_pkParam, pkD3DTexture);
            return true;
        }
        else
        {
            // Texture not found
            return false;
        }
    }

    // Check for Attribute mapping
    if (m_eParameterType != NiD3DXEffectParameterDesc::PT_NONE)
    {
        // Textures first...
        if (m_eParameterType == NiD3DXEffectParameterDesc::PT_TEXTURE)
        {
            if (m_eTextureType == 
                NiD3DXEffectParameterTextureDesc::TT_3D)
            {
                if (m_pkTexture == NULL)
                    Construct3DTexture();
            }
            else if (m_eTextureType == 
                NiD3DXEffectParameterTextureDesc::TT_CUBE)
            {
                if (m_pkTexture == NULL)
                    ConstructCubeTexture();
            }
            else if (m_eTextureType == 
                NiD3DXEffectParameterTextureDesc::TT_2D)
            {
                if (m_pkTexture == NULL)
                    Construct2DTexture();
            }

            if (m_pkTexture)
            {
                pkEffect->SetTexture(m_pkParam, m_pkTexture);
                return true;
            }
            else
            {
                // Texture not found
                return false;
            }
        }
        
        // Extra Data objects next...
        if (pkGeometry == NULL)
            return false;

        // Grab the attribute from the geometry and set it
        if (m_bGlobal)
        {
            unsigned int uiDataSize = 0;
            void* pvData = NULL;
            bool bSuccess = NiD3DShaderFactory::RetrieveGlobalShaderConstant(
                m_pcName, uiDataSize, pvData);
            if (!bSuccess)
                return false;

            if (m_eParameterType == NiD3DXEffectParameterDesc::PT_FLOAT)
            {
                float fResult = *(float*)pvData;
                if (uiDataSize == sizeof(float))
                {
                    pkEffect->SetFloat(m_pkParam, fResult);
                    return true;
                }
            }
            else if (m_eParameterType == NiD3DXEffectParameterDesc::PT_VECTOR)
            {
                D3DXVECTOR4 kVector;
                float* pfResult = (float*)pvData;

                if (uiDataSize == 2 * sizeof(float))
                {
                    kVector.x = pfResult[0];
                    kVector.y = pfResult[1];
                    kVector.z = 0.0f;
                    kVector.w = 1.0f;
                }
                else if (uiDataSize == 3 * sizeof(float))
                {
                    kVector.x = pfResult[0];
                    kVector.y = pfResult[1];
                    kVector.z = pfResult[2];
                    kVector.w = 1.0f;
                }
                else
                {
                    assert(uiDataSize == 4 * sizeof(float));
                    kVector = (D3DXVECTOR4)pfResult;
                }

                pkEffect->SetVector(m_pkParam, &kVector);
                return true;
            }
            else if (m_eParameterType == NiD3DXEffectParameterDesc::PT_MATRIX)
            {
                D3DXPARAMETER_DESC kParamDesc;
                pkEffect->GetParameterDesc(m_pkParam, &kParamDesc);
                bool bTranspose = 
                    (kParamDesc.Class == D3DXPC_MATRIX_COLUMNS);

                // m_uiWidth = num columns
                // m_uiHeight = num rows
                D3DXMATRIX kMatrix;
                float* pfResult = (float*)pvData;
                if (uiDataSize == 16 * sizeof(float))
                {
                    kMatrix = (D3DXMATRIX)pfResult;
                }
                else if (m_uiWidth == 3)
                {
                    assert (uiDataSize >= 9 * sizeof(float));
                    kMatrix._11 = pfResult[0];
                    kMatrix._12 = pfResult[1];
                    kMatrix._13 = pfResult[2];
                    kMatrix._14 = 0.0f;
                    kMatrix._21 = pfResult[3];
                    kMatrix._22 = pfResult[4];
                    kMatrix._23 = pfResult[5];
                    kMatrix._24 = 0.0f;
                    kMatrix._31 = pfResult[6];
                    kMatrix._32 = pfResult[7];
                    kMatrix._33 = pfResult[8];
                    kMatrix._34 = 0.0f;
                    if (m_uiHeight == 3)
                    {
                        kMatrix._41 = 0.0f;
                        kMatrix._42 = 0.0f;
                        kMatrix._43 = 0.0f;
                        kMatrix._44 = 1.0f;
                    }
                    else
                    {
                        assert (uiDataSize >= 12 * sizeof(float));
                        kMatrix._41 = pfResult[9];
                        kMatrix._42 = pfResult[10];
                        kMatrix._43 = pfResult[11];
                        kMatrix._44 = 1.0f;
                    }
                }
                else
                {
                    assert (uiDataSize >= 12 * sizeof(float));
                    kMatrix._11 = pfResult[0];
                    kMatrix._12 = pfResult[1];
                    kMatrix._13 = pfResult[2];
                    kMatrix._14 = pfResult[3];
                    kMatrix._21 = pfResult[4];
                    kMatrix._22 = pfResult[5];
                    kMatrix._23 = pfResult[6];
                    kMatrix._24 = pfResult[7];
                    kMatrix._31 = pfResult[8];
                    kMatrix._32 = pfResult[9];
                    kMatrix._33 = pfResult[10];
                    kMatrix._34 = pfResult[11];
                    kMatrix._41 = 0.0f;
                    kMatrix._42 = 0.0f;
                    kMatrix._43 = 0.0f;
                    kMatrix._44 = 1.0f;
                }
                if (bTranspose)
                    pkEffect->SetMatrixTranspose(m_pkParam, &kMatrix);
                else
                    pkEffect->SetMatrix(m_pkParam, &kMatrix);
                return true;
            }
            else if (m_eParameterType == NiD3DXEffectParameterDesc::PT_UINT)
            {
                if (uiDataSize == sizeof(int))
                {
                    int iResult = *(int*)pvData;
                    pkEffect->SetInt(m_pkParam, (unsigned int)iResult);
                    return true;
                }
            }
            else if (m_eParameterType == NiD3DXEffectParameterDesc::PT_BOOL)
            {
                if (uiDataSize == sizeof(bool))
                {
                    bool bResult = *(bool*)pvData;
                    pkEffect->SetBool(m_pkParam, bResult);
                    return true;
                }
            }
            else
            {
                // These are currently the only types we consider
                assert(false);
            }
        }
        else
        {
            NiExtraData* pkExtra = pkGeometry->GetExtraData(m_pcName);
            if (!pkExtra)
                return false;

            if (m_eParameterType == NiD3DXEffectParameterDesc::PT_FLOAT)
            {
                NiFloatExtraData* pkFloatED = (NiFloatExtraData*)pkExtra;
            
                float fResult = pkFloatED->GetValue();
                pkEffect->SetFloat(m_pkParam, fResult);
                return true;
            }
            else if (m_eParameterType == NiD3DXEffectParameterDesc::PT_VECTOR)
            {
                D3DXVECTOR4 kVector;
                if (NiIsKindOf(NiFloatsExtraData, pkExtra))
                {
                    NiFloatsExtraData* pkFloatsED = (NiFloatsExtraData*)pkExtra;
                
                    float* pfResult = NULL;
                    unsigned int uiNumValues = 0;
                    pkFloatsED->GetArray(uiNumValues, pfResult);
                    if (uiNumValues == 2)
                    {
                        kVector.x = pfResult[0];
                        kVector.y = pfResult[1];
                        kVector.z = 0.0f;
                        kVector.w = 1.0f;
                    }
                    else if (uiNumValues == 3)
                    {
                        kVector.x = pfResult[0];
                        kVector.y = pfResult[1];
                        kVector.z = pfResult[2];
                        kVector.w = 1.0f;
                    }
                    else
                    {
                        assert(uiNumValues == 4);
                        kVector = (D3DXVECTOR4)pfResult;
                    }
                }
                else if (NiIsKindOf(NiColorExtraData, pkExtra))
                {
                    NiColorExtraData* pkColorED = (NiColorExtraData*)pkExtra;
                
                    kVector.x = pkColorED->GetRed();
                    kVector.y = pkColorED->GetGreen();
                    kVector.z = pkColorED->GetBlue();
                    assert(m_uiParameterCount == 3 || m_uiParameterCount == 4);
                    if (m_uiParameterCount == 3)
                        kVector.w = 1.0f;
                    else
                        kVector.w = pkColorED->GetAlpha();
                }
                pkEffect->SetVector(m_pkParam, &kVector);
                return true;
            }
            else if (m_eParameterType == NiD3DXEffectParameterDesc::PT_MATRIX)
            {
                NiFloatsExtraData* pkFloatsED = (NiFloatsExtraData*)pkExtra;
            
                float* pfResult = NULL;
                unsigned int uiNumValues = 0;
                pkFloatsED->GetArray(uiNumValues, pfResult);

                D3DXPARAMETER_DESC kParamDesc;
                pkEffect->GetParameterDesc(m_pkParam, &kParamDesc);
                bool bTranspose = 
                    (kParamDesc.Class == D3DXPC_MATRIX_COLUMNS);

                // m_uiWidth = num columns
                // m_uiHeight = num rows
                D3DXMATRIX kMatrix;
                if (uiNumValues == 16)
                {
                    kMatrix = (D3DXMATRIX)pfResult;
                }
                else if (m_uiWidth == 3)
                {
                    kMatrix._11 = pfResult[0];
                    kMatrix._12 = pfResult[1];
                    kMatrix._13 = pfResult[2];
                    kMatrix._14 = 0.0f;
                    kMatrix._21 = pfResult[3];
                    kMatrix._22 = pfResult[4];
                    kMatrix._23 = pfResult[5];
                    kMatrix._24 = 0.0f;
                    kMatrix._31 = pfResult[6];
                    kMatrix._32 = pfResult[7];
                    kMatrix._33 = pfResult[8];
                    kMatrix._34 = 0.0f;
                    if (m_uiHeight == 3)
                    {
                        kMatrix._41 = 0.0f;
                        kMatrix._42 = 0.0f;
                        kMatrix._43 = 0.0f;
                        kMatrix._44 = 1.0f;
                    }
                    else
                    {
                        kMatrix._41 = pfResult[9];
                        kMatrix._42 = pfResult[10];
                        kMatrix._43 = pfResult[11];
                        kMatrix._44 = 1.0f;
                    }
                }
                else
                {
                    kMatrix._11 = pfResult[0];
                    kMatrix._12 = pfResult[1];
                    kMatrix._13 = pfResult[2];
                    kMatrix._14 = pfResult[3];
                    kMatrix._21 = pfResult[4];
                    kMatrix._22 = pfResult[5];
                    kMatrix._23 = pfResult[6];
                    kMatrix._24 = pfResult[7];
                    kMatrix._31 = pfResult[8];
                    kMatrix._32 = pfResult[9];
                    kMatrix._33 = pfResult[10];
                    kMatrix._34 = pfResult[11];
                    kMatrix._41 = 0.0f;
                    kMatrix._42 = 0.0f;
                    kMatrix._43 = 0.0f;
                    kMatrix._44 = 1.0f;
                }
                if (bTranspose)
                    pkEffect->SetMatrixTranspose(m_pkParam, &kMatrix);
                else
                    pkEffect->SetMatrix(m_pkParam, &kMatrix);
                return true;
            }
            else if (m_eParameterType == NiD3DXEffectParameterDesc::PT_UINT)
            {
                // Currently only support setting 1 int.
                NiIntegerExtraData* pkIntED = (NiIntegerExtraData*)pkExtra;
            
                int iResult = pkIntED->GetValue();
                pkEffect->SetInt(m_pkParam, (unsigned int)iResult);
                return true;
            }
            else if (m_eParameterType == NiD3DXEffectParameterDesc::PT_BOOL)
            {
                // Currently only support setting 1 bool.
                NiBooleanExtraData* pkBoolED = (NiBooleanExtraData*)pkExtra;
            
                bool bResult = pkBoolED->GetValue();
                pkEffect->SetBool(m_pkParam, bResult);
                return true;
            }
            else
            {
                // These are currently the only types we consider
                assert(false);
            }
        }
    }

    return false;
}
//---------------------------------------------------------------------------
void NiD3DXEffectParameter::Construct2DTexture()
{
    assert (m_eTextureType == NiD3DXEffectParameterTextureDesc::TT_2D);

    NiD3DRenderer* pkD3DRenderer = (NiD3DRenderer*)NiRenderer::GetRenderer();
    assert(pkD3DRenderer);
    D3DDevicePtr pkD3DDevice = pkD3DRenderer->GetD3DDevice();
    assert (pkD3DDevice);

    HRESULT hr;
    LPDIRECT3DTEXTURE9 pk2DTex = NULL;
    if (m_pcTextureTarget != NULL)
    {
        // Currently do not procedurally generate texture
        return;
    }
    else if (m_pcTextureSource != NULL)
    {
        hr = D3DXCreateTextureFromFileEx(pkD3DDevice, m_pcTextureSource, 
            m_uiWidth, m_uiHeight, D3DX_DEFAULT, 0, D3DFMT_UNKNOWN, 
            D3DPOOL_MANAGED, D3DX_DEFAULT, D3DX_DEFAULT, 0, NULL, NULL, 
            &pk2DTex);
    }
    else
    {
        assert (false);
    }

    if (SUCCEEDED(hr))
        m_pkTexture = pk2DTex;
}
//---------------------------------------------------------------------------
void NiD3DXEffectParameter::Construct3DTexture()
{
    assert (m_eTextureType == NiD3DXEffectParameterTextureDesc::TT_3D);

    NiD3DRenderer* pkD3DRenderer = (NiD3DRenderer*)NiRenderer::GetRenderer();
    assert(pkD3DRenderer);
    D3DDevicePtr pkD3DDevice = pkD3DRenderer->GetD3DDevice();
    assert (pkD3DDevice);

    HRESULT hr;
    LPDIRECT3DVOLUMETEXTURE9 pk3DTex = NULL;
    if (m_pcTextureTarget != NULL)
    {
        // Currently do not procedurally generate texture
        return;
    }
    else if (m_pcTextureSource != NULL)
    {
        // Load texture file
        hr = D3DXCreateVolumeTextureFromFileEx(pkD3DDevice, m_pcTextureSource, 
            m_uiWidth, m_uiHeight, m_uiDepth, 1, 0, D3DFMT_UNKNOWN, 
            D3DPOOL_MANAGED, D3DX_DEFAULT, D3DX_DEFAULT, 0, NULL, NULL, 
            &pk3DTex);
    }
    else
    {
        assert (false);
    }

    if (SUCCEEDED(hr))
        m_pkTexture = pk3DTex;
}
//---------------------------------------------------------------------------
void NiD3DXEffectParameter::ConstructCubeTexture()
{
    assert (m_eTextureType == NiD3DXEffectParameterTextureDesc::TT_CUBE);

    NiD3DRenderer* pkD3DRenderer = (NiD3DRenderer*)NiRenderer::GetRenderer();
    assert(pkD3DRenderer);
    D3DDevicePtr pkD3DDevice = pkD3DRenderer->GetD3DDevice();
    assert (pkD3DDevice);

    HRESULT hr;
    LPDIRECT3DCUBETEXTURE9 pkCubeTex = NULL;
    if (m_pcTextureTarget != NULL)
    {
        // Currently do not procedurally generate texture
        return;
    }
    else if (m_pcTextureSource != NULL)
    {
        // Load texture file
        hr = D3DXCreateCubeTextureFromFileEx(pkD3DDevice, m_pcTextureSource, 
            m_uiWidth, D3DX_DEFAULT, 0, D3DFMT_UNKNOWN, D3DPOOL_MANAGED, 
            D3DX_DEFAULT, D3DX_DEFAULT, 0, NULL, NULL, &pkCubeTex);
    }
    else
    {
        assert (false);
    }

    if (SUCCEEDED(hr))
        m_pkTexture = pkCubeTex;
}
//---------------------------------------------------------------------------
#endif //#if defined(_DX9)

