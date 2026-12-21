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

#include "NiDefaultAVObjectPalette.h"
#include "NiCloningProcess.h"
#include <NiSystem.h>

//---------------------------------------------------------------------------
// Default implementation - NiDefaultAVObjectPalette
//---------------------------------------------------------------------------
NiImplementRTTI(NiDefaultAVObjectPalette, NiAVObjectPalette);

//---------------------------------------------------------------------------
// cloning
//---------------------------------------------------------------------------
NiObject* NiDefaultAVObjectPalette::CreateClone (
    NiCloningProcess& kCloning)
{
    NiDefaultAVObjectPalette* pPalette = new NiDefaultAVObjectPalette;
    assert( pPalette );
    CopyMembers(pPalette, kCloning);
    return pPalette;
}
//---------------------------------------------------------------------------
void NiDefaultAVObjectPalette::CopyMembers (NiDefaultAVObjectPalette* pDest,
    NiCloningProcess& kCloning) 
{
    NiAVObjectPalette::CopyMembers(pDest, kCloning);
}
//---------------------------------------------------------------------------
void NiDefaultAVObjectPalette::ProcessClone(NiCloningProcess& kCloning)
{
    NiAVObjectPalette::ProcessClone(kCloning);

    NiObject* pkClone;
    bool bCloned = kCloning.m_pkCloneMap->GetAt(this, pkClone);
    assert(bCloned);
    NiDefaultAVObjectPalette* pkDest = (NiDefaultAVObjectPalette*) pkClone;

    if (m_pkScene)
    {
        bCloned = kCloning.m_pkCloneMap->GetAt(m_pkScene, pkClone);
        assert(bCloned);
        pkDest->m_pkScene = (NiAVObject*) pkClone;
    }

    if (!m_kHash.IsEmpty())
    {
        NiTMapIterator kIter = m_kHash.GetFirstPos();
        while (kIter != NULL)
        {
            const char* pcKey;
            NiAVObject* pkValue;
            m_kHash.GetNext(kIter, pcKey, pkValue);
            if (pcKey != NULL && pkValue != NULL)
            {
                NiObject* pkClonedValue;
                bCloned = kCloning.m_pkCloneMap->GetAt(pkValue, pkClonedValue);
                assert(bCloned);
                if (bCloned)
                    pkDest->SetAVObject(pcKey, (NiAVObject*)pkClonedValue);
            }
        }
    }
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// streaming
//---------------------------------------------------------------------------
NiObject* NiDefaultAVObjectPalette::CreateObject()
{
    return new NiDefaultAVObjectPalette;
}
//---------------------------------------------------------------------------
void NiDefaultAVObjectPalette::LoadBinary (NiStream& stream)
{
    NiAVObjectPalette::LoadBinary(stream);

    m_pkScene = (NiAVObject*) stream.ResolveLinkID();

    unsigned int uiCount = 0;
    NiStreamLoadBinary(stream, uiCount);
    while (uiCount-- > 0)
    {
        char* pcString = NULL;
        stream.LoadCString(pcString);
        NiAVObject* pkObj = (NiAVObject*) stream.ResolveLinkID();

        if (pcString != NULL && pkObj != NULL)
        {
            SetAVObject(pcString, pkObj);
        }

        delete[] pcString;
    }
}
//---------------------------------------------------------------------------
void NiDefaultAVObjectPalette::LinkObject (NiStream& stream)
{
    NiAVObjectPalette::LinkObject(stream);
}
//---------------------------------------------------------------------------
bool NiDefaultAVObjectPalette::RegisterStreamables (NiStream& stream)
{
    return NiAVObjectPalette::RegisterStreamables(stream);
}
//---------------------------------------------------------------------------
void NiDefaultAVObjectPalette::SaveBinary (NiStream& stream)
{
    NiAVObjectPalette::SaveBinary(stream);
    stream.SaveLinkID(m_pkScene);
    unsigned int uiCount = m_kHash.GetCount();
    NiStreamSaveBinary(stream, uiCount);
    if (!m_kHash.IsEmpty())
    {
        NiTMapIterator kIter = m_kHash.GetFirstPos();
        while (kIter != NULL)
        {
            const char* pcKey;
            NiAVObject* pkValue;
            m_kHash.GetNext(kIter, pcKey, pkValue);
            stream.SaveCString(pcKey);
            stream.SaveLinkID(pkValue);
        }
    }
}
//---------------------------------------------------------------------------
bool NiDefaultAVObjectPalette::IsEqual (NiObject* pObject)
{
    if (!NiAVObjectPalette::IsEqual(pObject))
        return false;

    NiDefaultAVObjectPalette* pkDest = (NiDefaultAVObjectPalette*) pObject;
    if (pkDest->m_kHash.GetCount() != m_kHash.GetCount())
        return false;

    if (!m_kHash.IsEmpty())
    {
        NiTMapIterator kIter = m_kHash.GetFirstPos();
        while (kIter != NULL)
        {
            const char* pcKey;
            NiAVObject* pkValue;
            m_kHash.GetNext(kIter, pcKey, pkValue);
            
            NiAVObject* pkDestValue = pkDest->GetAVObject(pcKey);
            if (pkDestValue == NULL)
                return false;
        }
    }

    return true;
}
//---------------------------------------------------------------------------
void NiDefaultAVObjectPalette::GetViewerStrings (NiTArray<char*>* pStrings)
{
    NiAVObjectPalette::GetViewerStrings(pStrings);

    pStrings->Add(NiGetViewerString(NiDefaultAVObjectPalette::m_RTTI.GetName()));
}
//---------------------------------------------------------------------------
