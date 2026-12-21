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
#include "NiAnimationPCH.h"

#include "NiUVController.h"

NiImplementRTTI(NiUVController,NiTimeController);

//---------------------------------------------------------------------------
NiUVController::NiUVController(NiUVData* pData)
    :
    m_spUVData(pData)
{
    m_usTextureSet = 0;
    m_uiLastUOffsetIdx = 0;
    m_uiLastVOffsetIdx = 0;
    m_uiLastUTilingIdx = 0;
    m_uiLastVTilingIdx = 0;

    m_bNeedPreDisplay = false;
}
//---------------------------------------------------------------------------
NiUVController::~NiUVController()
{
    m_spUVData = 0;
}
//---------------------------------------------------------------------------
void NiUVController::ReplaceUOffsetData(NiFloatKey* pkKeys,
    unsigned int uiNumKeys, NiAnimationKey::KeyType eType, bool bUpdate)
{
    if (!m_spUVData)
        m_spUVData = new NiUVData;
    
    m_spUVData->ReplaceUOffsetAnim(pkKeys,uiNumKeys,eType);
    m_uiLastUOffsetIdx = 0;
    if (bUpdate)
        ResetKeyTimeExtrema();
}
//---------------------------------------------------------------------------
void NiUVController::ReplaceVOffsetData(NiFloatKey* pkKeys,
    unsigned int uiNumKeys, NiAnimationKey::KeyType eType, bool bUpdate)
{
    if (!m_spUVData)
        m_spUVData = new NiUVData;
    
    m_spUVData->ReplaceVOffsetAnim(pkKeys,uiNumKeys,eType);
    m_uiLastVOffsetIdx = 0;
    if (bUpdate)
        ResetKeyTimeExtrema();
}
//---------------------------------------------------------------------------
void NiUVController::ReplaceUTilingData(NiFloatKey* pkKeys,
    unsigned int uiNumKeys, NiAnimationKey::KeyType eType, bool bUpdate)
{
    if (!m_spUVData)
        m_spUVData = new NiUVData;

    m_spUVData->ReplaceUTilingAnim(pkKeys,uiNumKeys,eType);
    m_uiLastUTilingIdx = 0;
    if (bUpdate)
        ResetKeyTimeExtrema();
}
//---------------------------------------------------------------------------
void NiUVController::ReplaceVTilingData(NiFloatKey* pkKeys,
    unsigned int uiNumKeys, NiAnimationKey::KeyType eType, bool bUpdate)
{
    if (!m_spUVData)
        m_spUVData = new NiUVData;

    m_spUVData->ReplaceVTilingAnim(pkKeys,uiNumKeys,eType);
    m_uiLastVTilingIdx = 0;
    if (bUpdate)
        ResetKeyTimeExtrema();
}
//---------------------------------------------------------------------------
void NiUVController::ResetKeyTimeExtrema()
{
    m_fLoKeyTime = FLT_MAX;
    m_fHiKeyTime = -FLT_MAX;

    // Set low and high times from U Offset keys if they are extrema.
    unsigned int uiNumKeys, uiNumKeysM1;
    NiFloatKey::KeyType eType;
    unsigned char ucSize;
    NiFloatKey* pkKeys = GetUOffsetData(uiNumKeys,eType,ucSize);
    if (pkKeys)
    {
        if (pkKeys->GetKeyAt(0,ucSize)->GetTime() < m_fLoKeyTime)
            m_fLoKeyTime = pkKeys->GetKeyAt(0,ucSize)->GetTime();

        uiNumKeysM1 = uiNumKeys - 1;
        if (pkKeys->GetKeyAt(uiNumKeysM1,ucSize)->GetTime() > m_fHiKeyTime)
            m_fHiKeyTime = pkKeys->GetKeyAt(uiNumKeysM1,ucSize)->GetTime();
    }

    // Set low and high times from V Offset keys if they are extrema.
    pkKeys = GetVOffsetData(uiNumKeys,eType,ucSize);
    if (pkKeys)
    {
        if (pkKeys->GetKeyAt(0,ucSize)->GetTime() < m_fLoKeyTime)
            m_fLoKeyTime = pkKeys->GetKeyAt(0,ucSize)->GetTime();

        uiNumKeysM1 = uiNumKeys - 1;
        if (pkKeys->GetKeyAt(uiNumKeysM1,ucSize)->GetTime() > m_fHiKeyTime)
            m_fHiKeyTime = pkKeys->GetKeyAt(uiNumKeysM1,ucSize)->GetTime();
    }

    // Set low and high times from U Tiling keys if they are extrema.
    pkKeys = GetUTilingData(uiNumKeys,eType,ucSize);
    if (pkKeys)
    {
        if (pkKeys->GetKeyAt(0,ucSize)->GetTime() < m_fLoKeyTime)
            m_fLoKeyTime = pkKeys->GetKeyAt(0,ucSize)->GetTime();

        uiNumKeysM1 = uiNumKeys - 1;
        if (pkKeys->GetKeyAt(uiNumKeysM1,ucSize)->GetTime() > m_fHiKeyTime)
            m_fHiKeyTime = pkKeys->GetKeyAt(uiNumKeysM1,ucSize)->GetTime();
    }

    // Set low and high times from V Tiling keys if they are extrema.
    pkKeys = GetVTilingData(uiNumKeys,eType,ucSize);
    if (pkKeys)
    {
        if (pkKeys->GetKeyAt(0,ucSize)->GetTime() < m_fLoKeyTime)
            m_fLoKeyTime = pkKeys->GetKeyAt(0,ucSize)->GetTime();

        uiNumKeysM1 = uiNumKeys - 1;
        if (pkKeys->GetKeyAt(uiNumKeysM1,ucSize)->GetTime() > m_fHiKeyTime)
            m_fHiKeyTime = pkKeys->GetKeyAt(uiNumKeysM1,ucSize)->GetTime();
    }
}
//---------------------------------------------------------------------------
void NiUVController::Update(float fTime) 
{
    if(!DontDoUpdate(fTime))
        m_bNeedPreDisplay = true;
}
//---------------------------------------------------------------------------
void NiUVController::OnPreDisplay()
{
    if (!m_bNeedPreDisplay)
        return;

    NiGeometryData* pkTargetData = ((NiGeometry*)m_pTarget)->GetModelData();
    if (m_usTextureSet >= pkTargetData->GetTextureSets())
        return;

    // Get the U Offset
    float fUOffset = 0.0f;
    unsigned int uiNumKeys;
    NiFloatKey::KeyType eType;
    unsigned char ucSize;
    NiFloatKey* pkKeys = GetUOffsetData(uiNumKeys,eType,ucSize);
    if (pkKeys)
    {
        fUOffset = NiFloatKey::GenInterp(m_fScaledTime, pkKeys, eType,
            uiNumKeys, m_uiLastUOffsetIdx, ucSize);
    }

    // Get the V Offset
    float fVOffset = 0.0f;
    pkKeys = GetVOffsetData(uiNumKeys,eType,ucSize);
    if (pkKeys)
    {
        fVOffset = NiFloatKey::GenInterp(m_fScaledTime, pkKeys, eType,
            uiNumKeys, m_uiLastVOffsetIdx, ucSize);
    }

    // Get the U Tiling
    float fUTiling = 1.0f;
    pkKeys = GetUTilingData(uiNumKeys,eType,ucSize);
    if (pkKeys)
    {
        fUTiling = NiFloatKey::GenInterp(m_fScaledTime, pkKeys, eType,
            uiNumKeys, m_uiLastUTilingIdx, ucSize);

        // Tiling of 0.0f is bad
        assert (fUTiling != 0.0f);
    }

    // Get the V Tiling
    float fVTiling = 1.0f;
    pkKeys = GetVTilingData(uiNumKeys,eType,ucSize);
    if (pkKeys)
    {
        fVTiling = NiFloatKey::GenInterp(m_fScaledTime, pkKeys, eType,
            uiNumKeys, m_uiLastVTilingIdx, ucSize);

        // Tiling of 0.0f is bad
        assert (fVTiling != 0.0f);
    }

    // Calculate offset and tiling difference
    // Original UVs are not stored, so must calculate difference from last
    //   UV calculation
    float fUTilingDiff = fUTiling / m_spUVData->GetLastUTiling();
    float fUOffsetDiff = fUOffset - m_spUVData->GetLastUOffset() *
        fUTilingDiff;
    float fVTilingDiff = fVTiling / m_spUVData->GetLastVTiling();
    float fVOffsetDiff = fVOffset - m_spUVData->GetLastVOffset() *
        fVTilingDiff;

    // Apply to texture set
    NiPoint2* pkTextureSet = pkTargetData->GetTextureSet(m_usTextureSet);
    unsigned short usNumPoints = pkTargetData->GetVertexCount();

    NiPoint2 kDiff;

    // To match MAX behavior, tiling is centered about 0.5,
    // u offset subtracted, v added.

    kDiff.x = (1.0f - fUTilingDiff) * 0.5f - fUOffsetDiff;
    kDiff.y = (1.0f - fVTilingDiff) * 0.5f + fVOffsetDiff;

    for (unsigned short i = 0; i < usNumPoints; i++)
    {
        pkTextureSet[i].x = kDiff.x + fUTilingDiff * pkTextureSet[i].x;
        pkTextureSet[i].y = kDiff.y + fVTilingDiff * pkTextureSet[i].y;
    }

    m_spUVData->SetLastUVOffsetTiling(fUOffset, fVOffset, fUTiling,
        fVTiling);

    pkTargetData->MarkAsChanged(NiGeometryData::TEXTURE_MASK);

    m_bNeedPreDisplay = false;
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// cloning
//---------------------------------------------------------------------------
NiObject* NiUVController::CreateClone(
    NiCloningProcess& kCloning)
{
    NiUVController* pkCtrl = new NiUVController;
    CopyMembers(pkCtrl, kCloning);
    return pkCtrl;
}
//---------------------------------------------------------------------------
void NiUVController::CopyMembers(NiUVController* pkDest,
    NiCloningProcess& kCloning)
{
    NiTimeController::CopyMembers(pkDest, kCloning);

    pkDest->m_uiLastUOffsetIdx = m_uiLastUOffsetIdx;
    pkDest->m_uiLastVOffsetIdx = m_uiLastVOffsetIdx;
    pkDest->m_uiLastUTilingIdx = m_uiLastUTilingIdx;
    pkDest->m_uiLastVTilingIdx = m_uiLastVTilingIdx;
    pkDest->m_usTextureSet = m_usTextureSet;

    // NOTE.  By calling CreateClone() rather than passing m_spUVData
    // directly, this allows any change in what "clone" means to be
    // encapsulated by the CreateClone() call and does not require changing
    // the code here.
    if (m_spUVData)
    {
        pkDest->SetUVData(m_spUVData);
    }
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// streaming
//---------------------------------------------------------------------------
NiObject* NiUVController::CreateObject()
{
    return new NiUVController;
}
//---------------------------------------------------------------------------
void NiUVController::LoadBinary(NiStream& kStream)
{
    NiTimeController::LoadBinary(kStream);

    NiStreamLoadBinary(kStream, m_usTextureSet);
    kStream.ReadLinkID();   // m_spUVData
}
//---------------------------------------------------------------------------
void NiUVController::LinkObject(NiStream& kStream)
{
    NiTimeController::LinkObject(kStream);

    // link the shared data
    m_spUVData = (NiUVData*) kStream.GetObjectFromLinkID();
}
//---------------------------------------------------------------------------
bool NiUVController::RegisterStreamables(NiStream& kStream)
{
    if (!NiTimeController::RegisterStreamables(kStream))
        return false;

    if (m_spUVData)
        m_spUVData->RegisterStreamables(kStream);
    return true;
}
//---------------------------------------------------------------------------
void NiUVController::SaveBinary(NiStream& kStream)
{
    NiTimeController::SaveBinary(kStream);

    NiStreamSaveBinary(kStream, m_usTextureSet);
    kStream.SaveLinkID(m_spUVData);
}
//---------------------------------------------------------------------------
bool NiUVController::IsEqual(NiObject* pkObject)
{
    if (!NiTimeController::IsEqual(pkObject))
        return false;

    NiUVController* pkCtrl =(NiUVController*) pkObject;

    if (m_usTextureSet != pkCtrl->m_usTextureSet)
        return false;

    if ((m_spUVData == NULL) != (pkCtrl->m_spUVData == NULL))
        return false;

    if (m_spUVData != NULL && 
        !m_spUVData->IsEqual(pkCtrl->m_spUVData))
    {
        return false;
    }

    return true;
}
//---------------------------------------------------------------------------
void NiUVController::GetViewerStrings(NiTArray<char*>* pStrings)
{
    NiTimeController::GetViewerStrings(pStrings);

    pStrings->Add(NiGetViewerString(NiUVController::m_RTTI.GetName()));
}
//---------------------------------------------------------------------------
