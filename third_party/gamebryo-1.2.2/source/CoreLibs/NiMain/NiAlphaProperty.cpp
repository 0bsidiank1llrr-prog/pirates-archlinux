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

#include "NiAlphaProperty.h"
#include "NiBool.h"

#if defined(PS2)
#include <eestruct.h>
#endif

NiImplementRTTI(NiAlphaProperty,NiProperty);

NiAlphaPropertyPtr NiAlphaProperty::ms_spDefault;

//---------------------------------------------------------------------------
// cloning
//---------------------------------------------------------------------------
NiObject* NiAlphaProperty::CreateClone(
    NiCloningProcess& kCloning)
{
    NiAlphaProperty* pkDest = new NiAlphaProperty;
    CopyMembers(pkDest, kCloning);
    return pkDest;
}
//---------------------------------------------------------------------------
void NiAlphaProperty::CopyMembers(NiAlphaProperty* pkDest,
    NiCloningProcess& kCloning)
{
    NiProperty::CopyMembers(pkDest, kCloning);

    pkDest->m_uFlags = m_uFlags;

    pkDest->m_ucAlphaTestRef = m_ucAlphaTestRef;

#if defined(PS2)
    pkDest->m_ulGSAlpha = m_ulGSAlpha;
#endif
}
//---------------------------------------------------------------------------
// streaming
//---------------------------------------------------------------------------
NiObject* NiAlphaProperty::CreateObject()
{
    return new NiAlphaProperty;
}
//---------------------------------------------------------------------------
void NiAlphaProperty::LoadBinary(NiStream& kStream)
{
    NiProperty::LoadBinary(kStream);

// --- Begin NIF conversion code
    if (kStream.GetFileVersion() < NiStream::GetVersion(10, 0, 1, 2))
    {
        // Grab flag array
        m_uFlags = kStream.GetLastNiPropertyFlags();

        // Shift off bits used by NiProperty
        m_uFlags >>= NiProperty::MAX_POS;

        // Zero out bits unused by NiAlphaProperty
        m_uFlags &= ((1 << MAX_POS) - 1);
    }
    else
    {
        NiStreamLoadBinary(kStream, m_uFlags);
    }
// --- End NIF conversion code

    NiStreamLoadBinary(kStream, m_ucAlphaTestRef);

#if defined(PS2)
    UpdateGSAlpha();
#endif
}
//---------------------------------------------------------------------------
void NiAlphaProperty::LinkObject(NiStream& kStream)
{
    NiProperty::LinkObject(kStream);
}
//---------------------------------------------------------------------------
bool NiAlphaProperty::RegisterStreamables(NiStream& kStream)
{
    return NiProperty::RegisterStreamables(kStream);
}
//---------------------------------------------------------------------------
void NiAlphaProperty::SaveBinary(NiStream& kStream)
{
    NiProperty::SaveBinary(kStream);

    NiStreamSaveBinary(kStream, m_uFlags);

    NiStreamSaveBinary(kStream, m_ucAlphaTestRef);
}
//---------------------------------------------------------------------------
bool NiAlphaProperty::IsEqual(NiObject* pkObject)
{
    if (!NiProperty::IsEqual(pkObject))
        return false;

    NiAlphaProperty* pkAlpha = (NiAlphaProperty*) pkObject;

    if (GetAlphaBlending() != pkAlpha->GetAlphaBlending() ||
        GetSrcBlendMode() != pkAlpha->GetSrcBlendMode() ||
        GetDestBlendMode() != pkAlpha->GetDestBlendMode() || 
        GetAlphaTesting() != pkAlpha->GetAlphaTesting() ||
        GetTestMode() != pkAlpha->GetTestMode() ||
        GetTestRef() != pkAlpha->GetTestRef() ||
		GetNoSorter() != pkAlpha->GetNoSorter())
    {
        return false;
    }

    return true;
}
//---------------------------------------------------------------------------
void NiAlphaProperty::GetViewerStrings(NiTArray<char*>* pkStrings)
{
    NiProperty::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiAlphaProperty::m_RTTI.GetName()));

    pkStrings->Add(NiGetViewerString("m_bAlpha",  GetAlphaBlending()));
    pkStrings->Add(GetViewerString("m_eSrcBlend", GetSrcBlendMode()));
    pkStrings->Add(GetViewerString("m_eDestBlend", GetDestBlendMode()));
    pkStrings->Add(NiGetViewerString("m_bAlphaTest", GetAlphaTesting()));
    pkStrings->Add(GetViewerString("m_eTestMode", GetTestMode()));
    pkStrings->Add(NiGetViewerString("m_ucTestRef", GetTestRef()));
    pkStrings->Add(NiGetViewerString("m_bNoSorter", GetNoSorter()));
}
//---------------------------------------------------------------------------
char* NiAlphaProperty::GetViewerString(const char* pcPrefix,
    AlphaFunction eFunc)
{
    char* pcString = new char[strlen(pcPrefix)+22];

    switch (eFunc)
    {
    case ALPHA_ONE:
        sprintf(pcString,"%s = ALPHA_ONE",pcPrefix);
        break;
    case ALPHA_ZERO:
        sprintf(pcString,"%s = ALPHA_ZERO",pcPrefix);
        break;
    case ALPHA_SRCCOLOR:
        sprintf(pcString,"%s = ALPHA_SRCCOLOR",pcPrefix);
        break;
    case ALPHA_INVSRCCOLOR:
        sprintf(pcString,"%s = ALPHA_INVSRCCOLOR",pcPrefix);
        break;
    case ALPHA_DESTCOLOR:
        sprintf(pcString,"%s = ALPHA_DESTCOLOR",pcPrefix);
        break;
    case ALPHA_INVDESTCOLOR:
        sprintf(pcString,"%s = ALPHA_INVDESTCOLOR",pcPrefix);
        break;
    case ALPHA_SRCALPHA:
        sprintf(pcString,"%s = ALPHA_SRCALPHA",pcPrefix);
        break;
    case ALPHA_INVSRCALPHA:
        sprintf(pcString,"%s = ALPHA_INVSRCALPHA",pcPrefix);
        break;
    case ALPHA_DESTALPHA:
        sprintf(pcString,"%s = ALPHA_DESTALPHA",pcPrefix);
        break;
    case ALPHA_INVDESTALPHA:
        sprintf(pcString,"%s = ALPHA_INVDESTALPHA",pcPrefix);
        break;
    case ALPHA_SRCALPHASAT:
        sprintf(pcString,"%s = ALPHA_SRCALPHASAT",pcPrefix);
        break;
    }

    return pcString;
}
//---------------------------------------------------------------------------
char* NiAlphaProperty::GetViewerString(const char* pcPrefix,
    TestFunction eFunc)
{
    char* pcString = new char[strlen(pcPrefix)+22];

    switch (eFunc)
    {
    case TEST_ALWAYS:
        sprintf(pcString,"%s = TEST_ALWAYS",pcPrefix);
        break;
    case TEST_LESS:
        sprintf(pcString,"%s = TEST_LESS",pcPrefix);
        break;
    case TEST_EQUAL:
        sprintf(pcString,"%s = TEST_EQUAL",pcPrefix);
        break;
    case TEST_LESSEQUAL:
        sprintf(pcString,"%s = TEST_LESSEQUAL",pcPrefix);
        break;
    case TEST_GREATER:
        sprintf(pcString,"%s = TEST_GREATER",pcPrefix);
        break;
    case TEST_NOTEQUAL:
        sprintf(pcString,"%s = TEST_NOTEQUAL",pcPrefix);
        break;
    case TEST_GREATEREQUAL:
        sprintf(pcString,"%s = TEST_GREATEREQUAL",pcPrefix);
        break;
    case TEST_NEVER:
        sprintf(pcString,"%s = TEST_NEVER",pcPrefix);
        break;
    }

    return pcString;
}
//---------------------------------------------------------------------------
// NiStaticDataManager
//---------------------------------------------------------------------------
void NiAlphaProperty::_SDMInit()
{
    ms_spDefault = new NiAlphaProperty;
}
//---------------------------------------------------------------------------
    
