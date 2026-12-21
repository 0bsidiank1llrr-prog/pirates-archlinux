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
#include "NiLODNode.h"
#include "NiRangeLODData.h"

NiImplementRTTI(NiLODNode, NiSwitchNode);

int NiLODNode::ms_iGlobalLOD = -1;

//---------------------------------------------------------------------------
NiLODNode::NiLODNode()
{
    m_iIndex = 0;
    m_bLODActive = true;
}
//---------------------------------------------------------------------------
NiLODNode::~NiLODNode()
{
}
//---------------------------------------------------------------------------
void NiLODNode::UpdateWorldData()
{
    NiSwitchNode::UpdateWorldData();
    
    if (m_spLODData)
    {
        m_spLODData->UpdateWorldData(this);
    }
}
//---------------------------------------------------------------------------
void NiLODNode::Display(NiCamera* pkCamera)
{
    if (m_bLODActive)
    {
        if (m_spLODData)
        {
            m_iIndex = m_spLODData->GetLODLevel(pkCamera, this);

            // Check to see if there is a global LOD setting. If this is used
            // then override what the LOD Data has indicated. 
            if (ms_iGlobalLOD >= 0)
            {
                m_iIndex = m_spLODData->GetLODIndex(ms_iGlobalLOD);
            }

            // Scan Backwords to Make Sure we arn't selecting past the end 
            // of our children
            while((m_iIndex >= 0) && ((m_iIndex >= (int)m_kChildren.GetSize())
                || (m_kChildren.GetAt(m_iIndex) == NULL)))
            {
                m_iIndex--;
            }
        }
    }

    NiSwitchNode::Display(pkCamera);
}
//---------------------------------------------------------------------------
void NiLODNode::UpdateAllChildren()
{
    // Loop thourgh all of the children updating them with the last
    // time the LOD node was updted with
    for (int iLoop = 0; iLoop < (int)m_kChildren.GetSize(); iLoop++)
    {
        NiAVObject* pkChild = m_kChildren.GetAt(iLoop);
        
        if (pkChild != NULL)
        {
            // Only update the child if it hasn't already been updated
            if (m_kChildRevID.GetAt(iLoop) != m_uiRevID)
            {
                m_kChildRevID.SetAt(iLoop, m_uiRevID);
                pkChild->UpdateDownwardPass(m_fSavedTime,
                    m_bUpdateControllers);
            }
        }
    }
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// cloning
//---------------------------------------------------------------------------
NiObject* NiLODNode::CreateClone(
    NiCloningProcess& kCloning)
{
    NiLODNode* pNode = new NiLODNode;
    assert(pNode);
    CopyMembers(pNode, kCloning);
    return pNode;
}
//---------------------------------------------------------------------------
void NiLODNode::CopyMembers(NiLODNode* pkDest, 
    NiCloningProcess& kCloning)
{
    NiSwitchNode::CopyMembers(pkDest, kCloning);

    if (m_spLODData)
        pkDest->SetLODData(m_spLODData->Duplicate());
    else
        pkDest->SetLODData(NULL);
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// streaming
//---------------------------------------------------------------------------
NiObject* NiLODNode::CreateObject()
{
    return new NiLODNode;
}
//---------------------------------------------------------------------------
void NiLODNode::LoadBinary(NiStream& kStream)
{
    NiSwitchNode::LoadBinary(kStream);

    if (kStream.GetFileVersion() <= NiStream::GetVersion(10, 0, 1, 11))
    {
        // Convert to NiRangeLODData

        NiRangeLODData* pkRange = new NiRangeLODData;

        NiPoint3 kCenter;
        kCenter.LoadBinary(kStream);
        pkRange->SetCenter(kCenter);

        // Read the number of Ranges
        unsigned int uiRanges;
        NiStreamLoadBinary(kStream, uiRanges);

        if (uiRanges > 0)
        {
            float fNear;
            float fFar;
            pkRange->SetNumRanges(uiRanges);

            for (unsigned int i = 0; i < uiRanges; i++)
            {
                NiStreamLoadBinary(kStream, fNear);
                NiStreamLoadBinary(kStream, fFar);
    
                pkRange->SetRange(i, fNear, fFar);
            }

        }

        m_spLODData = (NiLODData*)pkRange;
    }
    else
    {
        // Read the Link ID for the 
        kStream.ReadLinkID();
    }

}
//---------------------------------------------------------------------------
void NiLODNode::LinkObject(NiStream& kStream)
{
    NiSwitchNode::LinkObject(kStream);

    if (kStream.GetFileVersion() >= NiStream::GetVersion(10, 0, 1, 12))
    {
        m_spLODData = (NiLODData*)kStream.GetObjectFromLinkID();
    }
}
//---------------------------------------------------------------------------
bool NiLODNode::RegisterStreamables(NiStream& kStream)
{
    if(!NiSwitchNode::RegisterStreamables(kStream))
        return false;

    if (m_spLODData)
    {
        m_spLODData->RegisterStreamables(kStream);
    }

    return true;
}
//---------------------------------------------------------------------------
void NiLODNode::SaveBinary(NiStream& kStream)
{
    NiSwitchNode::SaveBinary(kStream);

    kStream.SaveLinkID(m_spLODData);
}
//---------------------------------------------------------------------------
bool NiLODNode::IsEqual(NiObject* pkObject)
{
    if (!NiSwitchNode::IsEqual(pkObject))
        return false;

    NiLODNode* pkLOD = (NiLODNode*) pkObject;

    NiLODData* pkObjectData = pkLOD->GetLODData();

    // Check that both have LOD data
    if ((m_spLODData && !pkObjectData) ||
        (!m_spLODData && pkObjectData))
    {
        return false;
    }

    // Both have LOD data of the correct type and they are 
    // not equal
    if (m_spLODData && pkObjectData &&
        (m_spLODData->GetRTTI() == pkObjectData->GetRTTI()) &&
        !m_spLODData->IsEqual(pkObjectData))
    {
        return false;
    }

    return true;
}
//---------------------------------------------------------------------------
void NiLODNode::GetViewerStrings(NiTArray<char*>* pkStrings)
{
    NiSwitchNode::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiLODNode::m_RTTI.GetName()));

    if (m_spLODData)
    {
        m_spLODData->GetViewerStrings(pkStrings);
    }
    else
    {
        pkStrings->Add("NULL LOD Data");
    }
}
//---------------------------------------------------------------------------
