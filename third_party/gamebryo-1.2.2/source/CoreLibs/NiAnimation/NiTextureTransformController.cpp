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

#include "NiTextureTransformController.h"
#include <NiBool.h>
#include "NiFloatData.h"
#include "NiFloatInterpolator.h"

NiImplementRTTI(NiTextureTransformController, NiFloatInterpController);

//---------------------------------------------------------------------------
NiTextureTransformController::NiTextureTransformController(
    NiTexturingProperty* pkTarget, NiTexturingProperty::Map* pkMap, 
    TransformMember eMember): 
    m_eMember(eMember), m_pcCtlrID(NULL)
{
    m_uiLastIdx = 0;
    m_bShaderMap = false;
    m_uiMapIndex = 0;

    SetTarget(pkTarget);

    // Set the Shader Map and Map Index
    SetMap(pkMap);
}
//---------------------------------------------------------------------------
NiTextureTransformController::~NiTextureTransformController()
{
    ResetCtlrID();
}
//---------------------------------------------------------------------------
bool NiTextureTransformController::SetMap(
        NiTexturingProperty::Map* pkMap, NiTexturingProperty* pkTarget)
{
    m_pkMap = pkMap;

    // Check for clearing the Map
    if (pkMap == NULL)
    {   
        ResetCtlrID();
        return true;
    }


    // We must have a target to propey set the map
    if ((pkTarget == NULL) && (m_pTarget == NULL))
    {
        return false;
    }

    // Use the target passed in if we don't already have one.
    if (m_pTarget == NULL)
    {
        SetTarget(pkTarget);
    }


    unsigned int uiIndex;
    NiTexturingProperty* pkTexture = (NiTexturingProperty*)m_pTarget;
    const NiTArray<NiTexturingProperty::Map*>& kMaps = pkTexture->GetMaps();

    // Look for a regular map
    for( uiIndex = 0; uiIndex < kMaps.GetSize(); uiIndex++)
    {
        if (kMaps.GetAt(uiIndex) == pkMap)
        {
            m_bShaderMap = false;
            m_uiMapIndex = uiIndex;
            ResetCtlrID();
            return true;
        }
    }

    // Look for a Shader map
    for( uiIndex = 0; uiIndex < pkTexture->GetShaderArrayCount(); uiIndex++)
    {
        if (pkTexture->GetShaderMap(uiIndex) == pkMap)
        {
            m_bShaderMap = true;
            m_uiMapIndex = uiIndex;
            ResetCtlrID();
            return true;
        }
    }

    return false;
}
//---------------------------------------------------------------------------
void NiTextureTransformController::Update(float fTime)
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
            if (!SetInternalMap())
            {
                assert(false);  // you should never get here
                return;
            }

            // Get the Transform for this map
            NiTextureTransform* pkTransform = m_pkMap->GetTextureTransform();

            // Automatically create an Identity matrix if one isn't already there
            if (pkTransform == NULL)
            {
                pkTransform = new NiTextureTransform(NiPoint2(0.0f, 0.0f), 0.0f,
                    NiPoint2(1.0f, 1.0f), NiPoint2(0.5f, 0.5f), 
                    NiTextureTransform::MAYA_TRANSFORM);
                m_pkMap->SetTextureTransform(pkTransform);
            }

            NiPoint2 kPoint;

            switch(m_eMember)
            {
            case TT_TRANSLATE_U:
                kPoint = pkTransform->GetTranslate();
                kPoint.x = fValue;
                pkTransform->SetTranslate(kPoint);
                break;
            case TT_TRANSLATE_V:
                kPoint = pkTransform->GetTranslate();
                kPoint.y = fValue;
                pkTransform->SetTranslate(kPoint);
                break;
            case TT_ROTATE:
                pkTransform->SetRotate(fValue);
                break;
            case TT_SCALE_U:
                kPoint = pkTransform->GetScale();
                kPoint.x = fValue;
                pkTransform->SetScale(kPoint);
                break;
            case TT_SCALE_V:
                kPoint = pkTransform->GetScale();
                kPoint.y = fValue;
                pkTransform->SetScale(kPoint);
                break;
            }
        }
    }
}
//---------------------------------------------------------------------------
void NiTextureTransformController::GetTargetFloatValue(float& fValue)
{
    if (!SetInternalMap())
    {
        assert(false);  // you should never get here
        return;
    }

    // Get the Transform for this map
    NiTextureTransform* pkTransform = m_pkMap->GetTextureTransform();

    // Automatically create an Identity matrix if one isn't already there
    if (pkTransform == NULL)
    {
        assert(pkTransform != NULL);
        fValue = 0.0f;
        return;
    }

    NiPoint2 kPoint;

    switch(m_eMember)
    {
    case TT_TRANSLATE_U:
        kPoint = pkTransform->GetTranslate();
        fValue = kPoint.x;
        break;
    case TT_TRANSLATE_V:
        kPoint = pkTransform->GetTranslate();
        fValue = kPoint.y;
        break;
    case TT_ROTATE:
        fValue = pkTransform->GetRotate();
        break;
    case TT_SCALE_U:
        kPoint = pkTransform->GetScale();
        fValue = kPoint.x;
        break;
    case TT_SCALE_V:
        kPoint = pkTransform->GetScale();
        fValue = kPoint.y;
        break;
    }
}
//---------------------------------------------------------------------------
const char* NiTextureTransformController::GetCtlrID()
{
    if (m_pcCtlrID)
        return m_pcCtlrID;

    m_pcCtlrID = new char[50];
    switch(m_eMember)
    {
    case TT_TRANSLATE_U:
        sprintf(m_pcCtlrID, "%d-%d-TT_TRANSLATE_U", (int)m_bShaderMap,
            m_uiMapIndex);
        break;
    case TT_TRANSLATE_V:
        sprintf(m_pcCtlrID, "%d-%d-TT_TRANSLATE_V", (int)m_bShaderMap,
            m_uiMapIndex);
        break;
    case TT_ROTATE:
        sprintf(m_pcCtlrID, "%d-%d-TT_ROTATE", (int)m_bShaderMap,
            m_uiMapIndex);
        break;
    case TT_SCALE_U:
        sprintf(m_pcCtlrID, "%d-%d-TT_SCALE_U", (int)m_bShaderMap,
            m_uiMapIndex);
        break;
    case TT_SCALE_V:
        sprintf(m_pcCtlrID, "%d-%d-TT_SCALE_V", (int)m_bShaderMap,
            m_uiMapIndex);
        break;
    }    
    return m_pcCtlrID;
}
//---------------------------------------------------------------------------
void NiTextureTransformController::ResetCtlrID()
{
    delete [] m_pcCtlrID;
    m_pcCtlrID = NULL;
}
//---------------------------------------------------------------------------
void NiTextureTransformController::SetTarget(NiObjectNET* pkTarget)
{
    if (m_pTarget != pkTarget)
    {
        // Clear out cached map pointer
        m_pkMap = NULL;
    }

    NiTimeController::SetTarget(pkTarget);
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// cloning
//---------------------------------------------------------------------------
NiObject* NiTextureTransformController::CreateClone (
    NiCloningProcess& kCloning)
{
    NiTextureTransformController* pkCtrl = new NiTextureTransformController;
    CopyMembers(pkCtrl, kCloning);
    return pkCtrl;
}
//---------------------------------------------------------------------------
void NiTextureTransformController::CopyMembers(
    NiTextureTransformController* pkDest,
    NiCloningProcess& kCloning)
{
    NiFloatInterpController::CopyMembers(pkDest, kCloning);

    pkDest->m_uiLastIdx = m_uiLastIdx;
    pkDest->m_bShaderMap = m_bShaderMap;
    pkDest->m_uiMapIndex = m_uiMapIndex;
    pkDest->m_eMember = m_eMember;

    // pkDest->m_pkMap is purposely not set here because it will be set
    // during the Update call in SetInternalMap. It is initialized to NULL in
    // the constructor.
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// streaming
//---------------------------------------------------------------------------
NiObject* NiTextureTransformController::CreateObject()
{
    return new NiTextureTransformController;
}
//---------------------------------------------------------------------------
void NiTextureTransformController::LoadBinary(NiStream& kStream)
{
    NiFloatInterpController::LoadBinary(kStream);

    NiBool kTemp;
    NiStreamLoadBinary(kStream, kTemp);
    m_bShaderMap = (kTemp != 0);

    NiStreamLoadBinary(kStream, m_uiMapIndex);
    NiStreamLoadEnum(kStream, m_eMember);

    // This code will replace the streaming code for the float data.
    if (kStream.GetFileVersion() < NiStream::GetVersion(10, 1, 0, 104))
    {
        kStream.ReadLinkID();   // m_spFloatData
    }
}
//---------------------------------------------------------------------------
void NiTextureTransformController::LinkObject(NiStream& kStream)
{
    NiFloatInterpController::LinkObject(kStream);

    // This code will replace the streaming code for the float data.
    if (kStream.GetFileVersion() < NiStream::GetVersion(10, 1, 0, 104))
    {
        NiFloatData* pkFloatData = (NiFloatData*) 
            kStream.GetObjectFromLinkID(); 
        m_spInterpolator = new NiFloatInterpolator(pkFloatData);
        m_spInterpolator->Collapse();
    }
}
//---------------------------------------------------------------------------
bool NiTextureTransformController::RegisterStreamables(NiStream& kStream)
{
    if (!NiFloatInterpController::RegisterStreamables(kStream))
        return false;

    return true;
}
//---------------------------------------------------------------------------
void NiTextureTransformController::SaveBinary(NiStream& kStream)
{
    NiFloatInterpController::SaveBinary(kStream);

    NiBool kTemp = m_bShaderMap;

    NiStreamSaveBinary(kStream, kTemp);
    NiStreamSaveBinary(kStream, m_uiMapIndex);
    NiStreamSaveEnum(kStream, m_eMember);

}
//---------------------------------------------------------------------------
bool NiTextureTransformController::IsEqual(NiObject* pkObject)
{
    if (!NiFloatInterpController::IsEqual(pkObject))
        return false;

    NiTextureTransformController* pkCtrl = 
        (NiTextureTransformController*)pkObject;

    if (pkCtrl->m_uiLastIdx != m_uiLastIdx ||
        pkCtrl->m_bShaderMap != m_bShaderMap ||
        pkCtrl->m_uiMapIndex != m_uiMapIndex ||
        pkCtrl->m_eMember != m_eMember)
    {
        return false;
    }

    return true;
}
//---------------------------------------------------------------------------
void NiTextureTransformController::GetViewerStrings(NiTArray<char*>* pkStrings)
{
    NiFloatInterpController::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(
        NiTextureTransformController::m_RTTI.GetName()));
}
//---------------------------------------------------------------------------

