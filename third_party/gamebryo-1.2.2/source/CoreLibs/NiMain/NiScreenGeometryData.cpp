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

#include "NiScreenGeometryData.h"
#include "NiBool.h"
#include "NiRenderer.h"

NiImplementRTTI(NiScreenGeometryData,NiTriShapeData);

NiTPool<NiScreenGeometryData::ScreenElement>* 
    NiScreenGeometryData::ms_pkScreenElementPool = 0;

//---------------------------------------------------------------------------
NiScreenGeometryData::ScreenElement::ScreenElement() :
    m_usNumVerts(0),
    m_usNumTexCoordSets(0),
    m_pkVerts(NULL),
    m_pkColors(NULL),
    m_pkTexCoords(NULL)
{ /* */ }
//---------------------------------------------------------------------------
NiScreenGeometryData::ScreenElement::~ScreenElement()
{
    delete[] m_pkVerts;
    delete[] m_pkColors;
    delete[] m_pkTexCoords;
}
//---------------------------------------------------------------------------
void NiScreenGeometryData::ScreenElement::SetScreenElement(
    unsigned int uiNumVerts, short* psHorz, short* psVert, NiColorA* pkColor, 
    NiPoint2* pkTexture, unsigned short usNumTextureSets)
{
    assert (uiNumVerts > 2);
    NiPoint2* pkVertex = NULL;
    if (uiNumVerts == m_usNumVerts)
        pkVertex = m_pkVerts;
    else
        pkVertex = new NiPoint2[uiNumVerts];

    for (unsigned int i = 0; i < uiNumVerts; i++)
    {
        pkVertex[i].x = (float)psHorz[i];
        pkVertex[i].y = (float)psVert[i];
    }

    delete[] psHorz;
    delete[] psVert;

    SetScreenElement(uiNumVerts, pkVertex, pkColor, pkTexture, 
        usNumTextureSets);
}
//---------------------------------------------------------------------------
void NiScreenGeometryData::ScreenElement::SetScreenElement(
    unsigned int uiNumVerts, NiPoint2* pkVertex, NiColorA* pkColor, 
    NiPoint2* pkTexture, unsigned short usNumTextureSets)
{
    assert (uiNumVerts > 2 || uiNumVerts == 0);
    if (uiNumVerts != m_usNumVerts)
    {
        delete[] m_pkVerts;
        m_pkVerts = NULL;
        delete[] m_pkColors;
        m_pkColors = NULL;
        delete[] m_pkTexCoords;
        m_pkTexCoords = NULL;

        m_usNumVerts = uiNumVerts;
    }

    if (m_pkVerts != pkVertex)
    {
        delete[] m_pkVerts;
        m_pkVerts = pkVertex;
    }

    if (m_pkColors != pkColor)
    {
        delete[] m_pkColors;
        m_pkColors = pkColor;
    }

    if (m_pkTexCoords != pkTexture || m_usNumTexCoordSets != usNumTextureSets)
    {
        delete[] m_pkTexCoords;
        m_pkTexCoords = pkTexture;
        m_usNumTexCoordSets = usNumTextureSets;
    }
}
//---------------------------------------------------------------------------
void NiScreenGeometryData::ScreenElement::SetScreenElementRect(float fLeft, 
    float fTop, float fWidth, float fHeight, NiColorA* pkColor, 
    NiPoint2* pkTexture, unsigned short usNumTextureSets)
{
    NiPoint2* pkVertex = NULL;
    if (m_usNumVerts == 4)
        pkVertex = m_pkVerts;
    else
        pkVertex = new NiPoint2[4];

    float fRight = fLeft + fWidth;
    float fBottom = fTop + fHeight;

    pkVertex[0].x = fLeft;
    pkVertex[0].y = fTop;
    pkVertex[1].x = fLeft;
    pkVertex[1].y = fBottom;
    pkVertex[2].x = fRight;
    pkVertex[2].y = fBottom;
    pkVertex[3].x = fRight;
    pkVertex[3].y = fTop;

    SetScreenElement(4, pkVertex, pkColor, pkTexture, usNumTextureSets);
}
//---------------------------------------------------------------------------
void NiScreenGeometryData::ScreenElement::AppendTextureSet(NiPoint2* pkSet)
{
    if (m_pkTexCoords == NULL)
    {
        m_pkTexCoords = new NiPoint2[m_usNumVerts];
        assert(m_pkTexCoords);
        m_usNumTexCoordSets = 1;
        memcpy(m_pkTexCoords, pkSet, m_usNumVerts * sizeof(*pkSet));
    }
    else
    {
        // reallocate storage for the old and new texture coordinates
        unsigned int uiBase = m_usNumVerts * m_usNumTexCoordSets;
        NiPoint2* pkTexture = new NiPoint2[uiBase + m_usNumVerts];
        memcpy(pkTexture, m_pkTexCoords, uiBase * sizeof(*pkTexture));

        delete[] m_pkTexCoords;
        m_pkTexCoords = pkTexture;

        memcpy(m_pkTexCoords + uiBase, pkSet, m_usNumVerts *
            sizeof(*pkTexture));

        m_usNumTexCoordSets++;
    }
}
//---------------------------------------------------------------------------
NiScreenGeometryData::NiScreenGeometryData() :
    m_bPixelAccurate(false),
    m_bUnorderedElements(false),
    m_usActiveVerts(0),
    m_kScreenElements(4, 4)
{ /* */ }
//---------------------------------------------------------------------------
NiScreenGeometryData::~NiScreenGeometryData()
{
    RemoveAllScreenElements();
}
//---------------------------------------------------------------------------
unsigned int NiScreenGeometryData::AddScreenElement(unsigned int uiNumVerts, 
    NiPoint2* pkVertex, NiColorA* pkColor, NiPoint2* pkTexture, 
    unsigned short usNumTextureSets)
{
    ScreenElement* pkScreenElement = ms_pkScreenElementPool->GetFreeObject();
    pkScreenElement->SetScreenElement(uiNumVerts, pkVertex, pkColor, 
        pkTexture, usNumTextureSets);
    unsigned int uiIndex = (m_bUnorderedElements ?
        m_kScreenElements.AddFirstEmpty(pkScreenElement) :
        m_kScreenElements.Add(pkScreenElement));

    return uiIndex;
}
//---------------------------------------------------------------------------
unsigned int NiScreenGeometryData::AddScreenElement(unsigned int uiNumVerts, 
    short* psHorz, short* psVert, NiColorA* pkColor, NiPoint2* pkTexture, 
    unsigned short usNumTextureSets)
{
    ScreenElement* pkScreenElement = ms_pkScreenElementPool->GetFreeObject();
    pkScreenElement->SetScreenElement(uiNumVerts, psHorz, psVert, pkColor, 
        pkTexture, usNumTextureSets);
    unsigned int uiIndex = (m_bUnorderedElements ?
        m_kScreenElements.AddFirstEmpty(pkScreenElement) :
        m_kScreenElements.Add(pkScreenElement));
    return uiIndex;
}
//---------------------------------------------------------------------------
unsigned int NiScreenGeometryData::AddScreenElementRect(float fLeft, 
    float fTop, float fWidth, float fHeight, NiColorA* pkColor, 
    NiPoint2* pkTexture, unsigned short usNumTextureSets)
{
    ScreenElement* pkScreenElement = ms_pkScreenElementPool->GetFreeObject();
    pkScreenElement->SetScreenElementRect(fLeft, fTop, fWidth, fHeight, 
        pkColor, pkTexture, usNumTextureSets);
    unsigned int uiIndex = (m_bUnorderedElements ?
        m_kScreenElements.AddFirstEmpty(pkScreenElement) :
        m_kScreenElements.Add(pkScreenElement));
    return uiIndex;
}
//---------------------------------------------------------------------------
unsigned int NiScreenGeometryData::GetNumScreenElements() const
{
    return m_kScreenElements.GetEffectiveSize();
}
//---------------------------------------------------------------------------
unsigned int NiScreenGeometryData::GetScreenElementArraySize() const
{
    return m_kScreenElements.GetSize();
}
//---------------------------------------------------------------------------
NiScreenGeometryData::ScreenElement* NiScreenGeometryData::GetScreenElement(
    unsigned int uiIndex) const
{
    return m_kScreenElements.GetAt(uiIndex);
}
//---------------------------------------------------------------------------
void NiScreenGeometryData::SetScreenElement(unsigned int uiIndex, 
    NiScreenGeometryData::ScreenElement* pkElement)
{
    ScreenElement* pkOldElement = GetScreenElement(uiIndex);
    if (pkOldElement != pkElement)
    {
        m_kScreenElements.SetAt(uiIndex, pkElement);
        if (pkOldElement)
        {
            pkOldElement->SetScreenElement(0, NULL, NULL, NULL, 0);
            ms_pkScreenElementPool->ReleaseObject(pkOldElement);
        }
    }
}
//---------------------------------------------------------------------------
bool NiScreenGeometryData::RemoveScreenElement(unsigned int uiIndex)
{
    ScreenElement* pkElement = GetScreenElement(uiIndex);
    m_kScreenElements.SetAt(uiIndex, 0);
    if (pkElement)
    {
        pkElement->SetScreenElement(0, NULL, NULL, NULL, 0);
        ms_pkScreenElementPool->ReleaseObject(pkElement);
        return true;
    }
    return false;
}
//---------------------------------------------------------------------------
void NiScreenGeometryData::RemoveAllScreenElements()
{
    for (unsigned int i = 0; i < m_kScreenElements.GetSize(); i++)
        RemoveScreenElement(i);

    m_kScreenElements.SetSize(0);
}
//---------------------------------------------------------------------------
void NiScreenGeometryData::UpdateGeometryData()
{
    unsigned short usTotalVerts = 0;
    unsigned short usNumTexSets = 0;
    bool bColor = false;

    // If there are no screen elements, disable geometry and quick-out
    if (GetNumScreenElements() == 0)
    {
        m_usActiveVerts = 0;
        return;
    }

    unsigned int i = 0;
    unsigned int uiNumElements = GetScreenElementArraySize();
    for (; i < uiNumElements; i++)
    {
        ScreenElement* pkElement = GetScreenElement(i);
        if (pkElement)
        {
            usTotalVerts += pkElement->GetVertexCount();
            if (pkElement->GetColors())
                bColor = true;
            if (pkElement->GetTextureSets() > usNumTexSets)
                usNumTexSets = pkElement->GetTextureSets();
        }
    }

    // Ensure arrays are appropriately sized
    if (usTotalVerts > m_usVertices)
    {
        delete[] m_pkVertex;
        m_usVertices = usTotalVerts;
        m_pkVertex = new NiPoint3[m_usVertices];

        delete[] m_pkColor;
        m_pkColor = NULL;

        delete[] m_pkTexture;
        m_pkTexture = NULL;
        SetNumTextureSets(0);
    }
    
    m_usActiveVerts = usTotalVerts;

    if (bColor)
    {
        if (m_pkColor == NULL)
            m_pkColor = new NiColorA[m_usVertices];
    }
    else
    {
        if (m_pkColor)
        {
            delete[] m_pkColor;
            m_pkColor = NULL;
        }
    }

    if (usNumTexSets != GetTextureSets())
    {
        delete[] m_pkTexture;
        m_pkTexture = new NiPoint2[m_usVertices * usNumTexSets];
        SetNumTextureSets(usNumTexSets);
    }

    unsigned int uiTotalTris = usTotalVerts - GetNumScreenElements() * 2;
    if (uiTotalTris * 3 > m_uiTriListLength)
    {
        delete[] m_pusTriList;
        m_uiTriListLength = uiTotalTris * 3;
        m_pusTriList = new unsigned short[m_uiTriListLength];
    }
    m_usTriangles = uiTotalTris;

    // Begin filling arrays
    unsigned short usVertPos = 0;
    unsigned short usTriPos = 0;

    unsigned int uiScreenWidth = 
        NiRenderer::GetRenderer()->GetBackbufferWidth();
    unsigned int uiScreenHeight = 
        NiRenderer::GetRenderer()->GetBackbufferHeight();

    float fHorScale = 1.0f;
    float fVerScale = 1.0f;
    if (!m_bPixelAccurate)
    {
        fHorScale = (float)uiScreenWidth;
        fVerScale = (float)uiScreenHeight;
    }
    const float fZValue = 0.0f;

    for (i = 0; i < uiNumElements; i++)
    {
        ScreenElement* pkElement = GetScreenElement(i);
        if (pkElement)
        {
            unsigned short usNumVerts = pkElement->GetVertexCount();

            // Copy positions
            const NiPoint2* pkVerts = pkElement->GetVertices();
            unsigned int j = 0;
            for (; j < usNumVerts; j++)
            {
                m_pkVertex[usVertPos + j].x = pkVerts[j].x * fHorScale;
                m_pkVertex[usVertPos + j].y = pkVerts[j].y * fVerScale;
                m_pkVertex[usVertPos + j].z = fZValue;
            }

            // Copy colors
            if (bColor)
            {
                const NiColorA* pkColors = pkElement->GetColors();
                if (pkColors)
                {
                    memcpy(m_pkColor + usVertPos, pkColors, 
                        usNumVerts * sizeof(*pkColors));
                }
                else
                {
                    memset(m_pkColor + usVertPos, 0, 
                        usNumVerts * sizeof(*pkColors));
                }
            }

            // Copy tex coords
            for (j = 0; j < usNumTexSets; j++)
            {
                const NiPoint2* pkTexCoords = pkElement->GetTextureSet(j);
                if (pkTexCoords)
                {
                    memcpy(m_pkTexture + j * m_usVertices + usVertPos,
                        pkTexCoords, usNumVerts * sizeof(*pkTexCoords));
                }
                else
                {
                    memset(m_pkTexture + j * m_usVertices + usVertPos,
                        0, usNumVerts * sizeof(*pkTexCoords));
                }
            }

            // Fill in tri list
            unsigned short usNumTris = usNumVerts - 2;
            unsigned short usIndex = usTriPos;
            for (j = 0; j < usNumTris; j++)
            {
                m_pusTriList[usIndex++] = usVertPos;
                m_pusTriList[usIndex++] = usVertPos + j + 1;
                m_pusTriList[usIndex++] = usVertPos + j + 2;
            }

            usVertPos += usNumVerts;
            usTriPos += usNumTris * 3;
        }
    }

    if (m_usVertices)
        m_kBound.ComputeFromData(m_usVertices, m_pkVertex);

    MarkAsChanged(DIRTY_MASK);
}
//---------------------------------------------------------------------------
void NiScreenGeometryData::_SDMInit()
{
    ms_pkScreenElementPool = new NiTPool<ScreenElement>;
}
//---------------------------------------------------------------------------
void NiScreenGeometryData::_SDMShutdown()
{
    delete ms_pkScreenElementPool;
}
//---------------------------------------------------------------------------
void NiScreenGeometryData::CalculateNormals()
{
    /* */
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// streaming
//---------------------------------------------------------------------------
NiObject* NiScreenGeometryData::CreateObject()
{
    return new NiScreenGeometryData;
}
//---------------------------------------------------------------------------
void NiScreenGeometryData::LoadBinary(NiStream& kStream)
{
    if (kStream.GetFileVersion() < NiStream::GetVersion(10, 0, 1, 15))
        NiGeometryData::LoadBinary(kStream);
    else
        NiTriShapeData::LoadBinary(kStream);

    NiBool bPixelAccurate;
    NiStreamLoadBinary(kStream, bPixelAccurate);
    m_bPixelAccurate = (bPixelAccurate != 0);

    if (kStream.GetFileVersion() < NiStream::GetVersion(10, 0, 1, 15))
    {
        unsigned short usVertexCount;
        NiStreamLoadBinary(kStream, usVertexCount);
        m_usVertices = usVertexCount;
        NiStreamLoadBinary(kStream, m_usTriangles);
    }

    if (kStream.GetFileVersion() < NiStream::GetVersion(10, 0, 1, 15))
    {
        unsigned short usTriListLength;
        NiStreamLoadBinary(kStream, usTriListLength);
        m_uiTriListLength = usTriListLength;
        if (usTriListLength > 0)
        {
            m_pusTriList = new unsigned short[usTriListLength];
            NiStreamLoadBinary(kStream, m_pusTriList, usTriListLength);
        }
    }

    unsigned int uiArraySize = 0;
    NiStreamLoadBinary(kStream, uiArraySize);
    if (uiArraySize != 0)
    {
        m_kScreenElements.SetSize(uiArraySize);

        for (unsigned int i = 0; i < uiArraySize; i++)
        {
            unsigned short usNumVerts = 0;
            NiStreamLoadBinary(kStream, usNumVerts);
            if (usNumVerts != 0)
            {
                NiPoint2* pkVertex = NULL;
                NiColorA* pkColor = NULL;
                NiPoint2* pkTexture = NULL;
                unsigned short usNumTextureSets = 0;

                // Vertices
                NiBool bHasVertex;
                NiStreamLoadBinary(kStream, bHasVertex);
                if (bHasVertex != 0)
                {
                    pkVertex = new NiPoint2[usNumVerts];
                    assert(pkVertex);
#if !defined(NGC)
                    NiStreamLoadBinary(kStream, pkVertex, usNumVerts);
#else //#if !defined(NGC)
                    // Container elements must currently be loaded individually
                    // based on the current code arrangement on NGC for 
                    // byte-swapping.
                    for (unsigned int j = 0; j < usNumVerts; j++)
                        pkVertex[j].LoadBinary(kStream);
#endif //#if !defined(NGC)
                }

                // Colors
                NiBool bHasColor;
                NiStreamLoadBinary(kStream, bHasColor);
                if (bHasColor != 0)
                {
                    pkColor = new NiColorA[usNumVerts];
                    assert(pkColor);
#if !defined(NGC)
                    NiStreamLoadBinary(kStream, pkColor, usNumVerts);
#else //#if !defined(NGC)
                    // Container elements must currently be loaded individually
                    // based on the current code arrangement on NGC for 
                    // byte-swapping.
                    for (unsigned int j = 0; j < usNumVerts; j++)
                        pkColor[j].LoadBinary(kStream);
#endif //#if !defined(NGC)
                }

                // TexCoords
                NiStreamLoadBinary(kStream, usNumTextureSets);
                if (usNumTextureSets != 0)
                {
                    unsigned int uiNumCoords = usNumVerts * usNumTextureSets;
                    pkTexture = new NiPoint2[uiNumCoords];
                    assert(pkTexture);
#if !defined(NGC)
                    NiStreamLoadBinary(kStream, pkTexture, uiNumCoords);
#else //#if !defined(NGC)
                    // Container elements must currently be loaded individually
                    // based on the current code arrangement on NGC for 
                    // byte-swapping.
                    for (unsigned int j = 0; j < uiNumCoords; j++)
                        pkTexture[j].LoadBinary(kStream);
#endif //#if !defined(NGC)
                }

                ScreenElement* pkScreenElement = 
                    ms_pkScreenElementPool->GetFreeObject();
                pkScreenElement->SetScreenElement(usNumVerts, pkVertex, 
                    pkColor, pkTexture, usNumTextureSets);
                m_kScreenElements.SetAt(i, pkScreenElement);
            }
        }
    }
}
//---------------------------------------------------------------------------
void NiScreenGeometryData::LinkObject(NiStream& kStream)
{
    NiGeometryData::LinkObject(kStream);
}
//---------------------------------------------------------------------------
bool NiScreenGeometryData::RegisterStreamables(NiStream& kStream)
{
    return NiGeometryData::RegisterStreamables(kStream);
}
//---------------------------------------------------------------------------
void NiScreenGeometryData::SaveBinary(NiStream& kStream)
{
    NiTriShapeData::SaveBinary(kStream);

    NiBool bPixelAccurate = m_bPixelAccurate;
    NiStreamSaveBinary(kStream, bPixelAccurate);

    unsigned int uiArraySize = m_kScreenElements.GetSize();
    NiStreamSaveBinary(kStream, uiArraySize);
    for (unsigned int i = 0; i < uiArraySize; i++)
    {
        ScreenElement* pkScreenElement = 
            m_kScreenElements.GetAt(i);

        unsigned short usNumVerts = 
            (pkScreenElement ? pkScreenElement->GetVertexCount() : 0);
        NiStreamSaveBinary(kStream, usNumVerts);

        if (usNumVerts != 0)
        {
            NiPoint2* pkVertex = (NiPoint2*)pkScreenElement->GetVertices();
            NiColorA* pkColor = (NiColorA*)pkScreenElement->GetColors();
            NiPoint2* pkTexture = (NiPoint2*)pkScreenElement->GetTextures();
            unsigned short usNumTextureSets = 
                pkScreenElement->GetTextureSets();

            // Vertices
            NiBool bHasVertex = (pkVertex != NULL);
            NiStreamSaveBinary(kStream, bHasVertex);
            if (bHasVertex != 0)
            {
                for (unsigned int j = 0; j < usNumVerts; j++)
                    pkVertex[j].SaveBinary(kStream);
            }

            // Colors
            NiBool bHasColor = (pkColor != NULL);
            NiStreamSaveBinary(kStream, bHasColor);
            if (bHasColor != 0)
            {
                for (unsigned int j = 0; j < usNumVerts; j++)
                    pkColor[j].SaveBinary(kStream);
            }

            // TexCoords
            NiStreamSaveBinary(kStream, usNumTextureSets);
            if (usNumTextureSets != 0)
            {
                unsigned int uiNumCoords = usNumVerts * usNumTextureSets;
                for (unsigned int j = 0; j < uiNumCoords; j++)
                    pkTexture[j].SaveBinary(kStream);
            }
        }
    }
}
//---------------------------------------------------------------------------
bool NiScreenGeometryData::IsEqual(NiObject* pkObject)
{
    if (!NiTriShapeData::IsEqual(pkObject))
        return false;

    NiScreenGeometryData* pkData = (NiScreenGeometryData*) pkObject;

    if (pkData->m_bPixelAccurate != m_bPixelAccurate)
    {
        return false;
    }

    unsigned int uiEffSize0 = pkData->m_kScreenElements.GetEffectiveSize();
    unsigned int uiEffSize1 = m_kScreenElements.GetEffectiveSize();
    unsigned int uiSize0 = pkData->m_kScreenElements.GetSize();
    unsigned int uiSize1 = m_kScreenElements.GetSize();
    if (uiEffSize0 != uiEffSize1 || uiSize0 != uiSize1)
        return false;

    for (unsigned int i = 0; i < uiEffSize0; i++)
    {
        ScreenElement* pkElt0 = pkData->m_kScreenElements.GetAt(i);
        ScreenElement* pkElt1 = m_kScreenElements.GetAt(i);
        if (pkElt0)
        {
            if (pkElt1 == NULL)
                return false;

            unsigned int uiNumVerts0 = pkElt0->GetVertexCount();
            unsigned int uiNumVerts1 = pkElt1->GetVertexCount();
            unsigned int uiNumSets0 = pkElt0->GetTextureSets();
            unsigned int uiNumSets1 = pkElt1->GetTextureSets();

            if (uiNumVerts0 != uiNumVerts1 ||
                uiNumSets0 != uiNumSets1)
            {
                return false;
            }

            const NiPoint2* pkVerts0 = pkElt0->GetVertices();
            const NiPoint2* pkVerts1 = pkElt1->GetVertices();
            const NiColorA* pkColors0 = pkElt0->GetColors();
            const NiColorA* pkColors1 = pkElt1->GetColors();
            const NiPoint2* pkTexSets0 = pkElt0->GetTextures();
            const NiPoint2* pkTexSets1 = pkElt1->GetTextures();

            for (unsigned int j = 0; j < uiNumVerts0; j++)
            {
                if (pkVerts0[j] != pkVerts1[j] ||
                    pkColors0[j] != pkColors1[j])
                {
                    return false;
                }

                for (unsigned int k = 0; k < uiNumSets0; k++)
                {
                    if (pkTexSets0[j * uiNumSets0 + k] != 
                        pkTexSets1[j * uiNumSets0 + k])
                    {
                        return false;
                    }
                }
            }
        }
        else if (pkElt1 != NULL)
        {
            return false;
        }
    }

    return true;
}
//---------------------------------------------------------------------------
void NiScreenGeometryData::GetViewerStrings(NiTArray<char*>* pkStrings)
{
    NiGeometryData::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiScreenGeometryData::m_RTTI.GetName()));

    pkStrings->Add(NiGetViewerString("m_bPixelAccurate", m_bPixelAccurate));
    pkStrings->Add(NiGetViewerString("Num Elements",
        m_kScreenElements.GetEffectiveSize()));
}
//---------------------------------------------------------------------------
