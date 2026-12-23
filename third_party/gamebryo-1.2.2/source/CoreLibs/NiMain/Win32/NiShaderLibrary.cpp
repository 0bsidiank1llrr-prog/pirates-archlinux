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

#include "NiShaderLibrary.h"
#include "NiShader.h"

//---------------------------------------------------------------------------
NiShaderLibrary::NiShaderLibrary(char* pszName) :
    m_pszName(0)
{
    SetName(pszName);
}
//---------------------------------------------------------------------------
NiShaderLibrary::~NiShaderLibrary()
{
    delete [] m_pszName;
    m_pszName = 0;
}
//---------------------------------------------------------------------------
const char* NiShaderLibrary::GetName()
{
    return m_pszName;
}
//---------------------------------------------------------------------------
void NiShaderLibrary::SetName(char* pszName)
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
NiShader* NiShaderLibrary::GetShader(NiRenderer* pkRenderer, 
    const char* pszName, unsigned int uiImplementation)
{
    // Default implementation returns 0
    return 0;
}
//---------------------------------------------------------------------------
