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

#include "NiTextureAccumulator.h"

NiImplementRTTI(NiTextureAccumulator, NiAlphaAccumulator);

//---------------------------------------------------------------------------
// cloning
//---------------------------------------------------------------------------
NiTextureAccumulator::NiTextureAccumulator ()
: NiAlphaAccumulator()
{
    m_uiGrowBy = 128;
    m_pkFreeList = NULL;

    m_uiHashSlots = 53;
    m_ppkHashTable = new Node*[m_uiHashSlots];

    memset(m_ppkHashTable, 0, sizeof(Node*) * m_uiHashSlots);

    m_uiCurrentSlot = 0;
}
//---------------------------------------------------------------------------
NiTextureAccumulator::~NiTextureAccumulator ()
{
    NiTListIterator pkIter = m_kFreeBlocks.GetHeadPos();
    while (pkIter)
    {
        delete[] m_kFreeBlocks.GetNext(pkIter);
    }

    delete[] m_ppkHashTable;
}
//---------------------------------------------------------------------------
NiObject* NiTextureAccumulator::CreateClone (
    NiCloningProcess& kCloning)
{
    NiTextureAccumulator* pAccum = new NiTextureAccumulator;
    CopyMembers(pAccum, kCloning);
    return pAccum;
}
//---------------------------------------------------------------------------
void NiTextureAccumulator::CopyMembers (NiTextureAccumulator* pDest,
    NiCloningProcess& kCloning)
{
    NiAlphaAccumulator::CopyMembers(pDest, kCloning);

    pDest->m_bObserveNoSortHint = m_bObserveNoSortHint;
}
//---------------------------------------------------------------------------
void NiTextureAccumulator::FinishAccumulating ()
{
    if ( !m_pkCamera )
        return;

    NiRenderer* pkRenderer = m_pkCamera->GetRenderer();
    assert(pkRenderer);

    NiGeometry* pkObj = RemoveNextObject();
    while (pkObj)
    {
        pkObj->RenderImmediate(pkRenderer);

        pkObj = RemoveNextObject();
    }

    NiAlphaAccumulator::FinishAccumulating();
}
//---------------------------------------------------------------------------
void NiTextureAccumulator::InsertObject(NiGeometry* pkObj)
{
    NiTexture* pkTex 
        = pkObj->GetPropertyState()->GetTexturing()->GetBaseTexture();

    unsigned int uiIndex = HashID(pkTex);

    if (!m_pkFreeList)
    {
        m_pkFreeList = new Node[m_uiGrowBy];

        m_kFreeBlocks.AddHead(m_pkFreeList);

        // link the new nodes into the free list
        unsigned int i;
        Node* pkTemp = m_pkFreeList;
        for ( i = 1; i < m_uiGrowBy; i++)
        {
            pkTemp->m_pkHashNext = (pkTemp + 1);
            pkTemp++;
        }

        pkTemp->m_pkHashNext = NULL;

        // double the grow-by size each time we run out of nodes
        m_uiGrowBy <<= 1;
    }

    // reset iterator
    m_uiCurrentSlot = 0;

    Node* pkNew = m_pkFreeList;
    m_pkFreeList = m_pkFreeList->m_pkHashNext;

    pkNew->m_pkObj = pkObj;
    pkNew->m_pkTex = pkTex;

    Node* pkHashChain = m_ppkHashTable[uiIndex];

    while (pkHashChain)
    {
        // found other objects with the texture
        if (pkHashChain->m_pkTex == pkTex)
        {
            pkNew->m_pkObjNext = pkHashChain->m_pkObjNext;
            pkHashChain->m_pkObjNext = pkNew;
            return;
        }

        pkHashChain = pkHashChain->m_pkHashNext;
    }

    // no objects with the current texture have been added yet
    pkNew->m_pkHashNext = m_ppkHashTable[uiIndex];
    m_ppkHashTable[uiIndex] = pkNew;
    pkNew->m_pkObjNext = NULL;
}
//---------------------------------------------------------------------------
NiGeometry* NiTextureAccumulator::RemoveNextObject()
{
    // if the current hash slot is empty, then skip to the next full hash
    // slot or return NULL if we have seen all hash slots.
    while (1)
    {
        if (m_uiCurrentSlot >= m_uiHashSlots)
            return NULL;

        if(!m_ppkHashTable[m_uiCurrentSlot]) 
            m_uiCurrentSlot++;
        else
            break;
    }

    Node* pkHashSlot = m_ppkHashTable[m_uiCurrentSlot];

    // if the hash slot's first entry has more than one object (i.e. there
    // are several objects with the current texture), then, hook the next
    // object with that texture where the current object was.  Otherwise,
    // just point to the next texture object.

    if (pkHashSlot->m_pkObjNext)
    {
        // patch the next object of the same texture in the hash slot as the
        // first item
        m_ppkHashTable[m_uiCurrentSlot] = pkHashSlot->m_pkObjNext;
        pkHashSlot->m_pkObjNext->m_pkHashNext = pkHashSlot->m_pkHashNext;
    }
    else
    {
        // skip to the next texture
        m_ppkHashTable[m_uiCurrentSlot] = pkHashSlot->m_pkHashNext;
    }

    // patch the current node into the free list
    pkHashSlot->m_pkHashNext = m_pkFreeList;
    m_pkFreeList = pkHashSlot;

    return pkHashSlot->m_pkObj;
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// streaming
//---------------------------------------------------------------------------
NiObject* NiTextureAccumulator::CreateObject()
{
    return new NiTextureAccumulator;
}
//---------------------------------------------------------------------------
void NiTextureAccumulator::LoadBinary (NiStream& stream)
{
    NiAlphaAccumulator::LoadBinary(stream);
}
//---------------------------------------------------------------------------
void NiTextureAccumulator::LinkObject (NiStream& stream)
{
    NiAlphaAccumulator::LinkObject(stream);
}
//---------------------------------------------------------------------------
bool NiTextureAccumulator::RegisterStreamables (NiStream& stream)
{
    return NiAlphaAccumulator::RegisterStreamables(stream);
}
//---------------------------------------------------------------------------
void NiTextureAccumulator::SaveBinary (NiStream& stream)
{
    NiAlphaAccumulator::SaveBinary(stream);
}
//---------------------------------------------------------------------------
bool NiTextureAccumulator::IsEqual (NiObject* pObject)
{
    if ( !NiAlphaAccumulator::IsEqual(pObject) )
        return false;

    return true;
}
//---------------------------------------------------------------------------
