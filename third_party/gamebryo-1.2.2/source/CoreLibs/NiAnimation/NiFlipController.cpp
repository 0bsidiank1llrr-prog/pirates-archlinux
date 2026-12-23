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

#include "NiFlipController.h"
#include "NiFloatInterpolator.h"
#include "NiBlendFloatInterpolator.h"
#include "NiStepFloatKey.h"

NiImplementRTTI(NiFlipController, NiFloatInterpController);
#define SHADER_MAP_OFFSET 1024
//---------------------------------------------------------------------------
NiFlipController::NiFlipController()
    :
    m_kTextures(1,1),
    m_uiIndex(0),
    m_uiAffectedMap(0),
    m_pcCtlrID(NULL)
{ 
}
//---------------------------------------------------------------------------
NiFlipController::~NiFlipController()
{ 
    ResetCtlrID();
}
//---------------------------------------------------------------------------
NiBlendInterpolator* NiFlipController::CreateBlendInterpolator(
    unsigned short usIndex, bool bManagerControlled, bool bAccumulateAnimations,
    float fWeightThreshold, unsigned char ucArraySize) const
{
     assert(usIndex == 0);
     NiBlendInterpolator* pkInterp = new NiBlendFloatInterpolator(
        bManagerControlled, fWeightThreshold, ucArraySize);
     pkInterp->SetOnlyUseHighestWeight(true);
     return pkInterp;
}
//---------------------------------------------------------------------------
bool NiFlipController::SetAffectedMap(NiTexturingProperty::Map* pkMap)
{
    NiTexturingProperty* pkTexProp = (NiTexturingProperty*)m_pTarget;
    if (pkTexProp && pkMap)
    {
        const NiTArray<NiTexturingProperty::Map*>& kMaps = 
            pkTexProp->GetMaps();
        unsigned int uiSize = kMaps.GetSize();
        for (unsigned int i = 0; i < uiSize; i++)
        {
            if (kMaps.GetAt(i) == pkMap)
            {
                m_uiAffectedMap = i;
                ResetCtlrID();
                return true;
            }
        }
        for (unsigned int ui =0; ui < pkTexProp->GetShaderArrayCount(); ui++)
        {
            if (pkTexProp->GetShaderMap(ui) == pkMap)
            {
                m_uiAffectedMap = SHADER_MAP_OFFSET + ui;
                ResetCtlrID();
                return true;
            }
        }
    }
    return false;
}
//---------------------------------------------------------------------------
NiTexturingProperty::Map* NiFlipController::GetAffectedMap() const
{
    NiTexturingProperty* pkTexProp = (NiTexturingProperty*)m_pTarget;
    if (pkTexProp)
    {
        const NiTArray<NiTexturingProperty::Map*>& kMaps = pkTexProp->GetMaps();
        if (m_uiAffectedMap < kMaps.GetSize())
        {
            return kMaps.GetAt(m_uiAffectedMap);
        }
        else
        {
            return pkTexProp->GetShaderMap(m_uiAffectedMap - SHADER_MAP_OFFSET);
             
        }
    }
    return NULL;
}
//---------------------------------------------------------------------------
void NiFlipController::AttachTexture(NiTexture* pkTexture, 
    unsigned int uiIndex)
{
    if ( m_kTextures.GetSize() <= uiIndex )
        m_kTextures.SetSize(uiIndex+1);
        
    m_kTextures.SetAtGrow(uiIndex, pkTexture);
}
//---------------------------------------------------------------------------
NiTexturePtr NiFlipController::DetachTexture(unsigned int uiIndex)
{
    NiTexturePtr spTexture = m_kTextures.RemoveAt(uiIndex);
    return spTexture;
}
//---------------------------------------------------------------------------
NiTexture* NiFlipController::GetTextureAt(unsigned int uiIndex)
{
    if (uiIndex < m_kTextures.GetSize())
        return m_kTextures.GetAt(uiIndex);
    else
        return NULL;
}
//---------------------------------------------------------------------------
void NiFlipController::GetTargetFloatValue(float& fValue)
{
    fValue = (float) m_uiIndex;
}
//---------------------------------------------------------------------------
void NiFlipController::Update(float fTime)
{
    if (GetManagerControlled())
    {
        m_fScaledTime = INVALID_TIME;
    }
    else if (DontDoUpdate(fTime) &&
        (!m_spInterpolator || !m_spInterpolator->AlwaysUpdate()))
    {
        return;
    }

    if (m_spInterpolator)
    {
        float fValue;
        if (m_spInterpolator->Update(m_fScaledTime, m_pTarget, fValue))
        {
            unsigned int uiMaxIndex = m_kTextures.GetSize();
            assert( uiMaxIndex != 0 );
            // Add 0.01 f to the value to make sure we round down correctly in
            // the int conversion
            m_uiIndex = (int) (fValue + 0.01f);
            if (m_uiIndex >= uiMaxIndex)
                m_uiIndex = uiMaxIndex - 1;

            NiTexturingProperty* pkTexProp = (NiTexturingProperty*)m_pTarget;
            if (pkTexProp)
            {
                const NiTArray<NiTexturingProperty::Map*>& kMaps = pkTexProp->GetMaps();
                if (m_uiAffectedMap < kMaps.GetSize() &&
                    kMaps.GetAt(m_uiAffectedMap) != NULL)
                {
                    kMaps.GetAt(m_uiAffectedMap)->SetTexture(GetTexture());
                }
                else
                {
                    unsigned int uiAffectedMap = m_uiAffectedMap - SHADER_MAP_OFFSET;
                    if (uiAffectedMap < pkTexProp->GetShaderArrayCount() &&
                        pkTexProp->GetShaderMap(uiAffectedMap) != NULL)
                    {
                        pkTexProp->GetShaderMap(uiAffectedMap)->SetTexture(GetTexture());
                    }
                    else
                    {
                        assert(kMaps.GetAt(m_uiAffectedMap) != NULL);
                        assert(m_uiAffectedMap < kMaps.GetSize());
                    }
                }
            }
        }
    }
}
//---------------------------------------------------------------------------
const char* NiFlipController::GetCtlrID()
{
    if (m_pcCtlrID)
        return m_pcCtlrID;

    m_pcCtlrID = new char[15];
    sprintf(m_pcCtlrID, "%d", m_uiAffectedMap);
    return m_pcCtlrID;
}
//---------------------------------------------------------------------------
void NiFlipController::ResetCtlrID()
{
    delete [] m_pcCtlrID;
    m_pcCtlrID = NULL;
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// cloning
//---------------------------------------------------------------------------
NiObject* NiFlipController::CreateClone(NiCloningProcess& kCloning)
{
    NiFlipController* pCtrl = new NiFlipController;
    CopyMembers(pCtrl, kCloning);
    return pCtrl;
}
//---------------------------------------------------------------------------
void NiFlipController::CopyMembers(NiFlipController* pkDest,
    NiCloningProcess& kCloning)
{
    NiFloatInterpController::CopyMembers(pkDest, kCloning);

    pkDest->m_uiAffectedMap = m_uiAffectedMap;
    

    for (unsigned int uiI = 0; uiI < GetTextureArraySize(); uiI++)
    {
        NiTexture* pkTexture = GetTextureAt(uiI);
        pkDest->AttachTexture(pkTexture,uiI);
    }
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// streaming
//---------------------------------------------------------------------------
NiObject* NiFlipController::CreateObject()
{
    return new NiFlipController;
}
//---------------------------------------------------------------------------
void NiFlipController::LoadBinary(NiStream& kStream)
{
    NiFloatInterpController::LoadBinary(kStream);

    NiStreamLoadBinary(kStream,m_uiAffectedMap);
    if (kStream.GetFileVersion() < NiStream::GetVersion(10, 1, 0, 104))
    {
        float fStartTime;
        float fSecsPerFrame;
        NiStreamLoadBinary(kStream, fStartTime);
        NiStreamLoadBinary(kStream, fSecsPerFrame);
        unsigned int uiNumTextures = 
            kStream.ReadMultipleLinkIDs();  // m_kTextures

        NiFloatData* pkFloatData = new NiFloatData();
        if (uiNumTextures > 0)
        {
            NiStepFloatKey* pkFloatKeys = new NiStepFloatKey[uiNumTextures + 1];
            float fAccumTime = fStartTime;
            for (unsigned int ui = 0; ui < uiNumTextures; ui++)
            {
                pkFloatKeys[ui].SetTime(fAccumTime);
                pkFloatKeys[ui].SetValue((float) ui);
                fAccumTime += fSecsPerFrame;
            }

            // We have to add in one last key that forms our end point,
            // it must be a duplicate of the last texture index to ensure
            // clamping or looping works correctly
            pkFloatKeys[uiNumTextures].SetTime(fAccumTime);
            pkFloatKeys[uiNumTextures].SetValue((float) (uiNumTextures - 1));
            pkFloatData->ReplaceAnim(pkFloatKeys, uiNumTextures + 1, 
                NiFloatKey::STEPKEY);
            m_fLoKeyTime = fStartTime;
            m_fHiKeyTime = fAccumTime;
        }
        m_spInterpolator = new NiFloatInterpolator(pkFloatData);
        m_spInterpolator->Collapse();
        return;
    }

    kStream.ReadMultipleLinkIDs();  // m_kTextures
}
//---------------------------------------------------------------------------
void NiFlipController::LinkObject(NiStream& kStream)
{
    NiFloatInterpController::LinkObject(kStream);

    if (m_pTarget)
    {
        unsigned int uiSize = kStream.GetNumberOfLinkIDs();
        m_kTextures.SetSize(uiSize);
        for (unsigned int uiI = 0; uiI < uiSize; uiI++)
        {
            m_kTextures.SetAt(uiI,(NiTexture*)kStream.GetObjectFromLinkID());
        }
    }
}
//---------------------------------------------------------------------------
bool NiFlipController::RegisterStreamables(NiStream& kStream)
{
    if (!NiFloatInterpController::RegisterStreamables(kStream))
        return false;

    unsigned int uiSize = m_kTextures.GetSize();
    for (unsigned int uiI = 0; uiI < uiSize; uiI++)
    {
        NiTexture* pkTexture = m_kTextures.GetAt(uiI);
        if (pkTexture)
            pkTexture->RegisterStreamables(kStream);
    }

    return true;
}
//---------------------------------------------------------------------------
void NiFlipController::SaveBinary(NiStream& kStream)
{
    NiFloatInterpController::SaveBinary(kStream);

    NiStreamSaveBinary(kStream,m_uiAffectedMap);

    unsigned int uiSize = m_kTextures.GetSize();
    NiStreamSaveBinary(kStream,uiSize);
    for (unsigned int uiI = 0; uiI < uiSize; uiI++)
    {
        NiTexture* pkTexture = m_kTextures.GetAt(uiI);
        kStream.SaveLinkID(pkTexture);
    }
}
//---------------------------------------------------------------------------
bool NiFlipController::IsEqual(NiObject* pkObject)
{
    if (!NiFloatInterpController::IsEqual(pkObject))
        return false;

    NiFlipController* pkFlipController = (NiFlipController*) pkObject;

    if (m_uiAffectedMap != pkFlipController->m_uiAffectedMap)
    {
        return false;
    }

    return true;
}
//---------------------------------------------------------------------------
