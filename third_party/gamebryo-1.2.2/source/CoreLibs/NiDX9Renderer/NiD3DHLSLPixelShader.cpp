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

#include "NiD3DHLSLPixelShader.h"
#include "NiD3DShaderConstantMapEntry.h"

//---------------------------------------------------------------------------
NiD3DHLSLPixelShader::~NiD3DHLSLPixelShader()
{
    delete[] m_pcEntryPoint;
    delete[] m_pcShaderTarget;

    if (m_pkConstantTable)
    {
        m_pkConstantTable->Release();
        m_pkConstantTable = NULL;
    }
}
//---------------------------------------------------------------------------
void NiD3DHLSLPixelShader::DestroyRendererData()
{
    if (m_pkConstantTable)
    {
        m_pkConstantTable->Release();
        m_pkConstantTable = NULL;
    }

    NiD3DPixelShader::DestroyRendererData();
}
//---------------------------------------------------------------------------
void NiD3DHLSLPixelShader::RecreateRendererData()
{
    NiD3DPixelShader::RecreateRendererData();
}
//---------------------------------------------------------------------------
bool NiD3DHLSLPixelShader::SetPixelShaderConstant(
    NiD3DShaderConstantMapEntry* pkEntry, const void* pvDataSource, 
    unsigned int)
{
    if (m_pkConstantTable == NULL || m_pkD3DDevice == NULL)
        return false;

    if (pvDataSource == NULL)
        pvDataSource = pkEntry->GetDataSource();

    const char* pcVariableName = pkEntry->GetVariableName();
    if (pcVariableName == NULL)
    {
        // If setting constants here, use register instead of key name?
        pcVariableName = pkEntry->GetKey();
    }

    D3DXHANDLE pkVariable = m_pkConstantTable->GetConstantByName(NULL,
        pcVariableName);

    HRESULT hr = S_OK;
    if (pkVariable)
    {
        if (pkEntry->IsMatrix3() || pkEntry->IsMatrix4())
        {
            hr = m_pkConstantTable->SetMatrix(m_pkD3DDevice, pkVariable, 
                (const D3DXMATRIX*)pvDataSource);
        }
        else if (pkEntry->IsPoint2() ||
            pkEntry->IsPoint3() ||
            pkEntry->IsPoint4() ||
            pkEntry->IsColor())
        {
            hr = m_pkConstantTable->SetVector(m_pkD3DDevice, pkVariable, 
                (const D3DXVECTOR4*)pvDataSource);
        }
        else if (pkEntry->IsFloat())
        {
            hr = m_pkConstantTable->SetFloat(m_pkD3DDevice, pkVariable, 
                *(const float*)pvDataSource);
        }
        else if (pkEntry->IsUnsignedInt())
        {
            hr = m_pkConstantTable->SetInt(m_pkD3DDevice, pkVariable, 
                *(const DWORD*)pvDataSource);
        }
        else if (pkEntry->IsBool())
        {
            hr = m_pkConstantTable->SetBool(m_pkD3DDevice, pkVariable, 
                *(const BOOL*)pvDataSource);
        }
        else
        {
            assert (pkEntry->IsString() || pkEntry->IsTexture());
            return false;
        }
    }
    else
    {
        NiD3DRenderer::Warning("NiD3DHLSLPixelShader::SetPixelShaderConstant"
            " - %s - variable %s not found\n", m_pszName, pcVariableName);
        return false;
    }

    return SUCCEEDED(hr);
}
//---------------------------------------------------------------------------
bool NiD3DHLSLPixelShader::SetPixelShaderConstantArray(
    NiD3DShaderConstantMapEntry* pkEntry, const void* pvDataSource, 
    unsigned int uiNumEntries, unsigned int uiRegistersPerEntry,
    unsigned short* pusReorderArray)
{
    if (m_pkConstantTable == NULL || m_pkD3DDevice == NULL)
        return false;

    // Currently set array for matrices only!
    if (!pkEntry->IsMatrix3() && !pkEntry->IsMatrix4())
        return false;

    if (pvDataSource == NULL)
        pvDataSource = pkEntry->GetDataSource();

    const char* pcVariableName = pkEntry->GetVariableName();
    if (pcVariableName == NULL)
    {
        // If setting constants here, use register instead of key name?
        pcVariableName = pkEntry->GetKey();
    }

    D3DXHANDLE pkVariable = m_pkConstantTable->GetConstantByName(NULL,
        pcVariableName);

    if (pkVariable)
    {
        if (pusReorderArray)
        {
            unsigned int uiRegister = pkEntry->GetShaderRegister();

            for (unsigned int i = 0; i < uiNumEntries; i++)
            {
                unsigned short usNewIndex = pusReorderArray[i];

                D3DXHANDLE pkMatrix = m_pkConstantTable->GetConstantElement(
                    pkVariable, i);
                HRESULT hr = m_pkConstantTable->SetMatrix(m_pkD3DDevice, 
                    pkMatrix, (const D3DXMATRIX*)
                    (((const float*)pvDataSource) + 
                    (usNewIndex * uiRegistersPerEntry * 4)));
                
                if (FAILED(hr))
                    return false;
                
                uiRegister += uiRegistersPerEntry;
            }
        }
        else
        {
            HRESULT hr = m_pkConstantTable->SetMatrixArray(m_pkD3DDevice, 
                pkVariable, (const D3DXMATRIX*)pvDataSource, uiNumEntries);
            return SUCCEEDED(hr);
        }
    }
    else
    {
        NiD3DRenderer::Warning("NiD3DHLSLPixelShader::"
            "SetPixelShaderConstantArray"
            " - %s - variable %s not found\n", m_pszName, pcVariableName);
        return false;
    }

    return true;
}
//---------------------------------------------------------------------------
