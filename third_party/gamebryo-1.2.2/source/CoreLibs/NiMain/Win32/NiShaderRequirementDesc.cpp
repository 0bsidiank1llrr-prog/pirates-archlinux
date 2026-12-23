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

#include "NiShaderRequirementDesc.h"
#include "NiShader.h"
#include "NiShaderFactory.h"

//---------------------------------------------------------------------------
NiShaderRequirementDesc::NiShaderRequirementDesc() :
    NiShaderDescBase(),
    m_uiMinPixelShaderVersion(0xffffffff), 
    m_uiMaxPixelShaderVersion(0), 
    m_uiMinVertexShaderVersion(0xffffffff), 
    m_uiMaxVertexShaderVersion(0), 
    m_uiMinUserVersion(0xffffffff), 
    m_uiMaxUserVersion(0), 
    m_uiPlatformFlags(0), 
    m_uiBonesPerPartition(0), 
    m_eBinormalTangentMethod(NiGeometryData::NBT_METHOD_NONE)
{
}
//---------------------------------------------------------------------------
NiShaderRequirementDesc::~NiShaderRequirementDesc()
{
}
//---------------------------------------------------------------------------
const unsigned int NiShaderRequirementDesc::GetMinPixelShaderVersion() const
{
    return m_uiMinPixelShaderVersion;
}
//---------------------------------------------------------------------------
const unsigned int NiShaderRequirementDesc::GetMaxPixelShaderVersion() const
{
    return m_uiMaxPixelShaderVersion;
}
//---------------------------------------------------------------------------
const unsigned int NiShaderRequirementDesc::GetMinVertexShaderVersion() const
{
    return m_uiMinVertexShaderVersion;
}
//---------------------------------------------------------------------------
const unsigned int NiShaderRequirementDesc::GetMaxVertexShaderVersion() const
{
    return m_uiMaxVertexShaderVersion;
}
//---------------------------------------------------------------------------
const unsigned int NiShaderRequirementDesc::GetMinUserDefinedVersion() const
{
    return m_uiMinUserVersion;
}
//---------------------------------------------------------------------------
const unsigned int NiShaderRequirementDesc::GetMaxUserDefinedVersion() const
{
    return m_uiMaxUserVersion;
}
//---------------------------------------------------------------------------
const unsigned int NiShaderRequirementDesc::GetPlatformFlags() const
{
    return m_uiPlatformFlags;
}
//---------------------------------------------------------------------------
const bool NiShaderRequirementDesc::IsPlatformDX8() const
{
    if (m_uiPlatformFlags & NiShader::NISHADER_DX8)
        return true;
    return false;
}
//---------------------------------------------------------------------------
const bool NiShaderRequirementDesc::IsPlatformDX9() const
{
    if (m_uiPlatformFlags & NiShader::NISHADER_DX9)
        return true;
    return false;
}
//---------------------------------------------------------------------------
const bool NiShaderRequirementDesc::IsPlatformXbox() const
{
    if (m_uiPlatformFlags & NiShader::NISHADER_XBOX)
        return true;
    return false;
}
//---------------------------------------------------------------------------
unsigned int NiShaderRequirementDesc::GetBonesPerPartition() const
{
    return m_uiBonesPerPartition;
}
//---------------------------------------------------------------------------
NiGeometryData::DataFlags NiShaderRequirementDesc::GetBinormalTangentMethod() 
    const
{
    return m_eBinormalTangentMethod;
}
//---------------------------------------------------------------------------
bool NiShaderRequirementDesc::GetSoftwareVPAcceptable() const
{
    return m_bSoftwareVPAcceptable;
}
//---------------------------------------------------------------------------
bool NiShaderRequirementDesc::GetSoftwareVPRequired() const
{
    return m_bSoftwareVPRequired;
}
//---------------------------------------------------------------------------
const unsigned int NiShaderRequirementDesc::GetMinorPixelShaderVersion(
    const unsigned int uiVersion)
{
    return NiShaderFactory::GetInstance()->
        GetMinorPixelShaderVersion(uiVersion);
}
//---------------------------------------------------------------------------
const unsigned int NiShaderRequirementDesc::GetMajorPixelShaderVersion(
    const unsigned int uiVersion)
{
    return NiShaderFactory::GetInstance()->
        GetMajorPixelShaderVersion(uiVersion);
}
//---------------------------------------------------------------------------
const unsigned int NiShaderRequirementDesc::CreatePixelShaderVersion(
    const unsigned int uiMajorVersion, const unsigned int uiMinorVersion)
{
    return NiShaderFactory::GetInstance()->
        CreatePixelShaderVersion(uiMajorVersion, uiMinorVersion);
}
//---------------------------------------------------------------------------
const unsigned int NiShaderRequirementDesc::GetMinorVertexShaderVersion(
    const unsigned int uiVersion)
{
    return NiShaderFactory::GetInstance()->
        GetMinorVertexShaderVersion(uiVersion);
}
//---------------------------------------------------------------------------
const unsigned int NiShaderRequirementDesc::GetMajorVertexShaderVersion(
    const unsigned int uiVersion)
{
    return NiShaderFactory::GetInstance()->
        GetMajorVertexShaderVersion(uiVersion);
}
//---------------------------------------------------------------------------
const unsigned int NiShaderRequirementDesc::CreateVertexShaderVersion(
    const unsigned int uiMajorVersion, const unsigned int uiMinorVersion)
{
    return NiShaderFactory::GetInstance()->
        CreateVertexShaderVersion(uiMajorVersion, uiMinorVersion);
}
//---------------------------------------------------------------------------
void NiShaderRequirementDesc::AddPixelShaderVersion(unsigned int uiVersion)
{
    if (m_uiMinPixelShaderVersion > uiVersion)
        m_uiMinPixelShaderVersion = uiVersion;
    if (m_uiMaxPixelShaderVersion < uiVersion)
        m_uiMaxPixelShaderVersion = uiVersion;
}
//---------------------------------------------------------------------------
void NiShaderRequirementDesc::AddVertexShaderVersion(unsigned int uiVersion)
{
    if (m_uiMinVertexShaderVersion > uiVersion)
        m_uiMinVertexShaderVersion = uiVersion;
    if (m_uiMaxVertexShaderVersion < uiVersion)
        m_uiMaxVertexShaderVersion = uiVersion;
}
//---------------------------------------------------------------------------
void NiShaderRequirementDesc::AddUserDefinedVersion(unsigned int uiVersion)
{
    if (m_uiMinUserVersion > uiVersion)
        m_uiMinUserVersion = uiVersion;
    if (m_uiMaxUserVersion < uiVersion)
        m_uiMaxUserVersion = uiVersion;
}
//---------------------------------------------------------------------------
void NiShaderRequirementDesc::AddPlatformFlags(unsigned int uiPlatformFlags)
{
    m_uiPlatformFlags |= uiPlatformFlags;
}
//---------------------------------------------------------------------------
void NiShaderRequirementDesc::RemovePlatformFlags(
    unsigned int uiPlatformFlags)
{
    m_uiPlatformFlags &= ~uiPlatformFlags;
}
//---------------------------------------------------------------------------
void NiShaderRequirementDesc::SetPlatformDX8(bool bAllowed)
{
    if (bAllowed)
        m_uiPlatformFlags |= NiShader::NISHADER_DX8;
    else
        m_uiPlatformFlags &= ~NiShader::NISHADER_DX8;
}
//---------------------------------------------------------------------------
void NiShaderRequirementDesc::SetPlatformDX9(bool bAllowed)
{
    if (bAllowed)
        m_uiPlatformFlags |= NiShader::NISHADER_DX9;
    else
        m_uiPlatformFlags &= ~NiShader::NISHADER_DX9;
}
//---------------------------------------------------------------------------
void NiShaderRequirementDesc::SetPlatformXbox(bool bAllowed)
{
    if (bAllowed)
        m_uiPlatformFlags |= NiShader::NISHADER_XBOX;
    else
        m_uiPlatformFlags &= ~NiShader::NISHADER_XBOX;
}
//---------------------------------------------------------------------------
void NiShaderRequirementDesc::SetBonesPerPartition(unsigned int uiBPP)
{
    m_uiBonesPerPartition = uiBPP;
}
//---------------------------------------------------------------------------
void NiShaderRequirementDesc::SetBinormalTangentMethod(
    NiGeometryData::DataFlags eNBTMethod)
{
    m_eBinormalTangentMethod = eNBTMethod;
}
//---------------------------------------------------------------------------
void NiShaderRequirementDesc::SetSoftwareVPAcceptable(bool bSoftwareVP)
{
    m_bSoftwareVPAcceptable = bSoftwareVP;
}
//---------------------------------------------------------------------------
void NiShaderRequirementDesc::SetSoftwareVPRequired(bool bSoftwareVP)
{
    m_bSoftwareVPRequired = bSoftwareVP;
}
//---------------------------------------------------------------------------
bool NiShaderRequirementDesc::SaveBinary(NiBinaryStream& kStream)
{
    if (!NiShaderDescBase::SaveBinary(kStream))
        return false;
    if (!WriteUInt(kStream, m_uiMinPixelShaderVersion))
        return false;
    if (!WriteUInt(kStream, m_uiMaxPixelShaderVersion))
        return false;
    if (!WriteUInt(kStream, m_uiMinVertexShaderVersion))
        return false;
    if (!WriteUInt(kStream, m_uiMaxVertexShaderVersion))
        return false;
    if (!WriteUInt(kStream, m_uiMinUserVersion))
        return false;
    if (!WriteUInt(kStream, m_uiMaxUserVersion))
        return false;
    if (!WriteUInt(kStream, m_uiPlatformFlags))
        return false;
    if (!WriteUInt(kStream, m_uiBonesPerPartition))
        return false;
    unsigned int uiNBTMethod = m_eBinormalTangentMethod;
    if (!WriteUInt(kStream, uiNBTMethod))
        return false;
    if (!WriteUInt(kStream, (unsigned int)m_bSoftwareVPAcceptable))
        return false;
    if (!WriteUInt(kStream, (unsigned int)m_bSoftwareVPRequired))
        return false;
    return true;
}
//---------------------------------------------------------------------------
bool NiShaderRequirementDesc::LoadBinary(NiBinaryStream& kStream)
{
    if (!NiShaderDescBase::LoadBinary(kStream))
        return false;
    if (!ReadUInt(kStream, m_uiMinPixelShaderVersion))
        return false;
    if (!ReadUInt(kStream, m_uiMaxPixelShaderVersion))
        return false;
    if (!ReadUInt(kStream, m_uiMinVertexShaderVersion))
        return false;
    if (!ReadUInt(kStream, m_uiMaxVertexShaderVersion))
        return false;
    if (!ReadUInt(kStream, m_uiMinUserVersion))
        return false;
    if (!ReadUInt(kStream, m_uiMaxUserVersion))
        return false;
    if (!ReadUInt(kStream, m_uiPlatformFlags))
        return false;
    if (!ReadUInt(kStream, m_uiBonesPerPartition))
        return false;
    unsigned int uiNBTMethod;
    if (!ReadUInt(kStream, uiNBTMethod))
        return false;
    m_eBinormalTangentMethod = (NiGeometryData::DataFlags)uiNBTMethod;
    unsigned int uiValue;
    if (!ReadUInt(kStream, uiValue))
        return false;
    m_bSoftwareVPAcceptable = (uiValue != 0);
    if (!ReadUInt(kStream, uiValue))
        return false;
    m_bSoftwareVPRequired = (uiValue != 0);
    return true;
}
//---------------------------------------------------------------------------
