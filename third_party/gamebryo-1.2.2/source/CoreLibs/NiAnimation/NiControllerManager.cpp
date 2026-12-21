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

#include "NiControllerManager.h"
#include <NiCloningProcess.h>
#include <NiNode.h>
#include <NiSystem.h>
#include <NiDefaultAVObjectPalette.h>
#include "NiTransformController.h"
#include "NiBlendAccumTransformInterpolator.h"

NiImplementRTTI(NiControllerManager, NiTimeController);

//---------------------------------------------------------------------------
NiControllerManager::NiControllerManager() : m_bCumulative(false)
{
}
//---------------------------------------------------------------------------
NiControllerManager::NiControllerManager(NiAVObject* pkTarget,
    bool bCumulativeAnimations) : m_bCumulative(bCumulativeAnimations)
{
    assert(pkTarget);

    NiTimeController::SetTarget(pkTarget);
    m_spObjectPalette = new NiDefaultAVObjectPalette(pkTarget);
}
//---------------------------------------------------------------------------
NiControllerManager::~NiControllerManager()
{
    m_kSequenceArray.RemoveAll();
    m_kTempBlendSeqs.RemoveAll();
}
//---------------------------------------------------------------------------
void NiControllerManager::Update(float fTime)
{
    if (!GetActive())
    {
        return;
    }

    for (unsigned int ui = 0; ui < m_kSequenceArray.GetSize(); ui++)
    {
        NiControllerSequence* pkSequence = m_kSequenceArray.GetAt(ui);
        if (pkSequence)
        {
            pkSequence->Update(fTime);
        }
    }
}
//---------------------------------------------------------------------------
NiControllerSequence* NiControllerManager::AddSequenceFromFile(
    const char* pcFilename, unsigned int uiIndex, const char* pcName)
{
    // Load the sequence from file.
    NiControllerSequencePtr spSequence =
        NiControllerSequence::CreateSequenceFromFile(pcFilename, uiIndex);
    if (!spSequence)
    {
        return NULL;
    }

    // Set the accum root name if not set (to support loading older KF files).
    if (!spSequence->GetAccumRootName())
    {
        spSequence->SetAccumRootName(m_pTarget->GetName());
    }

    // Add the sequence to the manager.
    if (!AddSequence(spSequence, pcName))
    {
        return NULL;
    }

    return spSequence;
}
//---------------------------------------------------------------------------
NiControllerSequence* NiControllerManager::AddSequenceFromFile(
    const NiStream& kStream, unsigned int uiIndex, const char* pcName)
{
    // Load the sequence from file.
    NiControllerSequencePtr spSequence = NiControllerSequence::
        CreateSequenceFromFile(kStream, uiIndex);
    if (!spSequence)
    {
        return NULL;
    }

    // Set the accum root name if not set (to support loading older KF files).
    if (!spSequence->GetAccumRootName())
    {
        spSequence->SetAccumRootName(m_pTarget->GetName());
    }

    // Add the sequence to the manager.
    if (!AddSequence(spSequence, pcName))
    {
        return NULL;
    }

    return spSequence;
}
//---------------------------------------------------------------------------
bool NiControllerManager::AddAllSequencesFromFile(const char* pcFilename)
{
    // Load the sequences from file.
    NiTArray<NiControllerSequencePtr> kSequences;
    if (!NiControllerSequence::CreateAllSequencesFromFile(pcFilename,
        kSequences))
    {
        return false;
    }

    // Add each sequence to the manager.
    bool bSuccess = true;
    m_kSequenceArray.SetSize(m_kSequenceArray.GetSize() + 
        kSequences.GetSize());
    for (unsigned int ui = 0; ui < kSequences.GetSize(); ui++)
    {
        NiControllerSequence* pkSequence = kSequences.GetAt(ui);
        if (pkSequence)
        {
            // Set the accum root name if not set (to support loading older
            // KF files).
            if (!pkSequence->GetAccumRootName())
            {
                pkSequence->SetAccumRootName(m_pTarget->GetName());
            }

            // Add the sequence to the manager.
            bSuccess = bSuccess && AddSequence(pkSequence);
        }
    }
    kSequences.RemoveAll();

    return bSuccess;
}
//---------------------------------------------------------------------------
bool NiControllerManager::AddSequence(NiControllerSequence* pkSequence,
    const char* pcName, bool bStoreTargets)
{
    assert(pkSequence);

    if (!pkSequence->SetOwner(this))
    {
        NiOutputDebugString("Error adding sequence: Sequence already has "
            "an owner.\n");
        return false;
    }

    // Set the accum root name if not set (to support loading older
    // KF files).
    if (!pkSequence->GetAccumRootName())
    {
        pkSequence->SetAccumRootName(m_pTarget->GetName());
    }

    if (bStoreTargets)
    {
        assert(m_pTarget && NiIsKindOf(NiAVObject, m_pTarget));
        if (!pkSequence->StoreTargets((NiAVObject*) m_pTarget))
        {
            pkSequence->SetOwner(NULL);
            return false;
        }
    }

    if (pcName)
    {
        pkSequence->SetName(pcName);
    }

    m_kIndexMap.SetAt(pkSequence->GetName(), 
        m_kSequenceArray.AddFirstEmpty(pkSequence));

    return true;
}
//---------------------------------------------------------------------------
NiControllerSequencePtr NiControllerManager::RemoveSequence(
    const char* pcName)
{
    assert(pcName);

    unsigned int uiIndex;
    if (m_kIndexMap.GetAt(pcName, uiIndex))
    {
        NiControllerSequencePtr spSequence;
        spSequence = m_kSequenceArray.GetAt(uiIndex);
        if (spSequence)
        {
            spSequence->ClearTargets();
            spSequence->SetOwner(NULL);

            m_kIndexMap.RemoveAt(pcName);
            m_kSequenceArray.RemoveAt(uiIndex);
        }
        return spSequence;
    }

    return NULL;
}
//---------------------------------------------------------------------------
NiControllerSequencePtr NiControllerManager::RemoveSequence(
    NiControllerSequence* pkSequence)
{
    assert(pkSequence);

    for (unsigned int ui = 0; ui < m_kSequenceArray.GetSize(); ui++)
    {
        NiControllerSequencePtr spSequence = m_kSequenceArray.GetAt(ui);
        if (spSequence == pkSequence)
        {
            m_kSequenceArray.RemoveAt(ui);

            NiTMapIterator kIter = m_kIndexMap.GetFirstPos();
            while (kIter)
            {
                const char* pcName;
                unsigned int uiIndex;
                m_kIndexMap.GetNext(kIter, pcName, uiIndex);
                if (uiIndex == ui)
                {
                    m_kIndexMap.RemoveAt(pcName);
                    break;
                }
            }

            spSequence->ClearTargets();
            spSequence->SetOwner(NULL);
            return spSequence;
        }
    }
        
    return NULL;
}
//---------------------------------------------------------------------------
void NiControllerManager::RemoveAllSequences()
{
    for (unsigned int ui = 0; ui < m_kSequenceArray.GetSize(); ui++)
    {
        NiControllerSequence* pkSequence = m_kSequenceArray.GetAt(ui);
        if (pkSequence)
        {
            pkSequence->ClearTargets();
            pkSequence->SetOwner(NULL);
        }
    }
    m_kSequenceArray.RemoveAll();
    m_kIndexMap.RemoveAll();
}
//---------------------------------------------------------------------------
bool NiControllerManager::CrossFade(const char* pcSourceSequenceName,
    const char* pcDestSequenceName, float fDuration, int iPriority,
    bool bStartOver, float fWeight, const char* pcTimeSyncSeqName, bool bStrict)
{
    assert(pcSourceSequenceName && pcDestSequenceName);

    unsigned int uiSourceIndex, uiDestIndex;
    if (m_kIndexMap.GetAt(pcSourceSequenceName, uiSourceIndex) &&
        m_kIndexMap.GetAt(pcDestSequenceName, uiDestIndex))
    {
        unsigned int uiTimeSyncSeqIndex;
        if (pcTimeSyncSeqName)
        {
            if (m_kIndexMap.GetAt(pcTimeSyncSeqName, uiTimeSyncSeqIndex))
            {
                return CrossFade(m_kSequenceArray.GetAt(uiSourceIndex),
                    m_kSequenceArray.GetAt(uiDestIndex), fDuration, iPriority,
                    bStartOver, fWeight,
                    m_kSequenceArray.GetAt(uiTimeSyncSeqIndex), bStrict);
            }
            else
            {
                return false;
            }
        }
        else
        {
            return CrossFade(m_kSequenceArray.GetAt(uiSourceIndex),
                m_kSequenceArray.GetAt(uiDestIndex), fDuration, iPriority,
                bStartOver, fWeight, NULL, bStrict);
        }
    }

    return false;
}
//---------------------------------------------------------------------------
bool NiControllerManager::CrossFade(NiControllerSequence* pkSourceSequence,
    NiControllerSequence* pkDestSequence, float fDuration, int iPriority,
    bool bStartOver, float fWeight, NiControllerSequence* pkTimeSyncSeq, bool bStrict)
{
    assert(pkSourceSequence && pkSourceSequence->GetOwner() == this);
    assert(pkDestSequence && pkDestSequence->GetOwner() == this);

	if (bStrict)
	{
		// strict version - will not activate if either sequence not correct
		if (pkSourceSequence->GetState() == NiControllerSequence::INACTIVE ||
        pkDestSequence->GetState() != NiControllerSequence::INACTIVE)
		{
			return false;
		}
		else
		{
			pkSourceSequence->Deactivate(fDuration, true);
		}
	}
	else
	{
		// loose version - should activate successfully under all circumstances,
		// but may produce unpredictable results
		if (pkSourceSequence->GetState() != NiControllerSequence::INACTIVE)
		{
			pkSourceSequence->Deactivate(fDuration, true);
		}

		if (pkDestSequence->GetState() != NiControllerSequence::INACTIVE)
		{
			pkDestSequence->Deactivate(0.0f, true);
		}
	}

    return pkDestSequence->Activate(iPriority, bStartOver, fWeight, fDuration,
        pkTimeSyncSeq, true);
}
//---------------------------------------------------------------------------
bool NiControllerManager::BlendFromSequence(const char* pcSourceSequenceName,
    const char* pcDestSequenceName, float fDuration,
    const char* pcDestTextKey, int iPriority, float fSourceWeight,
    float fDestWeight, const char* pcTimeSyncSeqName)
{
    assert(pcSourceSequenceName && pcDestSequenceName);

    unsigned int uiSourceIndex, uiDestIndex;
    if (m_kIndexMap.GetAt(pcSourceSequenceName, uiSourceIndex) &&
        m_kIndexMap.GetAt(pcDestSequenceName, uiDestIndex))
    {
        NiControllerSequence* pkSourceSequence = m_kSequenceArray.GetAt(
            uiSourceIndex);
        NiControllerSequence* pkDestSequence = m_kSequenceArray.GetAt(
            uiDestIndex);
        assert(pkSourceSequence && pkDestSequence);

        NiControllerSequence* pkTimeSyncSeq = NULL;
        unsigned int uiTimeSyncIndex;
        if (pcTimeSyncSeqName)
        {
            if (m_kIndexMap.GetAt(pcTimeSyncSeqName, uiTimeSyncIndex))
            {
                pkTimeSyncSeq = m_kSequenceArray.GetAt(uiTimeSyncIndex);
                assert(pkTimeSyncSeq);
            }
            else
            {
                return false;
            }
        }

        return BlendFromSequence(pkSourceSequence, pkDestSequence, fDuration,
            pcDestTextKey, iPriority, fSourceWeight, fDestWeight,
            pkTimeSyncSeq);
    }

    return false;
}
//---------------------------------------------------------------------------
bool NiControllerManager::BlendFromSequence(const char* pcSourceSequenceName,
    const char* pcDestSequenceName, float fDuration, float fDestFrame,
    int iPriority, float fSourceWeight, float fDestWeight,
    const char* pcTimeSyncSeqName)
{
    assert(pcSourceSequenceName && pcDestSequenceName);

    unsigned int uiSourceIndex, uiDestIndex;
    if (m_kIndexMap.GetAt(pcSourceSequenceName, uiSourceIndex) &&
        m_kIndexMap.GetAt(pcDestSequenceName, uiDestIndex))
    {
        NiControllerSequence* pkSourceSequence = m_kSequenceArray.GetAt(
            uiSourceIndex);
        NiControllerSequence* pkDestSequence = m_kSequenceArray.GetAt(
            uiDestIndex);
        assert(pkSourceSequence && pkDestSequence);

        NiControllerSequence* pkTimeSyncSeq = NULL;
        unsigned int uiTimeSyncIndex;
        if (pcTimeSyncSeqName)
        {
            if (m_kIndexMap.GetAt(pcTimeSyncSeqName, uiTimeSyncIndex))
            {
                pkTimeSyncSeq = m_kSequenceArray.GetAt(uiTimeSyncIndex);
                assert(pkTimeSyncSeq);
            }
            else
            {
                return false;
            }
        }

        return BlendFromSequence(pkSourceSequence, pkDestSequence, fDuration,
            fDestFrame, iPriority, fSourceWeight, fDestWeight, pkTimeSyncSeq);
    }

    return false;
}
//---------------------------------------------------------------------------
bool NiControllerManager::StopBlendFromSequence(
    const char* pcSourceSequenceName, const char* pcDestSequenceName,
    float fEaseOutTime)
{
    assert(pcSourceSequenceName && pcDestSequenceName);

    unsigned int uiSourceIndex, uiDestIndex;
    if (m_kIndexMap.GetAt(pcSourceSequenceName, uiSourceIndex) &&
        m_kIndexMap.GetAt(pcDestSequenceName, uiDestIndex))
    {
        return StopBlendFromSequence(m_kSequenceArray.GetAt(uiSourceIndex), 
            m_kSequenceArray.GetAt(uiDestIndex), fEaseOutTime);
    }

    return false;
}
//---------------------------------------------------------------------------
bool NiControllerManager::StopBlendFromSequence(
    NiControllerSequence* pkSourceSequence,
    NiControllerSequence* pkDestSequence, float fEaseOutTime)
{
    assert(pkSourceSequence && pkSourceSequence->GetOwner() == this &&
        pkDestSequence && pkDestSequence->GetOwner() == this);

    pkSourceSequence->Deactivate(fEaseOutTime, true);
    pkDestSequence->Deactivate(fEaseOutTime, true);

    return true;
}
//---------------------------------------------------------------------------
bool NiControllerManager::Morph(const char* pcSourceSequenceName,
    const char* pcDestSequenceName, float fDuration, int iPriority,
    float fSourceWeight, float fDestWeight)
{
    assert(pcSourceSequenceName && pcDestSequenceName);

    unsigned int uiSourceIndex, uiDestIndex;
    if (m_kIndexMap.GetAt(pcSourceSequenceName, uiSourceIndex) &&
        m_kIndexMap.GetAt(pcDestSequenceName, uiDestIndex))
    {
        return Morph(m_kSequenceArray.GetAt(uiSourceIndex), 
            m_kSequenceArray.GetAt(uiDestIndex), fDuration, iPriority,
            fSourceWeight, fDestWeight);
    }

    return false;
}
//---------------------------------------------------------------------------
bool NiControllerManager::Morph(NiControllerSequence* pkSourceSequence,
    NiControllerSequence* pkDestSequence, float fDuration, int iPriority,
    float fSourceWeight, float fDestWeight)
{
    assert(pkSourceSequence && pkSourceSequence->GetOwner() == this &&
        pkDestSequence && pkDestSequence->GetOwner() == this);

    return pkSourceSequence->StartMorph(pkDestSequence, fDuration, iPriority,
        fSourceWeight, fDestWeight);
}
//---------------------------------------------------------------------------
bool NiControllerManager::StopMorph(const char* pcSourceSequenceName,
    const char* pcDestSequenceName, float fEaseOutTime)
{
    assert(pcSourceSequenceName && pcDestSequenceName);

    unsigned int uiSourceIndex, uiDestIndex;
    if (m_kIndexMap.GetAt(pcSourceSequenceName, uiSourceIndex) &&
        m_kIndexMap.GetAt(pcDestSequenceName, uiDestIndex))
    {
        return StopMorph(m_kSequenceArray.GetAt(uiSourceIndex), 
            m_kSequenceArray.GetAt(uiDestIndex), fEaseOutTime);
    }

    return false;
}
//---------------------------------------------------------------------------
bool NiControllerManager::StopMorph(NiControllerSequence* pkSourceSequence,
    NiControllerSequence* pkDestSequence, float fEaseOutTime)
{
    assert(pkSourceSequence && pkSourceSequence->GetOwner() == this &&
        pkDestSequence && pkDestSequence->GetOwner() == this);

    pkSourceSequence->Deactivate(fEaseOutTime, true);
    pkDestSequence->Deactivate(fEaseOutTime, true);

    return true;
}
//---------------------------------------------------------------------------
void NiControllerManager::ClearCumulativeAnimations()
{
    if (!m_bCumulative)
    {
        return;
    }

    NiAVObject* pkAccumRoot = GetAccumRoot();
    if (pkAccumRoot)
    {
        NiTransformController* pkTransformCtlr = NiGetController(
            NiTransformController, pkAccumRoot);
        if (pkTransformCtlr)
        {
            NiBlendAccumTransformInterpolator* pkAccumInterp = NiDynamicCast(
                NiBlendAccumTransformInterpolator,
                pkTransformCtlr->GetInterpolator());
            if (pkAccumInterp)
            {
                pkAccumInterp->ClearAccumulatedTransform();
            }
        }
    }
}
//---------------------------------------------------------------------------
void NiControllerManager::SetAccumulatedTransform(
    const NiQuatTransform& kTransform)
{
    if (!m_bCumulative)
    {
        return;
    }

    NiAVObject* pkAccumRoot = GetAccumRoot();
    if (pkAccumRoot)
    {
        NiTransformController* pkTransformCtlr = NiGetController(
            NiTransformController, pkAccumRoot);
        if (pkTransformCtlr)
        {
            NiBlendAccumTransformInterpolator* pkAccumInterp = NiDynamicCast(
                NiBlendAccumTransformInterpolator,
                pkTransformCtlr->GetInterpolator());
            if (pkAccumInterp)
            {
                pkAccumInterp->SetAccumulatedTransform(kTransform);
            }
        }
    }
}
//---------------------------------------------------------------------------
bool NiControllerManager::GetAccumulatedTransform(NiQuatTransform& kTransform)
    const
{
    if (!m_bCumulative)
    {
        return false;
    }

    NiAVObject* pkAccumRoot = GetAccumRoot();
    if (pkAccumRoot)
    {
        NiTransformController* pkTransformCtlr = NiGetController(
            NiTransformController, pkAccumRoot);
        if (pkTransformCtlr)
        {
            NiBlendAccumTransformInterpolator* pkAccumInterp = NiDynamicCast(
                NiBlendAccumTransformInterpolator,
                pkTransformCtlr->GetInterpolator());
            if (pkAccumInterp)
            {
                return pkAccumInterp->GetValue(kTransform);
            }
        }
    }

    return false;
}
//---------------------------------------------------------------------------
bool NiControllerManager::BlendFromPose(const char* pcSequenceName,
    const char* pcDestTextKey, float fDuration, int iPriority,
    const char* pcSequenceToSynchronize)
{
    // This function is constructs a temporary sequence of pose interpolators
    // in order to blend to the specified sequence. Whenever possible,
    // BlendFromSequence should be used instead. This function is usually only
    // needed when the source pose does not correspond to a frame in a
    // currently animating sequence.

    assert(pcSequenceName);

    unsigned int uiIndex;
    if (m_kIndexMap.GetAt(pcSequenceName, uiIndex))
    {
        NiControllerSequence* pkSequence = m_kSequenceArray.GetAt(uiIndex);
        assert(pkSequence);

        NiControllerSequence* pkSequenceToSynchronize = NULL;
        unsigned int uiSyncIndex;
        if (pcSequenceToSynchronize)
        {
            if (m_kIndexMap.GetAt(pcSequenceToSynchronize, uiSyncIndex))
            {
                pkSequenceToSynchronize = m_kSequenceArray.GetAt(uiSyncIndex);
            }
            else
            {
                return false;
            }
        }

        return BlendFromPose(pkSequence, pcDestTextKey, fDuration, iPriority,
            pkSequenceToSynchronize);
    }

    return false;
}
//---------------------------------------------------------------------------
bool NiControllerManager::BlendFromPose(const char* pcSequenceName,
    float fDestFrame, float fDuration, int iPriority,
    const char* pcSequenceToSynchronize)
{
    // This function is constructs a temporary sequence of pose interpolators
    // in order to blend to the specified sequence. Whenever possible,
    // BlendFromSequence should be used instead. This function is usually only
    // needed when the source pose does not correspond to a frame in a
    // currently animating sequence.

    assert(pcSequenceName);

    unsigned int uiIndex;
    if (m_kIndexMap.GetAt(pcSequenceName, uiIndex))
    {
        NiControllerSequence* pkSequence = m_kSequenceArray.GetAt(uiIndex);
        assert(pkSequence);

        NiControllerSequence* pkSequenceToSynchronize = NULL;
        unsigned int uiSyncIndex;
        if (pcSequenceToSynchronize)
        {
            if (m_kIndexMap.GetAt(pcSequenceToSynchronize, uiSyncIndex))
            {
                pkSequenceToSynchronize = m_kSequenceArray.GetAt(uiSyncIndex);
            }
            else
            {
                return false;
            }
        }

        return BlendFromPose(pkSequence, fDestFrame, fDuration, iPriority,
            pkSequenceToSynchronize);
    }

    return false;
}
//---------------------------------------------------------------------------
bool NiControllerManager::BlendFromPose(NiControllerSequence* pkSequence,
    const char* pcDestTextKey, float fDuration, int iPriority,
    NiControllerSequence* pkSequenceToSynchronize)
{
    // This function is constructs a temporary sequence of pose interpolators
    // in order to blend to the specified sequence. Whenever possible,
    // BlendFromSequence should be used instead. This function is usually only
    // needed when the source pose does not correspond to a frame in a
    // currently animating sequence.

    assert(pkSequence && pkSequence->GetOwner() == this &&
        (!pkSequenceToSynchronize || pkSequenceToSynchronize->GetOwner() ==
        this));

    NiControllerSequence* pkTempSequence = CreateTempBlendSequence(pkSequence,
        pkSequenceToSynchronize);
    return pkTempSequence->StartBlend(pkSequence, fDuration, pcDestTextKey,
        iPriority, 1.0f, 1.0f, NULL);
}
//---------------------------------------------------------------------------
bool NiControllerManager::BlendFromPose(NiControllerSequence* pkSequence,
    float fDestFrame, float fDuration, int iPriority,
    NiControllerSequence* pkSequenceToSynchronize)
{
    // This function is constructs a temporary sequence of pose interpolators
    // in order to blend to the specified sequence. Whenever possible,
    // BlendFromSequence should be used instead. This function is usually only
    // needed when the source pose does not correspond to a frame in a
    // currently animating sequence.

    assert(pkSequence && pkSequence->GetOwner() == this &&
        (!pkSequenceToSynchronize || pkSequenceToSynchronize->GetOwner() ==
        this));

    NiControllerSequence* pkTempSequence = CreateTempBlendSequence(pkSequence,
        pkSequenceToSynchronize);
    return pkTempSequence->StartBlend(pkSequence, fDuration, fDestFrame,
        iPriority, 1.0f, 1.0f, NULL);
}
//---------------------------------------------------------------------------
bool NiControllerManager::StopBlendFromPose(const char* pcSequenceName)
{
    assert(pcSequenceName);

    unsigned int uiIndex;
    if (m_kIndexMap.GetAt(pcSequenceName, uiIndex))
    {
        NiControllerSequence* pkSequence = m_kSequenceArray.GetAt(uiIndex);
        return StopBlendFromPose(pkSequence);
    }

    return false;
}
//---------------------------------------------------------------------------
bool NiControllerManager::StopBlendFromPose(NiControllerSequence* pkSequence)
{
    assert(false);
    return false;
}
//---------------------------------------------------------------------------
bool NiControllerManager::Sum(const char* pcSourceSequenceName,
    const char* pcDestSequenceName, float fWeight, int iPriority,
    float fEaseInTime)
{
    // This function is deprecated. ActivateSequence should instead be called
    // on both sequences with the appropriate weight values.

    assert(pcSourceSequenceName && pcDestSequenceName);

    unsigned int uiSourceIndex, uiDestIndex;
    if (m_kIndexMap.GetAt(pcSourceSequenceName, uiSourceIndex) &&
        m_kIndexMap.GetAt(pcDestSequenceName, uiDestIndex))
    {
        return Sum(m_kSequenceArray.GetAt(uiSourceIndex), 
            m_kSequenceArray.GetAt(uiDestIndex), fWeight, iPriority,
            fEaseInTime);
    }

    return false;
}
//---------------------------------------------------------------------------
bool NiControllerManager::Sum(NiControllerSequence* pkSourceSequence,
    NiControllerSequence* pkDestSequence, float fWeight, int iPriority,
    float fEaseInTime)
{
    // This function is deprecated. ActivateSequence should instead be called
    // on both sequences with the appropriate weight values.

    assert(pkSourceSequence && pkSourceSequence->GetOwner() == this &&
        pkDestSequence && pkDestSequence->GetOwner() == this);
    assert(fWeight >= 0.0f && fWeight <= 1.0f);

    if (!pkSourceSequence->Activate(iPriority, false, fWeight, fEaseInTime,
        pkDestSequence, false) || !pkDestSequence->Activate(iPriority, true,
        1.0f - fWeight, fEaseInTime, NULL, false))
    {
        return false;
    }

    return true;
}
//---------------------------------------------------------------------------
bool NiControllerManager::SetSumWeight(const char* pcSourceSequenceName,
    const char* pcDestSequenceName, float fWeight)
{
    // This function is deprecated. SetSequenceWeight should instead be called
    // on both sequences with the appropriate weight values.

    assert(pcSourceSequenceName && pcDestSequenceName);

    unsigned int uiSourceIndex, uiDestIndex;
    if (m_kIndexMap.GetAt(pcSourceSequenceName, uiSourceIndex) &&
        m_kIndexMap.GetAt(pcDestSequenceName, uiDestIndex))
    {
        return SetSumWeight(m_kSequenceArray.GetAt(uiSourceIndex), 
            m_kSequenceArray.GetAt(uiDestIndex), fWeight);
    }

    return false;
}
//---------------------------------------------------------------------------
bool NiControllerManager::SetSumWeight(NiControllerSequence* pkSourceSequence,
    NiControllerSequence* pkDestSequence, float fWeight)
{
    // This function is deprecated. SetSequenceWeight should instead be called
    // on both sequences with the appropriate weight values.

    assert(pkSourceSequence && pkSourceSequence->GetOwner() == this &&
        pkDestSequence && pkDestSequence->GetOwner() == this);
    assert(fWeight >= 0.0f && fWeight <= 1.0f);
    assert(pkSourceSequence->GetState() != NiControllerSequence::INACTIVE &&
        pkDestSequence->GetState() != NiControllerSequence::INACTIVE);

    pkSourceSequence->SetSequenceWeight(fWeight);
    pkDestSequence->SetSequenceWeight(1.0f - fWeight);

    return true;
}
//---------------------------------------------------------------------------
bool NiControllerManager::StopSum(const char* pcSourceSequenceName,
    const char* pcDestSequenceName, float fEaseOutTime)
{
    // This function is deprecated. DeactivateSequence should instead be
    // called on both sequences.

    assert(pcSourceSequenceName && pcDestSequenceName);

    unsigned int uiSourceIndex, uiDestIndex;
    if (m_kIndexMap.GetAt(pcSourceSequenceName, uiSourceIndex) &&
        m_kIndexMap.GetAt(pcDestSequenceName, uiDestIndex))
    {
        return StopSum(m_kSequenceArray.GetAt(uiSourceIndex), 
            m_kSequenceArray.GetAt(uiDestIndex), fEaseOutTime);
    }

    return false;
}
//---------------------------------------------------------------------------
bool NiControllerManager::StopSum(NiControllerSequence* pkSourceSequence,
    NiControllerSequence* pkDestSequence, float fEaseOutTime)
{
    // This function is deprecated. DeactivateSequence should instead be
    // called on both sequences.

    assert(pkSourceSequence && pkSourceSequence->GetOwner() == this &&
        pkDestSequence && pkDestSequence->GetOwner() == this);
    assert(pkSourceSequence->GetState() != NiControllerSequence::INACTIVE &&
        pkDestSequence->GetState() != NiControllerSequence::INACTIVE);

    pkSourceSequence->Deactivate(fEaseOutTime, false);
    pkDestSequence->Deactivate(fEaseOutTime, false);

    return true;
}
//---------------------------------------------------------------------------
bool NiControllerManager::TargetIsRequiredType() const
{
    return NiIsKindOf(NiAVObject, m_pTarget);
}
//---------------------------------------------------------------------------
NiControllerSequence* NiControllerManager::CreateTempBlendSequence(
    NiControllerSequence* pkSequence,
    NiControllerSequence* pkSequenceToSynchronize)
{
    // Determine temp sequence array size.
    unsigned int uiArraySize;
    if (pkSequenceToSynchronize)
    {
        uiArraySize = pkSequenceToSynchronize->GetArraySize();
    }
    else
    {
        uiArraySize = pkSequence->GetArraySize();
    }

    // Get/create temp sequence.
    NiControllerSequence* pkTempSequence = NULL;
    unsigned int ui;
    for (ui = 0; ui < m_kTempBlendSeqs.GetSize(); ui++)
    {
        NiControllerSequence* pkSeq = m_kTempBlendSeqs.GetAt(ui);
        if (pkSeq->GetState() == NiControllerSequence::INACTIVE)
        {
            if (pkSeq->GetArraySize() < uiArraySize)
            {
                RemoveSequence(pkSeq);
                m_kTempBlendSeqs.RemoveAt(ui--);
                continue;
            }
            else
            {
                pkTempSequence = pkSeq;
                break;
            }
        }
    }
    if (!pkTempSequence)
    {
        pkTempSequence = new NiControllerSequence("__TempBlendSequence__",
            uiArraySize);
        m_kTempBlendSeqs.Add(pkTempSequence);
    }
    else
    {
        RemoveSequence(pkTempSequence);
    }

    pkSequence->PopulatePoseSequence(pkTempSequence, uiArraySize,
        pkSequenceToSynchronize);

    AddSequence(pkTempSequence, NULL, false);

    return pkTempSequence;
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// cloning
//---------------------------------------------------------------------------
NiObject* NiControllerManager::CreateClone(NiCloningProcess& kCloning)
{
    NiControllerManager* pkManager = new NiControllerManager;
    CopyMembers(pkManager, kCloning);
    return pkManager;
}
//---------------------------------------------------------------------------
void NiControllerManager::CopyMembers(NiControllerManager* pkDest,
    NiCloningProcess& kCloning)
{
    NiTimeController::CopyMembers(pkDest, kCloning);

    pkDest->m_bCumulative = m_bCumulative;

    for (unsigned int ui = 0; ui < m_kSequenceArray.GetSize(); ui++)
    {
        NiControllerSequence* pkSequence = m_kSequenceArray.GetAt(ui);
        if (pkSequence)
        {
            NiControllerSequence* pkNewSequence = (NiControllerSequence*)
                pkSequence->CreateClone(kCloning);
            bool bSuccess = pkDest->AddSequence(pkNewSequence, NULL, false);
            assert(bSuccess);
        }
    }

    if (m_spObjectPalette)
    {
        pkDest->m_spObjectPalette = (NiAVObjectPalette*) m_spObjectPalette
            ->CreateClone(kCloning);
    }
}
//---------------------------------------------------------------------------
void NiControllerManager::ProcessClone(NiCloningProcess& kCloning)
{
    NiTimeController::ProcessClone(kCloning);

    unsigned int ui;
    for (ui = 0; ui < m_kSequenceArray.GetSize(); ui++)
    {
        NiControllerSequence* pkSequence = m_kSequenceArray.GetAt(ui);
        if (pkSequence)
        {
            pkSequence->ProcessClone(kCloning);
            pkSequence->StoreTargets((NiAVObject*) m_pTarget);
        }
    }

    NiObject* pkClone;
    bool bCloned = kCloning.m_pkCloneMap->GetAt(this, pkClone);
    assert(pkClone);
    NiControllerManager* pkDest = (NiControllerManager*) pkClone;

    for (ui = 0; ui < m_kTempBlendSeqs.GetSize(); ui++)
    {
        bCloned = kCloning.m_pkCloneMap->GetAt(m_kTempBlendSeqs.GetAt(ui),
            pkClone);
        if (bCloned)
        {
            pkDest->m_kTempBlendSeqs.Add((NiControllerSequence*) pkClone);
        }
        else
        {
            pkDest->m_kTempBlendSeqs.Add(m_kTempBlendSeqs.GetAt(ui));
        }
    }

    if (m_spObjectPalette)
    {
        m_spObjectPalette->ProcessClone(kCloning);
    }
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// streaming
//---------------------------------------------------------------------------
bool NiControllerManager::RegisterStreamables(NiStream& kStream)
{
    if (!NiTimeController::RegisterStreamables(kStream))
    {
        return false;
    }

    for (unsigned int ui = 0; ui < m_kSequenceArray.GetSize(); ui++)
    {
        NiControllerSequence* pkSequence = m_kSequenceArray.GetAt(ui);
        if (pkSequence)
            pkSequence->RegisterStreamables(kStream);
    }

    if (m_spObjectPalette)
    {
        m_spObjectPalette->RegisterStreamables(kStream);
    }

    return true;
}
//---------------------------------------------------------------------------
void NiControllerManager::SaveBinary(NiStream& kStream)
{
    NiTimeController::SaveBinary(kStream);

    NiBool bCumulative = m_bCumulative;
    NiStreamSaveBinary(kStream, bCumulative);

    unsigned int uiNumSequences = m_kSequenceArray.GetSize();
    NiStreamSaveBinary(kStream, uiNumSequences);

    for (unsigned int ui = 0; ui < uiNumSequences; ui++)
    {
        NiControllerSequence* pkSequence = m_kSequenceArray.GetAt(ui);
        if (pkSequence)
            kStream.SaveLinkID(pkSequence);
    }

    kStream.SaveLinkID(m_spObjectPalette);
}
//---------------------------------------------------------------------------
NiObject* NiControllerManager::CreateObject()
{
    return new NiControllerManager;
}
//---------------------------------------------------------------------------
void NiControllerManager::LoadBinary(NiStream& kStream)
{
    NiTimeController::LoadBinary(kStream);

    NiBool bCumulative;
    NiStreamLoadBinary(kStream, bCumulative);
    m_bCumulative = (bCumulative != 0);

    kStream.ReadMultipleLinkIDs(); // m_kSequenceArray

    if (kStream.GetFileVersion() >= kStream.GetVersion(10, 1, 0, 104))
    {
        m_spObjectPalette = (NiDefaultAVObjectPalette*)
            kStream.ResolveLinkID();
    }
}
//---------------------------------------------------------------------------
void NiControllerManager::LinkObject(NiStream& kStream)
{
    NiTimeController::LinkObject(kStream);
    
    unsigned int uiNumSequences = kStream.GetNumberOfLinkIDs();
    m_kSequenceArray.SetSize(uiNumSequences);
    for (unsigned int ui = 0; ui < uiNumSequences; ui++)
    {
        NiControllerSequence* pkSequence = (NiControllerSequence*)
            kStream.GetObjectFromLinkID();
        bool bSuccess = AddSequence(pkSequence, NULL, false);
        assert(bSuccess);
    }
}
//---------------------------------------------------------------------------
void NiControllerManager::PostLinkObject(NiStream& kStream)
{
    NiTimeController::PostLinkObject(kStream);

    assert(m_pTarget && NiIsKindOf(NiAVObject, m_pTarget));
    NiAVObject* pkRoot = (NiAVObject*) m_pTarget;
    
    for (unsigned int ui = 0; ui < m_kSequenceArray.GetSize(); ui++)
    {
        NiControllerSequence* pkSequence = m_kSequenceArray.GetAt(ui);
        if (pkSequence)
            pkSequence->StoreTargets(pkRoot);

    }
}
//---------------------------------------------------------------------------
bool NiControllerManager::IsEqual(NiObject* pkObject)
{
    if (!NiTimeController::IsEqual(pkObject))
    {
        return false;
    }

    NiControllerManager* pkManager = (NiControllerManager*) pkObject;

    if (m_kSequenceArray.GetSize() != pkManager->m_kSequenceArray.GetSize())
    {
        return false;
    }


    NiTMapIterator kIter = m_kIndexMap.GetFirstPos();
    while (kIter)
    {
        const char* pcName;
        unsigned int uiIndex0;
        m_kIndexMap.GetNext(kIter, pcName, uiIndex0);

        unsigned int uiIndex1;
        if (!pkManager->m_kIndexMap.GetAt(pcName, uiIndex1))
        {
            return false;
        }
        if (uiIndex0 != uiIndex0)
        {
            return false;
        }
    }

    for (unsigned int ui = 0; ui < m_kSequenceArray.GetSize(); ui++)
    {
        NiControllerSequence* pkSequence0 = m_kSequenceArray.GetAt(ui);
        NiControllerSequence* pkSequence1 = 
            pkManager->m_kSequenceArray.GetAt(ui);
        if(pkSequence0 && pkSequence1)
        {
            if (!pkSequence0->IsEqual(pkSequence1))
                return false;
        }
        else if (pkSequence0 != pkSequence1)
        {
            return false;
        }
    }

    return true;
}
//---------------------------------------------------------------------------
