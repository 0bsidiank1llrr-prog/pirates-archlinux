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

#include "NiPalette.h"
#include "NiRenderer.h"

NiImplementRTTI(NiPalette, NiObject);

NiPalette* NiPalette::ms_pkHead = 0;
NiPalette* NiPalette::ms_pkTail = 0;
NiCriticalSection NiPalette::ms_kPaletteListCriticalSection;

//---------------------------------------------------------------------------
NiPalette::NiPalette()
{
    m_bAlpha = false;
    m_uiEntries = 0;    
    m_pkPalette = NULL;

    // RevID's of 0 are reserved for use in the renderers, so we must 
    // initialize the RevID to 1
    m_uiRevID = 1;
    
    m_pkRendererData = 0;

    AddPaletteToList();
}
//---------------------------------------------------------------------------
NiPalette::NiPalette(const NiPalette& kPal)
{
    m_bAlpha = kPal.m_bAlpha;
    m_uiEntries = kPal.m_uiEntries;

    // RevID's of 0 are reserved for use in the renderers, so we must 
    // initialize the RevID to 1
    m_uiRevID = 1;

    m_pkPalette = new PaletteEntry[m_uiEntries];
    memcpy(m_pkPalette, kPal.m_pkPalette, kPal.m_uiEntries *
        sizeof(PaletteEntry));

    m_pkRendererData = 0;
    CreateRendererData();

    AddPaletteToList();
}
//---------------------------------------------------------------------------
NiPalette::NiPalette(bool bHasAlpha, unsigned int uiEntries)
{
    m_bAlpha = bHasAlpha;
    m_uiEntries = uiEntries;
    m_pkPalette = new PaletteEntry[m_uiEntries];
    // Copy the given palette entries into the object.

    // RevID's of 0 are reserved for use in the renderers, so we must 
    // initialize the RevID to 1
    m_uiRevID = 1;
    
    m_pkRendererData = 0;
    CreateRendererData();

    AddPaletteToList();
}
//---------------------------------------------------------------------------
NiPalette::NiPalette(bool bHasAlpha, unsigned int uiEntries,
    const PaletteEntry* pkEntries)
{
    // RevID's of 0 are reserved for use in the renderers, so we must 
    // initialize the RevID to 1
    m_uiRevID = 1;

    m_bAlpha = bHasAlpha;
    m_uiEntries = uiEntries;

    m_pkPalette = new PaletteEntry[m_uiEntries];
    // Copy the given palette entries into the object.
    memcpy(m_pkPalette, pkEntries, m_uiEntries * sizeof(PaletteEntry));
    
    m_pkRendererData = 0;
    CreateRendererData();

    AddPaletteToList();
}
//---------------------------------------------------------------------------
NiPalette::~NiPalette()
{
    delete [] m_pkPalette;

    delete m_pkRendererData;

    RemovePaletteFromList();
}
//---------------------------------------------------------------------------
void NiPalette::CreateRendererData() 
{
    NiRenderer* pkRenderer = NiRenderer::GetRenderer();
    if (pkRenderer)
        pkRenderer->CreatePaletteRendererData(this);
}
//---------------------------------------------------------------------------
NiPalette& NiPalette::operator=(const NiPalette& kPal)
{
    if (this == &kPal)
        return *this;

    // DO NOT copy the renderer-specific data
    if (m_pkRendererData)
    {
        delete m_pkRendererData;
        m_pkRendererData = 0;
    }
    
    m_bAlpha = kPal.m_bAlpha;
    m_uiRevID = 1;

    if (m_uiEntries != kPal.m_uiEntries)
    {
        delete [] m_pkPalette;

        m_uiEntries = kPal.m_uiEntries;

        m_pkPalette = new PaletteEntry[m_uiEntries];
    }
    memcpy(m_pkPalette, kPal.m_pkPalette, kPal.m_uiEntries *
        sizeof(PaletteEntry));

    return *this;
}
//---------------------------------------------------------------------------
// streaming
//---------------------------------------------------------------------------
NiObject* NiPalette::CreateObject()
{
    return new NiPalette;
}
//---------------------------------------------------------------------------
void NiPalette::LoadBinary(NiStream& kStream)
{
    NiObject::LoadBinary(kStream);

    NiBool bAlpha;
    NiStreamLoadBinary(kStream, bAlpha);
    m_bAlpha = (bAlpha != 0);

    // for future expansion - the number of palette entries
    unsigned int uiEntries;
    NiStreamLoadBinary(kStream, uiEntries);
    assert(uiEntries == 256 || uiEntries == 16);

    if (uiEntries != m_uiEntries)
    {
        delete [] m_pkPalette;
        m_uiEntries = uiEntries;
        m_pkPalette = new PaletteEntry[m_uiEntries];
    }

    NiStreamLoadBinary(kStream, (unsigned char*)m_pkPalette,
        m_uiEntries * sizeof(PaletteEntry));
 
    // Create renderer data only after palette data has been loaded
    CreateRendererData();
}
//---------------------------------------------------------------------------
void NiPalette::LinkObject(NiStream& kStream)
{
    NiObject::LinkObject(kStream);
}
//---------------------------------------------------------------------------
bool NiPalette::RegisterStreamables(NiStream& kStream)
{
    return NiObject::RegisterStreamables(kStream);
}
//---------------------------------------------------------------------------
void NiPalette::SaveBinary(NiStream& kStream)
{
    NiObject::SaveBinary(kStream);

    NiStreamSaveBinary(kStream, (NiBool) m_bAlpha);

    NiStreamSaveBinary(kStream, m_uiEntries);
 
    NiStreamSaveBinary(kStream, (unsigned char*)m_pkPalette,
        m_uiEntries * sizeof(PaletteEntry));
}
//---------------------------------------------------------------------------
bool NiPalette::IsEqual(NiObject* pkObject)
{
    if (!NiObject::IsEqual(pkObject))
        return false;

    NiPalette* pkPalette = (NiPalette*)pkObject;

    if (m_bAlpha != pkPalette->m_bAlpha)
        return false;

    if (m_uiEntries != pkPalette->m_uiEntries)
        return false;

    if (memcmp(m_pkPalette, pkPalette->m_pkPalette, 
        m_uiEntries * sizeof(PaletteEntry) != 0))
    {
        return false;
    }

    return true;
}
//---------------------------------------------------------------------------
void NiPalette::GetViewerStrings(NiTArray<char*>* pkStrings)
{
    NiObject::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiPalette::m_RTTI.GetName()));
}
//---------------------------------------------------------------------------
