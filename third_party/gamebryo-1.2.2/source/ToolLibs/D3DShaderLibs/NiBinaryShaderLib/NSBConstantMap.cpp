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

#include "NSBConstantMap.h"
#include "NSBShader.h"
#include "NSBUtility.h"

#include <NiShaderDesc.h>
#include <NiD3DUtility.h>
#include <NiD3DSCM_Pixel.h>
#include <NiD3DSCM_Vertex.h>
#include <NiD3DRendererHeaders.h>
#include <NiD3DGlobalConstantEntry.h>
#include <NiD3DShaderFactory.h>

//---------------------------------------------------------------------------
NSBConstantMap::NSBCM_Entry::~NSBCM_Entry()
{
}
//---------------------------------------------------------------------------
bool NSBConstantMap::NSBCM_Entry::SaveBinary(NiBinaryStream& kStream)
{
    if (!NiD3DUtility::WriteString(kStream, m_pszKey))
        return false;
    if (!NiD3DUtility::WriteUInt(kStream, m_uiFlags))
        return false;
    if (!NiD3DUtility::WriteUInt(kStream, m_uiExtra))
        return false;
    if (!NiD3DUtility::WriteUInt(kStream, m_uiShaderRegister))
        return false;
    if (!NiD3DUtility::WriteUInt(kStream, m_uiRegisterCount))
        return false;
    if (!NiD3DUtility::WriteString(kStream, m_pszVariableName))
        return false;
    if (!NiD3DUtility::WriteUInt(kStream, m_uiDataSize))
        return false;
    if (!NiD3DUtility::WriteUInt(kStream, m_uiDataStride))
        return false;
    if (!NiD3DUtility::WriteData(kStream, m_pvDataSource, m_uiDataSize))
        return false;
    return true;
}
//---------------------------------------------------------------------------
bool NSBConstantMap::NSBCM_Entry::LoadBinary(NiBinaryStream& kStream)
{
    if (!NiD3DUtility::AllocateAndReadString(kStream, m_pszKey))
        return false;
    if (!NiD3DUtility::ReadUInt(kStream, m_uiFlags))
        return false;
    if (!NiD3DUtility::ReadUInt(kStream, m_uiExtra))
        return false;
    if (!NiD3DUtility::ReadUInt(kStream, m_uiShaderRegister))
        return false;
    if (!NiD3DUtility::ReadUInt(kStream, m_uiRegisterCount))
        return false;
    if (NSBShader::GetReadVersion() == 0x00010001)
    {
        // Version 1.1 didn't have variable names
    }
    else
    {
        if (!NiD3DUtility::AllocateAndReadString(kStream, m_pszVariableName))
            return false;
    }
    if (!NiD3DUtility::ReadUInt(kStream, m_uiDataSize))
        return false;
    if (!NiD3DUtility::ReadUInt(kStream, m_uiDataStride))
        return false;
    if (!NiD3DUtility::AllocateAndReadData(kStream, m_pvDataSource))
        return false;
    m_bOwnData = true;
    return true;
}
//---------------------------------------------------------------------------
NSBConstantMap::NSBConstantMap() :
    m_uiUsage(0)
{
    m_kEntryList.RemoveAll();
    m_kListIter_DX8 = 0;
    m_kEntryList_DX8.RemoveAll();
    m_kListIter_DX9 = 0;
    m_kEntryList_DX9.RemoveAll();
    m_kListIter_XBox = 0;
    m_kEntryList_XBox.RemoveAll();
}
//---------------------------------------------------------------------------
NSBConstantMap::~NSBConstantMap()
{
    NSBCM_Entry* pkEntry;

    m_kListIter = m_kEntryList.GetHeadPos();
    while (m_kListIter)
    {
        pkEntry = m_kEntryList.GetNext(m_kListIter);
        if (pkEntry)
            delete pkEntry;
    }
    m_kEntryList.RemoveAll();

    m_kListIter_DX8 = m_kEntryList_DX8.GetHeadPos();
    while (m_kListIter_DX8)
    {
        pkEntry = m_kEntryList_DX8.GetNext(m_kListIter_DX8);
        if (pkEntry)
            delete pkEntry;
    }
    m_kEntryList_DX8.RemoveAll();

    m_kListIter_DX9 = m_kEntryList_DX9.GetHeadPos();
    while (m_kListIter_DX9)
    {
        pkEntry = m_kEntryList_DX9.GetNext(m_kListIter_DX9);
        if (pkEntry)
            delete pkEntry;
    }
    m_kEntryList_DX9.RemoveAll();

    m_kListIter_XBox = m_kEntryList_XBox.GetHeadPos();
    while (m_kListIter_XBox)
    {
        pkEntry = m_kEntryList_XBox.GetNext(m_kListIter_XBox);
        if (pkEntry)
            delete pkEntry;
    }
    m_kEntryList_XBox.RemoveAll();
}
//---------------------------------------------------------------------------
unsigned int NSBConstantMap::GetGlobalEntryCount()
{
    return m_kEntryList.GetSize();
}
//---------------------------------------------------------------------------
unsigned int NSBConstantMap::GetPlatformEntryCount(
    NiShader::Platform ePlatform)
{
    switch (ePlatform)
    {
    case NiShader::NISHADER_DX8:
        return m_kEntryList_DX8.GetSize();
    case NiShader::NISHADER_DX9:
        return m_kEntryList_DX9.GetSize();
    case NiShader::NISHADER_XBOX:
        return m_kEntryList_XBox.GetSize();
    }
    return 0;
}
//---------------------------------------------------------------------------
unsigned int NSBConstantMap::GetTotalEntryCount()
{
    return GetGlobalEntryCount() + GetPlatformEntryCount(NiShader::NISHADER_DX8)
        + GetPlatformEntryCount(NiShader::NISHADER_DX9)
        + GetPlatformEntryCount(NiShader::NISHADER_XBOX);
}
//---------------------------------------------------------------------------
bool NSBConstantMap::AddEntry(char* pszKey, unsigned int uiFlags, 
    unsigned int uiExtra, unsigned int uiReg, unsigned int uiCount,
    char* pszVariableName, unsigned int uiSize, unsigned int uiStride, 
    void* pvSource, bool bCopyData)
{
    NSBCM_Entry* pkEntry = GetEntryByKey(pszKey);
    if (pkEntry)
    {
        NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, 
            true, "* ERROR: NSBConstantMap::AddEntry\n"
            "    Failed to add entry %s\n"
            "    It already exists!\n", 
            pkEntry->GetKey());
        return false;
    }

    pkEntry = CreateEntry(pszKey, uiFlags, uiExtra, uiReg, uiCount, 
        pszVariableName, uiSize, uiStride, pvSource, bCopyData);
    if (!pkEntry)
    {
        return false;
    }

    m_kEntryList.AddTail(pkEntry);

    return true;
}
//---------------------------------------------------------------------------
bool NSBConstantMap::AddPlatformSpecificEntry(unsigned int uiPlatformFlags, 
    char* pszKey, unsigned int uiFlags, unsigned int uiExtra, 
    unsigned int uiReg, unsigned int uiCount, char* pszVariableName, 
    unsigned int uiSize, unsigned int uiStride, void* pvSource, 
    bool bCopyData)
{
    bool bResult = true;

    if (uiPlatformFlags & NiShader::NISHADER_DX8)
    {
        if (!AddPlatformSpecificEntry_DX8(pszKey, uiFlags, uiExtra, uiReg, 
            uiCount, pszVariableName, uiSize, uiStride, pvSource, bCopyData))
        {
            bResult = false;
        }
    }

    if (uiPlatformFlags & NiShader::NISHADER_DX9)
    {
        if (!AddPlatformSpecificEntry_DX9(pszKey, uiFlags, uiExtra, uiReg, 
            uiCount, pszVariableName, uiSize, uiStride, pvSource, bCopyData))
        {
            bResult = false;
        }
    }

    if (uiPlatformFlags & NiShader::NISHADER_XBOX)
    {
        if (!AddPlatformSpecificEntry_XBox(pszKey, uiFlags, uiExtra, uiReg, 
            uiCount, pszVariableName, uiSize, uiStride, pvSource, bCopyData))
        {
            bResult = false;
        }
    }

    return bResult;
}
//---------------------------------------------------------------------------
NSBConstantMap::NSBCM_Entry* NSBConstantMap::GetFirstEntry()
{
    NSBCM_Entry* pkEntry = 0;

    m_kListIter = m_kEntryList.GetHeadPos();
    if (m_kListIter)
        pkEntry = m_kEntryList.GetNext(m_kListIter);
    return pkEntry;
}
//---------------------------------------------------------------------------
NSBConstantMap::NSBCM_Entry* NSBConstantMap::GetNextEntry()
{
    NSBCM_Entry* pkEntry = 0;

    if (m_kListIter)
        pkEntry = m_kEntryList.GetNext(m_kListIter);
    return pkEntry;
}
//---------------------------------------------------------------------------
NSBConstantMap::NSBCM_Entry* NSBConstantMap::GetFirstPlatformEntry(
    NiShader::Platform ePlatform)
{
    NSBCM_Entry* pkEntry = 0;

    NiTListIterator* pkIter = 0;
    NiTPointerList<NSBCM_Entry*>* pkEntryList = 0;

    if (!GetPlatformListPointers(ePlatform, pkIter, pkEntryList))
        return 0;

    *pkIter = pkEntryList->GetHeadPos();
    if (*pkIter)
        pkEntry = pkEntryList->GetNext(*pkIter);
    return pkEntry;
}
//---------------------------------------------------------------------------
NSBConstantMap::NSBCM_Entry* NSBConstantMap::GetNextPlatformEntry(
    NiShader::Platform ePlatform)
{
    NSBCM_Entry* pkEntry = 0;

    NiTListIterator* pkIter = 0;
    NiTPointerList<NSBCM_Entry*>* pkEntryList = 0;

    if (!GetPlatformListPointers(ePlatform, pkIter, pkEntryList))
        return 0;

    if (*pkIter)
        pkEntry = pkEntryList->GetNext(*pkIter);
    return pkEntry;
}
//---------------------------------------------------------------------------
NSBConstantMap::NSBCM_Entry* NSBConstantMap::GetEntryByKey(char* pszKey)
{
    NSBCM_Entry* pkEntry = 0;

    m_kListIter = m_kEntryList.GetHeadPos();
    while (m_kListIter)
    {
        pkEntry = m_kEntryList.GetNext(m_kListIter);
        if (pkEntry)
        {
            if (strcmp(pkEntry->GetKey(), pszKey) == 0)
                return pkEntry;
        }
    }

    return 0;
}
//---------------------------------------------------------------------------
NSBConstantMap::NSBCM_Entry* NSBConstantMap::GetPlatformEntryByKey(
    NiShader::Platform ePlatform, char* pszKey)
{
    NSBCM_Entry* pkEntry = 0;

    NiTListIterator* pkIter = 0;
    NiTPointerList<NSBCM_Entry*>* pkEntryList = 0;

    if (!GetPlatformListPointers(ePlatform, pkIter, pkEntryList))
        return false;

    *pkIter = pkEntryList->GetHeadPos();
    while (*pkIter)
    {
        pkEntry = pkEntryList->GetNext(*pkIter);
        if (pkEntry)
        {
            if (strcmp(pkEntry->GetKey(), pszKey) == 0)
                return pkEntry;
        }
    }

    return 0;
}
//---------------------------------------------------------------------------
unsigned int NSBConstantMap::GetEntryIndexByKey(char* pszKey)
{
    NSBCM_Entry* pkEntry = 0;
    unsigned int uiIndex = 0;

    m_kListIter = m_kEntryList.GetHeadPos();
    while (m_kListIter)
    {
        pkEntry = m_kEntryList.GetNext(m_kListIter);
        if (pkEntry)
        {
            if (strcmp(pkEntry->GetKey(), pszKey) == 0)
                return uiIndex;
        }
        uiIndex++;
    }

    return 0xffffffff;
}
//---------------------------------------------------------------------------
unsigned int NSBConstantMap::GetPlatformEntryIndexByKey(
    NiShader::Platform ePlatform, char* pszKey)
{
    NiTListIterator* pkIter = 0;
    NiTPointerList<NSBCM_Entry*>* pkEntryList = 0;

    if (!GetPlatformListPointers(ePlatform, pkIter, pkEntryList))
        return 0;

    NSBCM_Entry* pkEntry = 0;
    unsigned int uiIndex = 0;

    *pkIter = pkEntryList->GetHeadPos();
    while (*pkIter)
    {
        pkEntry = pkEntryList->GetNext(*pkIter);
        if (pkEntry)
        {
            if (strcmp(pkEntry->GetKey(), pszKey) == 0)
                return uiIndex;
        }
        uiIndex++;
    }

    return 0xffffffff;
}
//---------------------------------------------------------------------------
NiD3DSCM_Pixel* NSBConstantMap::GetD3DSCM_Pixel(NiD3DRenderer* pkRenderer, 
    NiShaderDesc* pkShaderDesc)
{
    if (!pkRenderer)
        return 0;

    if (m_uiUsage != NiD3DShaderConstantMap::SCM_USAGE_PIXEL)
        return 0;

    if (GetTotalEntryCount() == 0)
        return 0;

    NiD3DSCM_Pixel* pkSCMP = new NiD3DSCM_Pixel(pkRenderer);
    if (!pkSCMP)
        return 0;

    NSBCM_Entry* pkEntry = GetFirstEntry();
    while (pkEntry)
    {
        if (!ProcessPixelMapEntry(pkRenderer, pkShaderDesc, pkEntry, 
            pkSCMP))
        {
            NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, 
                true, "* ERROR: NSBConstantMap::GetD3DSCM_Pixel\n"
                "    Failed processing of entry %s\n", 
                pkEntry->GetKey());
        }
        pkEntry = GetNextEntry();
    }

    // These sections are compile-time determined, and will only add the
    // shader constants that are specific to the platform the library has
    // be compiled for.
