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

#include "NSBStateGroup.h"
#if defined(_DEBUG)
#include "NSBUtility.h"
#include "NSBStageAndSamplerStates.h"
#endif  //#if defined(_DEBUG)

#include <NiD3DUtility.h>
#include <NiD3DRenderStateGroup.h>
#include <NiD3DTextureStageGroup.h>
#include <NiD3DShaderFactory.h>

//---------------------------------------------------------------------------
void NSBStateGroup::NSBSGEntry::SetAttribute(const char* pszAttribute)
{
    NiD3DUtility::SetString(m_pszAttribute, pszAttribute);
}
//---------------------------------------------------------------------------
bool NSBStateGroup::NSBSGEntry::SaveBinary(NiBinaryStream& kStream)
{
    if (!NiD3DUtility::WriteUInt(kStream, m_uiFlags))
        return false;
    if (!NiD3DUtility::WriteUInt(kStream, m_uiState))
        return false;
    if (!NiD3DUtility::WriteUInt(kStream, m_uiValue))
        return false;
    if (!NiD3DUtility::WriteString(kStream, m_pszAttribute))
        return false;
    return true;
}
//---------------------------------------------------------------------------
bool NSBStateGroup::NSBSGEntry::LoadBinary(NiBinaryStream& kStream)
{
    if (!NiD3DUtility::ReadUInt(kStream, m_uiFlags))
        return false;
    if (!NiD3DUtility::ReadUInt(kStream, m_uiState))
        return false;
    if (!NiD3DUtility::ReadUInt(kStream, m_uiValue))
        return false;
    if (!NiD3DUtility::AllocateAndReadString(kStream, m_pszAttribute))
        return false;
    return true;
}
//---------------------------------------------------------------------------
NSBStateGroup::NSBStateGroup()
{
    m_kStateList.RemoveAll();
}
//---------------------------------------------------------------------------
NSBStateGroup::~NSBStateGroup()
{
    // Clean up the list
    NSBSGEntry* pkEntry;

    m_kStateIter = m_kStateList.GetHeadPos();
    while (m_kStateIter)
    {
        pkEntry = m_kStateList.GetNext(m_kStateIter);
        if (pkEntry)
            delete pkEntry;
    }
    m_kStateList.RemoveAll();
}
//---------------------------------------------------------------------------
void NSBStateGroup::SetState(unsigned int uiState, unsigned int uiValue, 
    bool bSave)
{
    NSBSGEntry* pkEntry = FindStateInList(uiState);
    if (pkEntry)
    {
        NiD3DUtility::Log("Warning: NSBStateGroup::SetState> Overwriting "
            " State 0x%08x - original value 0x%08x - new value 0x%08x\n",
            uiState, pkEntry->GetValue(), uiValue);

        NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, 
            true, "* WARNING: NSBStateGroup::SetState\n"
            "    Overwriting State 0x%08x\n"
            "    Original Value = 0x%08x\n"
            "    New Value      = 0x%08x\n", 
            uiState, pkEntry->GetValue(), uiValue);

        pkEntry->SetValue(uiValue);
        pkEntry->SetSaved(bSave);
        pkEntry->SetUseAttribute(false);
        return;
    }

    // The entry didn't exist, so create one and add it
    pkEntry = new NSBSGEntry();
    assert(pkEntry);

    pkEntry->SetState(uiState);
    pkEntry->SetValue(uiValue);
    pkEntry->SetSaved(bSave);
    pkEntry->SetUseAttribute(false);

    m_kStateList.AddTail(pkEntry);
}
//---------------------------------------------------------------------------
void NSBStateGroup::SetState(unsigned int uiState, const char* pszAttribute, 
    bool bSave)
{
    NSBSGEntry* pkEntry = FindStateInList(uiState);
    if (pkEntry)
    {
        // We may want to generate a warning about this.
        pkEntry->SetAttribute(pszAttribute);
        pkEntry->SetSaved(bSave);
        pkEntry->SetUseAttribute(true);
        return;
    }

    // The entry didn't exist, so create one and add it
    pkEntry = new NSBSGEntry();
    assert(pkEntry);

    pkEntry->SetState(uiState);
    pkEntry->SetAttribute(pszAttribute);
    pkEntry->SetSaved(bSave);
    pkEntry->SetUseAttribute(true);

    m_kStateList.AddTail(pkEntry);
}
//---------------------------------------------------------------------------
unsigned int NSBStateGroup::GetStateCount()
{
    return m_kStateList.GetSize();
}
//---------------------------------------------------------------------------
NSBStateGroup::NSBSGEntry* NSBStateGroup::GetFirstState()
{
    NSBSGEntry* pkEntry = 0;

    m_kStateIter = m_kStateList.GetHeadPos();
    if (m_kStateIter)
        pkEntry = m_kStateList.GetNext(m_kStateIter);

    return pkEntry;
}
//---------------------------------------------------------------------------
NSBStateGroup::NSBSGEntry* NSBStateGroup::GetNextState()
{
    NSBSGEntry* pkEntry = 0;

    if (m_kStateIter)
        pkEntry = m_kStateList.GetNext(m_kStateIter);

    return pkEntry;
}
//---------------------------------------------------------------------------
bool NSBStateGroup::SetupRenderStateGroup(NiD3DRenderStateGroup& kRSGroup)
{
#if defined(_DX9)
    return SetupRenderStateGroup_DX9(kRSGroup);
#elif defined(_DX8)
    return SetupRenderStateGroup_DX8(kRSGroup);
#elif defined(_XBOX)
    return SetupRenderStateGroup_XBox(kRSGroup);
#endif
}
//---------------------------------------------------------------------------
bool NSBStateGroup::SetupTextureStageGroup(NiD3DTextureStageGroup& kTSGroup)
{
#if defined(_DX9)
    return SetupTextureStageGroup_DX9(kTSGroup);
#elif defined(_DX8)
    return SetupTextureStageGroup_DX8(kTSGroup);
#elif defined(_XBOX)
    return SetupTextureStageGroup_XBox(kTSGroup);
#endif
}
//---------------------------------------------------------------------------
bool NSBStateGroup::SetupTextureSamplerGroup(
    NiD3DTextureStageGroup& kTSGroup)
{
#if defined(_DX9)
    return SetupTextureSamplerGroup_DX9(kTSGroup);
#elif defined(_DX8)
    return SetupTextureSamplerGroup_DX8(kTSGroup);
#elif defined(_XBOX)
    return SetupTextureSamplerGroup_XBox(kTSGroup);
#endif
}
//---------------------------------------------------------------------------
bool NSBStateGroup::SaveBinary(NiBinaryStream& kStream)
{
    unsigned int uiCount = m_kStateList.GetSize();
    if (!NiD3DUtility::WriteUInt(kStream, uiCount))
        return false;
    
    unsigned int uiTestCount = 0;

    NSBSGEntry* pkEntry = GetFirstState();
    while (pkEntry)
    {
        if (!pkEntry->SaveBinary(kStream))
            return false;
        uiTestCount++;
        pkEntry = GetNextState();
    }

    if (uiTestCount != uiCount)
        return false;
    return true;
}
//---------------------------------------------------------------------------
bool NSBStateGroup::LoadBinary(NiBinaryStream& kStream)
{
    unsigned int uiCount;
    if (!NiD3DUtility::ReadUInt(kStream, uiCount))
        return false;

    NSBSGEntry* pkEntry;
    for (unsigned int ui = 0; ui < uiCount; ui++)
    {
        pkEntry = new NSBSGEntry();
        assert(pkEntry);

        if (!pkEntry->LoadBinary(kStream))
            return false;

        m_kStateList.AddTail(pkEntry);
    }

    return true;
}
//---------------------------------------------------------------------------
NSBStateGroup::NSBSGEntry* NSBStateGroup::FindStateInList(
    unsigned int uiState)
{
    NSBSGEntry* pkEntry = GetFirstState();
    while (pkEntry)
    {
        if (pkEntry->GetState() == uiState)
            return pkEntry;

        pkEntry = GetNextState();
    }

    return 0;
}
//---------------------------------------------------------------------------
#if defined(_DEBUG)
//---------------------------------------------------------------------------
void NSBStateGroup::Dump(FILE* pf, DumpMode eMode)
{
    NSBUtility::Dump(pf, true, "Entry Count = %d\n", GetStateCount());
    
    NSBUtility::IndentInsert();

    NSBSGEntry* pkEntry = GetFirstState();
    while (pkEntry)
    {
        if (eMode == DUMP_RENDERSTATES)
            DumpEntryAsRenderState(pf, pkEntry);
        else
        if (eMode == DUMP_STAGESTATES)
            DumpEntryAsStageState(pf, pkEntry);
        else
        if (eMode == DUMP_SAMPLERSTATES)
            DumpEntryAsSamplerState(pf, pkEntry);
        else
            DumpEntryAsUnknown(pf, pkEntry);

        pkEntry = GetNextState();
    }

    NSBUtility::IndentRemove();
}
//---------------------------------------------------------------------------
void NSBStateGroup::DumpEntryAsUnknown(FILE* pf, NSBSGEntry* pkEntry)
{
    if (!pkEntry)
        return;

    NSBUtility::Dump(pf, true, "0x%08x = 0x%08x %s\n", pkEntry->GetState(), 
        pkEntry->GetValue(), pkEntry->IsSaved() ? "SAVED" : "");
}
//---------------------------------------------------------------------------
void NSBStateGroup::DumpEntryAsRenderState(FILE* pf, NSBSGEntry* pkEntry)
{
    if (!pkEntry)
        return;

    const char* pszState = NSBRenderStates::LookupRenderStateString(
        (NSBRenderStates::NiD3DRenderState)pkEntry->GetState());
    NSBUtility::Dump(pf, true, "%32s = 0x%08x %s\n", pszState, 
        pkEntry->GetValue(), pkEntry->IsSaved() ? "SAVED" : "");
}
//---------------------------------------------------------------------------
void NSBStateGroup::DumpEntryAsStageState(FILE* pf, NSBSGEntry* pkEntry)
{
    if (!pkEntry)
        return;

    const char* pszState = 
        NSBStageAndSamplerStates::LookupTextureStageString(
            (NSBStageAndSamplerStates::NiD3DTextureStageState)
            pkEntry->GetState());
    const char* pszValue = 
        NSBStageAndSamplerStates::LookupTextureStageValueString(
            (NSBStageAndSamplerStates::NiD3DTextureStageState)pkEntry->GetState(),
            pkEntry->GetValue());
            
    NSBUtility::Dump(pf, true, "%32s = %32s %s\n", pszState, pszValue, 
        pkEntry->IsSaved() ? "SAVED" : "");
}
//---------------------------------------------------------------------------
void NSBStateGroup::DumpEntryAsSamplerState(FILE* pf, NSBSGEntry* pkEntry)
{
    if (!pkEntry)
        return;

    const char* pszState = 
        NSBStageAndSamplerStates::LookupTextureSamplerString(
        (NSBStageAndSamplerStates::NiD3DTextureSamplerState)
            pkEntry->GetState());
    const char* pszValue = 
        NSBStageAndSamplerStates::LookupTextureSamplerValueString(
            (NSBStageAndSamplerStates::NiD3DTextureSamplerState)pkEntry->GetState(),
            pkEntry->GetValue());
            
    NSBUtility::Dump(pf, true, "%32s = %32s %s\n", pszState, pszValue, 
        pkEntry->IsSaved() ? "SAVED" : "");
}
//---------------------------------------------------------------------------
#endif  //#if defined(_DEBUG)
//---------------------------------------------------------------------------
