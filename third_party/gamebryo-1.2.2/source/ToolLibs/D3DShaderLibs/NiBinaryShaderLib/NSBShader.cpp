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

#include "NSBShader.h"
#include "NSBUtility.h"
#include "NSBPass.h"
#include "NSBTextureStage.h"

#include <NiShaderDesc.h>
#include <NiD3DUtility.h>
#include <NiD3DTextureStage.h>
#include <NiD3DRendererHeaders.h>
#include <NiD3DShaderFactory.h>

//---------------------------------------------------------------------------
unsigned int NSBShader::ms_uiReadVersion = NSBShader::NSB_VERSION;
NSBShader::CREATENIBINARYSHADER NSBShader::ms_pfnCreateNiBinaryShader = 
    NSBShader::DefaultCreateNiBinaryShader;
//---------------------------------------------------------------------------
NSBShader::NSBShader() :
    m_pszName(0),
    m_pszDescription(0), 
    m_uiMinPixelShaderVersion(0xffffffff), 
    m_uiMaxPixelShaderVersion(0), 
    m_uiMinVertexShaderVersion(0xffffffff), 
    m_uiMaxVertexShaderVersion(0), 
    m_uiMinUserVersion(0xffffffff), 
    m_uiMaxUserVersion(0), 
    m_uiPlatform(0), 
    m_uiMinPixelShaderVersionRequest(0), 
    m_uiMaxPixelShaderVersionRequest(0), 
    m_uiMinVertexShaderVersionRequest(0), 
    m_uiMaxVertexShaderVersionRequest(0), 
    m_uiMinUserVersionRequest(0), 
    m_uiMaxUserVersionRequest(0), 
    m_uiPlatformRequest(0),
    m_spShaderDesc(0)
{
    m_kPackingDefMap.RemoveAll();
    m_kImplementationArray.RemoveAll();
}
//---------------------------------------------------------------------------
NSBShader::~NSBShader()
{
    NiD3DUtility::Log("Killing NSBShader %s\n", m_pszName);

    m_spShaderDesc = 0;
    delete [] m_pszName;
    delete [] m_pszDescription;

    const char* pszName;
    NiTMapIterator kIter;

    NSBPackingDef* pkPackingDef;
    kIter = m_kPackingDefMap.GetFirstPos();
    while (kIter)
    {
        m_kPackingDefMap.GetNext(kIter, pszName, pkPackingDef);
        if (pkPackingDef)
        {
            delete pkPackingDef;
        }
    }
    m_kPackingDefMap.RemoveAll();

    NSBImplementation* pkImplementation;
    for (unsigned int ui = 0; ui < m_kImplementationArray.GetSize(); ui++)
    {
        pkImplementation = m_kImplementationArray.GetAt(ui);
        if (pkImplementation)
        {
            delete pkImplementation;
            m_kImplementationArray.SetAt(ui, 0);
        }
    }
    m_kImplementationArray.RemoveAll();
}
//---------------------------------------------------------------------------
NiBinaryShader* NSBShader::DefaultCreateNiBinaryShader(
    const char* pacClassName)
{
    if (pacClassName && strcmp(pacClassName, ""))
    {
        NiD3DRenderer::Warning("NSBShader::DefaultCreateNiBinaryShader "
            "called for class name %s\n"
            "   Did you intend to have a callback set for this???\n",
        pacClassName);
    }

    return 0;
}
//---------------------------------------------------------------------------
unsigned int NSBShader::GetPackingDefCount()
{
    return m_kPackingDefMap.GetCount();
}
//---------------------------------------------------------------------------
NSBPackingDef* NSBShader::GetPackingDef(const char* pszName, 
    bool bCreate)
{
    NSBPackingDef* pkPackingDef = 0;

    if (!m_kPackingDefMap.GetAt(pszName, pkPackingDef))
    {
        if (bCreate)
        {
            pkPackingDef = new NSBPackingDef();
            assert(pkPackingDef);

            pkPackingDef->SetName(pszName);
            m_kPackingDefMap.SetAt(pszName, pkPackingDef);
        }
    }

    return pkPackingDef;
}
//---------------------------------------------------------------------------
unsigned int NSBShader::GetImplementationCount()
{
    return m_kImplementationArray.GetEffectiveSize();
}
//---------------------------------------------------------------------------
NSBImplementation* NSBShader::GetImplementation(const char* pszName, 
    bool bCreate, unsigned int uiNextIndex)
{
    NSBImplementation* pkImplementation = 0;

    pkImplementation = GetImplementationByName(pszName);
    if (!pkImplementation)
    {
        if (bCreate)
        {
            pkImplementation = new NSBImplementation();
            assert(pkImplementation);

            pkImplementation->SetName(pszName);
            pkImplementation->SetIndex(uiNextIndex);
            m_kImplementationArray.SetAtGrow(uiNextIndex, pkImplementation);
        }
    }

    return pkImplementation;
}
//---------------------------------------------------------------------------
NSBImplementation* NSBShader::GetImplementationByName(const char* pszName)
{
    unsigned int uiSize = m_kImplementationArray.GetSize();

    NSBImplementation* pkImplementation;
    for (unsigned int ui = 0; ui < uiSize; ui++)
    {
        pkImplementation = m_kImplementationArray.GetAt(ui);
        if (pkImplementation)
        {
            if (strcmp(pkImplementation->GetName(), pszName) == 0)
                return pkImplementation;
        }
    }

    return 0;
}
//---------------------------------------------------------------------------
NSBImplementation* NSBShader::GetImplementationByIndex(unsigned int uiIndex)
{
    return m_kImplementationArray.GetAt(uiIndex);
}
//---------------------------------------------------------------------------
NiBinaryShader* NSBShader::GetD3DShader(NiD3DRenderer* pkRenderer, 
    unsigned int uiImplementation)
{
    NSBImplementation* pkImplementation = 0;

    VersionInfo kVersionInfo;
    SetupVersionInfo(pkRenderer, kVersionInfo);

    if (uiImplementation != NiShader::DEFAULT_IMPLEMENTATION &&
        uiImplementation < m_kImplementationArray.GetSize())
    {
        // Grab the proper implementation
        pkImplementation = m_kImplementationArray.GetAt(uiImplementation);
        if (!IsImplementationValid(pkImplementation, kVersionInfo))
        {
            NiD3DRenderer::Warning("NSBShader::GetD3DShader - %s - "
                "Requested implementation (%d) invalid on operating "
                "hardware.\n", GetName(), uiImplementation);
            pkImplementation = 0;
        }
    }

    if (!pkImplementation)
    {
        // Get the best for the hardware
        pkImplementation = GetBestImplementation(pkRenderer);
        if (!pkImplementation)
        {
            NiD3DRenderer::Warning("NSBShader::GetD3DShader - %s - Unable "
                "to find valid implementation for hardware.\n",
                GetName());
            return 0;
        }
    }

    // This will ALWAYS be set - at least to the default.
    NiBinaryShader* pkShader = ms_pfnCreateNiBinaryShader(
        pkImplementation->GetClassName());
    if (!pkShader)
    {
        pkShader = new NiBinaryShader();
    }
    // We better have a shader by now!
    assert(pkShader);

    pkShader->SetD3DRenderer(pkRenderer);
    pkShader->SetName(GetName());
    pkShader->SetImplementation(uiImplementation);

    pkShader->SetUserDefinedDataSet(m_spUserDefinedDataSet);
    pkShader->SetImplementationUserDefinedDataSet(
        pkImplementation->GetUserDefinedDataSet());
    NSBPass* pkPass;
    for (unsigned int ui = 0; ui < pkImplementation->GetPassCount(); ui++)
    {
        pkPass = pkImplementation->GetPass(ui, false);
        if (pkPass)
        {
            NSBUserDefinedDataSet* pkUDDSet = 
                pkPass->GetUserDefinedDataSet();
            pkShader->SetPassUserDefinedDataSet(ui, pkUDDSet);
        }
    }

    if (!RegisterTextureStageGlobals(pkRenderer, pkImplementation))
    {
        // Determine how to handle the error case
        NiD3DRenderer::Warning("NSBShader::GetD3DShader - %s - Failed "
            "to register global texture stage variables.\n",
            GetName());
    }

    if (!pkImplementation->SetupNiBinaryShader(*pkShader, m_spShaderDesc))
    {
        NiD3DRenderer::Error("NSBShader::GetD3DShader - %s - Failed "
            "to setup the binary shader.\n", GetName());
        delete pkShader;
        return 0;
    }

    // Setup the packing definition
    if (pkImplementation->GetPackingDef())
    {
        NSBPackingDef* pkPackingDef = GetPackingDef(
            pkImplementation->GetPackingDef(), false);
        if (!pkPackingDef)
        {
            NiD3DRenderer::Error("NSBShader::GetD3DShader - %s - Failed "
                "to find packing definition for implementation.\n",
                GetName());
            assert(!"Failed to find packing def!");
            delete pkShader;
            return 0;
        }
        else
        {
            // Use the platform here once we DX8/DX9 are able to compile
            // into a single applciation.
            NiD3DShaderDeclaration* pkShaderDecl = 
                pkPackingDef->GetShaderDeclaration(NiShader::NISHADER_AGNOSTIC,
                    pkRenderer);
            if (!pkShaderDecl)
            {
                NiD3DRenderer::Error("NSBShader::GetD3DShader - %s - "
                    "Failed to convert packing definition to "
                    "NiD3DShaderDeclaration.\n", GetName());
                assert(!"Failed to convert packing def!");
                delete pkShader;
                return 0;
            }

            pkShader->SetShaderDecl(pkShaderDecl);
        }
    }
    else
    {
        pkShader->SetShaderDecl(0);
    }

    if (!ReleaseTextureStageGlobals(pkRenderer, pkImplementation))
    {
        // Determine how to handle the error case
        NiD3DRenderer::Warning("NSBShader::GetD3DShader - %s - Failed "
            "to release global texture stage variables.\n",
            GetName());
    }

    return pkShader;
}
//---------------------------------------------------------------------------
NiShaderDesc* NSBShader::GetShaderDesc()
{
    if (m_spShaderDesc)
        return m_spShaderDesc;

    m_spShaderDesc = new NiShaderDesc();
    assert(m_spShaderDesc);

    m_spShaderDesc->SetName(m_pszName);
    m_spShaderDesc->SetDescription(m_pszDescription);

    m_spShaderDesc->AddPixelShaderVersion(m_uiMinPixelShaderVersion);
    m_spShaderDesc->AddPixelShaderVersion(m_uiMaxPixelShaderVersion);
    m_spShaderDesc->AddVertexShaderVersion(m_uiMinVertexShaderVersion);
    m_spShaderDesc->AddVertexShaderVersion(m_uiMaxVertexShaderVersion);
    m_spShaderDesc->AddUserDefinedVersion(m_uiMinUserVersion);
    m_spShaderDesc->AddUserDefinedVersion(m_uiMaxUserVersion);
    m_spShaderDesc->AddPlatformFlags(m_uiPlatform);

    NiShaderAttributeDesc* pkAttribDesc = m_kAttribTable.GetFirstAttribute();
    while (pkAttribDesc)
    {
        NiShaderAttributeDesc* pkNewDesc = new NiShaderAttributeDesc();
        assert(pkNewDesc);
        
        *pkNewDesc = *pkAttribDesc;

        m_spShaderDesc->AddAttribute(pkNewDesc);

        pkAttribDesc = m_kAttribTable.GetNextAttribute();
    }

    NSBImplementation* pkImplementation;
    m_spShaderDesc->SetNumberOfImplementations(GetImplementationCount());
    for (unsigned int ui = 0; ui < m_kImplementationArray.GetSize(); ui++)
    {
        pkImplementation = m_kImplementationArray.GetAt(ui);
        if (pkImplementation)
        {
            NSBRequirements* pkReqs = pkImplementation->GetRequirements();
            assert(pkReqs);
            // Currently, implementation 0 defines the bones per partition
            // as well as the Binormal Tangent method.
            if (ui == 0)
            {
                m_spShaderDesc->SetBonesPerPartition(
                    pkReqs->GetBonesPerPartition());
                m_spShaderDesc->SetBinormalTangentMethod(
                    pkReqs->GetBinormalTangentMethod());
            }

            NiShaderRequirementDesc* pkReqDesc = 
                new NiShaderRequirementDesc();
            assert(pkReqDesc);

            pkReqDesc->SetName(pkImplementation->GetName());
            pkReqDesc->SetDescription(pkImplementation->GetDesc());
            pkReqDesc->AddPixelShaderVersion(pkReqs->GetPSVersion());
            pkReqDesc->AddVertexShaderVersion(pkReqs->GetVSVersion());
            pkReqDesc->AddUserDefinedVersion(pkReqs->GetUserVersion());
            pkReqDesc->AddPlatformFlags(pkReqs->GetPlatformFlags());
            pkReqDesc->SetBonesPerPartition(pkReqs->GetBonesPerPartition());
            pkReqDesc->SetBinormalTangentMethod(
                pkReqs->GetBinormalTangentMethod());
            pkReqDesc->SetSoftwareVPAcceptable(
                pkReqs->GetSoftwareVPAcceptable());
            pkReqDesc->SetSoftwareVPRequired(
                pkReqs->GetSoftwareVPRequired());
            
            m_spShaderDesc->SetImplementationDescription(ui, pkReqDesc);
        }
    }

    return m_spShaderDesc;
}
//---------------------------------------------------------------------------
void NSBShader::SetName(const char* pszName)
{
    NiD3DUtility::SetString(m_pszName, pszName);
}
//---------------------------------------------------------------------------
void NSBShader::SetDescription(const char* pszDescription)
{
    NiD3DUtility::SetString(m_pszDescription, pszDescription);
}
//---------------------------------------------------------------------------
bool NSBShader::Save(const char* pszFilename)
{
    // Open a binary stream
    NiFile* pkFile = NiFile::GetFile(pszFilename, NiFile::WRITE_ONLY);
    if (!pkFile)
        return false;

    bool bResult = SaveBinary(*pkFile);
    delete pkFile;

    return bResult;
}
//---------------------------------------------------------------------------
bool NSBShader::SaveBinary(NiBinaryStream& kStream)
{
    if (!NiD3DUtility::WriteUInt(kStream, MAGIC_NUMBER))
        return false;

    if (!NiD3DUtility::WriteUInt(kStream, NSB_VERSION))
        return false;

    if (!NiD3DUtility::WriteString(kStream, m_pszName))
        return false;

    if (!NiD3DUtility::WriteString(kStream, m_pszDescription))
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

    if (!m_kGlobalAttribTable.SaveBinary(kStream))
        return false;

    if (!m_kAttribTable.SaveBinary(kStream))
        return false;

    if (!SaveBinaryPackingDefs(kStream))
        return false;

    if (!SaveBinaryImplementations(kStream))
        return false;

    return true;
}
//---------------------------------------------------------------------------
bool NSBShader::Load(const char* pszFilename)
{
    // Open a binary stream
    NiFile* pkFile = NiFile::GetFile(pszFilename, NiFile::READ_ONLY);
    if (!pkFile)
        return false;

    bool bResult = LoadBinary(*pkFile);
    delete pkFile;

#if defined(_DEBUG_DUMP_LOADED_SHADER_)
    if (bResult)
        Dump();
#endif  //#if defined(_DEBUG_DUMP_LOADED_SHADER_)

    return bResult;
}
//---------------------------------------------------------------------------
bool NSBShader::LoadBinary(NiBinaryStream& kStream)
{
    unsigned int uiData;
    if (!NiD3DUtility::ReadUInt(kStream, uiData))
        return false;
    if (uiData != MAGIC_NUMBER)
        return false;

    if (!NiD3DUtility::ReadUInt(kStream, ms_uiReadVersion))
        return false;
    if (ms_uiReadVersion > NSBShader::NSB_VERSION)
        return false;

    if (!NiD3DUtility::AllocateAndReadString(kStream, m_pszName))
        return false;

    if (!NiD3DUtility::AllocateAndReadString(kStream, m_pszDescription))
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

    if (!m_kGlobalAttribTable.LoadBinary(kStream))
        return false;

    if (!m_kAttribTable.LoadBinary(kStream))
        return false;

    if (!LoadBinaryPackingDefs(kStream))
        return false;

    if (!LoadBinaryImplementations(kStream))
        return false;

    return true;
}
//---------------------------------------------------------------------------
bool NSBShader::RegisterTextureStageGlobals(NiD3DRenderer* pkRenderer, 
    NSBImplementation* pkImplementation)
{
    bool bResult = true;

    // If texture stages use any globals for the transform, we need to
    // register them w/ the renderer so that things line up correctly
    // when we are converting them.
    unsigned int uiPassCount = pkImplementation->GetPassCount();
    for (unsigned int ui = 0; ui < uiPassCount; ui++)
    {
        NSBPass* pkPass = pkImplementation->GetPass(ui, false);
        if (pkPass)
        {
            unsigned int uiStageCount = pkPass->GetStageCount();
            for (unsigned int uj = 0; uj < uiStageCount; uj++)
            {
                NSBTextureStage* pkStage = pkPass->GetStage(uj, false);
                if (pkStage)
                {
                    // See if it have a global transformation
                    unsigned int uiFlags = 
                        pkStage->GetTextureTransformFlags();
                    if ((uiFlags & NiD3DTextureStage::TSTTF_SOURCE_MASK) == 
                        NiD3DTextureStage::TSTTF_GLOBAL)
                    {
                        // Grab the entry for the global table
                        NiShaderAttributeDesc* pkDesc = 
                            m_kGlobalAttribTable.GetAttributeByName(
                            (char*)pkStage->GetGlobalName());
                        if (!pkDesc)
                        {
                            // Log this error???
                            bResult = false;
                            continue;
                        }

                        assert(NiD3DShaderConstantMapEntry::IsMatrix4(
                            pkDesc->GetType()));

                        float afData[16];
                        float* pfData = afData;
                        pkDesc->GetValue_Matrix4(pfData);
                        // Register it w/ the renderer
                        NiD3DShaderFactory::RegisterGlobalShaderConstant(
                            pkDesc->GetName(), pkDesc->GetType(),
                            sizeof(float) * 16, afData);
                    }
                }
            }
        }
    }

    return bResult;
}
//---------------------------------------------------------------------------
bool NSBShader::ReleaseTextureStageGlobals(NiD3DRenderer* pkRenderer, 
    NSBImplementation* pkImplementation)
{
    bool bResult = true;

    // This function will release the globals in texture stages. It is called
    // after the shader is setup, so that the entries will properly be
    // released when the texture stage is released.
    unsigned int uiPassCount = pkImplementation->GetPassCount();
    for (unsigned int ui = 0; ui < uiPassCount; ui++)
    {
        NSBPass* pkPass = pkImplementation->GetPass(ui, false);
        if (pkPass)
        {
            unsigned int uiStageCount = pkPass->GetStageCount();
            for (unsigned int uj = 0; uj < uiStageCount; uj++)
            {
                NSBTextureStage* pkStage = pkPass->GetStage(uj, false);
                if (pkStage)
                {
                    // See if it have a global transformation
                    unsigned int uiFlags = 
                        pkStage->GetTextureTransformFlags();
                    if ((uiFlags & NiD3DTextureStage::TSTTF_SOURCE_MASK) == 
                        NiD3DTextureStage::TSTTF_GLOBAL)
                    {
                        // Grab the entry for the global table
                        NiShaderAttributeDesc* pkDesc = 
                            m_kGlobalAttribTable.GetAttributeByName(
                            (char*)pkStage->GetGlobalName());
                        if (!pkDesc)
                        {
                            // Log this error???
                            bResult = false;
                            continue;
                        }

                        assert(NiD3DShaderConstantMapEntry::IsMatrix4(
                            pkDesc->GetType()));

                        // Release it
                        NiD3DShaderFactory::ReleaseGlobalShaderConstant(
                            pkDesc->GetName());
                    }
                }
            }
        }
    }

    return bResult;
}
//---------------------------------------------------------------------------
// Helper functions for retrieving the best implementation
//---------------------------------------------------------------------------
typedef NiTPointerList<NSBImplementation*> NSBImplementationList;

