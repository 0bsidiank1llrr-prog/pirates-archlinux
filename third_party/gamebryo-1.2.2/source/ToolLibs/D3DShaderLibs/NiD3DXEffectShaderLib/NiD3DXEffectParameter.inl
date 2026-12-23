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
// NiD3DXEffectParameter inline functions
//---------------------------------------------------------------------------
inline const char* NiD3DXEffectParameter::GetName() const
{
    return m_pcName;
}
//---------------------------------------------------------------------------
inline void NiD3DXEffectParameter::SetParameterPtr(D3DXParameterPtr pkParam)
{
    m_pkParam = pkParam;
}
//---------------------------------------------------------------------------
inline D3DXParameterPtr NiD3DXEffectParameter::GetParameterPtr() const
{
    return m_pkParam;
}
//---------------------------------------------------------------------------
inline bool NiD3DXEffectParameter::RequiresTime() const
{
    return (m_eMapping == NiD3DSCM_Vertex::SCMV_DEF_CONSTS_TIME ||
        m_eMapping == NiD3DSCM_Vertex::SCMV_DEF_CONSTS_SINTIME ||
        m_eMapping == NiD3DSCM_Vertex::SCMV_DEF_CONSTS_COSTIME ||
        m_eMapping == NiD3DSCM_Vertex::SCMV_DEF_CONSTS_TANTIME ||
        m_eMapping == 
            NiD3DSCM_Vertex::SCMV_DEF_CONSTS_TIME_SINTIME_COSTIME_TANTIME);
}
//---------------------------------------------------------------------------
inline void NiD3DXEffectParameter::SetUsed(bool bUsed)
{
    m_bUsed = bUsed;
}
//---------------------------------------------------------------------------
inline bool NiD3DXEffectParameter::GetUsed() const
{
    return m_bUsed;
}
//---------------------------------------------------------------------------
inline NiD3DSCM_Vertex::Vertex_DefinedMappings 
    NiD3DXEffectParameter::GetMapping() const
{
    return m_eMapping;
}
//---------------------------------------------------------------------------
inline unsigned int NiD3DXEffectParameter::GetArrayCount() const
{
    return m_uiArrayCount;
}
//---------------------------------------------------------------------------
