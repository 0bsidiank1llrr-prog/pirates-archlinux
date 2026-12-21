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

#include "NiSingleInterpController.h"

NiImplementRTTI(NiSingleInterpController, NiInterpController);

//---------------------------------------------------------------------------
NiSingleInterpController::NiSingleInterpController()
{
}
//---------------------------------------------------------------------------
unsigned short NiSingleInterpController::GetInterpolatorCount() const
{
    return 1;
}
//---------------------------------------------------------------------------
NiInterpolator* NiSingleInterpController::GetInterpolator(
    unsigned short usIndex) const
{
    assert(usIndex == 0);
    return m_spInterpolator;
}
//---------------------------------------------------------------------------
void NiSingleInterpController::SetInterpolator(NiInterpolator* pkInterpolator,
    unsigned short usIndex)
{
    assert(usIndex == 0);
    assert(!pkInterpolator || InterpolatorIsCorrectType(pkInterpolator,
        usIndex));
    m_spInterpolator = pkInterpolator;
}
//---------------------------------------------------------------------------
const char* NiSingleInterpController::GetInterpolatorID(unsigned short 
    usIndex) 
{
    return NULL;
}
//---------------------------------------------------------------------------
unsigned short NiSingleInterpController::GetInterpolatorIndex(const char* pcID) 
    const
{
    return 0;
}
//---------------------------------------------------------------------------
bool NiSingleInterpController::TargetIsRequiredType() const
{
    return InterpTargetIsCorrectType(m_pTarget);
}
//---------------------------------------------------------------------------
void NiSingleInterpController::GuaranteeTimeRange(float fStartTime, 
    float fEndTime)
{
    if (m_spInterpolator)
    {
        m_spInterpolator->GuaranteeTimeRange(fStartTime, 
            fEndTime);
    }
}
//---------------------------------------------------------------------------
void NiSingleInterpController::ResetTimeExtrema()
{
    NiInterpController::ResetTimeExtrema();
    if (m_spInterpolator)
    {
        m_spInterpolator->GetActiveTimeRange(m_fLoKeyTime, m_fHiKeyTime);
    }
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// Cloning
//---------------------------------------------------------------------------
void NiSingleInterpController::CopyMembers(NiSingleInterpController* pkDest,
    NiCloningProcess& kCloning)
{
    NiInterpController::CopyMembers(pkDest, kCloning);

    if (m_spInterpolator)
    {
        pkDest->m_spInterpolator = (NiInterpolator*) m_spInterpolator
            ->CreateClone(kCloning);
    }
}
//---------------------------------------------------------------------------
void NiSingleInterpController::ProcessClone(NiCloningProcess& kCloning)
{
    NiInterpController::ProcessClone(kCloning);

    if (m_spInterpolator)
    {
        m_spInterpolator->ProcessClone(kCloning);
    }
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// Streaming
//---------------------------------------------------------------------------
void NiSingleInterpController::LoadBinary(NiStream& kStream)
{
    NiInterpController::LoadBinary(kStream);

    if (kStream.GetFileVersion() < NiStream::GetVersion(10, 1, 0, 104))
    {
        return;
    }

    m_spInterpolator = (NiInterpolator*) kStream.ResolveLinkID();
}
//---------------------------------------------------------------------------
void NiSingleInterpController::LinkObject(NiStream& kStream)
{
    NiInterpController::LinkObject(kStream);

    if (kStream.GetFileVersion() < NiStream::GetVersion(10, 1, 0, 104))
    {
        return;
    }
}
//---------------------------------------------------------------------------
bool NiSingleInterpController::RegisterStreamables(NiStream& kStream)
{
    if (!NiInterpController::RegisterStreamables(kStream))
    {
        return false;
    }

    if (m_spInterpolator)
    {
        m_spInterpolator->RegisterStreamables(kStream);
    }

    return true;
}
//---------------------------------------------------------------------------
void NiSingleInterpController::SaveBinary(NiStream& kStream)
{
    NiInterpController::SaveBinary(kStream);

    kStream.SaveLinkID(m_spInterpolator);
}
//---------------------------------------------------------------------------
bool NiSingleInterpController::IsEqual(NiObject* pkObject)
{
    if (!NiInterpController::IsEqual(pkObject))
    {
        return false;
    }

    NiSingleInterpController* pkDest = (NiSingleInterpController*) pkObject;

    if ((m_spInterpolator && !pkDest->m_spInterpolator) ||
        (!m_spInterpolator && pkDest->m_spInterpolator) ||
        (m_spInterpolator &&
            !m_spInterpolator->IsEqual(pkDest->m_spInterpolator)))
    {
        return false;
    }

    return true;
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// Viewer strings
//---------------------------------------------------------------------------
void NiSingleInterpController::GetViewerStrings(NiTArray<char*>* pkStrings)
{
    NiInterpController::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiSingleInterpController::m_RTTI
        .GetName()));

    if (m_spInterpolator)
    {
        m_spInterpolator->GetViewerStrings(pkStrings);
    }
}
//---------------------------------------------------------------------------
