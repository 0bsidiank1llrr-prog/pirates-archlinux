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

#include "NiMessageBox.h"
#include "NiOS.h"
#include "NiRTLib.h"

MessageBoxFunction NiMessageBox::ms_pfnMessageBox = 
    NiMessageBox::DefaultMessageBox;

//---------------------------------------------------------------------------
unsigned int NiMessageBox::DefaultMessageBox(const char* pcText, 
    const char* pcCaption, void* pvExtraData)
{
    fprintf(stderr, "%s: %s\n", pcCaption, pcText);
    return 0;
}
//---------------------------------------------------------------------------