#if defined(_DX8)
    pkEntry = GetFirstPlatformEntry(NiShader::NISHADER_DX8);
    while (pkEntry)
    {
        if (!ProcessPixelMapEntry(pkRenderer, pkShaderDesc, pkEntry, 
            pkSCMP))
        {
            NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, 
                true, "* ERROR: NSBConstantMap::GetD3DSCM_Pixel\n"
                "    Failed processing of entry %s\n", 
                pkEntry->GetKey());
        }
        pkEntry = GetNextPlatformEntry(NiShader::NISHADER_DX8);
    }
#elif defined(_DX9)
    pkEntry = GetFirstPlatformEntry(NiShader::NISHADER_DX9);
    while (pkEntry)
    {
        if (!ProcessPixelMapEntry(pkRenderer, pkShaderDesc, pkEntry, 
            pkSCMP))
        {
            NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, 
                true, "* ERROR: NSBConstantMap::GetD3DSCM_Pixel\n"
                "    Failed processing of entry %s\n", 
                pkEntry->GetKey());
        }
        pkEntry = GetNextPlatformEntry(NiShader::NISHADER_DX9);
    }
#elif defined(_XBOX)
    pkEntry = GetFirstPlatformEntry(NiShader::NISHADER_XBOX);
    while (pkEntry)
    {
        if (!ProcessPixelMapEntry(pkRenderer, pkShaderDesc, pkEntry, 
            pkSCMP))
        {
            NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, 
                true, "* ERROR: NSBConstantMap::GetD3DSCM_Pixel\n"
                "    Failed processing of entry %s\n", 
                pkEntry->GetKey());
        }
        pkEntry = GetNextPlatformEntry(NiShader::NISHADER_XBOX);
    }
