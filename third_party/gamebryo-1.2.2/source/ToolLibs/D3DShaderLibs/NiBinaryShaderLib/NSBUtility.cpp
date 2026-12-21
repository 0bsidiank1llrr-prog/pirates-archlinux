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

#include "NSBUtility.h"
#include "NSBStateGroup.h"
#include "NSBConstantMap.h"

#include <NiD3DUtility.h>
#include <NiSystem.h>

//---------------------------------------------------------------------------
NiD3DRenderer* NSBUtility::ms_pkD3DRenderer = 0;
#if defined(_DEBUG)
unsigned int NSBUtility::ms_uiIndent = 0;
#endif  //#if defined(_DEBUG)
//---------------------------------------------------------------------------
void NSBUtility::SetRenderer(NiD3DRenderer* pkRenderer)
{
    ms_pkD3DRenderer = pkRenderer;
}
//---------------------------------------------------------------------------
NiD3DRenderer* NSBUtility::GetRenderer()
{
    return ms_pkD3DRenderer;
}
//---------------------------------------------------------------------------
bool NSBUtility::SaveBinaryStateGroup(NiBinaryStream& kStream,
    NSBStateGroup* pkStateGroup)
{
    unsigned int uiValue;

    if (pkStateGroup)
    {
        uiValue = 1;
        if (!NiD3DUtility::WriteUInt(kStream, uiValue))
            return false;
        if (!pkStateGroup->SaveBinary(kStream))
            return false;
    }
    else
    {
        uiValue = 0;
        if (!NiD3DUtility::WriteUInt(kStream, uiValue))
            return false;
    }

    return true;
}
//---------------------------------------------------------------------------
bool NSBUtility::LoadBinaryStateGroup(NiBinaryStream& kStream, 
    NSBStateGroup*& pkStateGroup)
{
    unsigned int uiValue;
    if (!NiD3DUtility::ReadUInt(kStream, uiValue))
        return false;

    if (uiValue == 0)
    {
        // No render state group was written
        return true;
    }

    pkStateGroup = new NSBStateGroup();
    assert(pkStateGroup);

    if (!pkStateGroup->LoadBinary(kStream))
    {
        delete pkStateGroup;
        pkStateGroup = 0;
        return false;
    }

    return true;
}
//---------------------------------------------------------------------------
bool NSBUtility::SaveBinaryConstantMap(NiBinaryStream& kStream,
    NSBConstantMap* pkMap)
{
    unsigned int uiValue;

    if (pkMap)
    {
        uiValue = 1;
        if (!NiD3DUtility::WriteUInt(kStream, uiValue))
            return false;

        if (!pkMap->SaveBinary(kStream))
            return false;
    }
    else
    {
        uiValue = 0;
        if (!NiD3DUtility::WriteUInt(kStream, uiValue))
            return false;
    }

    return true;
}
//---------------------------------------------------------------------------
bool NSBUtility::LoadBinaryConstantMap(NiBinaryStream& kStream,
    NSBConstantMap*& pkMap)
{
    unsigned int uiValue;
    if (!NiD3DUtility::ReadUInt(kStream, uiValue))
        return false;

    if (uiValue == 0)
    {
        // No constant map stored
        pkMap = 0;
        return true;
    }

    pkMap = new NSBConstantMap();
    assert(pkMap);

    if (!pkMap->LoadBinary(kStream))
    {
        delete pkMap;
        pkMap = 0;
        return false;
    }

    return true;
}
//---------------------------------------------------------------------------
#if defined(_DEBUG)
//---------------------------------------------------------------------------
void NSBUtility::IndentInsert()
{
    ms_uiIndent += 4;
}
//---------------------------------------------------------------------------
void NSBUtility::IndentRemove()
{
    ms_uiIndent -= 4;
}
//---------------------------------------------------------------------------
void NSBUtility::Dump(FILE* pf, bool bIndent, char* pszFmt, ...)
{
    char    szTemp[1024];
    char    szMessage[1024];

    if (bIndent && (ms_uiIndent != 0))
    {
        szMessage[0] = ' ';
        szMessage[1] = 0;
        for (unsigned int ui = 1; ui < ms_uiIndent; ui++)
            strcat(szMessage, " ");
    }
    else
    {
        szMessage[0] = 0;
    }

    va_list args;
    va_start(args, pszFmt);
    vsprintf(szTemp, pszFmt, args);
    va_end(args);

    strcat(szMessage, szTemp);
    if (pf)
        fputs(szMessage, pf);
    else
        NiOutputDebugString(szMessage);
}
//---------------------------------------------------------------------------
#endif  //#if defined(_DEBUG)
//---------------------------------------------------------------------------
