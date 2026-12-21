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

#include "NiScreenPolygon.h"
#include "NiRenderer.h"

NiImplementRTTI(NiScreenPolygon, NiObject);

//---------------------------------------------------------------------------
NiScreenPolygon::NiScreenPolygon(unsigned short usVertices, 
    const NiPoint3* pVertex, const NiPoint2* pTexture, const NiColorA* pColor)
{
    m_usVertices = usVertices;

    m_pkVertex = new NiPoint3[usVertices];
    memcpy(m_pkVertex, pVertex, usVertices * sizeof(m_pkVertex[0]));
    
    if (pTexture)
    {
        m_pkTexture = new NiPoint2[usVertices];
        memcpy(m_pkTexture, pTexture, usVertices * sizeof(m_pkTexture[0]));
    }
    else
    {
        m_pkTexture = NULL;
    }

    if (pColor)
    {
        m_pkColor = new NiColorA[usVertices];
        memcpy(m_pkColor, pColor, usVertices * sizeof(m_pkColor[0]));
    }
    else
    {
        m_pkColor = NULL;
    }

    m_spPropertyState = new NiPropertyState;
    m_usDirtyFlags = 0;

#if defined(PS2)
    m_ucIndex = 0;
#elif defined(WIN32) || defined(_XBOX)
    m_pkBuffData = 0;
#elif defined(NGC)
    m_pvBufferData = 0;
#endif 
}
//---------------------------------------------------------------------------
NiScreenPolygon::~NiScreenPolygon()
{
    NiRenderer::RemoveScreenPolygon(this);
    delete[] m_pkVertex;
    delete[] m_pkTexture;
    delete[] m_pkColor;

#if defined(NGC)
    m_pvBufferData = 0;
#endif
}
//---------------------------------------------------------------------------
void NiScreenPolygon::Draw(NiRenderer* pRenderer)
{
    // modify display state
    pRenderer->SetPropertyState(m_spPropertyState);
    pRenderer->SetEffectState(NULL);

    pRenderer->RenderScreenPoly(this);
}
//---------------------------------------------------------------------------
void NiScreenPolygon::DetachProperty(NiProperty* pProperty)
{
    unsigned int i;

    for (i = 0; i < NiProperty::MAX_TYPES; i++)
    {
        if ((*m_spPropertyState)[i] == pProperty)
        {
            NiPropertyState tmp;
            m_spPropertyState->SetProperty(tmp[i]);
        }
    }
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// cloning
//---------------------------------------------------------------------------
NiObject* NiScreenPolygon::CreateClone(
    NiCloningProcess& kCloning)
{
    NiScreenPolygon* pClone = new NiScreenPolygon(m_usVertices,
        m_pkVertex, m_pkTexture, m_pkColor);
    assert(pClone);
    CopyMembers(pClone, kCloning);
    return pClone;
}
//---------------------------------------------------------------------------
void NiScreenPolygon::CopyMembers(NiScreenPolygon* pDest,
    NiCloningProcess& kCloning)
{
    NiObject::CopyMembers(pDest, kCloning);

    // share properties
    pDest->m_spPropertyState = new NiPropertyState(*m_spPropertyState);
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// streaming
//---------------------------------------------------------------------------
NiObject* NiScreenPolygon::CreateObject()
{
    return new NiScreenPolygon;
}
//---------------------------------------------------------------------------
void NiScreenPolygon::LoadBinary(NiStream& stream)
{
    NiObject::LoadBinary(stream);

    unsigned short i;

    // flag to indicate existence of vertices (always true)
    NiStreamLoadBinary(stream, m_usVertices);
    assert(m_usVertices);
    m_pkVertex = new NiPoint3[m_usVertices];
    assert(m_pkVertex);
    for (i = 0; i < m_usVertices; i++)
    {
        m_pkVertex[i].LoadBinary(stream);
    }

    // flag to indicate existence of texture coordinates
    NiBool bHasTexture;
    if (stream.GetFileVersion() < NiStream::GetVersion(4, 1, 0, 0))
    {
        NiStreamLoadBinary(stream, m_pkTexture);
        bHasTexture = (m_pkTexture != NULL);
    }
    else
    {
        NiStreamLoadBinary(stream, bHasTexture);
    }

    if (bHasTexture)
    {
        m_pkTexture = new NiPoint2[m_usVertices];
        assert(m_pkTexture);
        for (i = 0; i < m_usVertices; i++)
        {
            m_pkTexture[i].LoadBinary(stream);
        }
    }

    // flag to indicate existence of colors
    NiBool bHasColor;
    if (stream.GetFileVersion() < NiStream::GetVersion(4, 1, 0, 0))
    {
        NiStreamLoadBinary(stream, m_pkColor);
        bHasColor = (m_pkColor != NULL);
    }
    else
    {
        NiStreamLoadBinary(stream, bHasColor);
    }

    if (bHasColor)
    {
        m_pkColor = new NiColorA[m_usVertices];
        assert(m_pkColor);
        for (i = 0; i < m_usVertices; i++)
        {
            m_pkColor[i].LoadBinary(stream);
        }
    }

    stream.ReadMultipleLinkIDs();   // m_spPropertyState
}
//---------------------------------------------------------------------------
void NiScreenPolygon::LinkObject(NiStream& stream)
{
    NiObject::LinkObject(stream);

    // link properties
    unsigned int uiListSize = stream.GetNumberOfLinkIDs();
    while (uiListSize--)
    {
        AttachProperty((NiProperty*) stream.GetObjectFromLinkID());
    }
}
//---------------------------------------------------------------------------
bool NiScreenPolygon::RegisterStreamables(NiStream& stream)
{
    if(!NiObject::RegisterStreamables(stream))
        return false;

    // save properties
    for(unsigned int i = 0; i < NiProperty::MAX_TYPES; i++)
    {
        (*m_spPropertyState)[i]->RegisterStreamables(stream);
    }

    return true;
}
//---------------------------------------------------------------------------
void NiScreenPolygon::SaveBinary(NiStream& stream)
{
    NiObject::SaveBinary(stream);

    unsigned short i;

    // flag to indicate existence of vertices (always true)
    assert(m_usVertices);    
    NiStreamSaveBinary(stream, m_usVertices);
    for (i = 0; i < m_usVertices; i++)
    {
        m_pkVertex[i].SaveBinary(stream);
    }

    // flag to indicate existence of texture coordinates
    NiBool bHasTexture = (m_pkTexture != NULL);
    NiStreamSaveBinary(stream, bHasTexture);
    if (bHasTexture)
    {
        for (i = 0; i < m_usVertices; i++)
        {
            m_pkTexture[i].SaveBinary(stream);
        }
    }

    // flag to indicate existence of colors
    NiBool bHasColor = (m_pkColor != NULL);
    NiStreamSaveBinary(stream, bHasColor);
    if (bHasColor)
    {
        for (i = 0; i < m_usVertices; i++)
        {
            m_pkColor[i].SaveBinary(stream);
        }
    }

    // save properties
    unsigned int uiListSize = NiProperty::MAX_TYPES;
    NiStreamSaveBinary(stream, uiListSize);
    if (uiListSize > 0)
    {
        // save properties
        for(i = 0; i < uiListSize; i++)
        {
            NiProperty* pProperty = (*m_spPropertyState)[i];
            stream.SaveLinkID(pProperty);        
        }
    }
}
//---------------------------------------------------------------------------
bool NiScreenPolygon::IsEqual(NiObject* pkObject)
{
    if (!NiObject::IsEqual(pkObject))
        return false;

    NiScreenPolygon* pkPoly = (NiScreenPolygon*)pkObject;

    unsigned short i;

    if (m_usVertices != pkPoly->m_usVertices)
        return false;

    // vertices
    for (i = 0; i < m_usVertices; i++)
    {
        if (m_pkVertex[i] != pkPoly->m_pkVertex[i])
            return false;
    }

    // texture coordinates
    if ((m_pkTexture && !pkPoly->m_pkTexture) || 
        (!m_pkTexture && pkPoly->m_pkTexture))
    {
        return false;
    }

    if (m_pkTexture)
    {
        for (i = 0; i < m_usVertices; i++)
        {
            if (m_pkTexture[i] != pkPoly->m_pkTexture[i])
                return false;
        }
    }

    // flag to indicate existence of colors
    if ((m_pkColor && !pkPoly->m_pkColor) ||
        (!m_pkColor && pkPoly->m_pkColor))
    {
        return false;
    }

    if (m_pkColor)
    {
        for (i = 0; i < m_usVertices; i++)
        {
            if (m_pkColor[i] != pkPoly->m_pkColor[i])
                return false;
        }
    }

    // properties

    for (i = 0; i < NiProperty::MAX_TYPES; i++)
    {
        NiProperty* pkP1 = (*m_spPropertyState)[i];
        NiProperty* pkP2 = (*(pkPoly->m_spPropertyState))[i];
        if (pkP1 != pkP2)
            return false;
    }

    return true;
}
//---------------------------------------------------------------------------
void NiScreenPolygon::GetViewerStrings(NiTArray<char*>* pkStrings)
{
    NiObject::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiScreenPolygon::m_RTTI.GetName()));

    pkStrings->Add(NiGetViewerString("m_usVertices", m_usVertices));
    pkStrings->Add(NiGetViewerString("m_pkVertex", m_pkVertex));
    pkStrings->Add(NiGetViewerString("m_pkTexture", m_pkTexture));
    pkStrings->Add(NiGetViewerString("m_pkColor", m_pkColor));

    for (unsigned int i = 0; i < NiProperty::MAX_TYPES; i++)
    {
        NiProperty* pkProperty = (*m_spPropertyState)[i];
        pkStrings->Add(NiGetViewerString(
            pkProperty->GetRTTI()->GetName(), pkProperty));
    }
}
//---------------------------------------------------------------------------