#endif

    return pkSCMP;
}
//---------------------------------------------------------------------------
NiD3DSCM_Vertex* NSBConstantMap::GetD3DSCM_Vertex(NiD3DRenderer* pkRenderer, 
    NiShaderDesc* pkShaderDesc)
{
    if (!pkRenderer)
        return 0;

    if (m_uiUsage != NiD3DShaderConstantMap::SCM_USAGE_VERTEX)
        return 0;

    if (GetTotalEntryCount() == 0)
        return 0;

    NiD3DSCM_Vertex* pkSCMV = new NiD3DSCM_Vertex(pkRenderer);
    if (!pkSCMV)
        return 0;

    NSBCM_Entry* pkEntry = GetFirstEntry();
    while (pkEntry)
    {
        if (!ProcessVertexMapEntry(pkRenderer, pkShaderDesc, pkEntry, 
            pkSCMV))
        {
            NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, 
                true, "* ERROR: NSBConstantMap::GetD3DSCM_Vertex\n"
                "    Failed processing of entry %s\n", 
                pkEntry->GetKey());
        }

        pkEntry = GetNextEntry();
    }

    // These sections are compile-time determined, and will only add the
    // shader constants that are specific to the platform the library has
    // be compiled for.
#if defined(_DX8)
    pkEntry = GetFirstPlatformEntry(NiShader::NISHADER_DX8);
    while (pkEntry)
    {
        if (!ProcessVertexMapEntry(pkRenderer, pkShaderDesc, pkEntry, 
            pkSCMV))
        {
            NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, 
                true, "* ERROR: NSBConstantMap::GetD3DSCM_Vertex\n"
                "    Failed processing of entry %s\n", 
                pkEntry->GetKey());
        }

        pkEntry = GetNextPlatformEntry(NiShader::NISHADER_DX8);
    }
