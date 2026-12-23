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

#include "NSBPass.h"
#include "NSBStateGroup.h"
#include "NSBTextureStage.h"
#include "NSBUtility.h"
#include "NSBShader.h"

#include <NiD3DUtility.h>
#include <NiD3DPass.h>
#include <NiD3DRendererHeaders.h>

//---------------------------------------------------------------------------
NSBPass::NSBPass() :
    m_pcName(0), 
    m_pkRenderStateGroup(0), 
    m_pkPixelConstantMap(0), 
    m_pkVertexConstantMap(0), 
    m_pcPixelShaderProgramFileXBox(0), 
    m_pcPixelShaderProgramFileDX8(0), 
    m_pcPixelShaderProgramFileDX9(0), 
    m_pcPSProgramEntryPoint(0),
    m_pcPSProgramTarget(0),
    m_pcVertexShaderProgramFileXBox(0),
    m_pcVertexShaderProgramFileDX8(0),
    m_pcVertexShaderProgramFileDX9(0),
    m_pcVSProgramEntryPoint(0),
    m_pcVSProgramTarget(0),
    m_bSoftwareVP(false)
{
    m_akStages.RemoveAll();
}
//---------------------------------------------------------------------------
NSBPass::~NSBPass()
{
    delete [] m_pcName;
    delete m_pkRenderStateGroup;
    delete m_pkPixelConstantMap;
    delete m_pkVertexConstantMap;
    delete [] m_pcPixelShaderProgramFileXBox;
    delete [] m_pcPixelShaderProgramFileDX8;
    delete [] m_pcPixelShaderProgramFileDX9;
    delete [] m_pcPSProgramEntryPoint;
    delete [] m_pcPSProgramTarget;
    delete [] m_pcVertexShaderProgramFileXBox;
    delete [] m_pcVertexShaderProgramFileDX8;
    delete [] m_pcVertexShaderProgramFileDX9;
    delete [] m_pcVSProgramEntryPoint;
    delete [] m_pcVSProgramTarget;

    // Clean up the Stagees
    NSBTextureStage* pkStage;
    unsigned int uiSize = m_akStages.GetSize();
    for (unsigned int ui = 0; ui < uiSize; ui++)
    {
        pkStage = m_akStages.GetAt(ui);
        if (pkStage)
        {
            delete pkStage;
            m_akStages.SetAt(ui, 0);
        }
    }

    m_akStages.RemoveAll();
}
//---------------------------------------------------------------------------
void NSBPass::SetName(const char* pcName)
{
    NiD3DUtility::SetString(m_pcName, pcName);
}
//---------------------------------------------------------------------------
NSBStateGroup* NSBPass::GetRenderStateGroup()
{
    if (m_pkRenderStateGroup == 0)
        m_pkRenderStateGroup = new NSBStateGroup();

    return m_pkRenderStateGroup;
}
//---------------------------------------------------------------------------
void NSBPass::SetPixelShaderProgramFileXBox(const char* pcProgramFileName)
{
    NiD3DUtility::SetString(m_pcPixelShaderProgramFileXBox, 
        pcProgramFileName);
}
//---------------------------------------------------------------------------
void NSBPass::SetPixelShaderProgramFileDX8(const char* pcProgramFileName)
{
    NiD3DUtility::SetString(m_pcPixelShaderProgramFileDX8, 
        pcProgramFileName);
}
//---------------------------------------------------------------------------
void NSBPass::SetPixelShaderProgramFileDX9(const char* pcProgramFileName)
{
    NiD3DUtility::SetString(m_pcPixelShaderProgramFileDX9, 
        pcProgramFileName);
}
//---------------------------------------------------------------------------
void NSBPass::SetPixelShaderProgramEntryPoint(const char* pcEntryPoint)
{
    NiD3DUtility::SetString(m_pcPSProgramEntryPoint, pcEntryPoint);
}
//---------------------------------------------------------------------------
void NSBPass::SetPixelShaderProgramShaderTarget(const char* pcShaderTarget)
{
    NiD3DUtility::SetString(m_pcPSProgramTarget, pcShaderTarget);
}
//---------------------------------------------------------------------------
void NSBPass::SetVertexShaderProgramFileXBox(const char* pcProgramFileName)
{
    NiD3DUtility::SetString(m_pcVertexShaderProgramFileXBox, 
        pcProgramFileName);
}
//---------------------------------------------------------------------------
void NSBPass::SetVertexShaderProgramFileDX8(const char* pcProgramFileName)
{
    NiD3DUtility::SetString(m_pcVertexShaderProgramFileDX8, 
        pcProgramFileName);
}
//---------------------------------------------------------------------------
void NSBPass::SetVertexShaderProgramFileDX9(const char* pcProgramFileName)
{
    NiD3DUtility::SetString(m_pcVertexShaderProgramFileDX9, 
        pcProgramFileName);
}
//---------------------------------------------------------------------------
void NSBPass::SetVertexShaderProgramEntryPoint(const char* pcEntryPoint)
{
    NiD3DUtility::SetString(m_pcVSProgramEntryPoint, pcEntryPoint);
}
//---------------------------------------------------------------------------
void NSBPass::SetVertexShaderProgramShaderTarget(const char* pcShaderTarget)
{
    NiD3DUtility::SetString(m_pcVSProgramTarget, pcShaderTarget);
}
//---------------------------------------------------------------------------
NSBConstantMap* NSBPass::GetPixelConstantMap()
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
NSBConstantMap* NSBPass::GetVertexConstantMap()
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
unsigned int NSBPass::GetStageCount()
{
    return m_akStages.GetSize();
}
//---------------------------------------------------------------------------
NSBTextureStage* NSBPass::GetStage(unsigned int uiIndex, bool bCreate)
{
    NSBTextureStage* pkStage = 0;
    
    if (m_akStages.GetSize() > uiIndex)
        pkStage = m_akStages.GetAt(uiIndex);
    if (!pkStage)
    {
        if (bCreate)
        {
            // Create all stages up to new one, to ensure 
            // stage array is packed
            m_akStages.SetSize(uiIndex + 1);
            for (unsigned int i = m_akStages.GetSize(); i <= uiIndex; i++)
            {
                pkStage = new NSBTextureStage();
                assert(pkStage);

                pkStage->SetStage(i);

                m_akStages.SetAt(i, pkStage);
            }
        }
    }

    return pkStage;
}
//---------------------------------------------------------------------------
bool NSBPass::SetupNiD3DPass(NiD3DPass& kPass, NiShaderDesc* pkShaderDesc)
{
    // Convert the NSB representation to a run-time NiD3DPass

    // RenderStateGroup
    NiD3DRenderStateGroup* pkRSGroup = 0;
    if (m_pkRenderStateGroup)
    {
        if (m_pkRenderStateGroup->GetStateCount())
        {
//            pkRSGroup = new NiD3DRenderStateGroup();
//            NiD3DRenderer* pkRenderer = NSBUtility::GetRenderer();
//            pkRSGroup = pkRenderer->AllocateRenderStateGroup();
            pkRSGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup();
            assert(pkRSGroup);

            if (!m_pkRenderStateGroup->SetupRenderStateGroup(*pkRSGroup))
            {
                delete pkRSGroup;
                return false;
            }
        }
    }
    kPass.SetRenderStateGroup(pkRSGroup);

    // Setup the 'local' constant mappings
    // Pixel
    if (m_pkPixelConstantMap)
    {
        kPass.SetPixelConstantMap(
            m_pkPixelConstantMap->GetD3DSCM_Pixel(kPass.GetD3DRenderer(), 
            pkShaderDesc));
    }
    else
    {
        kPass.SetPixelConstantMap(0);
    }

    // Vertex
    if (m_pkVertexConstantMap)
    {
        kPass.SetVertexConstantMap(
            m_pkVertexConstantMap->GetD3DSCM_Vertex(kPass.GetD3DRenderer(), 
            pkShaderDesc));
    }
    else
    {
        kPass.SetVertexConstantMap(0);
    }

    // Shader Programs
#if defined(_XBOX)
    kPass.SetVertexShaderProgramFileName(m_pcVertexShaderProgramFileXBox);
    kPass.SetPixelShaderProgramFileName(m_pcPixelShaderProgramFileXBox);
#elif defined(_DX8)
    kPass.SetVertexShaderProgramFileName(m_pcVertexShaderProgramFileDX8);
    kPass.SetPixelShaderProgramFileName(m_pcPixelShaderProgramFileDX8);
#elif defined(_DX9)
    kPass.SetVertexShaderProgramFileName(m_pcVertexShaderProgramFileDX9);
    kPass.SetPixelShaderProgramFileName(m_pcPixelShaderProgramFileDX9);
#endif  //#if defined(_XBOX)
    kPass.SetVertexShaderProgramEntryPoint(m_pcVSProgramEntryPoint);
    kPass.SetVertexShaderProgramShaderTarget(m_pcVSProgramTarget);
    kPass.SetPixelShaderProgramEntryPoint(m_pcPSProgramEntryPoint);
    kPass.SetPixelShaderProgramShaderTarget(m_pcPSProgramTarget);

    kPass.SetSoftwareVertexProcessing(m_bSoftwareVP);

    NSBTextureStage* pkStage;
    unsigned int uiStageCount = m_akStages.GetSize();
    if (uiStageCount > NiD3DPass::ms_uiMaxSamplers)
        return false;

    for (unsigned int ui = 0; ui < uiStageCount; ui++)
    {
        pkStage = m_akStages.GetAt(ui);
        if (pkStage)
        {
            NiD3DTextureStagePtr spD3DStage = kPass.GetStage(ui);
            if (!spD3DStage)
            {
                spD3DStage = new NiD3DTextureStage();
                assert(spD3DStage);
            }

            if (!pkStage->SetupD3DTextureStage(*spD3DStage))
            {
                return false;
            }
            
            kPass.SetStage(ui, spD3DStage);
        }
    }

    return true;
}
//---------------------------------------------------------------------------
bool NSBPass::SaveBinary(NiBinaryStream& kStream)
{
    if (!NiD3DUtility::WriteString(kStream, m_pcName))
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

    if (!NSBUtility::SaveBinaryStateGroup(kStream, m_pkRenderStateGroup))
        return false;
    if (!SaveBinaryPixelShaderProgram(kStream))
        return false;
    if (!NSBUtility::SaveBinaryConstantMap(kStream, m_pkPixelConstantMap))
        return false;
    if (!SaveBinaryVertexShaderProgram(kStream))
        return false;
    if (!NSBUtility::SaveBinaryConstantMap(kStream, m_pkVertexConstantMap))
        return false;
    if (!NiD3DUtility::WriteUInt(kStream, (unsigned int)m_bSoftwareVP))
        return false;
    if (!SaveBinaryStages(kStream))
        return false;
    return true;
}
//---------------------------------------------------------------------------
bool NSBPass::LoadBinary(NiBinaryStream& kStream)
{
    if (!NiD3DUtility::AllocateAndReadString(kStream, m_pcName))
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

    delete m_pkRenderStateGroup;
    m_pkRenderStateGroup = 0;
    if (!NSBUtility::LoadBinaryStateGroup(kStream, m_pkRenderStateGroup))
        return false;
    
    if (!LoadBinaryPixelShaderProgram(kStream))
        return false;

    delete m_pkPixelConstantMap;
    m_pkPixelConstantMap = 0;
    if (!NSBUtility::LoadBinaryConstantMap(kStream, m_pkPixelConstantMap))
        return false;

    if (!LoadBinaryVertexShaderProgram(kStream))
        return false;

    delete m_pkVertexConstantMap;
    m_pkVertexConstantMap = 0;
    if (!NSBUtility::LoadBinaryConstantMap(kStream, m_pkVertexConstantMap))
        return false;

    unsigned int uiSoftwareVP = 0;
    if (!NiD3DUtility::ReadUInt(kStream, uiSoftwareVP))
        return false;
    m_bSoftwareVP = (uiSoftwareVP != 0);

    if (!LoadBinaryStages(kStream))
        return false;

    return true;
}
//---------------------------------------------------------------------------
bool NSBPass::SaveBinaryPixelShaderProgram(NiBinaryStream& kStream)
{
    if (!NiD3DUtility::WriteString(kStream, m_pcPixelShaderProgramFileXBox))
        return false;
    if (!NiD3DUtility::WriteString(kStream, m_pcPixelShaderProgramFileDX8))
        return false;
    if (!NiD3DUtility::WriteString(kStream, m_pcPixelShaderProgramFileDX9))
        return false;
    if (!NiD3DUtility::WriteString(kStream, m_pcPSProgramEntryPoint))
        return false;
    if (!NiD3DUtility::WriteString(kStream, m_pcPSProgramTarget))
        return false;
    return true;
}
//---------------------------------------------------------------------------
bool NSBPass::SaveBinaryVertexShaderProgram(NiBinaryStream& kStream)
{
    if (!NiD3DUtility::WriteString(kStream, m_pcVertexShaderProgramFileXBox))
        return false;
    if (!NiD3DUtility::WriteString(kStream, m_pcVertexShaderProgramFileDX8))
        return false;
    if (!NiD3DUtility::WriteString(kStream, m_pcVertexShaderProgramFileDX9))
        return false;
    if (!NiD3DUtility::WriteString(kStream, m_pcVSProgramEntryPoint))
        return false;
    if (!NiD3DUtility::WriteString(kStream, m_pcVSProgramTarget))
        return false;
    return true;
}
//---------------------------------------------------------------------------
bool NSBPass::SaveBinaryStages(NiBinaryStream& kStream)
{
    unsigned int uiCount = m_akStages.GetEffectiveSize();

    if (!NiD3DUtility::WriteUInt(kStream, uiCount))
        return false;

    unsigned int uiTestCount = 0;
    NSBTextureStage* pkStage;
    for (unsigned int ui = 0; ui < m_akStages.GetSize(); ui++)
    {
        pkStage = m_akStages.GetAt(ui);
        if (pkStage)
        {
            if (!pkStage->SaveBinary(kStream))
                return false;
            uiTestCount++;
        }
    }

    if (uiTestCount != uiCount)
        return false;

    return true;
}
//---------------------------------------------------------------------------
bool NSBPass::LoadBinaryPixelShaderProgram(NiBinaryStream& kStream)
{
    if (NSBShader::GetReadVersion() == 0x00010001)
    {
        // Version 1.1 only had a single shader file name
        if (!NiD3DUtility::AllocateAndReadString(kStream, 
            m_pcPixelShaderProgramFileXBox))
        {
            return false;
        }
        NiD3DUtility::SetString(m_pcPixelShaderProgramFileDX8, 
            m_pcPixelShaderProgramFileXBox);
        NiD3DUtility::SetString(m_pcPixelShaderProgramFileDX9, 
            m_pcPixelShaderProgramFileXBox);
    }
    else
    {
        if (!NiD3DUtility::AllocateAndReadString(kStream, 
            m_pcPixelShaderProgramFileXBox))
        {
            return false;
        }
        if (!NiD3DUtility::AllocateAndReadString(kStream, 
            m_pcPixelShaderProgramFileDX8))
        {
            return false;
        }
        if (!NiD3DUtility::AllocateAndReadString(kStream, 
            m_pcPixelShaderProgramFileDX9))
        {
            return false;
        }
    }

    if (NSBShader::GetReadVersion() == 0x00010001)
    {
        // Version 1.1 didn't have entry points or targets.
    }
    else
    {
        if (!NiD3DUtility::AllocateAndReadString(kStream, 
            m_pcPSProgramEntryPoint))
        {
            return false;
        }
        if (!NiD3DUtility::AllocateAndReadString(kStream, 
            m_pcPSProgramTarget))
        {
            return false;
        }
    }

    return true;
}
//---------------------------------------------------------------------------
bool NSBPass::LoadBinaryVertexShaderProgram(NiBinaryStream& kStream)
{
    if (NSBShader::GetReadVersion() == 0x00010001)
    {
        // Version 1.1 only had a single shader file name
        if (!NiD3DUtility::AllocateAndReadString(kStream, 
            m_pcVertexShaderProgramFileXBox))
        {
            return false;
        }
        NiD3DUtility::SetString(m_pcVertexShaderProgramFileDX8, 
            m_pcVertexShaderProgramFileXBox);
        NiD3DUtility::SetString(m_pcVertexShaderProgramFileDX9, 
            m_pcVertexShaderProgramFileXBox);
    }
    else
    {
        if (!NiD3DUtility::AllocateAndReadString(kStream, 
            m_pcVertexShaderProgramFileXBox))
        {
            return false;
        }
        if (!NiD3DUtility::AllocateAndReadString(kStream, 
            m_pcVertexShaderProgramFileDX8))
        {
            return false;
        }
        if (!NiD3DUtility::AllocateAndReadString(kStream, 
            m_pcVertexShaderProgramFileDX9))
        {
            return false;
        }
    }

    if (!NiD3DUtility::AllocateAndReadString(kStream, 
        m_pcVSProgramEntryPoint))
    {
        return false;
    }
    if (!NiD3DUtility::AllocateAndReadString(kStream, m_pcVSProgramTarget))
        return false;
    return true;
}
//---------------------------------------------------------------------------
bool NSBPass::LoadBinaryStages(NiBinaryStream& kStream)
{
    unsigned int uiCount;

    if (!NiD3DUtility::ReadUInt(kStream, uiCount))
        return false;

    m_akStages.SetSize(uiCount);

    NSBTextureStage* pkStage;
    for (unsigned int ui = 0; ui < uiCount; ui++)
    {
        pkStage = new NSBTextureStage();
        assert(pkStage);

        if (!pkStage->LoadBinary(kStream))
            return false;

        assert (ui == pkStage->GetStage());
        m_akStages.SetAt(ui, pkStage);
    }

    return true;
}
//---------------------------------------------------------------------------
#if defined(_DEBUG)
//---------------------------------------------------------------------------
void NSBPass::Dump(FILE* pf)
{
    NSBUtility::Dump(pf, true, "Pass %s\n", m_pcName);
    NSBUtility::IndentInsert();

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

    NSBUtility::Dump(pf, true, "\n");
    NSBUtility::Dump(pf, true, "PixelShader Program File (Xbox): %s\n", 
        m_pcPixelShaderProgramFileXBox);
    NSBUtility::Dump(pf, true, "PixelShader Program File (DX8) : %s\n", 
        m_pcPixelShaderProgramFileDX8);
    NSBUtility::Dump(pf, true, "PixelShader Program File (DX9) : %s\n", 
        m_pcPixelShaderProgramFileDX9);

    NSBUtility::Dump(pf, true, "\n");
    NSBUtility::Dump(pf, true, "PixelShader Program Entry Point: %s\n", 
        m_pcPSProgramEntryPoint);

    NSBUtility::Dump(pf, true, "\n");
    NSBUtility::Dump(pf, true, "PixelShader Program Shader Target: %s\n", 
        m_pcPSProgramTarget);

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

    NSBUtility::Dump(pf, true, "\n");
    NSBUtility::Dump(pf, true, "VertexShader Program File (Xbox): %s\n", 
        m_pcVertexShaderProgramFileXBox);
    NSBUtility::Dump(pf, true, "VertexShader Program File (DX8) : %s\n", 
        m_pcVertexShaderProgramFileDX8);
    NSBUtility::Dump(pf, true, "VertexShader Program File (DX9) : %s\n", 
        m_pcVertexShaderProgramFileDX9);

    NSBUtility::Dump(pf, true, "\n");
    NSBUtility::Dump(pf, true, "VertexShader Program Entry Point: %s\n", 
        m_pcVSProgramEntryPoint);

    NSBUtility::Dump(pf, true, "\n");
    NSBUtility::Dump(pf, true, "VertexShader Program Shader Target: %s\n", 
        m_pcVSProgramTarget);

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

    NSBUtility::Dump(pf, true, "\n");
    NSBUtility::Dump(pf, true, "Software Vertex Processing: %s\n", 
        m_bSoftwareVP ? "True" : "False");

    unsigned int uiCount = m_akStages.GetSize();
    NSBUtility::Dump(pf, true, "Stage Count = %d\n", 
        m_akStages.GetEffectiveSize());
    NSBUtility::IndentInsert();
    for (unsigned int ui = 0; ui < uiCount; ui++)
    {
        NSBTextureStage* pkStage = m_akStages.GetAt(ui);
        if (pkStage)
            pkStage->Dump(pf);
    }
    NSBUtility::IndentRemove();

    NSBUtility::IndentRemove();
}
//---------------------------------------------------------------------------
#endif  //#if defined(_DEBUG)
//---------------------------------------------------------------------------
