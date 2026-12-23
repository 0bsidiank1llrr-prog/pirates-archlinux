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
#include "NiDynamicEffect.h"
#include "NiNode.h"
#include "NiRenderer.h"

NiImplementRTTI(NiDynamicEffect,NiAVObject);

int NiDynamicEffect::ms_iNextIndex = 1;

//---------------------------------------------------------------------------
#if !defined(_XBOX) && !defined(WIN32)
NiCriticalSection NiDynamicEffect::ms_kCritSec;
#endif
//---------------------------------------------------------------------------
NiDynamicEffect::NiDynamicEffect() : m_bOn(true), m_uiPushCount(0),
    m_uiRevID(1)
{
    // bookkeeping
#if !defined(_XBOX) && !defined(WIN32)
    ms_kCritSec.Lock();
    m_iIndex = ms_iNextIndex++;
    ms_kCritSec.Unlock();
#else
    m_iIndex = InterlockedIncrement((LONG*)&ms_iNextIndex);
#endif
}
//---------------------------------------------------------------------------
NiDynamicEffect::~NiDynamicEffect()
{
    DetachAllAffectedNodes();
    DetachAllUnaffectedNodes();
}
//---------------------------------------------------------------------------
void NiDynamicEffect::AttachAffectedNode (NiNode* pkAffectedNode)
{
    // ensure that we don't recurse forever
    if(m_kAffectedNodeList.FindPos(pkAffectedNode))
        return;

    m_kAffectedNodeList.AddHead(pkAffectedNode);
    pkAffectedNode->AttachEffect(this);
}

