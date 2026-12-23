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

#include "NSBTextureStage.h"
#include "NSBUtility.h"

#include <NiD3DTextureStage.h>

//---------------------------------------------------------------------------
NSBTextureStage::NSBTextureStage() :
    m_pszName(0), 
    m_uiStage(0), 
    m_uiTextureFlags(0), 
    m_pkTextureStageGroup(0), 
    m_pkSamplerStageGroup(0), 
    m_bTextureTransform(false), 
    m_uiTextureTransformFlags(NiD3DTextureStage::TSTTF_IGNORE), 
    m_pszGlobalEntry(0)
{
    m_kTextureTransformation._11 = 1.0f;
    m_kTextureTransformation._12 = 0.0f;
    m_kTextureTransformation._13 = 0.0f;
    m_kTextureTransformation._14 = 0.0f;
    m_kTextureTransformation._21 = 0.0f;
    m_kTextureTransformation._22 = 1.0f;
    m_kTextureTransformation._23 = 0.0f;
    m_kTextureTransformation._24 = 0.0f;
    m_kTextureTransformation._31 = 0.0f;
    m_kTextureTransformation._32 = 0.0f;
    m_kTextureTransformation._33 = 1.0f;
    m_kTextureTransformation._34 = 0.0f;
    m_kTextureTransformation._41 = 0.0f;
    m_kTextureTransformation._42 = 0.0f;
    m_kTextureTransformation._43 = 0.0f;
    m_kTextureTransformation._44 = 1.0f;
}
//---------------------------------------------------------------------------
NSBTextureStage::~NSBTextureStage()
{
    delete [] m_pszGlobalEntry;
    delete [] m_pszName;
    delete m_pkTextureStageGroup;
    delete m_pkSamplerStageGroup;
}
//---------------------------------------------------------------------------
void NSBTextureStage::SetName(const char* pszName)
{
    NiD3DUtility::SetString(m_pszName, pszName);
}
//---------------------------------------------------------------------------
NSBStateGroup* NSBTextureStage::GetTextureStageGroup()
{
    if (m_pkTextureStageGroup == 0)
        m_pkTextureStageGroup = new NSBStateGroup();

    return m_pkTextureStageGroup;
}
//---------------------------------------------------------------------------
NSBStateGroup* NSBTextureStage::GetSamplerStageGroup()
{
    if (m_pkSamplerStageGroup == 0)
        m_pkSamplerStageGroup = new NSBStateGroup();

    return m_pkSamplerStageGroup;
}
//---------------------------------------------------------------------------
bool NSBTextureStage::SetupD3DTextureStage(NiD3DTextureStage& kD3DStage)
{
#if defined(_DX9)
    return SetupD3DTextureStage_DX9(kD3DStage);
#elif defined(_DX8)
    return SetupD3DTextureStage_DX8(kD3DStage);
#elif defined(_XBOX)
    return SetupD3DTextureStage_XBox(kD3DStage);
#endif
    return false;
}
//---------------------------------------------------------------------------
bool NSBTextureStage::SaveBinary(NiBinaryStream& kStream)
{
    if (!NiD3DUtility::WriteString(kStream, m_pszName))
        return false;
    if (!NiD3DUtility::WriteUInt(kStream, m_uiStage))
        return false;
    if (!NiD3DUtility::WriteUInt(kStream, m_uiTextureFlags))
        return false;
    if (!NSBUtility::SaveBinaryStateGroup(kStream, m_pkTextureStageGroup))
        return false;
    if (!NSBUtility::SaveBinaryStateGroup(kStream, m_pkSamplerStageGroup))
        return false;
    if (!SaveBinaryTextureTransform(kStream))
        return false;
    return true;
}
//---------------------------------------------------------------------------
bool NSBTextureStage::LoadBinary(NiBinaryStream& kStream)
{
    if (!NiD3DUtility::AllocateAndReadString(kStream, m_pszName))
        return false;
    if (!NiD3DUtility::ReadUInt(kStream, m_uiStage))
        return false;
    if (!NiD3DUtility::ReadUInt(kStream, m_uiTextureFlags))
        return false;
    if (!NSBUtility::LoadBinaryStateGroup(kStream, m_pkTextureStageGroup))
        return false;
    if (!NSBUtility::LoadBinaryStateGroup(kStream, m_pkSamplerStageGroup))
        return false;
    if (!LoadBinaryTextureTransform(kStream))
        return false;
    return true;
}
//---------------------------------------------------------------------------
bool NSBTextureStage::SaveBinaryTextureTransform(NiBinaryStream& kStream)
{
    unsigned int uiValue = m_bTextureTransform ? 1 : 0;
    if (!NiD3DUtility::WriteUInt(kStream, uiValue))
        return false;
    if (!NiD3DUtility::WriteFloats(kStream, &m_kTextureTransformation._11, 16))
        return false;
    if (!NiD3DUtility::WriteUInt(kStream, m_uiTextureTransformFlags))
        return false;
    if (!NiD3DUtility::WriteString(kStream, m_pszGlobalEntry))
        return false;
    return true;
}
//---------------------------------------------------------------------------
bool NSBTextureStage::LoadBinaryTextureTransform(NiBinaryStream& kStream)
{
    unsigned int uiValue;
    if (!NiD3DUtility::ReadUInt(kStream, uiValue))
        return false;
    if (uiValue == 1)
        m_bTextureTransform = true;
    else
        m_bTextureTransform = false;
    if (!NiD3DUtility::ReadFloats(kStream, &m_kTextureTransformation._11, 16))
        return false;

    if (!NiD3DUtility::ReadUInt(kStream, m_uiTextureTransformFlags))
        return false;
    if (!NiD3DUtility::AllocateAndReadString(kStream, m_pszGlobalEntry))
        return false;

    return true;
}
//---------------------------------------------------------------------------
#if defined(_DEBUG)
//---------------------------------------------------------------------------
void NSBTextureStage::Dump(FILE* pf)
{
    NSBUtility::Dump(pf, true, "TextureStage %s\n", m_pszName);
    NSBUtility::IndentInsert();

    NSBUtility::Dump(pf, true, "Stage         = %d\n", m_uiStage);
    NSBUtility::Dump(pf, true, "Texture Flags = 0x%08x\n", m_uiTextureFlags);

    if (m_pkTextureStageGroup)
    {
        NSBUtility::Dump(pf, true, "TextureStageGroup\n");
        NSBUtility::IndentInsert();
        m_pkTextureStageGroup->Dump(pf, NSBStateGroup::DUMP_STAGESTATES);
        NSBUtility::IndentRemove();
    }
    else
    {
        NSBUtility::Dump(pf, true, "***  NO STAGE GROUP ***\n");
    }

    if (m_pkSamplerStageGroup)
    {
        NSBUtility::Dump(pf, true, "SamplerStageGroup\n");
        NSBUtility::IndentInsert();
        m_pkSamplerStageGroup->Dump(pf, NSBStateGroup::DUMP_SAMPLERSTATES);
        NSBUtility::IndentRemove();
    }
    else
    {
        NSBUtility::Dump(pf, true, "**  NO SAMPLER GROUP **\n");
    }

    NSBUtility::Dump(pf, true, "TextureTransform ");
    if (m_bTextureTransform)
        NSBUtility::Dump(pf, false, "ENABLE\n");
    else
        NSBUtility::Dump(pf, false, "DISABLED\n");

    NSBUtility::IndentRemove();
}
//---------------------------------------------------------------------------
#endif  //#if defined(_DEBUG)
//---------------------------------------------------------------------------
