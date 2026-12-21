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
#include "NiSystem.h"
#include "NiSystemTimeLock.h"

//---------------------------------------------------------------------------
void ReadNDLDevLock(char* pResult)
{
    char* pDevLock = getenv("ndldevlock");
    if (pDevLock)
        strcpy(pResult, pDevLock);
    else
        pResult[0] = '\0';
}
//---------------------------------------------------------------------------
void NormalizeExpireTime(unsigned long &ulTime)
{/**/}
//---------------------------------------------------------------------------
void DialogBoxExit(const char* pText, const char* pCaption)
{
    NiMessageBox(pText,pCaption);
    exit(0);
}
//---------------------------------------------------------------------------
bool CheckForTimeReset(unsigned int uiDecExpire)
{
    struct _finddata_t info;
    long handle = _findfirst("c:/windows/*.*",&info);
    if ( handle != -1 )
    {
        while ( _findnext(handle,&info) != -1 )
        {
            // If any file is more than 1 hour newer than the expiration time,
            // somebody is probably being a very bad bunny...
            // 3600 = 1 hr * 60 * 60
            if ( unsigned(info.time_write) > uiDecExpire+3600 )
                return true;
        }
    }
    return false;
}
//---------------------------------------------------------------------------
