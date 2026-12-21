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

#include "NiStencilProperty.h"

NiImplementRTTI(NiStencilProperty,NiProperty);

NiStencilPropertyPtr NiStencilProperty::ms_spDefault;

//---------------------------------------------------------------------------
// cloning
//---------------------------------------------------------------------------
NiObject* NiStencilProperty::CreateClone (
    NiCloningProcess& kCloning)
{
    NiStencilProperty* pDest = new NiStencilProperty;
    CopyMembers(pDest, kCloning);
    return pDest;
}
//---------------------------------------------------------------------------
void NiStencilProperty::CopyMembers (NiStencilProperty* pDest,
    NiCloningProcess& kCloning)
{
    NiProperty::CopyMembers(pDest, kCloning);

    pDest->m_bEnable = m_bEnable;

    pDest->m_eTest = m_eTest;

    pDest->m_uiRef = m_uiRef;
    pDest->m_uiMask = m_uiMask;

    pDest->m_eFailAct = m_eFailAct;
    pDest->m_eZFailAct = m_eZFailAct;
    pDest->m_ePassAct = m_ePassAct;

    pDest->m_eDrawMode = m_eDrawMode;
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// streaming
//---------------------------------------------------------------------------
NiObject* NiStencilProperty::CreateObject()
{
    return new NiStencilProperty;
}
//---------------------------------------------------------------------------
void NiStencilProperty::LoadBinary (NiStream& stream)
{
    NiProperty::LoadBinary(stream);

    NiStreamLoadBinary(stream, m_bEnable);

    NiStreamLoadEnum(stream, m_eTest);

    NiStreamLoadBinary(stream, m_uiRef);
    NiStreamLoadBinary(stream, m_uiMask);

    NiStreamLoadEnum(stream, m_eFailAct);
    NiStreamLoadEnum(stream, m_eZFailAct);
    NiStreamLoadEnum(stream, m_ePassAct);

    NiStreamLoadEnum(stream, m_eDrawMode);
}
//---------------------------------------------------------------------------
void NiStencilProperty::LinkObject (NiStream& stream)
{
    NiProperty::LinkObject(stream);
}
//---------------------------------------------------------------------------
bool NiStencilProperty::RegisterStreamables (NiStream& stream)
{
    return NiProperty::RegisterStreamables(stream);
}
//---------------------------------------------------------------------------
void NiStencilProperty::SaveBinary (NiStream& stream)
{
    NiProperty::SaveBinary(stream);

    NiStreamSaveBinary(stream, m_bEnable);

    NiStreamSaveEnum(stream, m_eTest);

    NiStreamSaveBinary(stream, m_uiRef);
    NiStreamSaveBinary(stream, m_uiMask);

    NiStreamSaveEnum(stream, m_eFailAct);
    NiStreamSaveEnum(stream, m_eZFailAct);
    NiStreamSaveEnum(stream, m_ePassAct);

    NiStreamSaveEnum(stream, m_eDrawMode);
}
//---------------------------------------------------------------------------
bool NiStencilProperty::IsEqual (NiObject* pObject)
{
    if ( !NiProperty::IsEqual(pObject) )
        return false;

    NiStencilProperty* pStencil = (NiStencilProperty*) pObject;

    if ( (pStencil->m_bEnable != m_bEnable)
        || (pStencil->m_eTest != m_eTest)
        || (pStencil->m_uiRef != m_uiRef)
        || (pStencil->m_uiMask != m_uiMask)
        || (pStencil->m_eFailAct != m_eFailAct)
        || (pStencil->m_eZFailAct != m_eZFailAct)
        || (pStencil->m_ePassAct != m_ePassAct)
        || (pStencil->m_eDrawMode != m_eDrawMode) )
    {
        return false;
    }

    return true;
}
//---------------------------------------------------------------------------
char* NiStencilProperty::GetViewerString (const char* pPrefix, 
    TestFunc eFunc)
{
    char* pString = new char[strlen(pPrefix)+22];

    switch ( eFunc )
    {
    case TEST_NEVER: 
        sprintf(pString,"%s = TEST_NEVER",pPrefix);
        break;
    case TEST_LESS:
        sprintf(pString,"%s = TEST_LESS",pPrefix);
        break;
    case TEST_EQUAL: 
        sprintf(pString,"%s = TEST_EQUAL",pPrefix);
        break;
    case TEST_LESSEQUAL: 
        sprintf(pString,"%s = TEST_LESSEQUAL",pPrefix);
        break;
    case TEST_GREATER:
        sprintf(pString,"%s = TEST_GREATER",pPrefix);
        break;
    case TEST_NOTEQUAL:
        sprintf(pString,"%s = TEST_NOTEQUAL",pPrefix);
        break;
    case TEST_GREATEREQUAL: 
        sprintf(pString,"%s = TEST_GREATEREQUAL",pPrefix);
        break;
    case TEST_ALWAYS: 
        sprintf(pString,"%s = TEST_ALWAYS",pPrefix);
        break;
    }

    return pString;
}
//---------------------------------------------------------------------------
char* NiStencilProperty::GetViewerString (const char* pPrefix, 
    Action eAct)
{
    char* pString = new char[strlen(pPrefix)+22];

    switch ( eAct )
    {
    case ACTION_KEEP:
        sprintf(pString,"%s = ACTION_KEEP",pPrefix);
        break;
    case ACTION_ZERO:
        sprintf(pString,"%s = ACTION_ZERO",pPrefix);
        break;
    case ACTION_REPLACE:
        sprintf(pString,"%s = ACTION_REPLACE",pPrefix);
        break;
    case ACTION_INCREMENT:
        sprintf(pString,"%s = ACTION_INCREMENT",pPrefix);
        break;
    case ACTION_DECREMENT:
        sprintf(pString,"%s = ACTION_DECREMENT",pPrefix);
        break;
    case ACTION_INVERT:
        sprintf(pString,"%s = ACTION_INVERT",pPrefix);
        break;
    }

    return pString;
}
//---------------------------------------------------------------------------
char* NiStencilProperty::GetViewerString (const char* pPrefix, 
    DrawMode eMode)
{
    char* pString = new char[strlen(pPrefix)+22];

    switch ( eMode )
    {
    case DRAW_CCW_OR_BOTH: 
        sprintf(pString,"%s = DRAW_CCW_OR_BOTH",pPrefix);
        break;
    case DRAW_CCW: 
        sprintf(pString,"%s = DRAW_CCW",pPrefix);
        break;
    case DRAW_CW: 
        sprintf(pString,"%s = DRAW_CW",pPrefix);
        break;
    case DRAW_BOTH: 
        sprintf(pString,"%s = DRAW_BOTH",pPrefix);
        break;
    }

    return pString;
}
//---------------------------------------------------------------------------
void NiStencilProperty::GetViewerStrings (NiTArray<char*>* pStrings)
{
    NiProperty::GetViewerStrings(pStrings);

    pStrings->Add(NiGetViewerString(NiStencilProperty::m_RTTI.GetName()));

    pStrings->Add(NiGetViewerString("m_bEnable",  GetStencilOn()));
    pStrings->Add(NiGetViewerString("m_uiRef",  GetStencilReference()));
    pStrings->Add(NiGetViewerString("m_uiMask",  GetStencilMask()));
    pStrings->Add(GetViewerString("m_eTest",  GetStencilFunction()));
    pStrings->Add(GetViewerString("m_eFailAct",  GetStencilFailAction()));
    pStrings->Add(GetViewerString("m_eZFailAct",  
        GetStencilPassZFailAction()));
    pStrings->Add(GetViewerString("m_ePassAct",  GetStencilPassAction()));
    pStrings->Add(GetViewerString("m_eDrawMode",  GetDrawMode()));
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// NiStaticDataManager
//---------------------------------------------------------------------------
void NiStencilProperty::_SDMInit()
{
    ms_spDefault = new NiStencilProperty;
}
//---------------------------------------------------------------------------
    
void NiStencilProperty::_SDMShutdown()
{
    assert(ms_spDefault->GetRefCount() == 1);
    ms_spDefault = NULL;
}
//---------------------------------------------------------------------------
