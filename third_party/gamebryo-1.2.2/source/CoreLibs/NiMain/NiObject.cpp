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

#include "NiObject.h"
#include "NiCloningProcess.h"
#include "NiStream.h"
#include <NiSystem.h>
#include <NiVersion.h>

// Including this to allow for optimizations relating to the static data
// manager initialization for NiMain
#include "NiMainSDM.h"
static NiMainSDM NiMainSDMObject;

//---------------------------------------------------------------------------
// The following copyright notice may not be removed.
static char NDLCopyRight[] NI_UNUSED =
    "Copyright 2005 Numerical Design, Ltd.";
//---------------------------------------------------------------------------
static char acGamebryoVersion[] NI_UNUSED = 
    GAMEBRYO_MODULE_VERSION_STRING(NiMain);
//---------------------------------------------------------------------------

NiImplementRootRTTI(NiObject);

//---------------------------------------------------------------------------
NiObject::NiObject ()
{
}
//---------------------------------------------------------------------------
NiObject::~NiObject ()
{
}
//---------------------------------------------------------------------------
unsigned int NiObject::GetBlockAllocationSize() const
{
    return 0;
}
//---------------------------------------------------------------------------
NiObjectGroup* NiObject::GetGroup() const
{
    return NULL;
}
//---------------------------------------------------------------------------
void NiObject::SetGroup(NiObjectGroup* pkGroup)
{
    // The object group is no longer stored in NiObject, so this function does
    // nothing.
}
//---------------------------------------------------------------------------
// cloning
//---------------------------------------------------------------------------
NiObject* NiObject::Clone()
{
    NiCloningProcess kCloning;
    NiObject* pClone = CreateClone(kCloning);
    ProcessClone(kCloning);
    return pClone;
}
//---------------------------------------------------------------------------
NiObject* NiObject::Clone(NiCloningProcess& kCloning)
{
    NiObject* pClone = CreateClone(kCloning);
    ProcessClone(kCloning);
    return pClone;
}
//---------------------------------------------------------------------------
NiObject* NiObject::CreateClone(
    NiCloningProcess& kCloning) 
{ 
    // Default behavior of cloning is to share.
    return this; 
}
//---------------------------------------------------------------------------
NiObject* NiObject::CreateSharedClone(NiCloningProcess& kCloning)
{
    NiObject* pkClone;
    if (kCloning.m_pkCloneMap->GetAt(this, pkClone))
        return pkClone;
    else
        return CreateClone(kCloning);
}
//---------------------------------------------------------------------------
void NiObject::ProcessClone(NiCloningProcess& kCloning)
{
    // Add this item into a hash table which allows any code with a pointer
    // to "this" to determine if ProcessClone has already been called for
    // this object.
    kCloning.m_pkProcessMap->SetAt(this, true);
}
//---------------------------------------------------------------------------
void NiObject::CopyMembers(NiObject* pDest,
    NiCloningProcess& kCloning)
{
    // Add an item into hash table which allows any code with a pointer to
    // "this" to access the cloned copy of "this" (pDest).
    kCloning.m_pkCloneMap->SetAt(this, pDest);
}
//---------------------------------------------------------------------------
NiObjectPtr NiObject::CreateDeepCopy()
{
    NiStream stream;
    stream.InsertObject(this);
    
    /* stream object to memory block */
    char* pBuffer = 0;
    int iBufferSize = 0;
    bool bSuccessful = stream.Save(pBuffer, iBufferSize);
    assert(bSuccessful);
    
    /* stream memory block back to object */
    stream.Load(pBuffer, iBufferSize);
    NiObjectPtr spCopy = stream.GetObjectAt(0);
    delete[] pBuffer;
    
    return spCopy;
}
//---------------------------------------------------------------------------
// streaming
//---------------------------------------------------------------------------
void NiObject::LoadBinary (NiStream& stream)
{
    if (stream.GetFileVersion() >= NiStream::GetVersion(5, 0, 0, 6) &&
        stream.GetFileVersion() < NiStream::GetVersion(10, 1, 0, 114))
    {
        unsigned int uiID;
        NiStreamLoadBinary(stream, uiID);
        SetGroup(stream.GetGroupFromID(uiID));
    }
}
//---------------------------------------------------------------------------
void NiObject::LinkObject (NiStream& stream)
{
}
//---------------------------------------------------------------------------
void NiObject::PostLinkObject(NiStream& kStream) 
{
}
//---------------------------------------------------------------------------
bool NiObject::RegisterStreamables (NiStream& stream)
{
    // If NiStream::RegisterSaveObject returns false, the object is already 
    // registered, and the caller does not need to register its members.

    return stream.RegisterSaveObject(this);
}
//---------------------------------------------------------------------------
void NiObject::SaveBinary (NiStream& stream)
{
}
//---------------------------------------------------------------------------
bool NiObject::IsEqual (NiObject* pObject)
{
    if ( !pObject )
        return false;

    if ( strcmp(GetRTTI()->GetName(),pObject->GetRTTI()->GetName()) != 0 )
        return false;

    return true;
}
//---------------------------------------------------------------------------
void NiObject::GetViewerStrings (NiTArray<char*>* pStrings)
{
    pStrings->Add(NiGetViewerString(NiObject::m_RTTI.GetName()));
    pStrings->Add(NiGetViewerString("this",this));
    pStrings->Add(NiGetViewerString("m_uiRefCount",GetRefCount()));
}
//---------------------------------------------------------------------------
