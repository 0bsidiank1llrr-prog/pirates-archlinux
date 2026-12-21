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

#include "NiRTLib.h"
#include "NiFilename.h"

//---------------------------------------------------------------------------
NiFilename::NiFilename(const char* pFullPath)
{
    m_acSubDir[0] = '\0';

    // Break down the file name here
    Splitpath(pFullPath);
}
//---------------------------------------------------------------------------
void NiFilename::GetFullPath(char* pFullPath) const
{
    Makepath(pFullPath);
}
//---------------------------------------------------------------------------
// helper function for Splitpath
static int FromBack(char c, const char* pStr, int hardLimit)
{
    int iLen = strlen(pStr);

    // Search for the character starting at the back of the string
    for(int j=iLen - 1; j >= hardLimit; j--) 
        if (pStr[j] == c) 
            return j;

    // Didn't find the value so return a sentinel value of -1
    return -1;
}
//---------------------------------------------------------------------------
// Wrapper/replacement for _splitpath. The char arrays should be allocated
// prior to calling this function.
// This function _does not_ handle multibyte characters.
void NiFilename::Splitpath(const char* pStr)
{
    // On c:foo:\b/a\r.bla.hmm, drive=c:,dir=foo:\b/a\, fname=r.bla, ext=.hmm
    // On c:foo:\b\a/r.bla.hmm, drive=c:,dir=foo:\b\a/, fname=r.bla, ext=.hmm
    // On c:foo:\b\a/r.bla.h\mm, drive=c:,dir=foo:\b\a/r.bla.h\, fname=mm, ext=
    // On /c:foo:\b\a/r.bla.h\mm, 
        // drive=,dir=/c:foo:\b\a/r.bla.h\, fname=mm, ext=
    // On :foo:\b\a/r.bla.h\mm, drive=,dir=:foo:\b\a/r.bla.h\, fname=mm, ext=
    // On /,        dir=/,      empty name
    // On bla,      empty dir,  name=bla
    // On /bla,     dir=/,      name=bla
    // On bla/,     dir=bla/,   empty name
    // On /bla/,    dir=/bla/,  empty name

    // Therefore, the algorithm appears to be:
    // 1. startPos = 0, endPos = end-of-string
    // 2. Search ONLY in the second position for colon,i.e. pos 1. 
    //        If one exists, drive = pos(0), pos(1), startPos = 2
    // 3. Search from right for / or \ and take the rightmost.
    // 4. Search from right for period. If period exists:
    //        If pos(period) < pos(\/), ext=empty
    //        else ext = pos(period)->end-of-string, endPos=pos(period)
    // 5. If \/ exists, dir=startPos->slashpos, startPos = slashpos+1
    // 6. name = startPos->endPos-1 + \0
#ifndef MAX
#define MAX(a, b) (((a) > (b)) ? (a) : (b))
#endif
#ifndef MIN
#define MIN(a, b) (((a) < (b)) ? (a) : (b))
#endif
    // One last monkey wrench: people can pass in NULL arguments to indicate
    //   that that variable doesn't need to be filled in.

    // 0. Initialize the strings that aren't NULL pointers
    m_acDrive[0] = '\0';
    m_acExt[0] = '\0';
    m_acDir[0] = '\0';
    m_acFname[0] = '\0';

    if (pStr == NULL)
        return;     // exit early if we're passed a NULL string to parse

    // 1. Initialize the bounds (can be shrunk by drive letter or extension)
    int startPos = 0;
    int endPos = strlen(pStr);
    // Assert: startPos points to position 0
    // Assert: endPos points to \0 at end of string
    if (endPos == 0)
        return;     // exit early if we're passed an empty string

    // 2. Is there a drive letter? Only check the second character, just 
    //    like WIN32.  Need to make sure the string is long enough first.
    if (endPos >= 2 && pStr[1] == ':') 
    { // Yes, there's a drive letter!
        m_acDrive[0] = pStr[0];
        m_acDrive[1] = ':';
        m_acDrive[2] = '\0';
        startPos = 2;
    } // otherwise, startPos remains at the beginning of the string
    // Assert: startPos points to position 0, or position right after :
    // Assert: endPos points to \0 at end of string

    // 3. Search from right for directory separator and take the rightmost.
    //   (but don't search backwards past the drive letter! e.g. \:bla should
    //   not find the slash)
    int iPosDS = MAX(FromBack('\\', pStr, startPos), 
                     FromBack('/', pStr, startPos));
    // Assert: startPos points to pos 0, or pos right after "drive letter:"
    // Assert: endPos points to \0 at end of string

    // 4. Search from right for period. If period exists:
    //        If pos(period) < pos(directory separator), ext=empty
    //        else ext = pos(period)->end-of-string, endPos=pos(period)
    int iPosPeriod = FromBack('.', pStr, startPos);
    // Is there a period?
    if (iPosPeriod != -1)
    {
        // Does the rightmost period occur after the rightmost DS?
        if (iPosPeriod > iPosDS) // If DSpos=-1 (no DS), still works
        {
            strcpy(m_acExt, pStr+iPosPeriod);
            endPos = MIN(endPos, iPosPeriod);
        } // otherwise (DS is to right of period), ext is empty
    }
    // Assert: startPos points to pos 0, or pos right after "drive letter:"
    // Assert: endPos points to \0 at end of string, or . in extension
    
    // 5. If dir. sep. exists, dir=startPos to DSpos, startPos = DSpos+1

    // Is there a directory separator?
    if (iPosDS != -1)
    {
        int howMany = iPosDS-startPos+1; // include the final char
        strncpy(m_acDir, pStr+startPos, MAX(0, howMany));
        m_acDir[howMany] = '\0';
        // set the start position to the start of the Filename (slashpos+1)
        startPos = iPosDS+1;
    }
    // Assert: startPos points to pos 0, pos right after "drive letter:"
    //         (on non-Mac), or pos after directory separator
    // Assert: endPos points to \0 at end of string, or . in extension

    // 6. name = startPos->endPos-1 + \0
    // Copy the filename (startPos->endPos)
    int howMany = endPos-startPos; // don't include the final char
    strncpy(m_acFname, pStr+startPos, MAX(0, howMany));
    m_acFname[howMany] = '\0';
}

