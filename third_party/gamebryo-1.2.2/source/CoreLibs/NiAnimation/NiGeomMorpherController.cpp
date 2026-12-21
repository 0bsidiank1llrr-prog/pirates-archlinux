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

#include "NiGeomMorpherController.h"
#include "NiFloatKey.h"
#include "NiSpline.h"
#include <NiTriShape.h>
#include "NiInterpolator.h"
#include "NiBlendFloatInterpolator.h"
#include "NiFloatInterpolator.h"

NiImplementRTTI(NiGeomMorpherController, NiInterpController);

bool NiGeomMorpherController::ms_bAlwaysUpdateClone = false;

//---------------------------------------------------------------------------
NiGeomMorpherController::NiGeomMorpherController(NiMorphData* pkData)
    :
    m_spMorphData(pkData), m_aspInterpolators(NULL)
{
    m_uFlags = 0;
    if (pkData)
    {
        AllocateInterpArray(pkData->GetNumTargets());
    }

    m_bNeedPreDisplay = false;
    m_bIgnoreBaseTarget = false;
    m_bAlwaysUpdate = false;
    m_bBoundCalculated = false;
}
//---------------------------------------------------------------------------
NiGeomMorpherController::~NiGeomMorpherController()
{
    m_spMorphData = 0;
    AllocateInterpArray(0);
}
//---------------------------------------------------------------------------
void NiGeomMorpherController::ReplaceTargets(
    NiMorphData::MorphTarget* pkMorphTargets, unsigned int uiNumTargets, 
    unsigned int uiNumVertsPerTarget, bool bUpdate)
{
    if (!m_spMorphData)
        m_spMorphData = new NiMorphData;

    m_spMorphData->ReplaceTargets(pkMorphTargets, uiNumTargets, 
        uiNumVertsPerTarget);

    AllocateInterpArray(m_spMorphData->GetNumTargets());

    if (bUpdate)
    {
        CalculateMorphBound();
    }
}
//---------------------------------------------------------------------------
void NiGeomMorpherController::ResetTimeExtrema()
{
    unsigned int uiNumTargets = GetNumTargets();

    m_fLoKeyTime = NI_INFINITY;
    m_fHiKeyTime = -NI_INFINITY;

    for (unsigned int uiI = 0; uiI < uiNumTargets; uiI++)
    {
        NiInterpolator* pkInterp = GetInterpolator(uiI);
        if (pkInterp)
        {
            float fHi = -NI_INFINITY;
            float fLo = NI_INFINITY;
            pkInterp->GetActiveTimeRange(fLo, fHi);
            
            if (fLo < m_fLoKeyTime)
                m_fLoKeyTime = fLo;
            if (fHi > m_fHiKeyTime)
                m_fHiKeyTime = fHi;
        }
    }
}
//---------------------------------------------------------------------------
void NiGeomMorpherController::Update(float fTime) 
{
    if (!m_spMorphData)
    {
        return;
    }

    if (GetManagerControlled())
    {
        m_bNeedPreDisplay = true;
        m_fScaledTime = INVALID_TIME;
    }
    else if(!DontDoUpdate(fTime) || m_bAlwaysUpdate)
    {
        m_bNeedPreDisplay = true;
    }
}
//---------------------------------------------------------------------------
void NiGeomMorpherController::GenMorphInterp(float fTime)
{
    NiPoint3* pkVerts = GetVertexData();

    unsigned int uiNumTargets = m_spMorphData->GetNumTargets();
    int iVertexDataArraySize = ((NiGeometry*)m_pTarget)->GetVertexCount();

    unsigned int uiI;
    for (uiI = 0; uiI < uiNumTargets; uiI++)
    {
        NiInterpolator* pkInterp = GetInterpolator(uiI);
        
        float fFrac = m_spMorphData->GetTarget(uiI)->GetWeight();
        if (uiI == 0 && m_spMorphData->GetRelativeTargets())
        {
            fFrac = (m_bIgnoreBaseTarget ? 0.0f : 1.0f);
        }
        else if (pkInterp)
        {
            if (!pkInterp->Update(m_fScaledTime, m_pTarget, fFrac))
            {
                // If the interpolator update failed for whatever reason,
                // leave the target weight alone.
                continue;
            }
        }
        else
        {
            continue;
        }

        m_spMorphData->GetTarget(uiI)->SetWeight(fFrac);
    }

    if (!m_bIgnoreBaseTarget)
    {
        memset(pkVerts, 0, iVertexDataArraySize*sizeof(NiPoint3));
    }

    for (uiI = 0; uiI < uiNumTargets; uiI++)
    {
        float fFrac = m_spMorphData->GetTarget(uiI)->GetWeight();
        if (fFrac >= 0.001f || fFrac <= -0.001f)
        {
            NiPoint3* pkDeltaVerts = m_spMorphData->GetTargetVerts(uiI);
            NiPoint3::PointsPlusEqualFloatTimesPoints(pkVerts, fFrac,
                pkDeltaVerts, iVertexDataArraySize);
        }
    }
}
//---------------------------------------------------------------------------
void NiGeomMorpherController::SetTarget(NiObjectNET* pkTarget)
{
    if (NiIsKindOf(NiGeometry, pkTarget))
    {
        NiTimeController::SetTarget(pkTarget);
        if (m_spMorphData)
        {
            CalculateMorphBound();
            m_bBoundCalculated = true;
        }
    }
    else
    {
        NiTimeController::SetTarget(NULL);
    }
}
//---------------------------------------------------------------------------
void NiGeomMorpherController::OnPreDisplay()
{
    if (m_bNeedPreDisplay)
    {
        GenMorphInterp(m_fScaledTime);

        NiGeometryData* pkData = ((NiGeometry*) m_pTarget)->GetModelData();
        pkData->MarkAsChanged(NiGeometryData::VERTEX_MASK);
        
        // If the base has normals and the application wants them 
        // updated, do so.

        if (GetUpdateNormals() && pkData->GetNormals())
            pkData->CalculateNormals();
            
        m_bNeedPreDisplay = false;
    }
}
//---------------------------------------------------------------------------
void NiGeomMorpherController::CalculateMorphBound()
{
    // Calculate morph bound by combining bounds of all targets
    // Assumes no target will have a weight of greater than 1.0f or less
    //   than 0.0f, and that the sum of weights will be 1.0f, or the bound 
    //   may be invalid.

    assert(m_pTarget);

    NiBound kBound;
    unsigned int uiNumTargets = m_spMorphData->GetNumTargets();
    if (uiNumTargets)
    {
        NiMorphData::MorphTarget* pkTarget = m_spMorphData->GetTarget(0);
        kBound.ComputeFromData(m_spMorphData->GetNumVertsPerTarget(),
            pkTarget->GetTargetVerts());

        for (unsigned int i = 1; i < uiNumTargets; i++)
        {
            pkTarget = m_spMorphData->GetTarget(i);
            NiBound kTargetBound;
            kTargetBound.ComputeFromData(
                m_spMorphData->GetNumVertsPerTarget(),
                pkTarget->GetTargetVerts());
            kBound.Merge(&kTargetBound);
        }
    }
    else
    {
        kBound.SetCenterAndRadius(NiPoint3::ZERO, 0.0f);
    }

    // Set the target's bound
    ((NiGeometry*)m_pTarget)->SetModelBound(kBound);
}
//---------------------------------------------------------------------------
void NiGeomMorpherController::GuaranteeTimeRange(float fStartTime,
    float fEndTime)
{
    for (unsigned int uiTarget = 0; uiTarget < 
         m_spMorphData->GetNumTargets();  uiTarget++)
    {
        NiInterpolator* pkInterp = GetInterpolator(uiTarget);
        if (pkInterp)
            pkInterp->GuaranteeTimeRange(fStartTime, fEndTime);
    }
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// cloning
//---------------------------------------------------------------------------
NiObject* NiGeomMorpherController::CreateClone(NiCloningProcess& kCloning)
{
    NiGeomMorpherController* pkClone = new NiGeomMorpherController;
    CopyMembers(pkClone, kCloning);
    return pkClone;
}
//---------------------------------------------------------------------------
void NiGeomMorpherController::CopyMembers(NiGeomMorpherController* pkDest,
    NiCloningProcess& kCloning)
{
    NiInterpController::CopyMembers(pkDest, kCloning);
    pkDest->m_uFlags = m_uFlags;

    if (m_spMorphData)
    {
        pkDest->SetMorphData(m_spMorphData, pkDest->m_pTarget != NULL);
    }

    if (ms_bAlwaysUpdateClone)
    {
        m_bAlwaysUpdate = true;
        pkDest->SetAlwaysUpdate(true);
    }

    for (unsigned short us = 0; us < GetInterpolatorCount(); us++)
    {
        if (m_aspInterpolators[us])
        {
            pkDest->SetInterpolator((NiInterpolator*)
                m_aspInterpolators[us]->CreateClone(kCloning), us);
        }
        else
        {
            pkDest->SetInterpolator(NULL, us);
        }
    }
}
//---------------------------------------------------------------------------
void NiGeomMorpherController::ProcessClone(NiCloningProcess& kCloning)
{
    NiInterpController::ProcessClone(kCloning);

    for (unsigned short us = 0; us < GetInterpolatorCount(); us++)
    {
        if (m_aspInterpolators[us])
        {
            m_aspInterpolators[us]->ProcessClone(kCloning);
        }
    }
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// streaming
//---------------------------------------------------------------------------
NiObject* NiGeomMorpherController::CreateObject()
{
    return new NiGeomMorpherController;
}
//---------------------------------------------------------------------------
void NiGeomMorpherController::LoadBinary(NiStream& kStream)
{
    NiInterpController::LoadBinary(kStream);

// --- Begin NIF conversion code
    if (kStream.GetFileVersion() < NiStream::GetVersion(10, 0, 1, 2))
    {
        // Grab flag array
        m_uFlags = kStream.GetLastNiTimeControllerFlags();

        // Shift off bits used by NiTimeController
        m_uFlags >>= NiTimeController::MAX_POS;

        // Zero out bits unused by NiGeomMorpherController
        m_uFlags &= ((1 << MAX_POS) - 1);
    }
    else
    {
        NiStreamLoadBinary(kStream, m_uFlags);
    }
// --- End NIF conversion code

    kStream.ReadLinkID();   // m_spMorphData

    if (kStream.GetFileVersion() >= NiStream::GetVersion(4, 0, 0, 2))
    {
        NiBool bAlwaysUpdate;
        NiStreamLoadBinary(kStream, bAlwaysUpdate);
        m_bAlwaysUpdate = (bAlwaysUpdate != 0);
    }
    
    if (kStream.GetFileVersion() >= NiStream::GetVersion(10, 1, 0, 104))
    {
        kStream.ReadMultipleLinkIDs(); // m_aspInterpolators
    }
}
//---------------------------------------------------------------------------
void NiGeomMorpherController::LinkObject(NiStream& kStream)
{
    NiInterpController::LinkObject(kStream);

    // link the shared data
    if (m_pTarget)
    {
        SetMorphData((NiMorphData*) kStream.GetObjectFromLinkID(), true);
        m_bBoundCalculated = true;
    }
    else
    {
        SetMorphData((NiMorphData*) kStream.GetObjectFromLinkID(), false);
    }

    if (kStream.GetFileVersion() < NiStream::GetVersion(10, 1, 0, 104)
        && m_spMorphData)
    {
        // we do not have to allocate the interpolator pointer array,
        // as it has already been allocated by the SetMorphData call
        unsigned int uiNumTargets = m_spMorphData->GetNumTargets();
        for (unsigned int ui = 0; ui < uiNumTargets; ui++)
        {
            NiMorphData::MorphTarget* pkTarget = 
                m_spMorphData->GetTarget(ui);
            assert(pkTarget != NULL);
            NiInterpolator* pkInterp = pkTarget->GetLegacyInterpolator();
            SetInterpolator(pkInterp, ui);
        }
    }
    else
    {
        // link interpolators
        // we do not have to allocate the interpolator pointer array,
        // as it has already been allocated by the SetMorphData call
        unsigned int uiSize = kStream.GetNumberOfLinkIDs();
        if (uiSize)
        {
            assert (uiSize == GetNumTargets());
            assert (uiSize == GetInterpolatorCount());
            for (unsigned int i = 0; i < uiSize; i++)
            {
                NiInterpolator* pkInterp = 
                    (NiInterpolator*) kStream.GetObjectFromLinkID();
                SetInterpolator(pkInterp, i);
            }
        }
    }

    if (m_spMorphData && kStream.GetFileVersion() <= 
        NiStream::GetVersion(4, 1, 0, 12))
    {
        GuaranteeTimeRange(GetBeginKeyTime(), GetEndKeyTime());
    }
}
//---------------------------------------------------------------------------
bool NiGeomMorpherController::RegisterStreamables (NiStream& kStream)
{
    if (!NiInterpController::RegisterStreamables(kStream))
        return false;

    if (m_spMorphData)
        m_spMorphData->RegisterStreamables(kStream);

    for (unsigned short us = 0; us < GetInterpolatorCount(); us++)
    {
        NiInterpolator* pkInterp = GetInterpolator(us);
        if(pkInterp)
        {
            pkInterp->RegisterStreamables(kStream);
        }
    }

    return true;
}
//---------------------------------------------------------------------------
void NiGeomMorpherController::SaveBinary (NiStream& kStream)
{
    NiInterpController::SaveBinary(kStream);

    NiStreamSaveBinary(kStream, m_uFlags);

    kStream.SaveLinkID(m_spMorphData);

    NiBool bAlwaysUpdate = m_bAlwaysUpdate;
    NiStreamSaveBinary(kStream, bAlwaysUpdate);

    unsigned int uiInterpCount = GetInterpolatorCount();
    NiStreamSaveBinary(kStream, uiInterpCount);
    for (unsigned short us = 0; us < uiInterpCount; us++)
    {
        NiInterpolator* pkInterp = GetInterpolator(us);
        kStream.SaveLinkID(pkInterp);
    }
}
//---------------------------------------------------------------------------
bool NiGeomMorpherController::IsEqual (NiObject* pkObject)
{
    if (!NiInterpController::IsEqual(pkObject))
        return false;

    NiGeomMorpherController* pkMorph = (NiGeomMorpherController*) pkObject;

    if (!m_spMorphData->IsEqual(pkMorph->m_spMorphData))
        return false;

    for (unsigned short us = 0; us < GetInterpolatorCount(); us++)
    {
        if (!pkMorph->GetInterpolator(us)->IsEqual(GetInterpolator(us)))
            return false;
    }

    return true;
}

//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
// NiInterpController methods
//---------------------------------------------------------------------------
unsigned short NiGeomMorpherController::GetInterpolatorCount() const
{
    return (unsigned short) GetNumTargets();
}
//---------------------------------------------------------------------------
const char* NiGeomMorpherController::GetInterpolatorID(unsigned short 
    usIndex) 
{
    assert (usIndex < GetInterpolatorCount());
    NiMorphData::MorphTarget* pkTarget = m_spMorphData->GetTarget(usIndex);
    assert(pkTarget);
    return pkTarget->GetName();
}
//---------------------------------------------------------------------------
unsigned short NiGeomMorpherController::GetInterpolatorIndex(const char* pcID) 
    const
{
    if (pcID == NULL)
        return INVALID_INDEX;

    for (unsigned short us = 0; us < GetNumTargets(); us++)
    {
        NiMorphData::MorphTarget* pkTarget = 
            m_spMorphData->GetTarget(us);
        assert(pkTarget);
        if (NiStricmp(pkTarget->GetName(), pcID) == 0)
            return us;
    }

    return INVALID_INDEX;
}
//---------------------------------------------------------------------------
NiInterpolator* NiGeomMorpherController::GetInterpolator(unsigned short usIndex) 
    const
{
    assert(m_aspInterpolators != NULL);
    assert(usIndex < GetInterpolatorCount());
    return m_aspInterpolators[usIndex];
}
//---------------------------------------------------------------------------
void NiGeomMorpherController::SetInterpolator(NiInterpolator* pkInterpolator,
    unsigned short usIndex)
{
    assert(m_aspInterpolators != NULL);
    assert(!pkInterpolator || InterpolatorIsCorrectType(pkInterpolator,
        usIndex));
    m_aspInterpolators[usIndex] = pkInterpolator;
}
//---------------------------------------------------------------------------
NiInterpolator* NiGeomMorpherController::CreatePoseInterpolator(unsigned short 
    usIndex)
{
    float fValue;
    NiMorphData::MorphTarget* pkTarget = GetTarget(usIndex);
    if (pkTarget)
        fValue = pkTarget->GetWeight();
    else
        fValue = 0.0f;

    NiFloatInterpolator* pkPoseInterp = 
        new NiFloatInterpolator(fValue);
    return pkPoseInterp;
}
//---------------------------------------------------------------------------
void NiGeomMorpherController::SynchronizePoseInterpolator(
    NiInterpolator* pkInterp, unsigned short usIndex)
{
    float fValue;
    NiMorphData::MorphTarget* pkTarget = GetTarget(usIndex);
    if (pkTarget)
        fValue = pkTarget->GetWeight();
    else
        fValue = 0.0f;

    NiFloatInterpolator* pkPoseInterp = 
        NiDynamicCast(NiFloatInterpolator, pkInterp);
    assert(pkPoseInterp);
    pkPoseInterp->SetPoseValue(fValue);
}
//---------------------------------------------------------------------------
NiBlendInterpolator* NiGeomMorpherController::CreateBlendInterpolator(
    unsigned short usIndex, bool bManagerControlled, bool bAccumulateAnimations,
    float fWeightThreshold, unsigned char ucArraySize) const
{
    return new NiBlendFloatInterpolator(bManagerControlled, fWeightThreshold,
        ucArraySize);
}
//---------------------------------------------------------------------------
bool NiGeomMorpherController::InterpolatorIsCorrectType(
    NiInterpolator* pkInterpolator, unsigned short usIndex) const
{
    assert(pkInterpolator);
    return pkInterpolator->IsFloatValueSupported();
}
//---------------------------------------------------------------------------
void NiGeomMorpherController::AllocateInterpArray(unsigned short usCount)
{
    delete [] m_aspInterpolators;
    if (usCount)
        m_aspInterpolators = new NiInterpolatorPtr[usCount];
    else
        m_aspInterpolators = NULL;
}
//---------------------------------------------------------------------------
