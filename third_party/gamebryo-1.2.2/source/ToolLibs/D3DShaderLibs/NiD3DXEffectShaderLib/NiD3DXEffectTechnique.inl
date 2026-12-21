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
// NiD3DXEffectTechnique inline functions
//---------------------------------------------------------------------------
inline const char* NiD3DXEffectTechnique::GetName() const
{
    return m_pkReqDesc->GetName();
}
//---------------------------------------------------------------------------
inline const char* NiD3DXEffectTechnique::GetDescription() const
{
    return m_pkReqDesc->GetDescription();
}
//---------------------------------------------------------------------------
inline const char* NiD3DXEffectTechnique::GetTechniqueName() const
{
    if (m_pcTechniqueName)
        return m_pcTechniqueName;
    else
        return m_pkReqDesc->GetName();
}
//---------------------------------------------------------------------------
inline unsigned int NiD3DXEffectTechnique::GetImplementation() const
{
    return m_uiImplementation;
}
//---------------------------------------------------------------------------
inline D3DXTechniquePtr NiD3DXEffectTechnique::GetTechniquePtr() const
{
    return m_pkTechnique;
}
//---------------------------------------------------------------------------
inline NiD3DXEffectFile* NiD3DXEffectTechnique::GetFile() const
{
    return m_pkFile;
}
//---------------------------------------------------------------------------
inline void NiD3DXEffectTechnique::SetFile(NiD3DXEffectFile* pkFile)
{
    m_pkFile = pkFile;
}
//---------------------------------------------------------------------------
inline bool NiD3DXEffectTechnique::GetTimeParameterPresent() const
{
    return m_bTimeParameter;
}
//---------------------------------------------------------------------------