bool ImplementationInList(NSBImplementation* pkImplementation, 
    NSBImplementationList* pkList)
{
    NSBImplementation* pkCheckImp;

    NiTListIterator pos = pkList->GetHeadPos();
    while (pos)
    {
        pkCheckImp = pkList->GetNext(pos);
        if (pkCheckImp == pkImplementation)
            return true;
    }

    return false;
}

void GetRequirementValues(NSBRequirements* pkReqs, unsigned int& uiPSVers, 
    unsigned int& uiVSVers, unsigned int& uiUser)
{
    assert(pkReqs);

    uiPSVers = pkReqs->GetPSVersion();
    if (uiPSVers == 0)
        uiPSVers = D3DPS_VERSION(0, 0);
    uiVSVers = pkReqs->GetVSVersion();
    if (uiVSVers == 0)
        uiVSVers = D3DVS_VERSION(0, 0);
    uiUser = pkReqs->GetUserVersion();
    if (uiUser == 0)
        uiUser = D3DVS_VERSION(0, 0);
}
//---------------------------------------------------------------------------
NSBImplementation* NSBShader::GetBestImplementation(
    NiD3DRenderer* pkRenderer)
{
    assert(pkRenderer);

    NSBImplementation* pkImplementation = 0;
    bool bFound = false;

    VersionInfo kVersionInfo;

    // Grab the version info from the renderer, adjusting parameters as
    // necessary to prevent illegal requests, etc. (For example, a request
    // that is higher than the system.)
    SetupVersionInfo(pkRenderer, kVersionInfo);

    unsigned int uiPSVers;
    unsigned int uiVSVers;
    unsigned int uiUser;
    NSBRequirements* pkReqs;
    
    NiTPointerList<NSBImplementation*> kValidList;
    kValidList.RemoveAll();

    unsigned int uiCount = m_kImplementationArray.GetSize();
    unsigned int ui;

    for (ui = 0; ui < uiCount; ui++)
    {
        pkImplementation = m_kImplementationArray.GetAt(ui);
        if (pkImplementation)
        {
            // Check the versions vs. the request ones...
            // NOTE: This assumes that implementations are listed
            // in a hardware-need order. ie, the highest hardware
            // requirements will be first in the list!
            if (IsImplementationValid(pkImplementation, kVersionInfo))
            {
                if (!ImplementationInList(pkImplementation, &kValidList))
                    kValidList.AddTail(pkImplementation);
            }
        }
    }

    // Now, check the valid list for the closest match to the requested
    // version.
    if (!bFound)
    {
        NiTListIterator pos;
        // Now, how do we decide on the 'closest' to the requested...
        // We will grab the first one that is <= the requested ones
        pos = kValidList.GetHeadPos();
        while (pos)
        {
            pkImplementation = kValidList.GetNext(pos);
            if (pkImplementation)
            {
                pkReqs = pkImplementation->GetRequirements();
                assert(pkReqs);
                GetRequirementValues(pkReqs, uiPSVers, uiVSVers, uiUser);

                if ((uiPSVers <= kVersionInfo.m_uiPS_Req) && 
                    (uiPSVers >= kVersionInfo.m_uiPS_Min) &&
                    (uiVSVers >= kVersionInfo.m_uiVS_Min) && 
                    (uiUser <= kVersionInfo.m_uiUser_Req) &&
                    (uiUser >= kVersionInfo.m_uiUser_Min))
                {
                    if (uiVSVers <= kVersionInfo.m_uiVS_Req ||
                        (kVersionInfo.m_bSoftwareVSCapable_Sys &&
                        pkImplementation->GetSoftwareVP()))
                    {
                        // We have found a workable implementation!
                        bFound = true;
                        break;
                    }
                }
            }
        }
    }

    kValidList.RemoveAll();

    if (!bFound)
    {
        NiShaderFactory::ReportError(NISHADERERR_UNKNOWN, false, 
            "* ERROR: Unable to find usable implementation for %s\n",
            GetName());
        return 0;
    }
    return pkImplementation;
}
//---------------------------------------------------------------------------
void NSBShader::SetupVersionInfo(NiD3DRenderer* pkRenderer, 
    VersionInfo& kVersionInfo)
{
    assert(pkRenderer);
    NiD3DShaderLibraryVersion* pkSLVersion = 
        pkRenderer->GetShaderLibraryVersion();
    assert(pkSLVersion);

    kVersionInfo.m_uiPS_Sys = pkSLVersion->GetSystemPixelShaderVersion();
    kVersionInfo.m_uiVS_Sys = pkSLVersion->GetSystemVertexShaderVersion();
    kVersionInfo.m_uiUser_Sys = pkSLVersion->GetSystemUserVersion();

    kVersionInfo.m_uiPS_Min = pkSLVersion->GetMinPixelShaderVersion();
    kVersionInfo.m_uiVS_Min = pkSLVersion->GetMinVertexShaderVersion();
    kVersionInfo.m_uiUser_Min = pkSLVersion->GetMinUserVersion();

    kVersionInfo.m_uiPS_Req = pkSLVersion->GetPixelShaderVersionRequest();
    kVersionInfo.m_uiVS_Req = pkSLVersion->GetVertexShaderVersionRequest();
    kVersionInfo.m_uiUser_Req = pkSLVersion->GetUserVersionRequest();

    kVersionInfo.m_uiPlatform = pkSLVersion->GetPlatform();

    kVersionInfo.m_bSoftwareVSCapable_Sys = pkRenderer->GetSWVertexCapable();

    // Do some quick checks to reduce the time spent in this function.

    // If the requested versions are GREATER THAN that the system, then we 
    // can bump down the request right now.
    if (kVersionInfo.m_uiPS_Sys < kVersionInfo.m_uiPS_Req)
        kVersionInfo.m_uiPS_Req = kVersionInfo.m_uiPS_Sys;
    if (kVersionInfo.m_uiVS_Sys < kVersionInfo.m_uiVS_Req)
        kVersionInfo.m_uiVS_Req = kVersionInfo.m_uiVS_Sys;
    if (kVersionInfo.m_uiUser_Sys < kVersionInfo.m_uiUser_Req)
        kVersionInfo.m_uiUser_Req = kVersionInfo.m_uiUser_Sys;
}
//---------------------------------------------------------------------------
NSBShader::ValidityFlag NSBShader::IsImplementationValid(
    NSBImplementation* pkImplementation, VersionInfo& kVersionInfo)
{
    if (!pkImplementation)
        return INVALID;

    // Check the versions vs. the request ones...
    // NOTE: This assumes that implementations are listed
    // in a hardware-need order. ie, the highest hardware
    // requirements will be first in the list!
    NSBRequirements* pkReqs = pkImplementation->GetRequirements();
    assert(pkReqs);
    unsigned int uiPSVers;
    unsigned int uiVSVers;
    unsigned int uiUser;
    GetRequirementValues(pkReqs, uiPSVers, uiVSVers, uiUser);

    // Check the platform first.
    if ((pkReqs->GetPlatformFlags() != 0) &&
        ((pkReqs->GetPlatformFlags() & kVersionInfo.m_uiPlatform) == 0))
    {
        return INVALID;
    }

    // Check the system versions to make sure the hardware 
    // can handle the implementation
    if (uiPSVers > kVersionInfo.m_uiPS_Sys)
        return INVALID;

    bool bSoftwareVP = false;
    
    if (pkReqs->GetSoftwareVPRequired())
    {
        if (kVersionInfo.m_bSoftwareVSCapable_Sys)
        {
            pkImplementation->SetSoftwareVP(true);
            bSoftwareVP = true;
        }
        else
        {
            return INVALID;
        }
    }

    if (!bSoftwareVP && uiVSVers > kVersionInfo.m_uiVS_Sys)
    {
        if (pkReqs->GetSoftwareVPAcceptable() &&
            kVersionInfo.m_bSoftwareVSCapable_Sys)
        {
            pkImplementation->SetSoftwareVP(true);
        }
        else
        {
            return INVALID;
        }
    }

    // Check the minimum versions to make sure it is acceptable
    // to the user
    if ((uiPSVers < kVersionInfo.m_uiPS_Min) || 
        (uiVSVers < kVersionInfo.m_uiVS_Min))
    {
        return INVALID;
    }

    // Check the user version stuff here??
    if ((uiUser > kVersionInfo.m_uiUser_Sys) || 
        (uiUser < kVersionInfo.m_uiUser_Min))
    {
        return INVALID;
    }

    if ((uiPSVers == kVersionInfo.m_uiPS_Req) && 
        (uiVSVers == kVersionInfo.m_uiVS_Req) &&
        (uiUser == kVersionInfo.m_uiUser_Req))
    {
        return VALID_REQUESTED;
    }

    return VALID;
}
//---------------------------------------------------------------------------
bool NSBShader::SaveBinaryPackingDefs(NiBinaryStream& kStream)
{
    unsigned int uiCount = m_kPackingDefMap.GetCount();

    if (!NiD3DUtility::WriteUInt(kStream, uiCount))
        return false;

    unsigned int uiTestCount = 0;

    const char* pszName;
    NSBPackingDef* pkPackingDef;
    NiTMapIterator iter = m_kPackingDefMap.GetFirstPos();
    while (iter)
    {
        m_kPackingDefMap.GetNext(iter, pszName, pkPackingDef);
        if (pszName && pkPackingDef)
        {
            // Stream the packing def
            if (!pkPackingDef->SaveBinary(kStream))
                return false;
            uiTestCount++;
        }
    }

    if (uiTestCount != uiCount)
        return false;

    return true;
}
//---------------------------------------------------------------------------
bool NSBShader::LoadBinaryPackingDefs(NiBinaryStream& kStream)
{
    unsigned int uiCount;

    if (!NiD3DUtility::ReadUInt(kStream, uiCount))
        return false;

    NSBPackingDef* pkPackingDef;
    for (unsigned int ui = 0; ui < uiCount; ui++)
    {
        pkPackingDef = new NSBPackingDef();
        assert(pkPackingDef);

        if (!pkPackingDef->LoadBinary(kStream))
            return false;

        m_kPackingDefMap.SetAt(pkPackingDef->GetName(), pkPackingDef);
    }

    return true;
}
//---------------------------------------------------------------------------
bool NSBShader::SaveBinaryImplementations(NiBinaryStream& kStream)
{
    unsigned int uiCount = m_kImplementationArray.GetEffectiveSize();
    unsigned int uiSize = m_kImplementationArray.GetSize();

    if (!NiD3DUtility::WriteUInt(kStream, uiCount))
        return false;

    unsigned int uiTestCount = 0;

    NSBImplementation* pkImplementation;

    for (unsigned int ui = 0; ui < uiSize; ui++)
    {
        pkImplementation = m_kImplementationArray.GetAt(ui);
        if (pkImplementation)
        {
            // Stream the packing def
            if (!pkImplementation->SaveBinary(kStream))
                return false;
            uiTestCount++;
        }
    }

    if (uiTestCount != uiCount)
        return false;

    return true;
}
//---------------------------------------------------------------------------
bool NSBShader::LoadBinaryImplementations(NiBinaryStream& kStream)
{
    unsigned int uiCount;

    if (!NiD3DUtility::ReadUInt(kStream, uiCount))
        return false;

    NSBImplementation* pkImplementation;
    for (unsigned int ui = 0; ui < uiCount; ui++)
    {
        pkImplementation = new NSBImplementation();
        assert(pkImplementation);

        if (!pkImplementation->LoadBinary(kStream))
            return false;

        NSBRequirements* pkReqs = pkImplementation->GetRequirements();
        if (pkReqs)
        {
            AddPixelShaderVersion(pkReqs->GetPSVersion());
            AddVertexShaderVersion(pkReqs->GetVSVersion());
            AddUserVersion(pkReqs->GetUserVersion());
            AddPlatform(pkReqs->GetPlatformFlags());
        }

        assert(ui == pkImplementation->GetIndex());
        m_kImplementationArray.SetAtGrow(ui, pkImplementation);
    }

    return true;
}
//---------------------------------------------------------------------------
#if defined(_DEBUG)
//---------------------------------------------------------------------------
void NSBShader::Dump()
{
    char szName[_MAX_PATH];

    sprintf(szName, "%s.log", m_pszName);
    FILE* pf = fopen(szName, "wt");
    
    NSBUtility::Dump(pf, true, "Dumping BinaryShader %s\n", m_pszName);

    NSBUtility::Dump(pf, true, "    Desc: %s", m_pszDescription);
    NSBUtility::Dump(pf, false, "\n");
    NSBUtility::Dump(pf, true, "    Min PS Version: %d.%d\n",
        D3DSHADER_VERSION_MAJOR(m_uiMinPixelShaderVersion),
        D3DSHADER_VERSION_MINOR(m_uiMinPixelShaderVersion));
    NSBUtility::Dump(pf, true, "    Max PS Version: %d.%d\n",
        D3DSHADER_VERSION_MAJOR(m_uiMaxPixelShaderVersion),
        D3DSHADER_VERSION_MINOR(m_uiMaxPixelShaderVersion));
    NSBUtility::Dump(pf, true, "    Min VS Version: %d.%d\n",
        D3DSHADER_VERSION_MAJOR(m_uiMinVertexShaderVersion),
        D3DSHADER_VERSION_MINOR(m_uiMinVertexShaderVersion));
    NSBUtility::Dump(pf, true, "    Max VS Version: %d.%d\n",
        D3DSHADER_VERSION_MAJOR(m_uiMaxVertexShaderVersion),
        D3DSHADER_VERSION_MINOR(m_uiMaxVertexShaderVersion));
    NSBUtility::Dump(pf, true, "    Min US Version: %d.%d\n",
        D3DSHADER_VERSION_MAJOR(m_uiMinUserVersion),
        D3DSHADER_VERSION_MINOR(m_uiMinUserVersion));
    NSBUtility::Dump(pf, true, "    Max US Version: %d.%d\n",
        D3DSHADER_VERSION_MAJOR(m_uiMaxUserVersion),
        D3DSHADER_VERSION_MINOR(m_uiMaxUserVersion));
    NSBUtility::Dump(pf, true, "          Platform: 0x%08x\n", m_uiPlatform);
    NSBUtility::Dump(pf, true, "\n");

    NSBUtility::Dump(pf, true, "Global Attribute Table:\n");
    NSBUtility::IndentInsert();
    m_kGlobalAttribTable.Dump(pf);
    NSBUtility::IndentRemove();
    NSBUtility::Dump(pf, true, "\n");

    NSBUtility::Dump(pf, true, "Local Attribute Table:\n");
    NSBUtility::IndentInsert();
    m_kAttribTable.Dump(pf);
    NSBUtility::IndentRemove();
    NSBUtility::Dump(pf, true, "\n");

    NSBUtility::Dump(pf, true, "PackingDef Count: %d\n", GetPackingDefCount());
    NSBUtility::Dump(pf, true, "\n");
//    NiTStringPointerMap<NSBPackingDef*> m_kPackingDefMap;

    NSBUtility::Dump(pf, true, "%2d Implementations\n", 
        m_kImplementationArray.GetEffectiveSize());
    for (unsigned int ui = 0; ui < m_kImplementationArray.GetSize(); ui++)
    {
        NSBImplementation* pkImpl = m_kImplementationArray.GetAt(ui);
        if (pkImpl)
        {
            NSBUtility::IndentInsert();
            pkImpl->Dump(pf);
            NSBUtility::IndentRemove();
            NSBUtility::Dump(pf, true, "\n");
        }
    }

    if (pf)
        fclose(pf);
}
//---------------------------------------------------------------------------
#endif  //#if defined(_DEBUG)
//---------------------------------------------------------------------------
