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

#include "NiRTLib.h"
#include "NiFilename.h"
#include "NiOS.h"

//---------------------------------------------------------------------------
NiFilename::NiFilename(const char* pFullPath)
{
    m_acSubDir[0] = '\0';

    // Break down the file name here
    Splitpath(pFullPath);
}
//---------------------------------------------------------------------------
void NiFilename::GetFullPath(char *pFullPath) const
{
    Makepath(pFullPath);
}
//---------------------------------------------------------------------------
// Wrapper/replacement for _splitpath. The char arrays should be allocated
// prior to calling this function.
// This function _does not_ handle multibyte characters.
void NiFilename::Splitpath(const char* pStr)
{
    _splitpath(pStr, m_acDrive, m_acDir, m_acFname, m_acExt);
}

//---------------------------------------------------------------------------
// Wrapper/replacement for _makepath.  pStr should already be allocated prior
// to calling this function
void NiFilename::Makepath(char* pStr) const
{
    // Deal with potential subdirectory by appending
    // Copy the subdirectory, if provided
    if (m_acSubDir[0] != '\0')
    {
        assert((strlen(m_acDir) + strlen(m_acSubDir)) < _MAX_DIR);
        char aTemp[_MAX_DIR];
        aTemp[0] = '\0';

        // Start with existing directory
        strcat(aTemp, m_acDir);

        // Do we need to append a trailing directory separator?
        int iLen = strlen(aTemp);

        if (iLen && aTemp[iLen-1] != '\\' && aTemp[iLen-1] != '/')
        {
            aTemp[iLen+1] = '\0';
            aTemp[iLen] = '\\'; // If so, append the slash
        }

        // Append subdirectory
        strcat(aTemp, m_acSubDir);

        _makepath(pStr, m_acDrive, aTemp, m_acFname, m_acExt);
    }
    else
    {
        _makepath(pStr, m_acDrive, m_acDir, m_acFname, m_acExt);
    }
}
//---------------------------------------------------------------------------