//---------------------------------------------------------------------------
// Wrapper/replacement for _makepath.  pStr should already be allocated prior
// to calling this function
void NiFilename::Makepath(char* pStr) const
{
    if (pStr != NULL)
    {
        pStr[0] = '\0'; // Initialize the destination string

        // Copy the drive letter, if provided
        if (m_acDrive[0] != '\0')
        {
            pStr[0] = m_acDrive[0];
            pStr[1] = ':';
            pStr[2] = '\0';
        }

        // Copy the directory, if provided
        if (m_acDir[0] != '\0')
        {
            strcat(pStr, m_acDir);
            // Do we need to append a trailing directory separator?
            int iLen = strlen(pStr);

            if (pStr[iLen-1] != '\\' && pStr[iLen-1] != '/')
            {
                pStr[iLen+1] = '\0';
                pStr[iLen] = '/'; // If so, append the slash
            }
        }

        // Copy the subdirectory, if provided
        if (m_acSubDir[0] != '\0')
        {
            strcat(pStr, m_acSubDir);
            // Do we need to append a trailing directory separator?
            int iLen = strlen(pStr);

            if (pStr[iLen-1] != '\\' && pStr[iLen-1] != '/')
            {
                pStr[iLen+1] = '\0';
                pStr[iLen] = '/'; // If so, append the slash
            }
        }

        // Copy the filename, if provided
        if (m_acFname[0] != '\0')
            strcat(pStr, m_acFname);

        // Copy the extension, if provided
        if (m_acExt[0] != '\0')
        {   // Do we need to prepend a period?
            if (m_acExt[0] != '.')
                strcat(pStr, ".");
            strcat(pStr, m_acExt);
        }
    }
}
