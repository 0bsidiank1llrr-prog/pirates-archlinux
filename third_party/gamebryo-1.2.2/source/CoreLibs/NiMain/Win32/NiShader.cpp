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
#include "NiMainPCH.h"

#include "NiShader.h"

//---------------------------------------------------------------------------
// NiShader - interface class for the implementation of the Shader System.
// This interface is currently empty, as the implementation is 
// platform-specific (D3D-based renderers) in this initial development.
// When/if the system spreads to other platforms, common functionality and
// interfaces will be pushed into here.
//---------------------------------------------------------------------------
NiImplementRootRTTI(NiShader);

//---------------------------------------------------------------------------
NiShader::NiShader() :
    m_pszName(0), 
    m_uiImplementation(0)
{
}
//---------------------------------------------------------------------------
NiShader::~NiShader()
{
    delete [] m_pszName;
}
//---------------------------------------------------------------------------
const char* NiShader::GetName() const
{
    return m_pszName;
}
//---------------------------------------------------------------------------
void NiShader::SetName(const char* pszName)
{
    delete [] m_pszName;
    m_pszName = 0;

    if (pszName && strcmp(pszName, ""))
    {
        m_pszName = new char[strlen(pszName) + 1];
        assert(m_pszName);
        strcpy(m_pszName, pszName);
    }
}
//---------------------------------------------------------------------------
unsigned int NiShader::GetImplementation() const
{
    return m_uiImplementation;
}
//---------------------------------------------------------------------------
void NiShader::SetImplementation(unsigned int uiImplementation)
{
    m_uiImplementation = uiImplementation;
}
//---------------------------------------------------------------------------
bool NiShader::SetupGeometry(NiGeometry* pkGeometry)
{
    // Default implementation does nothing
    return true;
}
//---------------------------------------------------------------------------
void NiShader::LoadBinary(NiStream& kStream)
{
    kStream.LoadCString(m_pszName);
    NiStreamLoadBinary(kStream, m_uiImplementation);
}
//---------------------------------------------------------------------------
void NiShader::SaveBinary(NiStream& kStream)
{
    kStream.SaveCString(m_pszName);
    NiStreamSaveBinary(kStream, m_uiImplementation);
}
//---------------------------------------------------------------------------
