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

#include "NiMaterialColorController.h"
#include "NiPosData.h"
#include "NiPoint3Interpolator.h"

NiImplementRTTI(NiMaterialColorController,NiPoint3InterpController);


//---------------------------------------------------------------------------
NiMaterialColorController::NiMaterialColorController()
{
    m_uFlags = 0;
    SetType(AMB);
}
//---------------------------------------------------------------------------
NiMaterialColorController::~NiMaterialColorController()
{
}
//---------------------------------------------------------------------------
bool NiMaterialColorController::InterpTargetIsCorrectType(NiObjectNET* 
    pkTarget) const
{
    return (NiIsKindOf(NiMaterialProperty, pkTarget));
}
//---------------------------------------------------------------------------
void NiMaterialColorController::GetTargetPoint3Value(NiPoint3& kValue)
{
    NiMaterialProperty* pkMaterial = (NiMaterialProperty*) m_pTarget;
    NiColor kColor;

    switch (GetType())
    {
        case AMB:
            kColor = pkMaterial->GetAmbientColor();
            break;
        case DIFF:
            kColor = pkMaterial->GetDiffuseColor();
            break;
        case SPEC:
            kColor = pkMaterial->GetSpecularColor();
            break;
        case SELF_ILLUM:
            kColor = pkMaterial->GetEmittance();
            break;
    }
    kValue.x = kColor.r;
    kValue.y = kColor.g;
    kValue.z = kColor.b;
}
//---------------------------------------------------------------------------
void NiMaterialColorController::Update(float fTime)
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
        NiPoint3 kValue;
        if (m_spInterpolator->Update(m_fScaledTime, m_pTarget, kValue))
        {
            NiMaterialProperty* pkMaterial = (NiMaterialProperty*) m_pTarget;
            NiColor kColor(kValue.x, kValue.y, kValue.z);

            if (kColor.r < 0.0f)
                kColor.r = 0.0f;
            else if (kColor.r > 1.0f)
                kColor.r = 1.0f;

            if (kColor.g < 0.0f)
                kColor.g = 0.0f;
            else if (kColor.g > 1.0f)
                kColor.g = 1.0f;

            if (kColor.b < 0.0f)
                kColor.b = 0.0f;
            else if (kColor.b > 1.0f)
                kColor.b = 1.0f;

            switch (GetType())
            {
                case AMB:
                    pkMaterial->SetAmbientColor(kColor);
                    break;
                case DIFF:
                    pkMaterial->SetDiffuseColor(kColor);
                    break;
                case SPEC:
                    pkMaterial->SetSpecularColor(kColor);
                    break;
                case SELF_ILLUM:
                    pkMaterial->SetEmittance(kColor);
                    break;
            }
        }
    }
}
//---------------------------------------------------------------------------
const char* NiMaterialColorController::GetCtlrID()
{
    switch(GetType())
    {
        case AMB:
            return "AMB";
        case DIFF:
            return "DIFF";
        case SPEC:
            return "SPEC";
        case SELF_ILLUM:
            return "SELF_ILLUM";
        default:
            return NULL;
    }
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// cloning
//---------------------------------------------------------------------------
NiObject* NiMaterialColorController::CreateClone (
    NiCloningProcess& kCloning)
{
    NiMaterialColorController* pkCtrl = new NiMaterialColorController;
    CopyMembers(pkCtrl, kCloning);
    return pkCtrl;
}
//---------------------------------------------------------------------------
void NiMaterialColorController::CopyMembers(NiMaterialColorController* pkDest,
    NiCloningProcess& kCloning)
{
    NiPoint3InterpController::CopyMembers(pkDest, kCloning);

    pkDest->m_uFlags = m_uFlags;
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// streaming
//---------------------------------------------------------------------------
NiObject* NiMaterialColorController::CreateObject()
{
    return new NiMaterialColorController;
}
//---------------------------------------------------------------------------
void NiMaterialColorController::LoadBinary(NiStream& kStream)
{
    NiPoint3InterpController::LoadBinary(kStream);

// --- Begin NIF conversion code
    if (kStream.GetFileVersion() < NiStream::GetVersion(10, 0, 1, 2))
    {
        // Grab flag array
        m_uFlags = kStream.GetLastNiTimeControllerFlags();

        // Shift off bits used by NiPoint3InterpController
        m_uFlags >>= NiTimeController::MAX_POS;

        // Zero out bits unused by NiMaterialColorController
        m_uFlags &= ((1 << MAX_POS) - 1);
    }
    else
    {
        NiStreamLoadBinary(kStream, m_uFlags);
    }

    if (kStream.GetFileVersion() < NiStream::GetVersion(10, 1, 0, 104))
    {
        kStream.ReadLinkID();   // m_spPosData
    }
// --- End NIF conversion code
}
//---------------------------------------------------------------------------
void NiMaterialColorController::LinkObject(NiStream& kStream)
{
    NiPoint3InterpController::LinkObject(kStream);

    if (kStream.GetFileVersion() < NiStream::GetVersion(10, 1, 0, 104))
    {
        NiPosData* pkPosData = (NiPosData*) 
            kStream.GetObjectFromLinkID(); 
        m_spInterpolator = new NiPoint3Interpolator(pkPosData);
        m_spInterpolator->Collapse();
    }
}
//---------------------------------------------------------------------------
bool NiMaterialColorController::RegisterStreamables(NiStream& kStream)
{
    if (!NiPoint3InterpController::RegisterStreamables(kStream))
        return false;
    return true;
}
//---------------------------------------------------------------------------
void NiMaterialColorController::SaveBinary(NiStream& kStream)
{
    NiPoint3InterpController::SaveBinary(kStream);

    NiStreamSaveBinary(kStream, m_uFlags);
}
//---------------------------------------------------------------------------
bool NiMaterialColorController::IsEqual(NiObject* pkObject)
{
    if (!NiPoint3InterpController::IsEqual(pkObject))
        return false;

    NiMaterialColorController* pkCtrl = (NiMaterialColorController*) pkObject;

    if (GetType() != pkCtrl->GetType())
        return false;

    return true;
}
//---------------------------------------------------------------------------
void NiMaterialColorController::GetViewerStrings(NiTArray<char*>* pkStrings)
{
    NiPoint3InterpController::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(
        NiMaterialColorController::m_RTTI.GetName()));
}
//---------------------------------------------------------------------------

