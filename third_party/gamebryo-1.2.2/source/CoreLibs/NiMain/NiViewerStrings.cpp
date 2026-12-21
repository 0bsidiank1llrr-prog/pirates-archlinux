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
#include "NiMainPCH.h"

#include "NiViewerStrings.h"

//---------------------------------------------------------------------------
char* NiGetViewerString (const char* pRttiName)
{
    char* pString = new char[strlen(pRttiName)+9];
    sprintf(pString,"--- %s ---",pRttiName);
    return pString;
}
//---------------------------------------------------------------------------
char* NiGetViewerString (const char* pPrefix, bool bValue)
{
    char* pString = new char[strlen(pPrefix)+9];
    if ( bValue )
        sprintf(pString,"%s = true",pPrefix);
    else
        sprintf(pString,"%s = false",pPrefix);
    return pString;
}
//---------------------------------------------------------------------------
char* NiGetViewerString (const char* pPrefix, char cValue)
{
    char* pString = new char[strlen(pPrefix)+5];
    sprintf(pString,"%s = %c",pPrefix,cValue);
    return pString;
}
//---------------------------------------------------------------------------
char* NiGetViewerString (const char* pPrefix, unsigned char ucValue)
{
    char* pString = new char[strlen(pPrefix)+7];
    sprintf(pString,"%s = %u",pPrefix,(unsigned int)ucValue);
    return pString;
}
//---------------------------------------------------------------------------
char* NiGetViewerString (const char* pPrefix, short sValue)
{
    char* pString = new char[strlen(pPrefix)+10];
    sprintf(pString,"%s = %hd",pPrefix,sValue);
    return pString;
}
//---------------------------------------------------------------------------
char* NiGetViewerString (const char* pPrefix, unsigned short usValue)
{
    char* pString = new char[strlen(pPrefix)+9];
    sprintf(pString,"%s = %hu",pPrefix,usValue);
    return pString;
}
//---------------------------------------------------------------------------
char* NiGetViewerString (const char* pPrefix, int iValue)
{
    char* pString = new char[strlen(pPrefix)+15];
    sprintf(pString,"%s = %d",pPrefix,iValue);
    return pString;
}
//---------------------------------------------------------------------------
char* NiGetViewerString (const char* pPrefix, unsigned int uiValue)
{
    char* pString = new char[strlen(pPrefix)+14];
    sprintf(pString,"%s = %u",pPrefix,uiValue);
    return pString;
}
//---------------------------------------------------------------------------
char* NiGetViewerString (const char* pPrefix, long lValue)
{
    char* pString = new char[strlen(pPrefix)+15];
    sprintf(pString,"%s = %ld",pPrefix,lValue);
    return pString;
}
//---------------------------------------------------------------------------
char* NiGetViewerString (const char* pPrefix, unsigned long ulValue)
{
    char* pString = new char[strlen(pPrefix)+14];
    sprintf(pString,"%s = %lu",pPrefix,ulValue);
    return pString;
}
//---------------------------------------------------------------------------
char* NiGetViewerString (const char* pPrefix, float fValue)
{
    char* pString = new char[strlen(pPrefix)+20];
    sprintf(pString,"%s = %g",pPrefix,fValue);
    return pString;
}
//---------------------------------------------------------------------------
char* NiGetViewerString (const char* pPrefix, double dValue)
{
    char* pString = new char[strlen(pPrefix)+20];
    sprintf(pString,"%s = %g",pPrefix,dValue);
    return pString;
}
//---------------------------------------------------------------------------
char* NiGetViewerString (const char* pPrefix, void* pValue)
{
    char* pString = new char[strlen(pPrefix)+16];
    sprintf(pString,"%s = %p",pPrefix,pValue);
    return pString;
}
//---------------------------------------------------------------------------
char* NiGetViewerString (const char* pPrefix, const char* pValue)
{
    char* pString;

    if ( pValue )
    {
        pString = new char[strlen(pPrefix)+strlen(pValue)+4];
        sprintf(pString,"%s = %s",pPrefix,pValue);
    }
    else
    {
        pString = new char[strlen(pPrefix)+8];
        sprintf(pString,"%s = NULL",pPrefix);
    }

    return pString;
}
//---------------------------------------------------------------------------