#elif defined(_DX9)
    pkEntry = GetFirstPlatformEntry(NiShader::NISHADER_DX9);
    while (pkEntry)
    {
        if (!ProcessVertexMapEntry(pkRenderer, pkShaderDesc, pkEntry, 
            pkSCMV))
        {
            NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, 
                true, "* ERROR: NSBConstantMap::GetD3DSCM_Vertex\n"
                "    Failed processing of entry %s\n", 
                pkEntry->GetKey());
        }

        pkEntry = GetNextPlatformEntry(NiShader::NISHADER_DX9);
    }
#elif defined(_XBOX)
    pkEntry = GetFirstPlatformEntry(NiShader::NISHADER_XBOX);
    while (pkEntry)
    {
        if (!ProcessVertexMapEntry(pkRenderer, pkShaderDesc, pkEntry, 
            pkSCMV))
        {
            NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, 
                true, "* ERROR: NSBConstantMap::GetD3DSCM_Vertex\n"
                "    Failed processing of entry %s\n", 
                pkEntry->GetKey());
        }

        pkEntry = GetNextPlatformEntry(NiShader::NISHADER_XBOX);
    }
#endif

    return pkSCMV;
}
//---------------------------------------------------------------------------
bool NSBConstantMap::SaveBinary(NiBinaryStream& kStream)
{
    if (!NiD3DUtility::WriteUInt(kStream, m_uiUsage))
        return false;
    if (!SaveBinaryEntries(kStream))
        return false;
    return true;
}
//---------------------------------------------------------------------------
bool NSBConstantMap::LoadBinary(NiBinaryStream& kStream)
{
    if (!NiD3DUtility::ReadUInt(kStream, m_uiUsage))
        return false;
    if (!LoadBinaryEntries(kStream))
        return false;
    return true;
}
//---------------------------------------------------------------------------
NSBConstantMap::NSBCM_Entry* NSBConstantMap::CreateEntry(char* pszKey, 
    unsigned int uiFlags, unsigned int uiExtra, unsigned int uiReg, 
    unsigned int uiCount, char* pszVariableName, unsigned int uiSize, 
    unsigned int uiStride, void* pvSource, bool bCopyData)
{
    NSBCM_Entry* pkEntry = new NSBCM_Entry();
    if (pkEntry)
    {
        pkEntry->SetKey(pszKey);
        pkEntry->SetFlags(uiFlags);
        pkEntry->SetExtra(uiExtra);
        pkEntry->SetShaderRegister(uiReg);
        pkEntry->SetRegisterCount(uiCount);
        pkEntry->SetVariableName(pszVariableName);
        pkEntry->SetData(uiSize, uiStride, pvSource, bCopyData);
    }

    return pkEntry;
}
//---------------------------------------------------------------------------
bool NSBConstantMap::AddPlatformSpecificEntry_DX8(char* pszKey, 
    unsigned int uiFlags, unsigned int uiExtra, unsigned int uiReg, 
    unsigned int uiCount, char* pszVariableName, unsigned int uiSize, 
    unsigned int uiStride, void* pvSource, bool bCopyData)
{
    NSBCM_Entry* pkEntry = GetPlatformEntryByKey(NiShader::NISHADER_DX8,
        pszKey);
    if (pkEntry)
    {
        // Once error tracking is complete, store this error
        return false;
    }

    pkEntry = CreateEntry(pszKey, uiFlags, uiExtra, uiReg, uiCount, 
        pszVariableName, uiSize, uiStride, pvSource, bCopyData);
    if (!pkEntry)
    {
        return false;
    }

    m_kEntryList_DX8.AddTail(pkEntry);

    return true;
}
//---------------------------------------------------------------------------
bool NSBConstantMap::AddPlatformSpecificEntry_DX9(char* pszKey, 
    unsigned int uiFlags, unsigned int uiExtra, unsigned int uiReg, 
    unsigned int uiCount, char* pszVariableName, unsigned int uiSize, 
    unsigned int uiStride, void* pvSource, bool bCopyData)
{
    NSBCM_Entry* pkEntry = GetPlatformEntryByKey(NiShader::NISHADER_DX9,
        pszKey);
    if (pkEntry)
    {
        // Once error tracking is complete, store this error
        return false;
    }

    pkEntry = CreateEntry(pszKey, uiFlags, uiExtra, uiReg, uiCount, 
        pszVariableName, uiSize, uiStride, pvSource, bCopyData);
    if (!pkEntry)
    {
        return false;
    }

    m_kEntryList_DX9.AddTail(pkEntry);

    return true;
}
//---------------------------------------------------------------------------
bool NSBConstantMap::AddPlatformSpecificEntry_XBox(char* pszKey, 
    unsigned int uiFlags, unsigned int uiExtra, unsigned int uiReg, 
    unsigned int uiCount, char* pszVariableName, unsigned int uiSize, 
    unsigned int uiStride, void* pvSource, bool bCopyData)
{
    NSBCM_Entry* pkEntry = GetPlatformEntryByKey(NiShader::NISHADER_XBOX,
        pszKey);
    if (pkEntry)
    {
        // Once error tracking is complete, store this error
        return false;
    }

    pkEntry = CreateEntry(pszKey, uiFlags, uiExtra, uiReg, uiCount, 
        pszVariableName, uiSize, uiStride, pvSource, bCopyData);
    if (!pkEntry)
    {
        return false;
    }

    m_kEntryList_XBox.AddTail(pkEntry);

    return true;
}
//---------------------------------------------------------------------------
bool NSBConstantMap::GetPlatformListPointers(NiShader::Platform ePlatform,
    NiTListIterator*& pkIter, NiTPointerList<NSBCM_Entry*>*& pkEntryList)
{
    pkIter = 0;
    pkEntryList = 0;

    switch (ePlatform)
    {
    case NiShader::NISHADER_DX8:
        pkIter = &m_kListIter_DX8;
        pkEntryList = &m_kEntryList_DX8;
        break;
    case NiShader::NISHADER_DX9:
        pkIter = &m_kListIter_DX9;
        pkEntryList = &m_kEntryList_DX9;
        break;
    case NiShader::NISHADER_XBOX:
        pkIter = &m_kListIter_XBox;
        pkEntryList = &m_kEntryList_XBox;
        break;
    }

    if (!pkIter || !pkEntryList)
    {
        // Invalid platform???
        return false;
    }

    return true;
}
//---------------------------------------------------------------------------
bool NSBConstantMap::ProcessPixelMapEntry(NiD3DRenderer* pkRenderer, 
    NiShaderDesc* pkShaderDesc, NSBCM_Entry* pkEntry, NiD3DSCM_Pixel* pkSCMP)
{
    if (!pkRenderer || !pkEntry || !pkSCMP)
        return false;

    NiD3DError err;

    if (pkEntry->IsGlobal())
    {
        // We have to register the constant with the renderer
        NiShaderAttributeDesc::AttributeType eType = 
            NiD3DShaderConstantMapEntry::GetAttributeType(
            pkEntry->GetFlags());
        if (!NiD3DShaderFactory::RegisterGlobalShaderConstant(
            pkEntry->GetKey(), eType, pkEntry->GetDataSize(), 
            pkEntry->GetDataSource()))
        {
            assert(!"Failed to add global constant!");
        }

            // Retrieve the global entry
            NiD3DShaderFactory* pkShaderFactory = (NiD3DShaderFactory*)
                NiD3DShaderFactory::GetInstance();

            NiD3DGlobalConstantEntry* pkGlobal = 
                pkShaderFactory->GetGlobalShaderConstantEntry(
                    pkEntry->GetKey());
            assert(pkGlobal);

        err = pkSCMP->AddEntry(pkEntry->GetKey(), pkEntry->GetFlags(),
            0, pkEntry->GetShaderRegister(), pkEntry->GetRegisterCount(), 
            pkEntry->GetVariableName(), pkEntry->GetDataSize(), 
            pkEntry->GetDataSize(), pkGlobal->GetDataSource());
    }
    else
    if (pkEntry->IsAttribute())
    {
        // Find default value in case attribute is not on geometry
        const NiShaderAttributeDesc* pkDesc = 
            pkShaderDesc->GetAttribute(pkEntry->GetKey());

            const char* pcValue;
            bool bValue;
            float afValue[16];
            float* pfValue = afValue;
            unsigned int uiValue;

            void* pvDataSource = afValue;
            unsigned int uiDataSize = 0;
            unsigned int uiDataStride = sizeof(afValue[0]);
            switch (pkDesc->GetType())
            {
            case NiShaderAttributeDesc::ATTRIB_TYPE_BOOL:
                pkDesc->GetValue_Bool(bValue);
                pvDataSource = &bValue;
                uiDataSize = sizeof(bValue);
                uiDataStride = sizeof(bValue);
                break;
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT:
                pkDesc->GetValue_UnsignedInt(uiValue);
                pvDataSource = &uiValue;
                uiDataSize = sizeof(uiValue);
                uiDataStride = sizeof(uiValue);
                break;
            case NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT:
                pkDesc->GetValue_Float(afValue[0]);
                uiDataSize = uiDataStride;
                break;
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT2:
            {
                NiPoint2 kValue;
                pkDesc->GetValue_Point2(kValue);
                afValue[0] = kValue.x;
                afValue[1] = kValue.y;
                uiDataSize = 2 * uiDataStride;
                break;
            }
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT3:
            {
                NiPoint3 kValue;
                pkDesc->GetValue_Point3(kValue);
                afValue[0] = kValue.x;
                afValue[1] = kValue.y;
                afValue[2] = kValue.z;
                uiDataSize = 3 * uiDataStride;
                break;
            }
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT4:
                pkDesc->GetValue_Point4(pfValue);
                uiDataSize = 4 * uiDataStride;
                break;
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3:
            {
                NiMatrix3 kValue;
                pkDesc->GetValue_Matrix3(kValue);
                afValue[0] = kValue.GetEntry(0, 0);
                afValue[1] = kValue.GetEntry(0, 1);
                afValue[2] = kValue.GetEntry(0, 2);
                afValue[3] = kValue.GetEntry(1, 0);
                afValue[4] = kValue.GetEntry(1, 1);
                afValue[5] = kValue.GetEntry(1, 2);
                afValue[6] = kValue.GetEntry(2, 0);
                afValue[7] = kValue.GetEntry(2, 1);
                afValue[8] = kValue.GetEntry(2, 2);
                uiDataSize = 9 * uiDataStride;
                break;
            }
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4:
                pkDesc->GetValue_Matrix4(pfValue);
                uiDataSize = 16 * uiDataStride;
                break;
            case NiShaderAttributeDesc::ATTRIB_TYPE_COLOR:
            {
                NiColorA kValue;
                pkDesc->GetValue_ColorA(kValue);
                afValue[0] = kValue.r;
                afValue[1] = kValue.g;
                afValue[2] = kValue.b;
                afValue[3] = kValue.a;
                uiDataSize = 4 * uiDataStride;
                break;
            }
            case NiShaderAttributeDesc::ATTRIB_TYPE_STRING:
            case NiShaderAttributeDesc::ATTRIB_TYPE_TEXTURE:
                pkDesc->GetValue_String(pcValue);
                pvDataSource = (void*)pcValue;
                uiDataSize = (pcValue == NULL || *pcValue == '\0' ? 
                    0 : strlen(pcValue) * sizeof(*pcValue));
                uiDataStride = sizeof(*pcValue);
                break;
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED:
            default:
                uiDataSize = 0;
                uiDataStride = 0;
                pvDataSource = NULL;
                break;
            }

        err = pkSCMP->AddEntry(pkEntry->GetKey(), pkEntry->GetFlags(),
            0, pkEntry->GetShaderRegister(), pkEntry->GetRegisterCount(), 
            pkEntry->GetVariableName(), uiDataSize, uiDataStride, 
            pvDataSource, true);
    }
    else
    {
        err = pkSCMP->AddEntry(pkEntry->GetKey(), pkEntry->GetFlags(),
            pkEntry->GetExtra(), pkEntry->GetShaderRegister(),
            pkEntry->GetRegisterCount(), pkEntry->GetVariableName(), 
            pkEntry->GetDataSize(), pkEntry->GetDataStride(), 
            pkEntry->GetDataSource());
    }
    
    if (err != NISHADERERR_OK)
        return false;

    return true;
}
//---------------------------------------------------------------------------
bool NSBConstantMap::ProcessVertexMapEntry(NiD3DRenderer* pkRenderer, 
    NiShaderDesc* pkShaderDesc, NSBCM_Entry* pkEntry, 
    NiD3DSCM_Vertex* pkSCMV)
{
    if (!pkRenderer || !pkEntry || !pkSCMV)
        return false;

    NiD3DError err;

    if (pkEntry->IsGlobal())
    {
        // We have to register the constant with the renderer
        NiShaderAttributeDesc::AttributeType eType = 
            NiD3DShaderConstantMapEntry::GetAttributeType(
            pkEntry->GetFlags());
        if (!NiD3DShaderFactory::RegisterGlobalShaderConstant(
            pkEntry->GetKey(), eType, pkEntry->GetDataSize(), 
            pkEntry->GetDataSource()))
        {
            assert(!"Failed to add global constant!");
        }

            // Retrieve the global entry
            NiD3DShaderFactory* pkShaderFactory = (NiD3DShaderFactory*)
                NiD3DShaderFactory::GetInstance();

            NiD3DGlobalConstantEntry* pkGlobal = 
                pkShaderFactory->GetGlobalShaderConstantEntry(
                    pkEntry->GetKey());
            assert(pkGlobal);

            err = pkSCMV->AddEntry(pkEntry->GetKey(), pkEntry->GetFlags(),
                0, pkEntry->GetShaderRegister(), pkEntry->GetRegisterCount(), 
                pkEntry->GetVariableName(), pkEntry->GetDataSize(), 
                pkEntry->GetDataSize(), pkGlobal->GetDataSource());
        }
        else if (pkEntry->IsAttribute())
        {
            // Find default value in case attribute is not on geometry
            const NiShaderAttributeDesc* pkDesc = 
                pkShaderDesc->GetAttribute(pkEntry->GetKey());

            const char* pcValue;
            bool bValue;
            float afValue[16];
            float* pfValue = afValue;
            unsigned int uiValue;

            void* pvDataSource = afValue;
            unsigned int uiDataSize = 0;
            unsigned int uiDataStride = sizeof(afValue[0]);
            switch (pkDesc->GetType())
            {
            case NiShaderAttributeDesc::ATTRIB_TYPE_BOOL:
                pkDesc->GetValue_Bool(bValue);
                pvDataSource = &bValue;
                uiDataSize = sizeof(bValue);
                uiDataStride = sizeof(bValue);
                break;
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT:
                pkDesc->GetValue_UnsignedInt(uiValue);
                pvDataSource = &uiValue;
                uiDataSize = sizeof(uiValue);
                uiDataStride = sizeof(uiValue);
                break;
            case NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT:
                pkDesc->GetValue_Float(*afValue);
                uiDataSize = uiDataStride;
                break;
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT2:
            {
                NiPoint2 kValue;
                pkDesc->GetValue_Point2(kValue);
                afValue[0] = kValue.x;
                afValue[1] = kValue.y;
                uiDataSize = 2 * uiDataStride;
                break;
            }
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT3:
            {
                NiPoint3 kValue;
                pkDesc->GetValue_Point3(kValue);
                afValue[0] = kValue.x;
                afValue[1] = kValue.y;
                afValue[2] = kValue.z;
                uiDataSize = 3 * uiDataStride;
                break;
            }
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT4:
                pkDesc->GetValue_Point4(pfValue);
                uiDataSize = 4 * uiDataStride;
                break;
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3:
            {
                NiMatrix3 kValue;
                pkDesc->GetValue_Matrix3(kValue);
                afValue[0] = kValue.GetEntry(0, 0);
                afValue[1] = kValue.GetEntry(0, 1);
                afValue[2] = kValue.GetEntry(0, 2);
                afValue[3] = kValue.GetEntry(1, 0);
                afValue[4] = kValue.GetEntry(1, 1);
                afValue[5] = kValue.GetEntry(1, 2);
                afValue[6] = kValue.GetEntry(2, 0);
                afValue[7] = kValue.GetEntry(2, 1);
                afValue[8] = kValue.GetEntry(2, 2);
                uiDataSize = 9 * uiDataStride;
                break;
            }
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4:
                pkDesc->GetValue_Matrix4(pfValue);
                uiDataSize = 16 * uiDataStride;
                break;
            case NiShaderAttributeDesc::ATTRIB_TYPE_COLOR:
            {
                NiColorA kValue;
                pkDesc->GetValue_ColorA(kValue);
                afValue[0] = kValue.r;
                afValue[1] = kValue.g;
                afValue[2] = kValue.b;
                afValue[3] = kValue.a;
                uiDataSize = 4 * uiDataStride;
                break;
            }
            case NiShaderAttributeDesc::ATTRIB_TYPE_STRING:
            case NiShaderAttributeDesc::ATTRIB_TYPE_TEXTURE:
                pkDesc->GetValue_String(pcValue);
                pvDataSource = (void*)pcValue;
                uiDataSize = (pcValue == NULL || *pcValue == '\0' ? 
                    0 : strlen(pcValue) * sizeof(*pcValue));
                uiDataStride = sizeof(*pcValue);
                break;
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED:
            default:
                uiDataSize = 0;
                uiDataStride = 0;
                pvDataSource = NULL;
                break;
            }

        err = pkSCMV->AddEntry(pkEntry->GetKey(), pkEntry->GetFlags(),
            pkEntry->GetExtra(), pkEntry->GetShaderRegister(), 
            pkEntry->GetRegisterCount(), pkEntry->GetVariableName(), 
            uiDataSize, uiDataStride, pvDataSource, true);
    }
    else
    {
        err = pkSCMV->AddEntry(pkEntry->GetKey(), pkEntry->GetFlags(),
            pkEntry->GetExtra(), pkEntry->GetShaderRegister(),
            pkEntry->GetRegisterCount(), pkEntry->GetVariableName(), 
            pkEntry->GetDataSize(), pkEntry->GetDataStride(), 
            pkEntry->GetDataSource());
    }
    
    if (err != NISHADERERR_OK)
        return false;

    return true;
}
//---------------------------------------------------------------------------
bool NSBConstantMap::SaveBinaryEntries(NiBinaryStream& kStream)
{
    unsigned int uiCount = m_kEntryList.GetSize();
    if (!NiD3DUtility::WriteUInt(kStream, uiCount))
        return false;

    unsigned int uiTestCount = 0;

    NSBCM_Entry* pkEntry = GetFirstEntry();
    while (pkEntry)
    {
        if (!pkEntry->SaveBinary(kStream))
            return false;
        uiTestCount++;
        pkEntry = GetNextEntry();
    }

    if (uiTestCount != uiCount)
        return false;

    // Version 1.4 added support for platform-specific constant map entries
    // DX8 comes first
    uiCount = m_kEntryList_DX8.GetSize();
    if (!NiD3DUtility::WriteUInt(kStream, uiCount))
        return false;

    uiTestCount = 0;

    pkEntry = GetFirstPlatformEntry(NiShader::NISHADER_DX8);
    while (pkEntry)
    {
        if (!pkEntry->SaveBinary(kStream))
            return false;
        uiTestCount++;
        pkEntry = GetNextPlatformEntry(NiShader::NISHADER_DX8);
    }

    if (uiTestCount != uiCount)
        return false;

    // DX9 comes next
    uiCount = m_kEntryList_DX9.GetSize();
    if (!NiD3DUtility::WriteUInt(kStream, uiCount))
        return false;

    uiTestCount = 0;

    pkEntry = GetFirstPlatformEntry(NiShader::NISHADER_DX9);
    while (pkEntry)
    {
        if (!pkEntry->SaveBinary(kStream))
            return false;
        uiTestCount++;
        pkEntry = GetNextPlatformEntry(NiShader::NISHADER_DX9);
    }

    if (uiTestCount != uiCount)
        return false;

    // Then Xbox
    uiCount = m_kEntryList_XBox.GetSize();
    if (!NiD3DUtility::WriteUInt(kStream, uiCount))
        return false;

    uiTestCount = 0;

    pkEntry = GetFirstPlatformEntry(NiShader::NISHADER_XBOX);
    while (pkEntry)
    {
        if (!pkEntry->SaveBinary(kStream))
            return false;
        uiTestCount++;
        pkEntry = GetNextPlatformEntry(NiShader::NISHADER_XBOX);
    }

    if (uiTestCount != uiCount)
        return false;

    return true;
}
//---------------------------------------------------------------------------
bool NSBConstantMap::LoadBinaryEntries(NiBinaryStream& kStream)
{
    unsigned int uiCount;
    if (!NiD3DUtility::ReadUInt(kStream, uiCount))
        return false;

    unsigned int ui = 0;
    for (; ui < uiCount; ui++)
    {
        NSBCM_Entry* pkEntry = new NSBCM_Entry();
        assert(pkEntry);

        if (!pkEntry->LoadBinary(kStream))
            return false;

        m_kEntryList.AddTail(pkEntry);
    }

    if (NSBShader::GetReadVersion() >= 0x00010004)
    {
        // Version 1.4 added support for platform-specific constant map 
        // entries

        // DX8 comes first
        if (!NiD3DUtility::ReadUInt(kStream, uiCount))
            return false;

        for (ui = 0; ui < uiCount; ui++)
        {
            NSBCM_Entry* pkEntry = new NSBCM_Entry();
            assert(pkEntry);

            if (!pkEntry->LoadBinary(kStream))
                return false;

            m_kEntryList_DX8.AddTail(pkEntry);
        }

        // DX9 comes next
        if (!NiD3DUtility::ReadUInt(kStream, uiCount))
            return false;

        for (ui = 0; ui < uiCount; ui++)
        {
            NSBCM_Entry* pkEntry = new NSBCM_Entry();
            assert(pkEntry);

            if (!pkEntry->LoadBinary(kStream))
                return false;

            m_kEntryList_DX9.AddTail(pkEntry);
        }

        // Then Xbox
        if (!NiD3DUtility::ReadUInt(kStream, uiCount))
            return false;

        for (ui = 0; ui < uiCount; ui++)
        {
            NSBCM_Entry* pkEntry = new NSBCM_Entry();
            assert(pkEntry);

            if (!pkEntry->LoadBinary(kStream))
                return false;

            m_kEntryList_XBox.AddTail(pkEntry);
        }
    }

    return true;
}
//---------------------------------------------------------------------------
#if defined(_DEBUG)
//---------------------------------------------------------------------------
void NSBConstantMap::Dump(FILE* pf)
{
    NSBUtility::Dump(pf, true, "      Usage = %d\n", m_uiUsage);
    NSBUtility::Dump(pf, true, "Entry Count = %d\n", m_kEntryList.GetSize());
    
    NSBUtility::IndentInsert();

    NSBCM_Entry* pkEntry = GetFirstEntry();
    while (pkEntry)
    {
        NSBUtility::Dump(pf, true, "%16s - ", pkEntry->GetKey());
        if (pkEntry->IsConstant())
            NSBUtility::Dump(pf, false, "Constant  ");
        if (pkEntry->IsDefined())
            NSBUtility::Dump(pf, false, "Defined   ");
        if (pkEntry->IsAttribute())
            NSBUtility::Dump(pf, false, "Attribute ");

        if (pkEntry->IsBool())
            NSBUtility::Dump(pf, false, "BOOL    ");
        if (pkEntry->IsString())
            NSBUtility::Dump(pf, false, "STRING  ");
        if (pkEntry->IsUnsignedInt())
            NSBUtility::Dump(pf, false, "UINT    ");
        if (pkEntry->IsFloat())
            NSBUtility::Dump(pf, false, "FLOAT   ");
        if (pkEntry->IsPoint2())
            NSBUtility::Dump(pf, false, "POINT2  ");
        if (pkEntry->IsPoint3())
            NSBUtility::Dump(pf, false, "POINT3  ");
        if (pkEntry->IsPoint4())
            NSBUtility::Dump(pf, false, "POINT4  ");
        if (pkEntry->IsMatrix3())
            NSBUtility::Dump(pf, false, "MATRIX3 ");
        if (pkEntry->IsMatrix4())
            NSBUtility::Dump(pf, false, "MATRIX4 ");
        if (pkEntry->IsColor())
            NSBUtility::Dump(pf, false, "COLOR   ");
        if (pkEntry->IsTexture())
            NSBUtility::Dump(pf, false, "TEXTURE ");

        NSBUtility::Dump(pf, false, "Ex    = %3d ", 
            pkEntry->GetExtra());
        NSBUtility::Dump(pf, false, "Reg   = %3d ", 
            pkEntry->GetShaderRegister());
        NSBUtility::Dump(pf, false, "Count = %3d ", 
            pkEntry->GetRegisterCount());
        NSBUtility::Dump(pf, false, "\n");

        pkEntry = GetNextEntry();
    }

    NSBUtility::IndentRemove();
}
//---------------------------------------------------------------------------
#endif  //#if defined(_DEBUG)
//---------------------------------------------------------------------------
