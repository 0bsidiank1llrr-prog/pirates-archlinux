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

#include "NSBUserDefinedDataBlock.h"
#include "NSBUtility.h"

#include <NiD3DUtility.h>
#include <NiD3DShaderConstantMap.h>
#include <NiD3DShaderFactory.h>

//---------------------------------------------------------------------------
bool NSBUserDefinedDataBlock::AddEntry(char* pszKey, unsigned int uiFlags, 
    unsigned int uiSize, unsigned int uiStride, void* pvSource, 
    bool bCopyData)
{
    NSBCM_Entry* pkEntry = GetEntryByKey(pszKey);
    if (pkEntry)
    {
        NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, 
            true, "* ERROR: NSBUserDefinedDataBlock::AddEntry\n"
            "    Failed to add entry %s\n"
            "    It already exists!\n", 
            pkEntry->GetKey());
        return false;
    }

    pkEntry = CreateEntry(pszKey, uiFlags, 0, 0xffffffff, 1, 0, 
        uiSize, uiStride, pvSource, bCopyData);
    if (!pkEntry)
    {
        NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, 
            true, "* ERROR: NSBUserDefinedDataBlock::AddEntry\n"
            "    Failed to create entry %s\n", 
            pszKey);
        return false;
    }

    m_kEntryList.AddTail(pkEntry);

    return true;
}
//---------------------------------------------------------------------------
NiD3DSCM_Pixel* NSBUserDefinedDataBlock::GetD3DSCM_Pixel(
    NiD3DRenderer* pkRenderer, NiShaderDesc* pkShaderDesc)
{
    assert(!"NSBUserDefinedDataBlock> GetD3DSCM_Pixel should NOT be "
        "called!");
    return 0;
}
//---------------------------------------------------------------------------
NiD3DSCM_Vertex* NSBUserDefinedDataBlock::GetD3DSCM_Vertex(
    NiD3DRenderer* pkRenderer, NiShaderDesc* pkShaderDesc)
{
    assert(!"NSBUserDefinedDataBlock> GetD3DSCM_Vertex should NOT be "
        "called!");
    return 0;
}
//---------------------------------------------------------------------------
bool NSBUserDefinedDataBlock::SaveBinary(NiBinaryStream& kStream)
{
    if (!NiD3DUtility::WriteString(kStream, m_pacName))
        return false;
    return NSBConstantMap::SaveBinary(kStream);
}
//---------------------------------------------------------------------------
bool NSBUserDefinedDataBlock::LoadBinary(NiBinaryStream& kStream)
{
    if (!NiD3DUtility::AllocateAndReadString(kStream, m_pacName))
        return false;
    return NSBConstantMap::LoadBinary(kStream);
}
//---------------------------------------------------------------------------
#if defined(_DEBUG)
//---------------------------------------------------------------------------
void NSBUserDefinedDataBlock::Dump(FILE* pf)
{
    NSBUtility::Dump(pf, true, "UserDefinedDataBlock\n");
    NSBUtility::IndentInsert();
    NSBUtility::Dump(pf, true, "Name = %s\n", m_pacName);
    NSBUtility::IndentInsert();
    NSBConstantMap::Dump(pf);
    NSBUtility::IndentRemove();
    NSBUtility::IndentRemove();
}
//---------------------------------------------------------------------------
#endif  //#if defined(_DEBUG)
//---------------------------------------------------------------------------
bool NSBUserDefinedDataBlock::SaveBinaryEntries(NiBinaryStream& kStream)
{
    return NSBConstantMap::SaveBinaryEntries(kStream);
}
//---------------------------------------------------------------------------
bool NSBUserDefinedDataBlock::LoadBinaryEntries(NiBinaryStream& kStream)
{
    return NSBConstantMap::LoadBinaryEntries(kStream);
}
//---------------------------------------------------------------------------
