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
#include "NiFogProperty.h"

NiImplementRTTI(NiFogProperty, NiProperty);

NiFogPropertyPtr NiFogProperty::ms_spDefault;

//---------------------------------------------------------------------------
// cloning
//---------------------------------------------------------------------------
NiObject* NiFogProperty::CreateClone(
    NiCloningProcess& kCloning)
{
    NiFogProperty* pkDest = new NiFogProperty;
    CopyMembers(pkDest, kCloning);
    return pkDest;
}
//---------------------------------------------------------------------------
void NiFogProperty::CopyMembers(NiFogProperty* pkDest,
    NiCloningProcess& kCloning)
{
    NiProperty::CopyMembers(pkDest, kCloning);

    pkDest->m_uFlags = m_uFlags;

    pkDest->m_fDepth = m_fDepth;
    pkDest->m_kColor = m_kColor;
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// streaming
//---------------------------------------------------------------------------
NiObject* NiFogProperty::CreateObject()
{
    return new NiFogProperty;
}
//---------------------------------------------------------------------------
void NiFogProperty::LoadBinary(NiStream& kStream)
{
    NiProperty::LoadBinary(kStream);

    // --- Begin NIF conversion code
    if (kStream.GetFileVersion() < NiStream::GetVersion(10, 0, 1, 2))
    {
        // Grab flag array
        m_uFlags = kStream.GetLastNiPropertyFlags();

        if (kStream.GetFileVersion() < NiStream::GetVersion(5, 0, 0, 22))
        {
            // An old bug in NiFogProperty caused data to be stored in wrong 
            // bits.
            // Fog enable was at bit 1 instead of 0:
            bool bFog = (m_uFlags >> 1) & 1; 
            // Fog function was at bits 3-4 instead of 1-2:
            FogFunction eFunc = (FogFunction) ((m_uFlags >> 3) & 3);
            // No other data is stored in m_uFlags, so clear it and store 
            // values in correct positions:
            m_uFlags = 0;
            SetFog(bFog);
            SetFogFunction(eFunc);
        }
        else
        {
            // Shift off bits used by NiProperty
            m_uFlags >>= NiProperty::MAX_POS;

            // Zero out bits unused by NiFogProperty
            m_uFlags &= ((1 << MAX_POS) - 1);
        }
    }
    else
    {
        NiStreamLoadBinary(kStream, m_uFlags);
    }
// --- End NIF conversion code

    // read native type members
    NiStreamLoadBinary(kStream, m_fDepth);
    m_kColor.LoadBinary(kStream);
}
//---------------------------------------------------------------------------
void NiFogProperty::LinkObject(NiStream& kStream)
{
    NiProperty::LinkObject(kStream);
}
//---------------------------------------------------------------------------
bool NiFogProperty::RegisterStreamables(NiStream& kStream)
{
    return NiProperty::RegisterStreamables(kStream);
}
//---------------------------------------------------------------------------
void NiFogProperty::SaveBinary (NiStream& kStream)
{
    NiProperty::SaveBinary(kStream);
    NiStreamSaveBinary(kStream, m_uFlags);
    NiStreamSaveBinary(kStream, m_fDepth);
    m_kColor.SaveBinary(kStream);
}
//---------------------------------------------------------------------------
bool NiFogProperty::IsEqual(NiObject* pkObject)
{
    if (!NiProperty::IsEqual(pkObject))
        return false;

    NiFogProperty* pkFog = (NiFogProperty*) pkObject;

    if (GetFog() != pkFog->GetFog() ||
        m_fDepth != pkFog->m_fDepth ||
        GetFogFunction() != pkFog->GetFogFunction() ||
        m_kColor != pkFog->m_kColor)
    {
        return false;
    }

    return true;
}
//---------------------------------------------------------------------------
void NiFogProperty::GetViewerStrings(NiTArray<char*>* pkStrings)
{
    NiProperty::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(m_RTTI.GetName()));

    pkStrings->Add(NiGetViewerString("Enable", GetFog()));
    pkStrings->Add(NiGetViewerString("Depth", m_fDepth));
    pkStrings->Add(GetViewerString("Function", GetFogFunction()));
    pkStrings->Add(m_kColor.GetViewerString("Color"));
}
//---------------------------------------------------------------------------
char* NiFogProperty::GetViewerString(const char* pcPrefix, FogFunction eFunc)
{
    char* pcString = new char[strlen(pcPrefix) + 20];

    switch (eFunc)
    {
    case FOG_Z_LINEAR:
        sprintf(pcString, "%s = FOG_Z_LINEAR", pcPrefix);
        break;
    case FOG_RANGE_SQ:
        sprintf(pcString, "%s = FOG_RANGE_SQ", pcPrefix);
        break;
    case FOG_VERTEX_ALPHA:
        sprintf(pcString, "%s = FOG_VERTEX_ALPHA", pcPrefix);
        break;
    }

    return pcString;
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// NiStaticDataManager
//---------------------------------------------------------------------------
void NiFogProperty::_SDMInit()
{
    ms_spDefault = new NiFogProperty;
}
//---------------------------------------------------------------------------
    
void NiFogProperty::_SDMShutdown()
{
    assert(ms_spDefault->GetRefCount() == 1);
    ms_spDefault = NULL;
}
//---------------------------------------------------------------------------
