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

#include "NiVertexColorProperty.h"

NiImplementRTTI(NiVertexColorProperty,NiProperty);

NiVertexColorPropertyPtr NiVertexColorProperty::ms_spDefault;

//---------------------------------------------------------------------------
// cloning
//---------------------------------------------------------------------------
NiObject* NiVertexColorProperty::CreateClone(
    NiCloningProcess& kCloning)
{
    NiVertexColorProperty* pkDest = new NiVertexColorProperty;
    CopyMembers(pkDest, kCloning);
    return pkDest;
}
//---------------------------------------------------------------------------
void NiVertexColorProperty::CopyMembers(NiVertexColorProperty* pkDest,
    NiCloningProcess& kCloning)
{
    NiProperty::CopyMembers(pkDest, kCloning);

    pkDest->m_uFlags = m_uFlags;
    pkDest->m_eSource = m_eSource;
    pkDest->m_eLighting = m_eLighting;
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// streaming
//---------------------------------------------------------------------------
NiObject* NiVertexColorProperty::CreateObject()
{
    return new NiVertexColorProperty;
}
//---------------------------------------------------------------------------
void NiVertexColorProperty::LoadBinary(NiStream& kStream)
{
    NiProperty::LoadBinary(kStream);

// --- Begin NIF conversion code
    if (kStream.GetFileVersion() < NiStream::GetVersion(10, 0, 1, 2))
    {
        // Grab flag array
        m_uFlags = kStream.GetLastNiPropertyFlags();

        // Shift off bits used by NiProperty
        m_uFlags >>= NiProperty::MAX_POS;

        // Zero out bits unused by NiVertexColorProperty
        m_uFlags &= ((1 << MAX_POS) - 1);
    }
    else
    {
        NiStreamLoadBinary(kStream, m_uFlags);
    }
// --- End NIF conversion code

    NiStreamLoadEnum(kStream, m_eSource);
    NiStreamLoadEnum(kStream, m_eLighting);
}
//---------------------------------------------------------------------------
void NiVertexColorProperty::LinkObject(NiStream& kStream)
{
    NiProperty::LinkObject(kStream);
}
//---------------------------------------------------------------------------
bool NiVertexColorProperty::RegisterStreamables(NiStream& kStream)
{
    return NiProperty::RegisterStreamables(kStream);
}
//---------------------------------------------------------------------------
void NiVertexColorProperty::SaveBinary(NiStream& kStream)
{
    NiProperty::SaveBinary(kStream);

    NiStreamSaveBinary(kStream, m_uFlags);
    NiStreamSaveEnum(kStream, m_eSource);
    NiStreamSaveEnum(kStream, m_eLighting);
}
//---------------------------------------------------------------------------
bool NiVertexColorProperty::IsEqual(NiObject* pkObject)
{
    if (!NiProperty::IsEqual(pkObject))
        return false;

    NiVertexColorProperty* pkVC = (NiVertexColorProperty*) pkObject;

    if (GetSourceMode() != pkVC->GetSourceMode() ||
        GetLightingMode() != pkVC->GetLightingMode())
    {
        return false;
    }

    return true;
}
//---------------------------------------------------------------------------
void NiVertexColorProperty::GetViewerStrings(NiTArray<char*>* pkStrings)
{
    NiProperty::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiVertexColorProperty::m_RTTI.GetName()));

    pkStrings->Add(GetViewerString("m_eSource", GetSourceMode()));
    pkStrings->Add(GetViewerString("m_eLighting", GetLightingMode()));
}
//---------------------------------------------------------------------------
char* NiVertexColorProperty::GetViewerString(const char* pcPrefix,
    SourceVertexMode eMode)
{
    char* pcString = new char[strlen(pcPrefix)+26];

    switch (eMode)
    {
    case SOURCE_IGNORE:
        sprintf(pcString,"%s = SOURCE_IGNORE", pcPrefix);
        break;
    case SOURCE_EMISSIVE:
        sprintf(pcString,"%s = SOURCE_EMISSIVE", pcPrefix);
        break;
    case SOURCE_AMB_DIFF:
        sprintf(pcString,"%s = SOURCE_AMB_DIFF", pcPrefix);
        break;
    }

    return pcString;
}
//---------------------------------------------------------------------------
char* NiVertexColorProperty::GetViewerString(const char* pcPrefix,
    LightingMode eMode)
{
    char* pcString = new char[strlen(pcPrefix)+26];

    switch (eMode)
    {
    case LIGHTING_E:
        sprintf(pcString,"%s = LIGHTING_E", pcPrefix);
        break;
    case LIGHTING_E_A_D:
        sprintf(pcString,"%s = LIGHTING_E_A_D", pcPrefix);
        break;
    }

    return pcString;
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// NiStaticDataManager
//---------------------------------------------------------------------------
void NiVertexColorProperty::_SDMInit()
{
    ms_spDefault = new NiVertexColorProperty;
}
//---------------------------------------------------------------------------
    
void NiVertexColorProperty::_SDMShutdown()
{
    assert(ms_spDefault->GetRefCount() == 1);
    ms_spDefault = NULL;
}
//---------------------------------------------------------------------------
