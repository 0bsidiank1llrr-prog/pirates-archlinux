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
#include "NiBinaryShaderLibPCH.h"

#include "NSBRequirements.h"
#include "NSBUtility.h"
#include "NSBShader.h"

#include <NiD3DUtility.h>

//---------------------------------------------------------------------------
NSBRequirements::NSBRequirements() :
    m_uiPSVersion(0), 
    m_uiVSVersion(0), 
    m_uiUserVersion(0), 
    m_uiPlatformFlags(0),
    m_bUsesNiRenderState(false), 
    m_bUsesNiLightState(false), 
    m_uiBonesPerPartition(0), 
    m_uiBoneMatrixRegisters(0), 
    m_eBoneCalcMethod(NiBinaryShader::BONECALC_SKIN),
    m_eBinormalTangentMethod(NiGeometryData::NBT_METHOD_NONE),
    m_bSoftwareVPAcceptable(false),
    m_bSoftwareVPRequired(false)
{
}
//---------------------------------------------------------------------------
NSBRequirements::~NSBRequirements()
{
}
//---------------------------------------------------------------------------
unsigned int NSBRequirements::GetPSVersion() const
{
    return m_uiPSVersion;
}
//---------------------------------------------------------------------------
void NSBRequirements::SetPSVersion(unsigned int uiVersion)
{
    m_uiPSVersion = uiVersion;
}
//---------------------------------------------------------------------------
unsigned int NSBRequirements::GetVSVersion() const
{
    return m_uiVSVersion;
}
//---------------------------------------------------------------------------
void NSBRequirements::SetVSVersion(unsigned int uiVersion)
{
    m_uiVSVersion = uiVersion;
}
//---------------------------------------------------------------------------
unsigned int NSBRequirements::GetUserVersion() const
{
    return m_uiUserVersion;
}
//---------------------------------------------------------------------------
void NSBRequirements::SetUserVersion(unsigned int uiVersion)
{
    m_uiUserVersion = uiVersion;
}
//---------------------------------------------------------------------------
unsigned int NSBRequirements::GetPlatformFlags() const
{
    return m_uiPlatformFlags;
}
//---------------------------------------------------------------------------
void NSBRequirements::SetPlatformFlags(unsigned int uiFlags)
{
    m_uiPlatformFlags = uiFlags;
}
//---------------------------------------------------------------------------
bool NSBRequirements::UsesNiRenderState() const
{
    return m_bUsesNiRenderState;
}
//---------------------------------------------------------------------------
void NSBRequirements::SetUsesNiRenderState(bool bUses)
{
    m_bUsesNiRenderState = bUses;
}
//---------------------------------------------------------------------------
bool NSBRequirements::UsesNiLightState() const
{
    return m_bUsesNiLightState;
}
//---------------------------------------------------------------------------
void NSBRequirements::SetUsesNiLightState(bool bUses)
{
    m_bUsesNiLightState = bUses;
}
//---------------------------------------------------------------------------
unsigned int NSBRequirements::GetBonesPerPartition() const
{
    return m_uiBonesPerPartition;
}
//---------------------------------------------------------------------------
void NSBRequirements::SetBonesPerPartition(unsigned int uiBones)
{
    m_uiBonesPerPartition = uiBones;
}
//---------------------------------------------------------------------------
unsigned int NSBRequirements::GetBoneMatrixRegisters() const
{
    return m_uiBoneMatrixRegisters;
}
//---------------------------------------------------------------------------
void NSBRequirements::SetBoneMatrixRegisters(unsigned int uiRegisters)
{
    m_uiBoneMatrixRegisters = uiRegisters;
}
//---------------------------------------------------------------------------
NiBinaryShader::BoneMatrixCalcMethod NSBRequirements::GetBoneCalcMethod() 
    const
{
    return m_eBoneCalcMethod;
}
//---------------------------------------------------------------------------
void NSBRequirements::SetBoneCalcMethod(
    NiBinaryShader::BoneMatrixCalcMethod eMethod)
{
    m_eBoneCalcMethod = eMethod;
}
//---------------------------------------------------------------------------
NiGeometryData::DataFlags NSBRequirements::GetBinormalTangentMethod() const
{
    return m_eBinormalTangentMethod;
}
//---------------------------------------------------------------------------
void NSBRequirements::SetBinormalTangentMethod(NiGeometryData::DataFlags 
    eNBTMethod)
{
    m_eBinormalTangentMethod = eNBTMethod;
}
//---------------------------------------------------------------------------
bool NSBRequirements::GetSoftwareVPAcceptable() const
{
    return m_bSoftwareVPAcceptable;
}
//---------------------------------------------------------------------------
void NSBRequirements::SetSoftwareVPAcceptable(bool bSoftwareVP)
{
    m_bSoftwareVPAcceptable = bSoftwareVP;
}
//---------------------------------------------------------------------------
bool NSBRequirements::GetSoftwareVPRequired() const
{
    return m_bSoftwareVPRequired;
}
//---------------------------------------------------------------------------
void NSBRequirements::SetSoftwareVPRequired(bool bSoftwareVP)
{
    m_bSoftwareVPRequired = bSoftwareVP;
}
//---------------------------------------------------------------------------
bool NSBRequirements::SaveBinary(NiBinaryStream& kStream)
{
    if (!NiD3DUtility::WriteUInt(kStream, m_uiPSVersion))
        return false;
    if (!NiD3DUtility::WriteUInt(kStream, m_uiVSVersion))
        return false;
    if (!NiD3DUtility::WriteUInt(kStream, m_uiUserVersion))
        return false;
    if (!NiD3DUtility::WriteUInt(kStream, m_uiPlatformFlags))
        return false;

    unsigned int uiValue;

    uiValue = m_bUsesNiRenderState ? 1 : 0;
    if (!NiD3DUtility::WriteUInt(kStream, uiValue))
        return false;

    //*** New addition - Gamebryo 1.0.1
    uiValue = m_bUsesNiLightState ? 1 : 0;
    if (!NiD3DUtility::WriteUInt(kStream, uiValue))
        return false;
     //*** New addition End

    if (!NiD3DUtility::WriteUInt(kStream, m_uiBonesPerPartition))
        return false;
    if (!NiD3DUtility::WriteUInt(kStream, m_uiBoneMatrixRegisters))
        return false;
    
    uiValue = (unsigned int)m_eBoneCalcMethod;
    if (!NiD3DUtility::WriteUInt(kStream, uiValue))
        return false;
    
    uiValue = (unsigned int)m_eBinormalTangentMethod;
    if (!NiD3DUtility::WriteUInt(kStream, uiValue))
        return false;

    uiValue = (unsigned int)m_bSoftwareVPAcceptable;
    if (!NiD3DUtility::WriteUInt(kStream, uiValue))
        return false;

    uiValue = (unsigned int)m_bSoftwareVPRequired;
    if (!NiD3DUtility::WriteUInt(kStream, uiValue))
        return false;

    return true;
}
//---------------------------------------------------------------------------
bool NSBRequirements::LoadBinary(NiBinaryStream& kStream)
{
    if (!NiD3DUtility::ReadUInt(kStream, m_uiPSVersion))
        return false;
    if (!NiD3DUtility::ReadUInt(kStream, m_uiVSVersion))
        return false;
    if (!NiD3DUtility::ReadUInt(kStream, m_uiUserVersion))
        return false;
    if (!NiD3DUtility::ReadUInt(kStream, m_uiPlatformFlags))
        return false;
    unsigned int uiValue;

    if (!NiD3DUtility::ReadUInt(kStream, uiValue))
        return false;
    m_bUsesNiRenderState = (uiValue == 0) ? false : true;

    //*** New addition - Gamebryo 1.0.1
    if (!NiD3DUtility::ReadUInt(kStream, uiValue))
        return false;
    m_bUsesNiLightState = (uiValue == 0) ? false : true;
    //*** New addition - end

    if (!NiD3DUtility::ReadUInt(kStream, m_uiBonesPerPartition))
        return false;
    if (!NiD3DUtility::ReadUInt(kStream, m_uiBoneMatrixRegisters))
        return false;

    if (!NiD3DUtility::ReadUInt(kStream, uiValue))
        return false;
    m_eBoneCalcMethod = (NiBinaryShader::BoneMatrixCalcMethod)uiValue;

    if (!NiD3DUtility::ReadUInt(kStream, uiValue))
        return false;
    m_eBinormalTangentMethod = (NiGeometryData::DataFlags)uiValue;

    // Version 1.7 added better support for software vertex processing
    if (NSBShader::GetReadVersion() >= 0x00010007)
    {
        if (!NiD3DUtility::ReadUInt(kStream, uiValue))
            return false;
        m_bSoftwareVPAcceptable = (uiValue != 0);

        if (!NiD3DUtility::ReadUInt(kStream, uiValue))
            return false;
        m_bSoftwareVPRequired = (uiValue != 0);
    }

    return true;
}
//---------------------------------------------------------------------------
#if defined(_DEBUG)
//---------------------------------------------------------------------------
void NSBRequirements::Dump(FILE* pf)
{
    NSBUtility::Dump(pf, true, "Requirements:\n");
    NSBUtility::IndentInsert();
    NSBUtility::Dump(pf, true, "PS        : %d.%d\n",
        D3DSHADER_VERSION_MAJOR(m_uiPSVersion),
        D3DSHADER_VERSION_MINOR(m_uiPSVersion));
    NSBUtility::Dump(pf, true, "VS        : %d.%d\n",
        D3DSHADER_VERSION_MAJOR(m_uiVSVersion),
        D3DSHADER_VERSION_MINOR(m_uiVSVersion));
    NSBUtility::Dump(pf, true, "US        : %d.%d\n",
        D3DSHADER_VERSION_MAJOR(m_uiUserVersion),
        D3DSHADER_VERSION_MINOR(m_uiUserVersion));
    NSBUtility::Dump(pf, true, "Platform  : 0x%08x\n", m_uiPlatformFlags);
    NSBUtility::Dump(pf, true, "UsesNiRS  : %s\n", 
        m_bUsesNiRenderState ? "true" : "false");
    NSBUtility::Dump(pf, true, "UsesNiLS  : %s\n", 
        m_bUsesNiLightState ? "true" : "false");
    NSBUtility::Dump(pf, true, "Bone/Part : %d\n", m_uiBonesPerPartition);
    NSBUtility::Dump(pf, true, "NBTMethod : 0x%08x\n", 
        (unsigned int)m_eBinormalTangentMethod);
    NSBUtility::Dump(pf, true, "SWVP OK   : %s\n", 
        m_bSoftwareVPAcceptable ? "true" : "false");
    NSBUtility::Dump(pf, true, "SWVP Req  : 0s\n", 
        m_bSoftwareVPRequired ? "true" : "false");
    NSBUtility::IndentRemove();
}
//---------------------------------------------------------------------------
#endif  //#if defined(_DEBUG)
//---------------------------------------------------------------------------
