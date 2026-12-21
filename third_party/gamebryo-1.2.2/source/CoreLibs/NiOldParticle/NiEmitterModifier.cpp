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
#include "NiOldParticlePCH.h"

#include "NiEmitterModifier.h"
#include "NiParticleSystemController.h"
#include <NiCloningProcess.h>

NiImplementRTTI(NiEmitterModifier, NiObject);

//---------------------------------------------------------------------------
void NiEmitterModifier::SetTarget(NiParticleSystemController* pkTarget)
{
    if (m_pkTarget == pkTarget)
        return;

    // Increment ref count to insure that "this" is not deleted when it is 
    // detached from m_pkTarget.
    IncRefCount();

    // Check if it already has a target
    if (m_pkTarget)
    {
        // Remove this from the old target's list
        RemoveFromTarget(m_pkTarget);
    }

    // add to new list
    if (pkTarget)
    {
        AddToTarget(pkTarget);
    }

    DecRefCount();
}
//---------------------------------------------------------------------------
void NiEmitterModifier::AddToTarget(NiParticleSystemController* pkTarget)
{
    // Make sure it's not already on the list;
    assert(pkTarget);
    NiEmitterModifier* pkList = pkTarget->m_spEmitterModifiers;
    while (pkList)
    {
        if (pkList == this)
        {
            return;
        }

        pkList = pkList->GetNext();
    }

    // Prepend the modifier to the list
    m_pkTarget = pkTarget;
    m_spNext = m_pkTarget->m_spEmitterModifiers;
    m_pkTarget->m_spEmitterModifiers = this;
}
//---------------------------------------------------------------------------
void NiEmitterModifier::RemoveFromTarget(NiParticleSystemController* pkTarget)
{
    NiEmitterModifier* pkList = m_pkTarget->m_spEmitterModifiers;
    if (!pkList)
    {
        return;
    }

    if (pkList == this)
    {
        NiEmitterModifierPtr spTemp = pkList;
        m_pkTarget->m_spEmitterModifiers = pkList->GetNext();
        spTemp = 0;
        return;
    }

    NiEmitterModifier* pkNext = pkList->GetNext();
    while (pkNext)
    {
        if (pkNext == this)
        {
            NiEmitterModifierPtr spTemp = pkNext;
            pkList->SetNext(pkNext->GetNext());
            spTemp = 0;
            return;
        }

        pkList = pkNext;
        pkNext = pkList->GetNext();
    }
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// cloning
//---------------------------------------------------------------------------
void NiEmitterModifier::CopyMembers(NiEmitterModifier* pkDest,
    NiCloningProcess& kCloning)
{
    NiObject::CopyMembers(pkDest, kCloning);
    
    if (m_pkTarget)
    {
        NiObject* pkClone;
        bool bCloned = kCloning.m_pkCloneMap->GetAt(m_pkTarget, pkClone);
        assert(bCloned && m_pkTarget->GetRTTI() == pkClone->GetRTTI());        
        pkDest->m_pkTarget = (NiParticleSystemController*) pkClone;
    }

    if (m_spNext)
    {
        pkDest->m_spNext = (NiEmitterModifier*) m_spNext->CreateClone(
            kCloning);
    }
}
//---------------------------------------------------------------------------
void NiEmitterModifier::ProcessClone(
    NiCloningProcess& kCloning)
{
    NiObject::ProcessClone(kCloning);

    if (m_spNext)
    {
        m_spNext->ProcessClone(kCloning);
    }
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// streaming
//---------------------------------------------------------------------------
void NiEmitterModifier::LoadBinary(NiStream& kStream)
{
    NiObject::LoadBinary(kStream);

    kStream.ReadLinkID();   // m_spNext
    kStream.ReadLinkID();   // m_pkTarget

}
//---------------------------------------------------------------------------
void NiEmitterModifier::LinkObject(NiStream& kStream)
{
    NiObject::LinkObject(kStream);

    m_spNext = (NiEmitterModifier*) kStream.GetObjectFromLinkID();
    
    m_pkTarget = (NiParticleSystemController*) kStream.GetObjectFromLinkID();
}
//---------------------------------------------------------------------------
bool NiEmitterModifier::RegisterStreamables(NiStream& kStream)
{
    if (!NiObject::RegisterStreamables(kStream))
        return false;

    if (m_spNext)
        m_spNext->RegisterStreamables(kStream);

    return true;
}
//---------------------------------------------------------------------------
void NiEmitterModifier::SaveBinary(NiStream& kStream)
{
    NiObject::SaveBinary(kStream);

    kStream.SaveLinkID(m_spNext);
    kStream.SaveLinkID(m_pkTarget);
}
//---------------------------------------------------------------------------
bool NiEmitterModifier::IsEqual(NiObject* pkObject)
{
    if (!NiObject::IsEqual(pkObject))
    {
        return false;
    }

    NiEmitterModifier* pkModifier = (NiEmitterModifier*)pkObject;


    if ((m_pkTarget && !pkModifier->m_pkTarget) || 
        (!m_pkTarget && pkModifier->m_pkTarget))
    {
        return false;
    }

    if (m_spNext)
    {
        return m_spNext->IsEqual(pkModifier->m_spNext);
    }

    return true;
}
//---------------------------------------------------------------------------

