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

#include "NiCamera.h"
#include "NiSortAdjustNode.h"

NiImplementRTTI(NiSortAdjustNode, NiNode);

//---------------------------------------------------------------------------
void NiSortAdjustNode::Display (NiCamera* pCamera)
{
    NiRenderer* pkRenderer = pCamera->GetRenderer();

    // Cache the current sorter
    NiAccumulatorPtr spSorter = pkRenderer->GetSorter();

    switch(m_eSortingMode)
    {
        case SORTING_OFF:
            // Set the sorter to NULL to turn off sorting
            pkRenderer->SetSorter(NULL);

            // render normally
            NiNode::Display(pCamera);

            break;
        case SORTING_SUBSORT:
            // Set the sorter to the desired subsorter
            pkRenderer->SetSorter(m_spAccum);

            // Prime the subsorter
            if(m_spAccum && m_spAccum->StartAccumulating(pCamera))
            {
                // render normally with the new subsorter
                NiNode::Display(pCamera);

                m_spAccum->FinishAccumulating();
            }
            else
            {
                // opening the subsorter failed - render normally with a NULL 
                // sorter
                pkRenderer->SetSorter(NULL);

                NiNode::Display(pCamera);
            }
            break;
        default:
            // default includes
            // case SORTING_INHERIT:
            NiNode::Display(pCamera);
            break;
    }

    // Restore the original sorter
    pCamera->GetRenderer()->SetSorter(spSorter);
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// cloning
//---------------------------------------------------------------------------
NiObject* NiSortAdjustNode::CreateClone (
    NiCloningProcess& kCloning)
{
    NiSortAdjustNode* pSortNode = new NiSortAdjustNode;
    CopyMembers(pSortNode, kCloning);
    return pSortNode;
}
//---------------------------------------------------------------------------
void NiSortAdjustNode::CopyMembers (NiSortAdjustNode* pDest,
    NiCloningProcess& kCloning)
{
    NiNode::CopyMembers(pDest, kCloning);
    
    pDest->m_eSortingMode = m_eSortingMode;

    if (m_spAccum)
    {
        pDest->m_spAccum = (NiAccumulator*)(m_spAccum->CreateClone(
            kCloning));
    }
    else
    {
        pDest->m_spAccum = NULL;
    }
}
//---------------------------------------------------------------------------
void NiSortAdjustNode::ProcessClone(NiCloningProcess& kCloning)
{
    NiNode::ProcessClone(kCloning);

    if (m_spAccum)
    {
        m_spAccum->ProcessClone(kCloning);
    }
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// streaming
//---------------------------------------------------------------------------
NiObject* NiSortAdjustNode::CreateObject()
{
    return new NiSortAdjustNode;
}
//---------------------------------------------------------------------------
void NiSortAdjustNode::LoadBinary (NiStream& stream)
{
    NiNode::LoadBinary(stream);

    NiStreamLoadEnum(stream, m_eSortingMode);

    stream.ReadLinkID();    // m_spAccum
}
//---------------------------------------------------------------------------
void NiSortAdjustNode::LinkObject (NiStream& stream)
{
    NiNode::LinkObject(stream);

    m_spAccum = (NiAccumulator*) stream.GetObjectFromLinkID();
}
//---------------------------------------------------------------------------
bool NiSortAdjustNode::RegisterStreamables (NiStream& stream)
{
    if ( !NiNode::RegisterStreamables(stream) )
        return false;

    if ( m_spAccum )
        m_spAccum->RegisterStreamables(stream);

    return true;
}
//---------------------------------------------------------------------------
void NiSortAdjustNode::SaveBinary (NiStream& stream)
{
    NiNode::SaveBinary(stream);

    NiStreamSaveEnum(stream, m_eSortingMode);

    NiAccumulator* pAccum = m_spAccum;
    stream.SaveLinkID(pAccum);
}
//---------------------------------------------------------------------------
bool NiSortAdjustNode::IsEqual (NiObject* pObject)
{
    if ( !NiNode::IsEqual(pObject) )
        return false;

    NiSortAdjustNode* pSortNode = (NiSortAdjustNode*) pObject;

    if(m_eSortingMode != pSortNode->m_eSortingMode)
        return false;

    if(m_spAccum)
    {
        if(!m_spAccum->IsEqual(pSortNode->m_spAccum))
            return false;
    }
    else
    {
        if(pSortNode->m_spAccum)
            return false;
    }

    return true;
}
//---------------------------------------------------------------------------

