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

#include "NiExtraData.h"
#include "NiBinaryExtraData.h"

NiImplementRTTI(NiExtraData,NiObject);

//---------------------------------------------------------------------------
NiExtraData::NiExtraData ()
{
    m_pcName = NULL;
}
//---------------------------------------------------------------------------
NiExtraData::NiExtraData(const char* pcName)
{
    assert(pcName && (strlen(pcName) > 0));

    if (pcName && (strlen(pcName) > 0))
    {
        m_pcName = new char[strlen(pcName)+1];
        strcpy(m_pcName, pcName);
    }
}
//---------------------------------------------------------------------------
NiExtraData::~NiExtraData ()
{
    delete[] m_pcName;
    m_pcName = NULL;
}
//---------------------------------------------------------------------------
const char* NiExtraData::GetName() const
{
    return m_pcName;
}
//---------------------------------------------------------------------------
void NiExtraData::SetName(const char* pcName)
{
    if (m_pcName)   // First, blow away the existing name, if any.
    {
        delete[] m_pcName;
        m_pcName = NULL;
    }

    if (pcName && (strlen(pcName) > 0)) // Then, set the name, if any.
    {
        m_pcName = new char[strlen(pcName)+1];
        strcpy(m_pcName, pcName);
    }
}
//---------------------------------------------------------------------------

// By default, extra data is both streamable and cloneable.

bool NiExtraData::IsCloneable() const
{
    return true;
}
//---------------------------------------------------------------------------
bool NiExtraData::IsStreamable() const
{
    return true;
}
//---------------------------------------------------------------------------

// The following INTERNAL function is used specifically in streaming Nif files
//    prior to Nif version 5.0.0.11.  In that case, the m_pcName member
//    variable initially holds a "next" pointer for the old style ExtraData
//    linked list.  Thus, it's important NOT to delete the name, which is
//    really a pointer to the "next" ExtraData instance.

void NiExtraData::ClearName()
{
    m_pcName = NULL;
}
//---------------------------------------------------------------------------
// cloning
//---------------------------------------------------------------------------
void NiExtraData::CopyMembers (NiExtraData* pDest,
    NiCloningProcess& kCloning)
{
    NiObject::CopyMembers(pDest, kCloning);

    pDest->SetName(m_pcName);
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// streaming
//---------------------------------------------------------------------------
NiObject* NiExtraData::CreateObject()
{
    return new NiExtraData;
}
//---------------------------------------------------------------------------
void NiExtraData::LoadBinary (NiStream& kStream)
{
    NiObject::LoadBinary(kStream);

    if (kStream.GetFileVersion() < NiStream::GetVersion(5, 0, 0, 11))
    {
        kStream.ReadLinkID();    // m_spNext
        unsigned int uiSize;
        NiStreamLoadBinary(kStream, uiSize);
        if ((uiSize > 0) && (NiIsExactKindOf(NiExtraData, this)))
        {
            char* pcChunk = new char[uiSize];
            assert(pcChunk);
            NiStreamLoadBinary(kStream, pcChunk, uiSize);

            NiBinaryExtraData* pkBinaryExtraData
                    = new NiBinaryExtraData(uiSize, pcChunk);
            if (pkBinaryExtraData)
            {
                // "this" will be deleted as a result of ChangeObject() call.
                kStream.ChangeObject(pkBinaryExtraData);
            }
        }
    }
    else
    {
        kStream.LoadCString(m_pcName);
    }
}
//---------------------------------------------------------------------------
void NiExtraData::LinkObject (NiStream& kStream)
{
    if (kStream.GetFileVersion() < NiStream::GetVersion(5, 0, 0, 11))
    {
        //m_spNext = (NiExtraData*) kStream.GetObjectFromLinkID();
        m_pcName = (char*)(kStream.GetObjectFromLinkID());
    }
}
//---------------------------------------------------------------------------
bool NiExtraData::RegisterStreamables (NiStream& kStream)
{
    if ( !NiObject::RegisterStreamables(kStream) )
        return false;

    //if ( m_spNext )
        //m_spNext->RegisterStreamables(kStream);

    return true;
}
//---------------------------------------------------------------------------
void NiExtraData::SaveBinary (NiStream& kStream)
{
    NiObject::SaveBinary(kStream);
    
    //kStream.SaveLinkID(m_spNext);
    
    //NiStreamSaveBinary(kStream,m_uiSize);
    //if ( m_uiSize > 0 && NiIsExactKindOf(NiExtraData,this) )
        //NiStreamSaveBinary(kStream,m_pChunk,m_uiSize);

    kStream.SaveCString(m_pcName); // new member data, as of 5.0.0.11
}
//---------------------------------------------------------------------------
bool NiExtraData::IsEqual (NiObject* pObject)
{
    if (!NiObject::IsEqual(pObject))
    {
        return false;
    }

    // assert:  pVoid is NiExtraData-derived
    NiExtraData* pkExtra = (NiExtraData*) pObject;

    if (strcmp(m_pcName, pkExtra->m_pcName) != 0)
    {
        return false;
    }

    return true;
}
//---------------------------------------------------------------------------
void NiExtraData::GetViewerStrings (NiTArray<char*>* pkStrings)
{
    pkStrings->Add(NiGetViewerString(NiExtraData::m_RTTI.GetName()));

    pkStrings->Add(NiGetViewerString("m_pcName", GetName()));
}
//---------------------------------------------------------------------------
