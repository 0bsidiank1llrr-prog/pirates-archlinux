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

#include "NSBUserDefinedDataSet.h"
#include "NSBUtility.h"

#include <NiD3DUtility.h>
#include <NiD3DShaderConstantMap.h>
#include <NiD3DShaderFactory.h>

//---------------------------------------------------------------------------
NSBUserDefinedDataSet::NSBUserDefinedDataSet()
{
    m_kBlockIter = 0;
    m_kUserDefinedDataBlocks.RemoveAll();
}
//---------------------------------------------------------------------------
NSBUserDefinedDataSet::~NSBUserDefinedDataSet()
{
    NSBUserDefinedDataBlock* pkBlock = GetFirstBlock();
    while (pkBlock)
    {
        delete pkBlock;
        pkBlock = GetNextBlock();
    }
    m_kUserDefinedDataBlocks.RemoveAll();
}
//---------------------------------------------------------------------------
unsigned int NSBUserDefinedDataSet::GetBlockCount()
{
    return m_kUserDefinedDataBlocks.GetSize();
}
//---------------------------------------------------------------------------
NSBUserDefinedDataBlock* NSBUserDefinedDataSet::GetBlock(const char* pacName, 
    bool bCreate)
{
    NiTListIterator kIter;
    NSBUserDefinedDataBlock* pkBlock;

    kIter = m_kUserDefinedDataBlocks.GetHeadPos();
    while (kIter)
    {
        pkBlock = m_kUserDefinedDataBlocks.GetNext(kIter);
        if (pkBlock && !stricmp(pkBlock->GetName(), pacName))
        {
            if (bCreate)
            {
                NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, 
                    true, "* WARNING: NSBUserDefinedDataSet::GetBlock\n"
                    "    Block %s already in set\n"
                    "    Create was true - POTENTIAL OVERWRITE ISSUE!\n", 
                    pacName);
            }
            return pkBlock;
        }
    }

    if (bCreate)
    {
        pkBlock = new NSBUserDefinedDataBlock(pacName);
        assert(pkBlock && 
            "NSBUserDefinedDataSet::GetBlock> Failed allocation!");

        // Add it to the list
        m_kUserDefinedDataBlocks.AddTail(pkBlock);

        return pkBlock;
    }
    return 0;
}
//---------------------------------------------------------------------------
NSBUserDefinedDataBlock* NSBUserDefinedDataSet::GetFirstBlock()
{
    m_kBlockIter = m_kUserDefinedDataBlocks.GetHeadPos();
    if (m_kBlockIter)
        return m_kUserDefinedDataBlocks.GetNext(m_kBlockIter);
    return 0;
}
//---------------------------------------------------------------------------
NSBUserDefinedDataBlock* NSBUserDefinedDataSet::GetNextBlock()
{
    if (m_kBlockIter)
        return m_kUserDefinedDataBlocks.GetNext(m_kBlockIter);
    return 0;
}
//---------------------------------------------------------------------------
bool NSBUserDefinedDataSet::SaveBinary(NiBinaryStream& kStream)
{
    unsigned int uiCount = GetBlockCount();

    if (!NiD3DUtility::WriteUInt(kStream, uiCount))
    {
        NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, 
            true, "* ERROR: NSBUserDefinedDataSet::SaveBinary\n"
            "    Failed to write count!\n");
        return false;
    }

    NSBUserDefinedDataBlock* pkBlock = GetFirstBlock();
    while (pkBlock)
    {
        if (!pkBlock->SaveBinary(kStream))
        {
            NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, 
                true, "* ERROR: NSBUserDefinedDataSet::SaveBinary\n"
                "    Failed to write block %s!\n",
                pkBlock->GetName());
            return false;
        }
        pkBlock = GetNextBlock();
    }

    return true;
}
//---------------------------------------------------------------------------
bool NSBUserDefinedDataSet::LoadBinary(NiBinaryStream& kStream)
{
    unsigned int uiCount;

    if (!NiD3DUtility::ReadUInt(kStream, uiCount))
    {
        NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, 
            false, "* ERROR: NSBUserDefinedDataSet::LoadBinary\n"
            "    Failed to read count!\n");
        return false;
    }

    for (unsigned int ui = 0; ui < uiCount; ui++)
    {
        NSBUserDefinedDataBlock* pkBlock = 
            new NSBUserDefinedDataBlock(0);
        assert(pkBlock);

        if (!pkBlock->LoadBinary(kStream))
        {
            NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, 
                false, "* ERROR: NSBUserDefinedDataSet::LoadBinary\n"
                "    Failed to read block %2d of %2d\n", 
                ui, uiCount);
            return false;
        }

        m_kUserDefinedDataBlocks.AddTail(pkBlock);
    }

    return true;
}
//---------------------------------------------------------------------------
#if defined(_DEBUG)
//---------------------------------------------------------------------------
void NSBUserDefinedDataSet::Dump(FILE* pf)
{
    NSBUtility::Dump(pf, true, "UserDefinedDataSet\n");
    NSBUtility::IndentInsert();

    NSBUtility::Dump(pf, true, "Count %d\n", GetBlockCount());

    NSBUserDefinedDataBlock* pkBlock;

    NiTListIterator kIter = m_kUserDefinedDataBlocks.GetHeadPos();
    while (kIter)
    {
        pkBlock = m_kUserDefinedDataBlocks.GetNext(kIter);
        if (pkBlock)
        {
            pkBlock->Dump(pf);
        }
    }
    NSBUtility::IndentRemove();
    NSBUtility::IndentRemove();
}
//---------------------------------------------------------------------------
#endif  //#if defined(_DEBUG)
//---------------------------------------------------------------------------
