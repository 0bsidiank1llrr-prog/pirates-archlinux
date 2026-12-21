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

#include "NiBool.h"
#include "NiZBufferProperty.h"

NiImplementRTTI(NiZBufferProperty, NiProperty);

NiZBufferPropertyPtr NiZBufferProperty::ms_spDefault;

//---------------------------------------------------------------------------
// cloning
//---------------------------------------------------------------------------
NiObject* NiZBufferProperty::CreateClone(
    NiCloningProcess& kCloning)
{
    NiZBufferProperty* pkDest = new NiZBufferProperty;
    CopyMembers(pkDest, kCloning);
    return pkDest;
}
//---------------------------------------------------------------------------
void NiZBufferProperty::CopyMembers(NiZBufferProperty* pkDest,
    NiCloningProcess& kCloning)
{
    NiProperty::CopyMembers(pkDest, kCloning);
    pkDest->m_uFlags = m_uFlags;
    pkDest->m_eTest = m_eTest;
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// streaming
//---------------------------------------------------------------------------
NiObject* NiZBufferProperty::CreateObject()
{
    return new NiZBufferProperty;
}
//---------------------------------------------------------------------------
void NiZBufferProperty::LoadBinary(NiStream& kStream)
{
    NiProperty::LoadBinary(kStream);

// --- Begin NIF conversion code
    if (kStream.GetFileVersion() < NiStream::GetVersion(10, 0, 1, 2))
    {
        // Grab flag array
        m_uFlags = kStream.GetLastNiPropertyFlags();

        // Shift off bits used by NiProperty
        m_uFlags >>= NiProperty::MAX_POS;

        // Zero out bits unused by NiZBufferProperty
        m_uFlags &= ((1 << MAX_POS) - 1);
    }
    else
    {
        NiStreamLoadBinary(kStream, m_uFlags);
    }
// --- End NIF conversion code

    if (kStream.GetFileVersion() >= NiStream::GetVersion(4, 1, 0, 5))
    {
        NiStreamLoadEnum(kStream, m_eTest);
    }
}
//---------------------------------------------------------------------------
void NiZBufferProperty::LinkObject(NiStream& kStream)
{
    NiProperty::LinkObject(kStream);
}
//---------------------------------------------------------------------------
bool NiZBufferProperty::RegisterStreamables(NiStream& kStream)
{
    return NiProperty::RegisterStreamables(kStream);
}
//---------------------------------------------------------------------------
void NiZBufferProperty::SaveBinary(NiStream& kStream)
{
    NiProperty::SaveBinary(kStream);
    NiStreamSaveBinary(kStream, m_uFlags);
    NiStreamSaveEnum(kStream, m_eTest);
}
//---------------------------------------------------------------------------
bool NiZBufferProperty::IsEqual(NiObject* pkObject)
{
    if (!NiProperty::IsEqual(pkObject))
        return false;

    NiZBufferProperty* pkZBuffer = (NiZBufferProperty*) pkObject;

    if (GetZBufferTest() != pkZBuffer->GetZBufferTest() ||
        GetZBufferWrite() != pkZBuffer->GetZBufferWrite() ||
        GetTestFunction() != pkZBuffer->GetTestFunction())
    {
        return false;
    }

    return true;
}
//---------------------------------------------------------------------------
void NiZBufferProperty::GetViewerStrings(NiTArray<char*>* pkStrings)
{
    NiProperty::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiZBufferProperty::m_RTTI.GetName()));

    pkStrings->Add(NiGetViewerString("m_bZTest", GetZBufferTest()));
    pkStrings->Add(NiGetViewerString("m_bZWrite", GetZBufferWrite()));

    char* apcTests[TEST_MAX_MODES] = 
    {
        "TEST_ALWAYS",
        "TEST_LESS",
        "TEST_EQUAL",
        "TEST_LESSEQUAL",
        "TEST_GREATER",
        "TEST_NOTEQUAL",
        "TEST_GREATEREQUAL",
        "TEST_NEVER",
    };

    pkStrings->Add(NiGetViewerString("m_eTest", apcTests[m_eTest]));
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// NiStaticDataManager
//---------------------------------------------------------------------------
void NiZBufferProperty::_SDMInit()
{
    ms_spDefault = new NiZBufferProperty;
}
//---------------------------------------------------------------------------
    
void NiZBufferProperty::_SDMShutdown()
{
    assert(ms_spDefault->GetRefCount() == 1);
    ms_spDefault = NULL;
}
//---------------------------------------------------------------------------