void NiAlphaProperty::_SDMShutdown()
{
    assert(ms_spDefault->GetRefCount() == 1);
    ms_spDefault = NULL;
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
#if defined(PS2)
void NiAlphaProperty::UpdateGSAlpha()
{
    // Translate into a value for the GS Alpha register.

    // Initialize to a value that effectively does no blending.
    // Cv = (Cs - Cs) * As + Cs
    // This will be used for modes not supported by the PS2.
    m_ulGSAlpha = SCE_GS_SET_ALPHA(0, 0, 0, 0, 0);

    AlphaFunction eSrc = GetSrcBlendMode();
    AlphaFunction eDst = GetDestBlendMode();

    switch (eSrc)
    {
        case ALPHA_ONE:
            switch (eDst)
            {
                case ALPHA_ONE:
                    // Cv = (Cs - 0) * 1.0 + Cd
                    m_ulGSAlpha = SCE_GS_SET_ALPHA(0, 2, 2, 1, 128);
                    break;
                case ALPHA_ZERO:
                    // Cv = (Cs - Cs) * As + Cs
                    m_ulGSAlpha = SCE_GS_SET_ALPHA(0, 0, 0, 0, 0);
                    break;
                case ALPHA_SRCALPHA:
                    // Cv = (Cd - 0) * As + Cs
                    m_ulGSAlpha = SCE_GS_SET_ALPHA(1, 2, 0, 0, 0);
                    break;
                case ALPHA_DESTALPHA:
                    // Cv = (Cd - 0) * Ad + Cs
                    m_ulGSAlpha = SCE_GS_SET_ALPHA(1, 2, 1, 0, 0);
                    break;
            }
            break;
        case ALPHA_ZERO:
            switch (eDst)
            {
                case ALPHA_ONE:
                    // Cv = (Cs - Cs) * As + Ad
                    m_ulGSAlpha = SCE_GS_SET_ALPHA(0, 0, 0, 1, 0);
                    break;
                case ALPHA_ZERO:
                    // Cv = (Cs - Cs) * As + 0
                    m_ulGSAlpha = SCE_GS_SET_ALPHA(0, 0, 0, 2, 0);
                    break;
                case ALPHA_SRCALPHA:
                    // Cv = (Cd - 0) * As + 0
                    m_ulGSAlpha = SCE_GS_SET_ALPHA(1, 2, 0, 2, 0);
                    break;
                case ALPHA_INVSRCALPHA:
                    // Cv = (0 - Cd) * As + Cd
                    m_ulGSAlpha = SCE_GS_SET_ALPHA(2, 1, 0, 1, 0);
                    break;
                case ALPHA_DESTALPHA:
                    // Cv = (Cd - 0) * Ad + 0
                    m_ulGSAlpha = SCE_GS_SET_ALPHA(1, 2, 1, 2, 0);
                    break;
                case ALPHA_INVDESTALPHA:
                    // Cv = (0 - Cd) * Ad + Cd
                    m_ulGSAlpha = SCE_GS_SET_ALPHA(2, 1, 1, 1, 0);
                    break;
            }
            break;
        case ALPHA_SRCALPHA:
            switch (eDst)
            {
                case ALPHA_ONE:
                    // Cv = (Cs - 0) * As + Cd
                    m_ulGSAlpha = SCE_GS_SET_ALPHA(0, 2, 0, 1, 0);
                    break;
                case ALPHA_ZERO:
                    // Cv = (Cs - 0) * As + 0
                    m_ulGSAlpha = SCE_GS_SET_ALPHA(0, 2, 0, 2, 0);
                    break;
                case ALPHA_INVSRCALPHA:
                    // Cv = (Cs - Cd) * As + Cd
                    m_ulGSAlpha = SCE_GS_SET_ALPHA(0, 1, 0, 1, 0);
                    break;
            }
            break;
        case ALPHA_INVSRCALPHA:
            switch (eDst)
            {
                case ALPHA_ZERO:
                    // Cv = (0 - Cs) * As + Cs
                    m_ulGSAlpha = SCE_GS_SET_ALPHA(2, 0, 0, 0, 0);
                    break;
                case ALPHA_SRCALPHA:
                    // Cv = (Cd - Cs) * As + Cs
                    m_ulGSAlpha = SCE_GS_SET_ALPHA(1, 0, 0, 0, 0);
                    break;
            }
            break;
        case ALPHA_DESTALPHA:
            switch (eDst)
            {
                case ALPHA_ONE:
                    // Cv = (Cs - 0) * Ad + Cd
                    m_ulGSAlpha = SCE_GS_SET_ALPHA(0, 2, 1, 1, 0);
                    break;
                case ALPHA_ZERO:
                    // Cv = (Cs - 0) * Ad + 0
                    m_ulGSAlpha = SCE_GS_SET_ALPHA(0, 2, 1, 2, 0);
                    break;
                case ALPHA_INVDESTALPHA:
                    // Cv = (Cs - Cd) * Ad + Cd
                    m_ulGSAlpha = SCE_GS_SET_ALPHA(0, 1, 1, 1, 0);
                    break;
            }
            break;
        case ALPHA_INVDESTALPHA:
            switch (eDst)
            {
                case ALPHA_ZERO:
                    // Cv = (0 - Cs) * Ad + Cs
                    m_ulGSAlpha = SCE_GS_SET_ALPHA(2, 0, 1, 0, 0);
                    break;
                case ALPHA_DESTALPHA:
                    // Cv = (Cd - Cs) * Ad + Cs
                    m_ulGSAlpha = SCE_GS_SET_ALPHA(1, 0, 1, 0, 0);
                    break;
            }
            break;
    }
}
#endif
