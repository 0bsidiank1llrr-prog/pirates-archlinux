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
#include "NiSystemPCH.h"

#include "NiFile.h"

NiFile::FILECREATEFUNC NiFile::ms_pfnFileCreateFunc = 
    NiFile::DefaultFileCreateFunc;

NiFile::FILEACCESSFUNC NiFile::ms_pfnFileAccessFunc =
    NiFile::DefaultFileAccessFunc;
    
//---------------------------------------------------------------------------
NiFile* NiFile::GetFile(const char *pcName, OpenMode eMode,
    unsigned int uiSize)
{
    return ms_pfnFileCreateFunc(pcName, eMode, uiSize);
}

//---------------------------------------------------------------------------
NiFile* NiFile::DefaultFileCreateFunc(const char *pcName, OpenMode eMode,
    unsigned int uiSize)
{
    return new NiFile(pcName, eMode, uiSize);
}

//---------------------------------------------------------------------------
void NiFile::SetFileCreateFunc(FILECREATEFUNC pfnFunc)
{
    ms_pfnFileCreateFunc = (pfnFunc == NULL) ? DefaultFileCreateFunc : pfnFunc;
}

//---------------------------------------------------------------------------
bool NiFile::Access(const char *pcName, OpenMode eMode)
{
    return ms_pfnFileAccessFunc(pcName, eMode);
}

//---------------------------------------------------------------------------
bool NiFile::DefaultFileAccessFunc(const char *pcName, OpenMode eMode)
{
    NiFile kFile(pcName, eMode, 0);
    return kFile.m_bGood;
}

//---------------------------------------------------------------------------
void NiFile::SetFileAccessFunc(FILEACCESSFUNC pfnFunc)
{
    ms_pfnFileAccessFunc = (pfnFunc == NULL) ? DefaultFileAccessFunc : pfnFunc;
}

//---------------------------------------------------------------------------
NiFile::operator bool() const
{
    return m_bGood;
}