//---------------------------------------------------------------------------
void NiDynamicEffect::DetachAffectedNode (NiNode* pkAffectedNode)
{
    // ensure that we don't recurse forever
    if(!m_kAffectedNodeList.FindPos(pkAffectedNode))
        return;

    m_kAffectedNodeList.Remove(pkAffectedNode);
    pkAffectedNode->DetachEffect(this);
}
//---------------------------------------------------------------------------
void NiDynamicEffect::DetachAllAffectedNodes ()
{
    while(!m_kAffectedNodeList.IsEmpty())
    {
        NiNode *pkNode = m_kAffectedNodeList.GetHead();
        m_kAffectedNodeList.RemoveHead();
        pkNode->DetachEffect(this);
    }
}
//---------------------------------------------------------------------------
void NiDynamicEffect::AttachUnaffectedNode (NiNode* pkUnaffectedNode)
{
    // ensure that we don't recurse forever
    if(m_kUnaffectedNodeList.FindPos(pkUnaffectedNode))
        return;

    m_kUnaffectedNodeList.AddHead(pkUnaffectedNode);
}
//---------------------------------------------------------------------------
void NiDynamicEffect::DetachUnaffectedNode (NiNode* pkUnaffectedNode)
{
    // ensure that we don't recurse forever
    if(!m_kUnaffectedNodeList.FindPos(pkUnaffectedNode))
        return;

    m_kUnaffectedNodeList.Remove(pkUnaffectedNode);
}
//---------------------------------------------------------------------------
void NiDynamicEffect::DetachAllUnaffectedNodes ()
{
    while(!m_kUnaffectedNodeList.IsEmpty())
    {
        m_kUnaffectedNodeList.RemoveHead();
    }
}
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
// cloning
//---------------------------------------------------------------------------
void NiDynamicEffect::CopyMembers (NiDynamicEffect* pkDest,
    NiCloningProcess& kCloning)
{
    NiAVObject::CopyMembers(pkDest, kCloning);

    // DO NOT copy the index - this must be unique across all lights, or the
    // renderers will get confused...
    // pDest->m_iIndex = m_iIndex;

    // This should be 0, as we should not be cloning during a Click pass...
    pkDest->m_uiPushCount = m_uiPushCount;

    // This is dubious - it should be safe, but the Rev ID could simply be
    // incremented, since these are two different lights.
    pkDest->m_uiRevID = m_uiRevID;

    // Copy m_bOn so that effects will retain the state.
    pkDest->m_bOn = m_bOn;

    // The list m_illuminatedNodeList is not processed.  The application
    // has the responsibility for cloning the relationships between the
    // lights and nodes.
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// streaming
//---------------------------------------------------------------------------
void NiDynamicEffect::LoadBinary (NiStream& kStream)
{
    NiAVObject::LoadBinary(kStream);

    if (kStream.GetFileVersion() >= NiStream::GetVersion(10, 1, 0, 102))
    {
        NiBool bValue;
        NiStreamLoadBinary(kStream, bValue);
        m_bOn = (bValue != 0);
    }

    if (kStream.GetFileVersion() < NiStream::GetVersion(4, 1, 0, 0))
    {
        // read affected node pointers (no need to process)
        int iListSize;
        NiStreamLoadBinary(kStream,iListSize);
        for (int i = 0; i < iListSize; i++)
        {
            NiNode* pkNode;
            NiStreamLoadBinary(kStream,pkNode);
        }
    }
    if (kStream.GetFileVersion() >= NiStream::GetVersion(10, 0, 1, 14))
    {
        kStream.ReadMultipleLinkIDs();  // m_kUnaffectedNodeList
    }

}
//---------------------------------------------------------------------------
void NiDynamicEffect::LinkObject (NiStream& kStream)
{
    NiAVObject::LinkObject(kStream);

    if (kStream.GetFileVersion() >= NiStream::GetVersion(10, 0, 1, 14))
    {
        // link lights in reverse order (for IsEqual to work properly)
        unsigned int uiSize = kStream.GetNumberOfLinkIDs();
    
        while (uiSize--)
        {
            NiNode* pkNode = 
                (NiNode*) kStream.GetObjectFromLinkID();

            if (pkNode)
            {
                m_kUnaffectedNodeList.AddHead(pkNode);
            }
        }
    }
    // Affected nodes will be linked by the nodes themselves.  They
    // should not be linked here (else you get a recursive loop).
}
//---------------------------------------------------------------------------
bool NiDynamicEffect::RegisterStreamables (NiStream& kStream)
{
    return NiAVObject::RegisterStreamables(kStream);
    
    // Affected nodes are already registered by the nodes themselves.
    // They should not be registered here (else you get a recursive loop).
}
//---------------------------------------------------------------------------
void NiDynamicEffect::SaveBinary (NiStream& kStream)
{
    NiAVObject::SaveBinary(kStream);

    // Save switch starting with version 10.1.0.102
    NiBool bValue = m_bOn;
    NiStreamSaveBinary(kStream, bValue);
        
    // save unaffected nodes
    int iListSize = m_kUnaffectedNodeList.GetSize();
    NiStreamSaveBinary(kStream, iListSize);
    if (iListSize > 0)
    {
        // save in reverse order because lights will link faster that way
        NiTListIterator kPos = m_kUnaffectedNodeList.GetTailPos();
        while (kPos)
        {
            kStream.SaveLinkID(m_kUnaffectedNodeList.GetPrev(kPos));
        }
    }
}
//---------------------------------------------------------------------------
bool NiDynamicEffect::IsEqual (NiObject* pkObject)
{
    if ( !NiAVObject::IsEqual(pkObject) )
        return false;

    NiDynamicEffect* pkEffect = (NiDynamicEffect*) pkObject;

    // node pointers
    unsigned int uiCount0 = m_kAffectedNodeList.GetSize();
    unsigned int uiCount1 = pkEffect->m_kAffectedNodeList.GetSize();
    if ( uiCount0 != uiCount1 )
        return false;

    if ( uiCount0 > 0 )
    {
        NiTListIterator kPos0 = m_kAffectedNodeList.GetHeadPos();
        NiTListIterator kPos1 = pkEffect->m_kAffectedNodeList.GetHeadPos();
        while ( kPos0 )
        {
            NiNode* pkNode0 = m_kAffectedNodeList.GetNext(kPos0);
            NiNode* pkNode1 = pkEffect->m_kAffectedNodeList.GetNext(kPos1);

            if ( (pkNode0 && !pkNode1) || (!pkNode0 && pkNode1) )
                return false;

            // Do not compare pkNode0 and pkNode1 for equality here.  Same
            // recursive loop problem as in RegisterStreamables.  The
            // comparisons of lights in NiNode::IsEqual will catch any
            // nonequalities.

        }
    }

        // node pointers
    uiCount0 = m_kUnaffectedNodeList.GetSize();
    uiCount1 = pkEffect->m_kUnaffectedNodeList.GetSize();
    if ( uiCount0 != uiCount1 )
        return false;

    if ( uiCount0 > 0 )
    {
        NiTListIterator kPos0 = m_kUnaffectedNodeList.GetHeadPos();
        NiTListIterator kPos1 = pkEffect->m_kUnaffectedNodeList.GetHeadPos();
        while ( kPos0 )
        {
            NiNode* pkNode0 = m_kUnaffectedNodeList.GetNext(kPos0);
            NiNode* pkNode1 = pkEffect->m_kUnaffectedNodeList.GetNext(kPos1);

            if ( (pkNode0 && !pkNode1) || (!pkNode0 && pkNode1) )
                return false;

            // Do not compare pkNode0 and pkNode1 for equality here.  Same
            // recursive loop problem as in RegisterStreamables.  The
            // comparisons of lights in NiNode::IsEqual will catch any
            // nonequalities.

        }
    }
    return true;
}
//---------------------------------------------------------------------------
void NiDynamicEffect::GetViewerStrings (NiTArray<char*>* pkStrings)
{
    NiAVObject::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiDynamicEffect::m_RTTI.GetName()));

    if ( !m_kAffectedNodeList.IsEmpty())
    {
        int i = 0;
        char acPrefix[64];

        NiTListIterator kPos = m_kAffectedNodeList.GetHeadPos();
        while ( kPos )
        {
            NiNode* pkNode = m_kAffectedNodeList.GetNext(kPos);
            sprintf(acPrefix, "affected node[%d]", i);
            pkStrings->Add(NiGetViewerString(acPrefix,pkNode));
            i++;
        }

        kPos = m_kUnaffectedNodeList.GetHeadPos();
        while ( kPos )
        {
            NiNode* pkNode = m_kUnaffectedNodeList.GetNext(kPos);
            sprintf(acPrefix, "unaffected node[%d]", i);
            pkStrings->Add(NiGetViewerString(acPrefix,pkNode));
            i++;
        }
    }
}
//---------------------------------------------------------------------------
bool NiDynamicEffect::IsUnaffectedNode(NiNode* pkPossibleNode)
{
    NiTListIterator kPos = m_kUnaffectedNodeList.GetHeadPos();
    while ( kPos )
    {
        NiNode* pkNode = m_kUnaffectedNodeList.GetNext(kPos);
        if (pkNode == pkPossibleNode)
            return true;
    }
    return false;
}
//---------------------------------------------------------------------------
