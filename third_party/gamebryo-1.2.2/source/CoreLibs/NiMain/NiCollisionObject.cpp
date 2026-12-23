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

#include "NiCollisionObject.h"
#include "NiAVObject.h"
#include "NiStream.h"

NiImplementRTTI(NiCollisionObject,NiObject);

//---------------------------------------------------------------------------
NiCollisionObject::NiCollisionObject(NiAVObject* pkSceneObject)
{
    SetSceneGraphObject(pkSceneObject);
}
//---------------------------------------------------------------------------
NiCollisionObject::NiCollisionObject()
{
    m_pkSceneObject = 0;
}
//---------------------------------------------------------------------------
NiCollisionObject::~NiCollisionObject()
{
    /* */
}
//---------------------------------------------------------------------------
void NiCollisionObject::SetSceneGraphObject(NiAVObject* pkSceneObject)
{
    m_pkSceneObject = pkSceneObject;

    if (m_pkSceneObject)
    {
        if (m_pkSceneObject->GetCollisionObject() != this)
            m_pkSceneObject->SetCollisionObject(this);
    }
}    
//---------------------------------------------------------------------------
NiAVObject* NiCollisionObject::GetSceneGraphObject() const
{
    return m_pkSceneObject;
}
//---------------------------------------------------------------------------
void NiCollisionObject::GetViewerStrings(NiTArray<char*>* pkStrings)
{
    NiObject::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiCollisionObject::m_RTTI.GetName()));

    AddViewerStrings(pkStrings);
}
//---------------------------------------------------------------------------
void NiCollisionObject::AddViewerStrings(NiTArray<char*>* pkStrings)
{
    pkStrings->Add(NiGetViewerString(NiCollisionObject::m_RTTI.GetName()));

    pkStrings->Add(NiGetViewerString("m_pkSceneObject", m_pkSceneObject));
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// cloning
//---------------------------------------------------------------------------
void NiCollisionObject::CopyMembers (NiCollisionObject* pDest,
    NiCloningProcess& kCloning)
{
    NiObject::CopyMembers(pDest, kCloning);

    // m_pkScreneObject must be filled in...
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// streaming
//---------------------------------------------------------------------------
void NiCollisionObject::LoadBinary (NiStream& kStream)
{
    NiObject::LoadBinary(kStream);

    kStream.ReadLinkID();   // m_pkSceneObject
}
//---------------------------------------------------------------------------
void NiCollisionObject::LinkObject (NiStream& kStream)
{
    NiObject::LinkObject(kStream);
    m_pkSceneObject = (NiAVObject*) kStream.GetObjectFromLinkID();
}
//---------------------------------------------------------------------------
bool NiCollisionObject::RegisterStreamables (NiStream& kStream)
{
    if ( !NiObject::RegisterStreamables(kStream) )
        return false;

    if ( m_pkSceneObject )
        m_pkSceneObject->RegisterStreamables(kStream);

    return true;
}
//---------------------------------------------------------------------------
void NiCollisionObject::SaveBinary (NiStream& kStream)
{
    NiObject::SaveBinary(kStream);

    kStream.SaveLinkID(m_pkSceneObject);
}
//---------------------------------------------------------------------------
bool NiCollisionObject::IsEqual (NiObject* pkObject)
{
    if ( !NiObject::IsEqual(pkObject) )
        return false;

    // Only require that both have a target or both do not.

    if (m_pkSceneObject && !pkObject)
        return false;

    if (!m_pkSceneObject && pkObject)
        return false;
       
    return true;
}
//---------------------------------------------------------------------------
