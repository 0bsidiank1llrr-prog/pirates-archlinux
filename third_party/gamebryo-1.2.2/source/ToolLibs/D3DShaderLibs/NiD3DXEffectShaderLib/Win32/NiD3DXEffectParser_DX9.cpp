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

#include <D3D9.h>
#include <D3DX9.h>
#include <NiRTLib.h>

#include "NiD3DXEffectParser.h"
#include "NiD3DXEffectParameterDesc.h"
#include "NiD3DXEffectTechniqueDesc.h"

//---------------------------------------------------------------------------
bool NiD3DXEffectParser::GetParametersAndTechniques(void* pkEffect, 
    unsigned int& uiNumParameters, unsigned int& uiNumTechniques)
{
    LPD3DXBASEEFFECT pkD3DXEffect = (LPD3DXBASEEFFECT)pkEffect;

    D3DXEFFECT_DESC kEffectDesc;
    HRESULT hr = pkD3DXEffect->GetDesc(&kEffectDesc);
    if (FAILED(hr))
        return false;

    uiNumParameters = kEffectDesc.Parameters;
    uiNumTechniques = kEffectDesc.Techniques;
    return true;
}
//---------------------------------------------------------------------------
NiD3DXEffectParameterDesc* NiD3DXEffectParser::GetParameter(void* pkEffect, 
    unsigned int uiIndex)
{
    LPD3DXBASEEFFECT pkD3DXEffect = (LPD3DXBASEEFFECT)pkEffect;

    D3DXHANDLE hParam = pkD3DXEffect->GetParameter(NULL, uiIndex);
    
    NiD3DXEffectParameterDesc* pkParamDesc = 
        NiD3DXEffectParser::GetParameterDesc(pkD3DXEffect, 
        (void*)hParam);

    return pkParamDesc;
}
//---------------------------------------------------------------------------
NiD3DXEffectTechniqueDesc* NiD3DXEffectParser::GetTechnique(void* pkEffect, 
    unsigned int uiIndex)
{
    LPD3DXBASEEFFECT pkD3DXEffect = (LPD3DXBASEEFFECT)pkEffect;

    D3DXHANDLE hTech = pkD3DXEffect->GetTechnique(uiIndex);

    NiD3DXEffectTechniqueDesc* pkTechDesc = 
        NiD3DXEffectParser::GetTechniqueDesc(pkD3DXEffect, 
        (void*)hTech);

    return pkTechDesc;
}
//---------------------------------------------------------------------------
NiD3DXEffectParameterDesc* NiD3DXEffectParser::GetParameterDesc(
    void* pvD3DXEffect, void* pvParamHandle)
{
    LPD3DXBASEEFFECT pkEffect = (LPD3DXBASEEFFECT)pvD3DXEffect;
    D3DXHANDLE hParam = (D3DXHANDLE)pvParamHandle;

    D3DXPARAMETER_DESC kParamDesc;
    pkEffect->GetParameterDesc(hParam, &kParamDesc);

    const char* pcSemantic = kParamDesc.Semantic;
    D3DXPARAMETER_CLASS eClass = kParamDesc.Class;
    D3DXPARAMETER_TYPE eType = kParamDesc.Type;

    // First check for numerical parameters
    if (eType == D3DXPT_BOOL ||
        eType == D3DXPT_INT ||
        eType == D3DXPT_FLOAT)
    {
        // Check for "StandardsGlobal" parameter
        if (pcSemantic && stricmp(pcSemantic, "StandardsGlobal") == 0)
        {
            // Currently unable to do anything about it, really
            return NULL;
        }

        // Map semantic to either a predefined constant map value
        // or to an NiShader attribute

        NiD3DXEffectParameterDesc* pkDesc = NULL;

        // No semantic -> attribute
        bool bAttribute = true;
        bool bGlobal = false;

        if (pcSemantic != NULL)
        {
            bAttribute = (strcmp(pcSemantic, "ATTRIBUTE") == 0);
            bGlobal = (strcmp(pcSemantic, "GLOBAL") == 0);
        }

        if (!bAttribute && !bGlobal)
        {
            pkDesc = QueryPredefined(pcSemantic, 
                (eClass == D3DXPC_MATRIX_COLUMNS), kParamDesc.Elements);
            if (pkDesc)
            {
                ParsePredefinedAnnotations(pkEffect, &kParamDesc, (void*)hParam, 
                    (NiD3DXEffectParameterPredefinedDesc*)pkDesc);
            }
        }

        // Unknown semantic -> attribute
        if (!bGlobal)
            bAttribute = true;

        if (!pkDesc)
        {
            // Semantic must map to an attribute
            if ((eClass == D3DXPC_VECTOR && kParamDesc.Columns == 1) ||
                ((eClass == D3DXPC_MATRIX_ROWS || 
                eClass == D3DXPC_MATRIX_COLUMNS) && kParamDesc.Elements == 1))
            {
                eClass = D3DXPC_SCALAR;
            }

            if (eClass == D3DXPC_MATRIX_ROWS || 
                eClass == D3DXPC_MATRIX_COLUMNS)
            {
                // Can currently only handle float matrices
                if (eType != D3DXPT_FLOAT)
                    return false;

                NiD3DXEffectParameterMatrixDesc* pkMatrixDesc = 
                    NiD3DXEffectParameterDesc::GetMatrixDesc();

                pkMatrixDesc->m_uiNumRows = kParamDesc.Rows;
                pkMatrixDesc->m_uiNumCols = kParamDesc.Columns;

                assert ((kParamDesc.Rows == 3 || kParamDesc.Rows == 4) && 
                    (kParamDesc.Columns == 3 || kParamDesc.Columns == 4));

                // Search for annotations
                ParseMatrixAnnotations(pkEffect, &kParamDesc, (void*)hParam, 
                    pkMatrixDesc);

                // Check for initial value
                D3DXMATRIX* pkMatrix = 
                    (D3DXMATRIX*)(pkMatrixDesc->m_afInitValue);
                HRESULT hr;
                if (eClass == D3DXPC_MATRIX_COLUMNS)
                    hr = pkEffect->GetMatrix(hParam, pkMatrix);
                else
                    hr = pkEffect->GetMatrixTranspose(hParam, pkMatrix);
                if (FAILED(hr))
                {
                    D3DXMatrixIdentity(pkMatrix);
                }

                pkDesc = pkMatrixDesc;
            }
            else if (eClass == D3DXPC_VECTOR)
            {
                // Can currently only handle float vectors/colors
                if (eType != D3DXPT_FLOAT)
                    return false;

                NiD3DXEffectParameterVectorDesc* pkVectorDesc = 
                    NiD3DXEffectParameterDesc::GetVectorDesc();

                pkVectorDesc->m_uiNumElements = kParamDesc.Columns;

                // Search for annotations

                ParseVectorAnnotations(pkEffect, &kParamDesc, (void*)hParam, 
                    pkVectorDesc);

                // Check for initial value
                HRESULT hr = pkEffect->GetVector(hParam, 
                    ((D3DXVECTOR4*)(pkVectorDesc->m_afInitValue)));
                if (FAILED(hr))
                {
                    pkVectorDesc->m_afInitValue[0] = 0.0f;
                    pkVectorDesc->m_afInitValue[1] = 0.0f;
                    pkVectorDesc->m_afInitValue[2] = 0.0f;
                    pkVectorDesc->m_afInitValue[3] = 0.0f;
                }

                pkDesc = pkVectorDesc;
            }
            else if (eClass == D3DXPC_SCALAR)
            {
                // Can currently only handle float, bool, or int scalars
                if (eType == D3DXPT_FLOAT)
                {
                    NiD3DXEffectParameterFloatDesc* pkFloatDesc = 
                        NiD3DXEffectParameterDesc::GetFloatDesc();

                    // Search for annotations
                    ParseFloatAnnotations(pkEffect, &kParamDesc, 
                        (void*)hParam, pkFloatDesc);

                    // Check for initial value
                    float fFloat;
                    HRESULT hr = pkEffect->GetFloat(hParam, &fFloat);
                    if (SUCCEEDED(hr))
                        pkFloatDesc->m_fInitValue = fFloat;
                    else
                        pkFloatDesc->m_fInitValue = 0.0f;

                    pkDesc = pkFloatDesc;
                }
                else if (eType == D3DXPT_BOOL)
                {
                    NiD3DXEffectParameterBooleanDesc* pkBooleanDesc = 
                        NiD3DXEffectParameterDesc::GetBooleanDesc();

                    // Search for annotations
                    ParseBooleanAnnotations(pkEffect, &kParamDesc, 
                        (void*)hParam, pkBooleanDesc);

                    // Check for initial value
                    BOOL bBool;
                    HRESULT hr = pkEffect->GetBool(hParam, &bBool);
                    if (SUCCEEDED(hr))
                        pkBooleanDesc->m_bInitValue = (bBool != FALSE);
                    else
                        pkBooleanDesc->m_bInitValue = false;

                    pkDesc = pkBooleanDesc;
                }
                else if (eType == D3DXPT_INT)
                {
                    NiD3DXEffectParameterIntegerDesc* pkIntegerDesc = 
                        NiD3DXEffectParameterDesc::GetIntegerDesc();

                    // Search for annotations
                    ParseIntegerAnnotations(pkEffect, &kParamDesc, 
                        (void*)hParam, pkIntegerDesc);

                    // Check for initial value
                    int iInt;
                    HRESULT hr = pkEffect->GetInt(hParam, &iInt);
                    if (SUCCEEDED(hr))
                        pkIntegerDesc->m_uiInitValue = (unsigned int)iInt;
                    else
                        pkIntegerDesc->m_uiInitValue = 0;

                    pkDesc = pkIntegerDesc;
                }
            }
            if (pkDesc)
                pkDesc->m_bGlobal = bGlobal;
        }

        if (pkDesc)
        {
            if (pkDesc->m_pcName == NULL ||
                pkDesc->m_pcName[0] == '\0')
            {
                pkDesc->m_pcName = kParamDesc.Name;
            }
            return pkDesc;
        }
        return NULL;
    }

    // Not a numeric parameter - continue on to check for texture
    if (eType == D3DXPT_TEXTURE ||
        eType == D3DXPT_TEXTURE2D ||
        eType == D3DXPT_TEXTURE3D ||
        eType == D3DXPT_TEXTURECUBE)
    {
        NiD3DXEffectParameterTextureDesc* pkDesc = 
            NiD3DXEffectParameterDesc::GetTextureDesc();

        pkDesc->m_pcName = kParamDesc.Name;

        // Search for annotations
        ParseTextureAnnotations(pkEffect, &kParamDesc, (void*)hParam, 
            pkDesc);

        // Check for initial value
        LPDIRECT3DBASETEXTURE9 pkTexture;
        HRESULT hr = pkEffect->GetTexture(hParam, &pkTexture);
        if (FAILED(hr))
            pkTexture = NULL;
        pkDesc->m_pvInitValue = pkTexture;
        return pkDesc;
    }

    // No luck
    return NULL;
}
//---------------------------------------------------------------------------
NiD3DXEffectTechniqueDesc* NiD3DXEffectParser::GetTechniqueDesc(
    void* pvD3DXEffect, void* pvTechHandle)
{
    LPD3DXBASEEFFECT pkEffect = (LPD3DXBASEEFFECT)pvD3DXEffect;
    D3DXHANDLE hTech = (D3DXHANDLE)pvTechHandle;

    D3DXTECHNIQUE_DESC kTechniqueDesc;
    pkEffect->GetTechniqueDesc(hTech, &kTechniqueDesc);

    NiD3DXEffectTechniqueDesc* pkDesc = NiD3DXEffectTechniqueDesc::GetDesc();

    pkDesc->m_pcName = kTechniqueDesc.Name;

    if (kTechniqueDesc.Annotations)
    {
        ParseTechniqueAnnotations(pkEffect, &kTechniqueDesc, (void*)hTech, 
            pkDesc);
    }

    // Get pixel/vertex shader annotations
    for (unsigned int uiPass = 0; uiPass < kTechniqueDesc.Passes; uiPass++)
    {
        D3DXHANDLE hPass = pkEffect->GetPass(hTech, uiPass);
        D3DXPASS_DESC kPassDesc;
        pkEffect->GetPassDesc(hPass, &kPassDesc);

        unsigned int uiVSVersion = 0;
        unsigned int uiPSVersion = 0;

        if (kPassDesc.pVertexShaderFunction != NULL)
        {
            uiVSVersion = D3DXGetShaderVersion(
                kPassDesc.pVertexShaderFunction);
        }

        if (kPassDesc.pPixelShaderFunction != NULL)
        {
            uiPSVersion = D3DXGetShaderVersion(
                kPassDesc.pPixelShaderFunction);
        }

        if (pkDesc->m_uiVSVersion < uiVSVersion)
            pkDesc->m_uiVSVersion = uiVSVersion;
        if (pkDesc->m_uiPSVersion < uiPSVersion)
            pkDesc->m_uiPSVersion = uiPSVersion;
    }

    return pkDesc;
}
//---------------------------------------------------------------------------
bool NiD3DXEffectParser::IsParameterUsed(void* pvD3DXEffect, 
    const char* pcParamName, const char* pcTechName)
{
    LPD3DXBASEEFFECT pkBaseEffect = (LPD3DXBASEEFFECT)pvD3DXEffect;
    LPD3DXEFFECT pkEffect;

    if (SUCCEEDED(pkBaseEffect->QueryInterface(IID_ID3DXEffect, 
        (LPVOID*)&pkEffect)))
    {
        assert (pkEffect);
        D3DXHANDLE hParam = pkEffect->GetParameterByName(NULL, pcParamName);
        D3DXHANDLE hTech = pkEffect->GetTechniqueByName(pcTechName);

        bool bReturn = (pkEffect->IsParameterUsed(hParam, hTech) != FALSE);
        pkEffect->Release();
        return bReturn;
    }

    // Assume parameter always used if no device exists
    return true;
}
//---------------------------------------------------------------------------
void NiD3DXEffectParser::ParseMatrixAnnotations(void* pvD3DXEffect, 
    void* pvParamDesc, void* pvParamHandle, 
    NiD3DXEffectParameterMatrixDesc* pkDesc)
{
    LPD3DXEFFECT pkEffect = (LPD3DXEFFECT)pvD3DXEffect;
    D3DXPARAMETER_DESC* pkParamDesc = (D3DXPARAMETER_DESC*)pvParamDesc;
    D3DXHANDLE hParam = (D3DXHANDLE)pvParamHandle;

    // Query annotations
    for (unsigned int i = 0; i < pkParamDesc->Annotations; i++)
    {
        D3DXHANDLE hAnnot = pkEffect->GetAnnotation(hParam, i);
        D3DXPARAMETER_DESC kAnnotDesc;
        pkEffect->GetParameterDesc(hAnnot, &kAnnotDesc);
        BOOL bBool;
        /*if (stricmp(kAnnotDesc.Name, "uiname") == 0)
        {
            pkEffect->GetString(hAnnot, &(pkDesc->m_pcName));
        }
        else */if (stricmp(kAnnotDesc.Name, "desc") == 0 ||
            stricmp(kAnnotDesc.Name, "description") == 0 ||
            stricmp(kAnnotDesc.Name, "uihelp") == 0)
        {
            pkEffect->GetString(hAnnot, &(pkDesc->m_pcDesc));
        }
        else if (stricmp(kAnnotDesc.Name, "hidden") == 0)
        {
            pkEffect->GetBool(hAnnot, &bBool);
            pkDesc->m_bHidden = (bBool != FALSE);
        }
        else if (stricmp(kAnnotDesc.Name, "uiwidget"))
        {
            const char* pcValue = NULL;
            pkEffect->GetString(hAnnot, &pcValue);
            if (pcValue && stricmp(pcValue, "none") == 0)
            {
                pkDesc->m_bHidden = true;
            }
        }
    }
}
//---------------------------------------------------------------------------
void NiD3DXEffectParser::ParseVectorAnnotations(void* pvD3DXEffect, 
    void* pvParamDesc, void* pvParamHandle, 
    NiD3DXEffectParameterVectorDesc* pkDesc)
{
    LPD3DXEFFECT pkEffect = (LPD3DXEFFECT)pvD3DXEffect;
    D3DXPARAMETER_DESC* pkParamDesc = (D3DXPARAMETER_DESC*)pvParamDesc;
    D3DXHANDLE hParam = (D3DXHANDLE)pvParamHandle;

    // Query annotations
    for (unsigned int i = 0; i < pkParamDesc->Annotations; i++)
    {
        D3DXHANDLE hAnnot = pkEffect->GetAnnotation(hParam, i);
        D3DXPARAMETER_DESC kAnnotDesc;
        pkEffect->GetParameterDesc(hAnnot, &kAnnotDesc);
        BOOL bBool;
        /*if (stricmp(kAnnotDesc.Name, "uiname") == 0)
        {
            pkEffect->GetString(hAnnot, &(pkDesc->m_pcName));
        }
        else */if (stricmp(kAnnotDesc.Name, "desc") == 0 ||
            stricmp(kAnnotDesc.Name, "description") == 0 ||
            stricmp(kAnnotDesc.Name, "uihelp") == 0)
        {
            pkEffect->GetString(hAnnot, &(pkDesc->m_pcDesc));
        }
        else if (stricmp(kAnnotDesc.Name, "hidden") == 0)
        {
            pkEffect->GetBool(hAnnot, &bBool);
            pkDesc->m_bHidden = (bBool != FALSE);
        }
        else if (stricmp(kAnnotDesc.Name, "uiwidget") == 0)
        {
            const char* pcValue = NULL;
            pkEffect->GetString(hAnnot, &pcValue);
            if (pcValue && 
                (stricmp(pcValue, "color") == 0 ||
                stricmp(pcValue, "colorswatch") == 0))
            {
                pkDesc->m_bColor = true;
            }
            else if (pcValue && stricmp(pcValue, "none") == 0)
            {
                pkDesc->m_bHidden = true;
            }
        }
        else if (stricmp(kAnnotDesc.Name, "color") == 0)
        {
            pkEffect->GetBool(hAnnot, &bBool);
            pkDesc->m_bColor = (bBool != FALSE);
        }
        else if (stricmp(kAnnotDesc.Name, "uitype") == 0)
        {
            const char* pcValue = NULL;
            pkEffect->GetString(hAnnot, &pcValue);
            if (pcValue && 
                (stricmp(pcValue, "color") == 0 ||
                stricmp(pcValue, "colorswatch") == 0))
            {
                pkDesc->m_bColor = true;
            }

        }
        else if (stricmp(kAnnotDesc.Name, "min") == 0 ||
            stricmp(kAnnotDesc.Name, "uimin") == 0)
        {
            pkEffect->GetVector(hAnnot, &((D3DXVECTOR4)pkDesc->m_afMinValue));
        }
        else if (stricmp(kAnnotDesc.Name, "max") == 0 ||
            stricmp(kAnnotDesc.Name, "uimax") == 0)
        {
            pkEffect->GetVector(hAnnot, &((D3DXVECTOR4)pkDesc->m_afMaxValue));
        }
    }
}
//---------------------------------------------------------------------------
void NiD3DXEffectParser::ParseFloatAnnotations(void* pvD3DXEffect, 
    void* pvParamDesc, void* pvParamHandle, 
    NiD3DXEffectParameterFloatDesc* pkDesc)
{
    LPD3DXEFFECT pkEffect = (LPD3DXEFFECT)pvD3DXEffect;
    D3DXPARAMETER_DESC* pkParamDesc = (D3DXPARAMETER_DESC*)pvParamDesc;
    D3DXHANDLE hParam = (D3DXHANDLE)pvParamHandle;

    // Query annotations
    for (unsigned int i = 0; i < pkParamDesc->Annotations; i++)
    {
        D3DXHANDLE hAnnot = pkEffect->GetAnnotation(hParam, i);
        D3DXPARAMETER_DESC kAnnotDesc;
        pkEffect->GetParameterDesc(hAnnot, &kAnnotDesc);
        BOOL bBool;
        /*if (stricmp(kAnnotDesc.Name, "uiname") == 0)
        {
            pkEffect->GetString(hAnnot, &(pkDesc->m_pcName));
        }
        else */if (stricmp(kAnnotDesc.Name, "desc") == 0 ||
            stricmp(kAnnotDesc.Name, "description") == 0 ||
            stricmp(kAnnotDesc.Name, "uihelp") == 0)
        {
            pkEffect->GetString(hAnnot, &pkDesc->m_pcDesc);
        }
        else if (stricmp(kAnnotDesc.Name, "hidden") == 0)
        {
            pkEffect->GetBool(hAnnot, &bBool);
            pkDesc->m_bHidden = (bBool != FALSE);
        }
        else if (stricmp(kAnnotDesc.Name, "uiwidget") == 0)
        {
            const char* pcValue = NULL;
            pkEffect->GetString(hAnnot, &pcValue);
            if (pcValue && stricmp(pcValue, "none") == 0)
            {
                pkDesc->m_bHidden = true;
            }
        }
        else if (stricmp(kAnnotDesc.Name, "min") == 0 ||
            stricmp(kAnnotDesc.Name, "uimin") == 0)
        {
            pkEffect->GetFloat(hAnnot, &pkDesc->m_fMinValue);
        }
        else if (stricmp(kAnnotDesc.Name, "max") == 0 ||
            stricmp(kAnnotDesc.Name, "uimax") == 0)
        {
            pkEffect->GetFloat(hAnnot, &pkDesc->m_fMaxValue);
        }
    }
}
//---------------------------------------------------------------------------
void NiD3DXEffectParser::ParseBooleanAnnotations(void* pvD3DXEffect, 
    void* pvParamDesc, void* pvParamHandle, 
    NiD3DXEffectParameterBooleanDesc* pkDesc)
{
    LPD3DXEFFECT pkEffect = (LPD3DXEFFECT)pvD3DXEffect;
    D3DXPARAMETER_DESC* pkParamDesc = (D3DXPARAMETER_DESC*)pvParamDesc;
    D3DXHANDLE hParam = (D3DXHANDLE)pvParamHandle;

    BOOL bBool = FALSE;

    // Query annotations
    for (unsigned int i = 0; i < pkParamDesc->Annotations; i++)
    {
        D3DXHANDLE hAnnot = pkEffect->GetAnnotation(hParam, i);
        D3DXPARAMETER_DESC kAnnotDesc;
        pkEffect->GetParameterDesc(hAnnot, &kAnnotDesc);
        /*if (stricmp(kAnnotDesc.Name, "uiname") == 0)
        {
            pkEffect->GetString(hAnnot, &(pkDesc->m_pcName));
        }
        else */if (stricmp(kAnnotDesc.Name, "desc") == 0 ||
            stricmp(kAnnotDesc.Name, "description") == 0 ||
            stricmp(kAnnotDesc.Name, "uihelp") == 0)
        {
            pkEffect->GetString(hAnnot, &pkDesc->m_pcDesc);
        }
        else if (stricmp(kAnnotDesc.Name, "hidden") == 0)
        {
            pkEffect->GetBool(hAnnot, &bBool);
            pkDesc->m_bHidden = (bBool != FALSE);
        }
        else if (stricmp(kAnnotDesc.Name, "uiwidget") == 0)
        {
            const char* pcValue = NULL;
            pkEffect->GetString(hAnnot, &pcValue);
            if (pcValue && stricmp(pcValue, "none") == 0)
            {
                pkDesc->m_bHidden = true;
            }
        }
    }
}
//---------------------------------------------------------------------------
void NiD3DXEffectParser::ParseIntegerAnnotations(void* pvD3DXEffect, 
    void* pvParamDesc, void* pvParamHandle, 
    NiD3DXEffectParameterIntegerDesc* pkDesc)
{
    LPD3DXEFFECT pkEffect = (LPD3DXEFFECT)pvD3DXEffect;
    D3DXPARAMETER_DESC* pkParamDesc = (D3DXPARAMETER_DESC*)pvParamDesc;
    D3DXHANDLE hParam = (D3DXHANDLE)pvParamHandle;

    int iInt = 0;

    // Query annotations
    for (unsigned int i = 0; i < pkParamDesc->Annotations; i++)
    {
        D3DXHANDLE hAnnot = pkEffect->GetAnnotation(hParam, i);
        D3DXPARAMETER_DESC kAnnotDesc;
        pkEffect->GetParameterDesc(hAnnot, &kAnnotDesc);
        BOOL bBool;
        /*if (stricmp(kAnnotDesc.Name, "uiname") == 0)
        {
            pkEffect->GetString(hAnnot, &(pkDesc->m_pcName));
        }
        else */if (stricmp(kAnnotDesc.Name, "desc") == 0 ||
            stricmp(kAnnotDesc.Name, "description") == 0 ||
            stricmp(kAnnotDesc.Name, "uihelp") == 0)
        {
            pkEffect->GetString(hAnnot, &pkDesc->m_pcDesc);
        }
        else if (stricmp(kAnnotDesc.Name, "hidden") == 0)
        {
            pkEffect->GetBool(hAnnot, &bBool);
            pkDesc->m_bHidden = (bBool != FALSE);
        }
        else if (stricmp(kAnnotDesc.Name, "uiwidget") == 0)
        {
            const char* pcValue = NULL;
            pkEffect->GetString(hAnnot, &pcValue);
            if (pcValue && stricmp(pcValue, "none") == 0)
            {
                pkDesc->m_bHidden = true;
            }
        }
        else if (stricmp(kAnnotDesc.Name, "min") == 0 ||
            stricmp(kAnnotDesc.Name, "uimin") == 0)
        {
            pkEffect->GetInt(hAnnot, &iInt);
            pkDesc->m_uiMinValue = (unsigned int)iInt;
        }
        else if (stricmp(kAnnotDesc.Name, "max") == 0 ||
            stricmp(kAnnotDesc.Name, "uimax") == 0)
        {
            pkEffect->GetInt(hAnnot, &iInt);
            pkDesc->m_uiMaxValue = (unsigned int)iInt;
        }
    }
}
//---------------------------------------------------------------------------
void NiD3DXEffectParser::ParseTextureAnnotations(void* pvD3DXEffect, 
    void* pvParamDesc, void* pvParamHandle, 
    NiD3DXEffectParameterTextureDesc* pkDesc)
{
    LPD3DXEFFECT pkEffect = (LPD3DXEFFECT)pvD3DXEffect;
    D3DXPARAMETER_DESC* pkParamDesc = (D3DXPARAMETER_DESC*)pvParamDesc;
    D3DXHANDLE hParam = (D3DXHANDLE)pvParamHandle;

    int iInt = 0;
    BOOL bBool = FALSE;
    const char* pcTextureType = NULL;

    pkDesc->m_uiTextureWidth = D3DX_DEFAULT;
    pkDesc->m_uiTextureHeight = D3DX_DEFAULT;
    pkDesc->m_uiTextureDepth = D3DX_DEFAULT;

    pkDesc->m_uiTextureIndex = 0xFFFFFFFF;

    // Query annotations
    for (unsigned int i = 0; i < pkParamDesc->Annotations; i++)
    {
        D3DXHANDLE hAnnot = pkEffect->GetAnnotation(hParam, i);
        D3DXPARAMETER_DESC kAnnotDesc;
        pkEffect->GetParameterDesc(hAnnot, &kAnnotDesc);
        /*if (stricmp(kAnnotDesc.Name, "uiname") == 0)
        {
            pkEffect->GetString(hAnnot, &(pkDesc->m_pcName));
        }
        else */if (stricmp(kAnnotDesc.Name, "desc") == 0 ||
            stricmp(kAnnotDesc.Name, "description") == 0 ||
            stricmp(kAnnotDesc.Name, "uihelp") == 0)
        {
            pkEffect->GetString(hAnnot, &pkDesc->m_pcDesc);
        }
        else if (stricmp(kAnnotDesc.Name, "hidden") == 0)
        {
            pkEffect->GetBool(hAnnot, &bBool);
            pkDesc->m_bHidden = (bBool != FALSE);
        }
        else if (stricmp(kAnnotDesc.Name, "uiwidget") == 0)
        {
            const char* pcValue = NULL;
            pkEffect->GetString(hAnnot, &pcValue);
            if (pcValue && stricmp(pcValue, "none") == 0)
            {
                pkDesc->m_bHidden = true;
            }
        }
        else if (stricmp(kAnnotDesc.Name, "name") == 0)
            pkEffect->GetString(hAnnot, &pkDesc->m_pcTextureName);
        else if (stricmp(kAnnotDesc.Name, "function") == 0)
            pkEffect->GetString(hAnnot, &pkDesc->m_pcTextureFunction);
        else if (stricmp(kAnnotDesc.Name, "target") == 0) 
            pkEffect->GetString(hAnnot, &pkDesc->m_pcTextureTarget);
        else if (stricmp(kAnnotDesc.Name, "width") == 0)
        {
            pkEffect->GetInt(hAnnot, &iInt);
            pkDesc->m_uiTextureWidth = (unsigned int)iInt;
        }
        else if (stricmp(kAnnotDesc.Name, "height") == 0)
        {
            pkEffect->GetInt(hAnnot, &iInt);
            pkDesc->m_uiTextureHeight = (unsigned int)iInt;
        }
        else if (stricmp(kAnnotDesc.Name, "depth") == 0)
        {
            pkEffect->GetInt(hAnnot, &iInt);
            pkDesc->m_uiTextureDepth = (unsigned int)iInt;
        }
        else if (stricmp(kAnnotDesc.Name, "type") == 0)
            pkEffect->GetString(hAnnot, &pcTextureType);
        else if (stricmp(kAnnotDesc.Name, "NTM") == 0)
            pkEffect->GetString(hAnnot, &pkDesc->m_pcTextureMap);
        else if (stricmp(kAnnotDesc.Name, "NTMIndex") == 0)
        {
            pkEffect->GetInt(hAnnot, &iInt);
            pkDesc->m_uiTextureIndex = (unsigned int)iInt;
        }
    }

    if (pcTextureType != NULL) 
    {
        if (stricmp(pcTextureType, "volume") == 0)
        {
            pkDesc->m_eTextureType = 
                NiD3DXEffectParameterTextureDesc::TT_3D;
        }
        else if (stricmp(pcTextureType, "cube") == 0)
        {
            pkDesc->m_eTextureType = 
                NiD3DXEffectParameterTextureDesc::TT_CUBE;
        }
    }
    else
    {
        pkDesc->m_eTextureType = NiD3DXEffectParameterTextureDesc::TT_2D;
    }

    // First try and locate the texture if it is given by name
    if (pkDesc->m_pcTextureName)
    {
        // Only look in current directory for now
        HANDLE hFile = CreateFile(pkDesc->m_pcTextureName, GENERIC_READ, 
            FILE_SHARE_READ, NULL, OPEN_EXISTING, 0, NULL);
        if (hFile == INVALID_HANDLE_VALUE) 
            pkDesc->m_pcTextureName = NULL;
        else
            CloseHandle(hFile);
    }

    // Indicate shader map if no other clues are given
    if (pkDesc->m_pcTextureName == NULL &&
        pkDesc->m_pcTextureFunction == NULL)
    {
        if (pkDesc->m_pcTextureMap == NULL)
            pkDesc->m_pcTextureMap = "shader";

        if (strcmp(pkDesc->m_pcTextureMap, "shader") == 0 &&
            pkDesc->m_uiTextureIndex == 0xFFFFFFFF)
        {
            pkDesc->m_uiTextureIndex = ms_uiShaderMapIndex++;
        }
    }
}
//---------------------------------------------------------------------------
void NiD3DXEffectParser::ParsePredefinedAnnotations(void* pvD3DXEffect, 
    void* pvParamDesc, void* pvParamHandle, 
    NiD3DXEffectParameterPredefinedDesc* pkDesc)
{
    LPD3DXEFFECT pkEffect = (LPD3DXEFFECT)pvD3DXEffect;
    D3DXPARAMETER_DESC* pkParamDesc = (D3DXPARAMETER_DESC*)pvParamDesc;
    D3DXHANDLE hParam = (D3DXHANDLE)pvParamHandle;

    int iInt = 0;

    // Query annotations
    for (unsigned int i = 0; i < pkParamDesc->Annotations; i++)
    {
        D3DXHANDLE hAnnot = pkEffect->GetAnnotation(hParam, i);
        D3DXPARAMETER_DESC kAnnotDesc;
        pkEffect->GetParameterDesc(hAnnot, &kAnnotDesc);
        if (stricmp(kAnnotDesc.Name, "NTMIndex") == 0)
        {
            pkEffect->GetInt(hAnnot, &iInt);
            pkDesc->m_uiExtraData = (unsigned int)iInt;
        }
    }
}
//---------------------------------------------------------------------------
void NiD3DXEffectParser::ParseTechniqueAnnotations(void* pvD3DXEffect, 
    void* pvTechDesc, void* pvTechHandle, NiD3DXEffectTechniqueDesc* pkDesc)
{
    LPD3DXEFFECT pkEffect = (LPD3DXEFFECT)pvD3DXEffect;
    D3DXTECHNIQUE_DESC* pkTechDesc = (D3DXTECHNIQUE_DESC*)pvTechDesc;
    int iInt;
    BOOL bBool = FALSE;
    const char* pcNBT = NULL;

    // Get name, description, implentation, and user version annotations
    for (unsigned int i = 0; i < pkTechDesc->Annotations; i++)
    {
        D3DXHANDLE hAnnot = 
            pkEffect->GetAnnotation((D3DXHANDLE)pvTechHandle, i);
        D3DXPARAMETER_DESC kAnnotDesc;
        pkEffect->GetParameterDesc(hAnnot, &kAnnotDesc);
        if (stricmp(kAnnotDesc.Name, "desc") == 0 ||
            stricmp(kAnnotDesc.Name, "description") == 0 ||
            stricmp(kAnnotDesc.Name, "uihelp") == 0)
        {
            pkEffect->GetString(hAnnot, &pkDesc->m_pcDesc);
        }
        else if (stricmp(kAnnotDesc.Name, "shadername") == 0)
            pkEffect->GetString(hAnnot, &pkDesc->m_pcTechniqueName);
        else if (stricmp(kAnnotDesc.Name, "implementation") == 0)
        {
            pkEffect->GetInt(hAnnot, &iInt);
            pkDesc->m_uiImplementation = (unsigned int)iInt;
        }
        else if (stricmp(kAnnotDesc.Name, "userversion") == 0)
        {
            pkEffect->GetInt(hAnnot, &iInt);
            pkDesc->m_uiUserVersion = (unsigned int)iInt;
        }
        else if (stricmp(kAnnotDesc.Name, "bonesperpartition") == 0)
        {
            pkEffect->GetInt(hAnnot, &iInt);
            pkDesc->m_uiBonesPerPartition = (unsigned int)iInt;
        }
        else if (stricmp(kAnnotDesc.Name, "nbtmethod") == 0)
            pkEffect->GetString(hAnnot, &pcNBT);
        else if (stricmp(kAnnotDesc.Name, "usesnirenderstate") == 0)
        {
            pkEffect->GetBool(hAnnot, &bBool);
            pkDesc->m_bUsesNiRenderState = (bBool != FALSE);
        }
        else if (stricmp(kAnnotDesc.Name, "usesnilightstate") == 0)
        {
            pkEffect->GetBool(hAnnot, &bBool);
            pkDesc->m_bUsesNiLightState = (bBool != FALSE);
        }
        else if (stricmp(kAnnotDesc.Name, "softwarevprequired") == 0)
        {
            pkEffect->GetBool(hAnnot, &bBool);
            pkDesc->m_bSoftwareVPRequired = (bBool != FALSE);
        }
        else if (stricmp(kAnnotDesc.Name, "softwarevpfallback") == 0)
        {
            pkEffect->GetBool(hAnnot, &bBool);
            pkDesc->m_bSoftwareVPAcceptible = (bBool != FALSE);
        }
    }

    pkDesc->m_eNBTMethod = NiGeometryData::NBT_METHOD_NONE;
    if (pcNBT)
    {
        if (stricmp(pcNBT, "NDL") == 0)
            pkDesc->m_eNBTMethod = NiGeometryData::NBT_METHOD_NDL;
        else if (stricmp(pcNBT, "MAX") == 0)
            pkDesc->m_eNBTMethod = NiGeometryData::NBT_METHOD_MAX;
        else if (stricmp(pcNBT, "ATI") == 0)
            pkDesc->m_eNBTMethod = NiGeometryData::NBT_METHOD_ATI;
    }
}
//---------------------------------------------------------------------------
