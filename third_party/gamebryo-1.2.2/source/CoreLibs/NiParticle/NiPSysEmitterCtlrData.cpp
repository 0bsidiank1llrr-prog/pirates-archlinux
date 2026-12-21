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
#include "NiParticlePCH.h"

#include "NiPSysEmitterCtlrData.h"
#include <NiStream.h>

NiImplementRTTI(NiPSysEmitterCtlrData, NiObject);

//---------------------------------------------------------------------------
NiPSysEmitterCtlrData::NiPSysEmitterCtlrData() :
    m_uiNumBirthRateKeys(0), m_pkBirthRateKeys(NULL),
    m_eBirthRateKeyType(NiFloatKey::NOINTERP), m_uiNumEmitterActiveKeys(0),
    m_pkEmitterActiveKeys(NULL), m_eEmitterActiveKeyType(NiBoolKey::NOINTERP)
{
}
//---------------------------------------------------------------------------
NiPSysEmitterCtlrData::~NiPSysEmitterCtlrData()
{
    if (m_pkBirthRateKeys)
    {
        NiFloatKey::DeleteFunction pfnDeleteFunc =
            NiFloatKey::GetDeleteFunction(m_eBirthRateKeyType);
        assert(pfnDeleteFunc);
        pfnDeleteFunc(m_pkBirthRateKeys);
    }

    if (m_pkEmitterActiveKeys)
    {
        NiBoolKey::DeleteFunction pfnDeleteFunc =
            NiBoolKey::GetDeleteFunction(m_eEmitterActiveKeyType);
        assert(pfnDeleteFunc);
        pfnDeleteFunc(m_pkEmitterActiveKeys);
    }
}
//---------------------------------------------------------------------------
void NiPSysEmitterCtlrData::GuaranteeKeysAtStartAndEnd(float fStartTime,
    float fEndTime)
{
    if (m_uiNumBirthRateKeys > 0)
    {
        NiAnimationKey* pkKeys = m_pkBirthRateKeys;
        NiAnimationKey::GuaranteeKeyAtStartAndEnd(NiAnimationKey::FLOATKEY,
            m_eBirthRateKeyType, pkKeys, m_uiNumBirthRateKeys, fStartTime,
            fEndTime);
        m_pkBirthRateKeys = (NiFloatKey*) pkKeys;
    }

    if (m_uiNumEmitterActiveKeys > 0)
    {
        NiAnimationKey* pkKeys = m_pkEmitterActiveKeys;
        NiAnimationKey::GuaranteeKeyAtStartAndEnd(NiAnimationKey::BOOLKEY, 
            m_eEmitterActiveKeyType, pkKeys,
            m_uiNumEmitterActiveKeys, fStartTime, fEndTime);
    }
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// Streaming
//---------------------------------------------------------------------------
NiObject* NiPSysEmitterCtlrData::CreateObject()
{
    return new NiPSysEmitterCtlrData;
}
//---------------------------------------------------------------------------
void NiPSysEmitterCtlrData::LoadBinary(NiStream& kStream)
{
    NiObject::LoadBinary(kStream);

    unsigned int uiNumBirthRateKeys;
    NiStreamLoadBinary(kStream, uiNumBirthRateKeys);
    if (uiNumBirthRateKeys > 0)
    {
        NiFloatKey::KeyType eBirthRateKeyType;
        NiStreamLoadEnum(kStream, eBirthRateKeyType);
        unsigned char ucSize = NiFloatKey::GetKeySize(eBirthRateKeyType);
        
        NiFloatKey::CreateFunction pfnCreateFunc =
            NiFloatKey::GetCreateFunction(eBirthRateKeyType);
        assert(pfnCreateFunc);
        NiFloatKey* pkBirthRateKeys = (NiFloatKey*) pfnCreateFunc(kStream,
            uiNumBirthRateKeys);
        assert(pkBirthRateKeys);
        NiFloatKey::FillDerivedValsFunction pfnFillDerivedFunc =
            NiFloatKey::GetFillDerivedFunction(eBirthRateKeyType);
        assert(pfnFillDerivedFunc);
        pfnFillDerivedFunc(pkBirthRateKeys, uiNumBirthRateKeys, ucSize);
        ReplaceBirthRateKeys(pkBirthRateKeys, uiNumBirthRateKeys,
            eBirthRateKeyType);
    }

    unsigned int uiNumEmitterActiveKeys;
    NiStreamLoadBinary(kStream, uiNumEmitterActiveKeys);
    if (uiNumEmitterActiveKeys > 0)
    {
        NiBoolKey::KeyType eEmitterActiveKeyType = NiBoolKey::STEPKEY;
        if (kStream.GetFileVersion() >= NiStream::GetVersion(10, 1, 0, 104))
            NiStreamLoadEnum(kStream, eEmitterActiveKeyType);

        unsigned char ucSize = NiBoolKey::GetKeySize(eEmitterActiveKeyType);
        
        NiBoolKey::CreateFunction pfnCreateFunc =
            NiBoolKey::GetCreateFunction(eEmitterActiveKeyType);
        assert(pfnCreateFunc);
        NiBoolKey* pkEmitterActiveKeys = (NiBoolKey*) pfnCreateFunc(kStream,
            uiNumEmitterActiveKeys);
        assert(pkEmitterActiveKeys);
        NiBoolKey::FillDerivedValsFunction pfnFillDerivedFunc =
            NiBoolKey::GetFillDerivedFunction(eEmitterActiveKeyType);
        assert(pfnFillDerivedFunc);
        pfnFillDerivedFunc(pkEmitterActiveKeys, uiNumEmitterActiveKeys, 
            ucSize);
        ReplaceEmitterActiveKeys(pkEmitterActiveKeys, uiNumEmitterActiveKeys,
            eEmitterActiveKeyType);
    }
}
//---------------------------------------------------------------------------
void NiPSysEmitterCtlrData::LinkObject(NiStream& kStream)
{
    NiObject::LinkObject(kStream);
}
//---------------------------------------------------------------------------
bool NiPSysEmitterCtlrData::RegisterStreamables(NiStream& kStream)
{
    return NiObject::RegisterStreamables(kStream);
}
//---------------------------------------------------------------------------
void NiPSysEmitterCtlrData::SaveBinary(NiStream& kStream)
{
    NiObject::SaveBinary(kStream);

    NiStreamSaveBinary(kStream, m_uiNumBirthRateKeys);
    if (m_uiNumBirthRateKeys > 0)
    {
        NiStreamSaveEnum(kStream, m_eBirthRateKeyType);
        NiFloatKey::SaveFunction pfnSaveFunc = NiFloatKey::GetSaveFunction(
            m_eBirthRateKeyType);
        assert(pfnSaveFunc);
        pfnSaveFunc(kStream, m_pkBirthRateKeys, m_uiNumBirthRateKeys);
    }

    NiStreamSaveBinary(kStream, m_uiNumEmitterActiveKeys);
    for (unsigned int ui = 0; ui < m_uiNumEmitterActiveKeys; ui++)
    if (m_uiNumEmitterActiveKeys > 0)
    {
        NiStreamSaveEnum(kStream, m_eEmitterActiveKeyType);
        NiBoolKey::SaveFunction pfnSaveFunc = NiBoolKey::GetSaveFunction(
            m_eEmitterActiveKeyType);
        assert(pfnSaveFunc);
        pfnSaveFunc(kStream, m_pkEmitterActiveKeys, m_uiNumEmitterActiveKeys);
    }
}
//---------------------------------------------------------------------------
bool NiPSysEmitterCtlrData::IsEqual(NiObject* pkObject)
{
    if (!NiObject::IsEqual(pkObject))
    {
        return false;
    }

    NiPSysEmitterCtlrData* pkDest = (NiPSysEmitterCtlrData*) pkObject;

    if (pkDest->m_uiNumBirthRateKeys != m_uiNumBirthRateKeys ||
        pkDest->m_eBirthRateKeyType != m_eBirthRateKeyType ||
        pkDest->m_uiNumEmitterActiveKeys != m_uiNumEmitterActiveKeys ||
        pkDest->m_ucBirthRateSize != m_ucBirthRateSize)
    {
        return false;
    }

    NiFloatKey::EqualFunction pfnEqualFunc = NiFloatKey::GetEqualFunction(
        m_eBirthRateKeyType);
    assert(pfnEqualFunc);
    unsigned int ui;
    for (ui = 0; ui < m_uiNumBirthRateKeys; ui++)
    {
        if (!pfnEqualFunc(*pkDest->m_pkBirthRateKeys->GetKeyAt(ui,
            m_ucBirthRateSize),
            *m_pkBirthRateKeys->GetKeyAt(ui, m_ucBirthRateSize)))
        {
            return false;
        }
    }

    for (ui = 0; ui < m_uiNumEmitterActiveKeys; ui++)
    {
        if (!pfnEqualFunc(*pkDest->m_pkEmitterActiveKeys->GetKeyAt(ui,
            m_ucEmitterActiveSize),
            *m_pkEmitterActiveKeys->GetKeyAt(ui, m_ucEmitterActiveSize)))
        {
            return false;
        }
    }

    return true;
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// Viewer strings
//---------------------------------------------------------------------------
void NiPSysEmitterCtlrData::GetViewerStrings(NiTArray<char*>* pkStrings)
{
    NiObject::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiPSysEmitterCtlrData::m_RTTI
        .GetName()));

    pkStrings->Add(NiGetViewerString("Num Birth Rate Keys",
        m_uiNumBirthRateKeys));
    const char* pcBirthRateKeyType;
    switch (m_eBirthRateKeyType)
    {
        case NiFloatKey::LINKEY:
            pcBirthRateKeyType = "LINKEY";
            break;
        case NiFloatKey::BEZKEY:
            pcBirthRateKeyType = "BEZKEY";
            break;
        case NiFloatKey::TCBKEY:
            pcBirthRateKeyType = "TCBKEY";
            break;
        default:
            pcBirthRateKeyType = "Unknown";
            break;
    }
    pkStrings->Add(NiGetViewerString("Birth Rate Key Type",
        pcBirthRateKeyType));

    pkStrings->Add(NiGetViewerString("Num Emitter Active Keys",
        m_uiNumEmitterActiveKeys));
}
//---------------------------------------------------------------------------
