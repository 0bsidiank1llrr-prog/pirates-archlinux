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

#include "NSBImplementation.h"
#include "NSBPass.h"
#include "NSBUtility.h"
#include "NSBShader.h"

#include <NiD3DUtility.h>
#include <NiBinaryShader.h>
#include <NiD3DRendererHeaders.h>

//---------------------------------------------------------------------------
NSBImplementation::NSBImplementation() :
    m_pszName(0), 
    m_pszDesc(0), 
    m_pszClassName(0), 
    m_uiIndex(0xffffffff), 
    m_pkRequirements(0), 
    m_pkRenderStateGroup(0), 
    m_pszPackingDef(0), 
    m_pkPixelConstantMap(0), 
    m_pkVertexConstantMap(0),
    m_bSoftwareVP(false)
{
    m_akPasses.RemoveAll();
    m_akPasses.SetSize(4);
}
//---------------------------------------------------------------------------
NSBImplementation::~NSBImplementation()
{
    delete m_pkVertexConstantMap;
    delete m_pkPixelConstantMap;
    delete m_pkRenderStateGroup;
    delete m_pkRequirements;
    delete [] m_pszPackingDef;
    delete [] m_pszClassName;
    delete [] m_pszDesc;
    delete [] m_pszName;

    // Clean up the passes
    NSBPass* pkPass;
    unsigned int uiSize = m_akPasses.GetSize();
    for (unsigned int ui = 0; ui < uiSize; ui++)
    {
        pkPass = m_akPasses.GetAt(ui);
        if (pkPass)
        {
            delete pkPass;
            m_akPasses.SetAt(ui, 0);
        }
    }
    m_akPasses.RemoveAll();
}
//---------------------------------------------------------------------------
void NSBImplementation::SetName(const char* pszName)
{
    NiD3DUtility::SetString(m_pszName, pszName);
}
//---------------------------------------------------------------------------
void NSBImplementation::SetDesc(const char* pszDesc)
{
    NiD3DUtility::SetString(m_pszDesc, pszDesc);
}
//---------------------------------------------------------------------------
void NSBImplementation::SetClassName(const char* pszClassName)
{
    NiD3DUtility::SetString(m_pszClassName, pszClassName);
}
//---------------------------------------------------------------------------
void NSBImplementation::SetPackingDef(const char* pszPackingDef)
{
    NiD3DUtility::SetString(m_pszPackingDef, pszPackingDef);
}
//---------------------------------------------------------------------------
NSBRequirements* NSBImplementation::GetRequirements()
{
    if (m_pkRequirements == 0)
        m_pkRequirements = new NSBRequirements();

    return m_pkRequirements;
}
//---------------------------------------------------------------------------
NSBStateGroup* NSBImplementation::GetRenderStateGroup()
{
    if (m_pkRenderStateGroup == 0)
        m_pkRenderStateGroup = new NSBStateGroup();

    return m_pkRenderStateGroup;
}
//---------------------------------------------------------------------------
NSBConstantMap* NSBImplementation::GetPixelConstantMap()
{
    if (m_pkPixelConstantMap == 0)
    {
        m_pkPixelConstantMap = new NSBConstantMap();
        assert(m_pkPixelConstantMap);
        m_pkPixelConstantMap->SetUsage(
            NiD3DShaderConstantMap::SCM_USAGE_PIXEL);
    }

    return m_pkPixelConstantMap;
}
//---------------------------------------------------------------------------
NSBConstantMap* NSBImplementation::GetVertexConstantMap()
{
    if (m_pkVertexConstantMap == 0)
    {
        m_pkVertexConstantMap = new NSBConstantMap();
        assert(m_pkVertexConstantMap);
        m_pkVertexConstantMap->SetUsage(
            NiD3DShaderConstantMap::SCM_USAGE_VERTEX);
    }

    return m_pkVertexConstantMap;
}
//---------------------------------------------------------------------------
unsigned int NSBImplementation::GetPassCount()
{
    return m_akPasses.GetEffectiveSize();
}
//---------------------------------------------------------------------------
NSBPass* NSBImplementation::GetPass(unsigned int uiIndex, bool bCreate)
{
    NSBPass* pkPass = 0;
    
    if (m_akPasses.GetSize() > uiIndex)
        pkPass = m_akPasses.GetAt(uiIndex);
    if (!pkPass)
    {
        if (bCreate)
        {
            pkPass = new NSBPass();
            assert(pkPass);

            m_akPasses.SetAtGrow(uiIndex, pkPass);
        }
    }

    return pkPass;
}
//---------------------------------------------------------------------------
bool NSBImplementation::SaveBinary(NiBinaryStream& kStream)
{
    if (!NiD3DUtility::WriteString(kStream, m_pszName))
        return false;
    if (!NiD3DUtility::WriteString(kStream, m_pszDesc))
        return false;
    // Version 1.5 added a user-defined class name to the implementation
    if (!NiD3DUtility::WriteString(kStream, m_pszClassName))
        return false;
    if (!NiD3DUtility::WriteUInt(kStream, m_uiIndex))
        return false;
    if (!SaveBinaryRequirements(kStream))
        return false;

    // Version 1.6 added support for user-defined data...
    unsigned int uiUDDSetPresent = 0;
    if (m_spUserDefinedDataSet)
    {
        uiUDDSetPresent = 1;
        NiD3DUtility::WriteUInt(kStream, uiUDDSetPresent);
        if (!m_spUserDefinedDataSet->SaveBinary(kStream))
            return false;
    }
    else
    {
        NiD3DUtility::WriteUInt(kStream, uiUDDSetPresent);
    }

    if (!SaveBinaryPackingDef(kStream))
        return false;
    if (!NSBUtility::SaveBinaryStateGroup(kStream, m_pkRenderStateGroup))
        return false;
    if (!NSBUtility::SaveBinaryConstantMap(kStream, m_pkPixelConstantMap))
        return false;
    if (!NSBUtility::SaveBinaryConstantMap(kStream, m_pkVertexConstantMap))
        return false;
    if (!SaveBinaryPasses(kStream))
        return false;
    if (!NiD3DUtility::WriteUInt(kStream, (unsigned int)m_bSoftwareVP))
        return false;
    return true;
}
//---------------------------------------------------------------------------
bool NSBImplementation::LoadBinary(NiBinaryStream& kStream)
{
    if (!NiD3DUtility::AllocateAndReadString(kStream, m_pszName))
        return false;
    if (!NiD3DUtility::AllocateAndReadString(kStream, m_pszDesc))
        return false;
    if (NSBShader::GetReadVersion() >= 0x00010005)
    {
        // Version 1.5 added support for user-defined class names
        if (!NiD3DUtility::AllocateAndReadString(kStream, m_pszClassName))
            return false;
    }
    if (!NiD3DUtility::ReadUInt(kStream, m_uiIndex))
        return false;
    if (!LoadBinaryRequirements(kStream))
        return false;

    // Version 1.6 added support for user-defined data...
    if (NSBShader::GetReadVersion() >= 0x00010006)
    {
        unsigned int uiUDDSetPresent;
        if (!NiD3DUtility::ReadUInt(kStream, uiUDDSetPresent))
            return false;
        if (uiUDDSetPresent)
        {
            m_spUserDefinedDataSet = new NSBUserDefinedDataSet();
            assert(m_spUserDefinedDataSet);
            if (!m_spUserDefinedDataSet->LoadBinary(kStream))
                return false;
        }
        else
        {
            m_spUserDefinedDataSet = 0;
        }
    }

    if (!LoadBinaryPackingDef(kStream))
        return false;

    delete m_pkRenderStateGroup;
    m_pkRenderStateGroup = 0;
    if (!NSBUtility::LoadBinaryStateGroup(kStream, m_pkRenderStateGroup))
        return false;
    
    delete m_pkPixelConstantMap;
    m_pkPixelConstantMap = 0;
    if (!NSBUtility::LoadBinaryConstantMap(kStream, m_pkPixelConstantMap))
        return false;

    delete m_pkVertexConstantMap;
    m_pkVertexConstantMap = 0;
    if (!NSBUtility::LoadBinaryConstantMap(kStream, m_pkVertexConstantMap))
        return false;
    
    if (!LoadBinaryPasses(kStream))
        return false;

    // Version 1.7 added better support for software vertex processing
    if (NSBShader::GetReadVersion() >= 0x00010007)
    {
        unsigned int uiSoftwareVP = 0;
        if (!NiD3DUtility::ReadUInt(kStream, uiSoftwareVP))
            return false;
        m_bSoftwareVP = (uiSoftwareVP != 0);
    }
    else
    {
        m_bSoftwareVP = false;
    }

    return true;
}
//---------------------------------------------------------------------------
bool NSBImplementation::SetupNiBinaryShader(NiBinaryShader& kShader, 
    NiShaderDesc* pkShaderDesc)
{
    // Requirements
    if (m_pkRequirements)
    {
        kShader.SetUsesNiRenderState(
            m_pkRequirements->UsesNiRenderState());
        kShader.SetUsesNiLightState(
            m_pkRequirements->UsesNiLightState());
        kShader.SetBonesPerPartition(
            m_pkRequirements->GetBonesPerPartition());
        kShader.SetBinormalTangentMethod(
            m_pkRequirements->GetBinormalTangentMethod());
        kShader.SetBoneMatrixRegisters(
            m_pkRequirements->GetBoneMatrixRegisters());
        kShader.SetBoneCalcMethod(
            m_pkRequirements->GetBoneCalcMethod());
    }
    else
    {
        kShader.SetUsesNiRenderState(false);
        kShader.SetUsesNiLightState(false);
        kShader.SetBonesPerPartition(0);
        kShader.SetBinormalTangentMethod(NiGeometryData::NBT_METHOD_NONE);
        kShader.SetBoneMatrixRegisters(0);
        kShader.SetBoneCalcMethod(NiBinaryShader::BONECALC_SKIN);
    }

    // Setup the 'global' constant mappings
    // Pixel
    if (m_pkPixelConstantMap)
    {
        kShader.SetPixelConstantMap(
            m_pkPixelConstantMap->GetD3DSCM_Pixel(kShader.GetD3DRenderer(),
            pkShaderDesc));
    }
    else
    {
        kShader.SetPixelConstantMap(0);
    }

    // Vertex
    if (m_pkVertexConstantMap)
    {
        kShader.SetVertexConstantMap(
            m_pkVertexConstantMap->GetD3DSCM_Vertex(kShader.GetD3DRenderer(),
            pkShaderDesc));
    }
    else
    {
        kShader.SetVertexConstantMap(0);
    }

    // 'Global' render states
    NiD3DRenderStateGroup* pkRSGroup = 0;
    if (m_pkRenderStateGroup)
    {
        if (m_pkRenderStateGroup->GetStateCount())
        {
            pkRSGroup = new NiD3DRenderStateGroup();
            
            assert(pkRSGroup);

            if (!m_pkRenderStateGroup->SetupRenderStateGroup(*pkRSGroup))
            {
                delete pkRSGroup;
                pkRSGroup = 0;
                return false;
            }
        }
    }
    kShader.SetRenderStateGroup(pkRSGroup);

    // Now, create the passes
    NSBPass* pkNSBPass;
    NiD3DPassPtr spPass;
    unsigned int uiCurrPass = 0;
    unsigned int uiPassCount = m_akPasses.GetSize();
    for (unsigned int ui = 0; ui < uiPassCount; ui++)
    {
        pkNSBPass = m_akPasses.GetAt(ui);
        if (pkNSBPass)
        {
            if (m_bSoftwareVP)
                pkNSBPass->SetSoftwareVertexProcessing(true);

            spPass = new NiD3DPass();
            if (!pkNSBPass->SetupNiD3DPass(*spPass, pkShaderDesc))
            {
                // FAILED!
                return false;
            }
            else
            {
                kShader.InsertPass(uiCurrPass, spPass);
                uiCurrPass++;
            }
        }
    }

    return true;
}
//---------------------------------------------------------------------------
bool NSBImplementation::SaveBinaryRequirements(NiBinaryStream& kStream)
{
    unsigned int uiValue;

    if (m_pkRequirements)
    {
        uiValue = 1;
        if (!NiD3DUtility::WriteUInt(kStream, uiValue))
            return false;

        if (!m_pkRequirements->SaveBinary(kStream))
            return false;
    }
    else
    {
        uiValue = 0;
        if (!NiD3DUtility::ReadUInt(kStream, uiValue))
            return false;
    }

    return true;
}
//---------------------------------------------------------------------------
bool NSBImplementation::SaveBinaryPackingDef(NiBinaryStream& kStream)
{
    if (!NiD3DUtility::WriteString(kStream, m_pszPackingDef))
        return false;

    return true;
}
//---------------------------------------------------------------------------
bool NSBImplementation::SaveBinaryPasses(NiBinaryStream& kStream)
{
    unsigned int uiCount = m_akPasses.GetEffectiveSize();

    if (!NiD3DUtility::WriteUInt(kStream, uiCount))
        return false;

    unsigned int uiTestCount = 0;
    NSBPass* pkPass;
    for (unsigned int ui = 0; ui < m_akPasses.GetSize(); ui++)
    {
        pkPass = m_akPasses.GetAt(ui);
        if (pkPass)
        {
            if (!pkPass->SaveBinary(kStream))
                return false;
            uiTestCount++;
        }
    }

    if (uiTestCount != uiCount)
        return false;

    return true;
}
//---------------------------------------------------------------------------
bool NSBImplementation::LoadBinaryRequirements(NiBinaryStream& kStream)
{
    unsigned int uiValue;

    if (!NiD3DUtility::ReadUInt(kStream, uiValue))
        return false;

    if (uiValue == 1)
    {
        m_pkRequirements = new NSBRequirements();
        assert(m_pkRequirements);

        if (!m_pkRequirements->LoadBinary(kStream))
            return false;
    }

    return true;
}
//---------------------------------------------------------------------------
bool NSBImplementation::LoadBinaryPackingDef(NiBinaryStream& kStream)
{
    if (!NiD3DUtility::AllocateAndReadString(kStream, m_pszPackingDef))
        return false;

    return true;
}
//---------------------------------------------------------------------------
bool NSBImplementation::LoadBinaryPasses(NiBinaryStream& kStream)
{
    unsigned int uiCount;

    if (!NiD3DUtility::ReadUInt(kStream, uiCount))
        return false;

    m_akPasses.SetSize(uiCount);

    NSBPass* pkPass;
    for (unsigned int ui = 0; ui < uiCount; ui++)
    {
        pkPass = new NSBPass();
        assert(pkPass);

        if (!pkPass->LoadBinary(kStream))
            return false;

        m_akPasses.SetAt(ui, pkPass);

        // If any pass requires SW Vertex processing, then the entire
        // implementation does.
        if (pkPass->GetSoftwareVertexProcessing())
            m_pkRequirements->SetSoftwareVPRequired(true);
    }

    return true;
}
//---------------------------------------------------------------------------
#if defined(_DEBUG)
//---------------------------------------------------------------------------
void NSBImplementation::Dump(FILE* pf)
{
    NSBUtility::Dump(pf, true, "Implementation %2d - %s\n", m_uiIndex, 
        m_pszName);

    NSBUtility::IndentInsert();
    
    NSBUtility::Dump(pf, true, "Desc: %s", m_pszDesc);
    NSBUtility::Dump(pf, false, "\n");

    NSBUtility::Dump(pf, true, "ClassName: %s", m_pszClassName);
    NSBUtility::Dump(pf, false, "\n");

    NSBUtility::Dump(pf, true, "ClassName: %s", m_pszClassName);
    NSBUtility::Dump(pf, false, "\n");

    NSBUtility::Dump(pf, true, "Software Vertex Processing: %s\n", 
        m_bSoftwareVP ? "True" : "False");
    NSBUtility::Dump(pf, true, "\n");

    if (m_pkRequirements)
        m_pkRequirements->Dump(pf);
    else
        NSBUtility::Dump(pf, true, "*** NO REQUIREMENTS ***\n");

    NSBUtility::Dump(pf, true, "PackingDef: %s\n", m_pszPackingDef);

    if (m_pkRenderStateGroup)
    {
        NSBUtility::Dump(pf, true, "RenderStateGroup\n");
        NSBUtility::IndentInsert();
        m_pkRenderStateGroup->Dump(pf, NSBStateGroup::DUMP_RENDERSTATES);
        NSBUtility::IndentRemove();
    }
    else
    {
        NSBUtility::Dump(pf, true, "***   NO RS GROUP   ***\n");
    }

    if (m_pkPixelConstantMap)
    {
        NSBUtility::Dump(pf, true, "PixelConstantMap\n");
        NSBUtility::IndentInsert();
        m_pkPixelConstantMap->Dump(pf);
        NSBUtility::IndentRemove();
    }
    else
    {
        NSBUtility::Dump(pf, true, "***  NO PIXEL CMAP  ***\n");
    }

    if (m_pkVertexConstantMap)
    {
        NSBUtility::Dump(pf, true, "VertexConstantMap\n");
        NSBUtility::IndentInsert();
        m_pkVertexConstantMap->Dump(pf);
        NSBUtility::IndentRemove();
    }
    else
    {
        NSBUtility::Dump(pf, true, "*** NO VERTEX CMAP  ***\n");
    }

    unsigned int uiCount = m_akPasses.GetSize();
    NSBUtility::Dump(pf, true, "%d Passes\n", 
        m_akPasses.GetEffectiveSize());
    NSBUtility::IndentInsert();
    for (unsigned int ui = 0; ui < uiCount; ui++)
    {
        NSBPass* pkPass = m_akPasses.GetAt(ui);
        if (pkPass)
            pkPass->Dump(pf);
    }
    NSBUtility::IndentRemove();

    NSBUtility::IndentRemove();
}
//---------------------------------------------------------------------------
#endif  //#if defined(_DEBUG)
//---------------------------------------------------------------------------
