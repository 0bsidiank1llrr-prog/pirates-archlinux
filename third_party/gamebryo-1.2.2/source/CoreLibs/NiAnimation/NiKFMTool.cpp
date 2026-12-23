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

#include "NiKFMTool.h"
#include <NiStream.h>
#include <NiMath.h>
#include <NiBool.h>

#define MAX_NUM_CHAIN_IDS 1000

const char* g_pcCurrentKFMVersion = "1.2.4";
const float NiKFMTool::MAX_DURATION = -1.0f;
const unsigned int NiKFMTool::SYNC_SEQUENCE_ID_NONE = (unsigned int ) -2;
//---------------------------------------------------------------------------
// Functions for adding components.
//---------------------------------------------------------------------------
NiKFMTool::KFM_RC NiKFMTool::AddSequence(unsigned int uiSequenceID,
    const char* pcName, const char* pcFilename, int iAnimIndex)
{
    // Create sequence.
    Sequence* pkSequence = new Sequence(uiSequenceID, pcName,
        pcFilename, iAnimIndex);

    // Add sequence to map.
    Sequence* pkOldSequence;
    if (m_mapSequences.GetAt(uiSequenceID, pkOldSequence))
    {
        delete pkOldSequence;
    }
    m_mapSequences.SetAt(uiSequenceID, pkSequence);

    return KFM_SUCCESS;
}
//---------------------------------------------------------------------------
NiKFMTool::KFM_RC NiKFMTool::AddTransition(unsigned int uiSrcID,
    unsigned int uiDesID, TransitionType eType, float fDuration)
{
    // Get specified sequence.
    Sequence* pkSequence = GetSequenceFromID(uiSrcID);
    if (!pkSequence)
    {
        return KFM_ERR_SEQUENCE;
    }

    // Create transition.
    Transition* pkTransition;
    if (eType == TYPE_DEFAULT_SYNC)
    {
        pkTransition = m_pkDefaultSyncTrans;
    }
    else if (eType == TYPE_DEFAULT_NONSYNC)
    {
        pkTransition = m_pkDefaultNonSyncTrans;
    }
    else
    {
        pkTransition = new Transition(eType, fDuration);
    }
    

    // Add transition to sequence.
    Transition* pkOldTransition;
    if (pkSequence->GetTransitions().GetAt(uiDesID, pkOldTransition))
    {
        if (pkOldTransition != m_pkDefaultSyncTrans &&
            pkOldTransition != m_pkDefaultNonSyncTrans)
        {
            delete pkOldTransition;
        }
    }
    pkSequence->GetTransitions().SetAt(uiDesID, pkTransition);

    return KFM_SUCCESS;
}
//---------------------------------------------------------------------------
NiKFMTool::KFM_RC NiKFMTool::AddBlendPair(unsigned int uiSrcID,
    unsigned int uiDesID, const char* pcStartKey, const char* pcTargetKey)
{
    // Get specified sequence.
    Sequence* pkSequence = GetSequenceFromID(uiSrcID);
    if (!pkSequence)
    {
        return KFM_ERR_SEQUENCE;
    }

    // Get specified transition.
    Transition* pkTransition = GetTransitionFromID(uiDesID, pkSequence);
    if (!pkTransition)
    {
        return KFM_ERR_TRANSITION;
    }
    else if (pkTransition->GetType() != TYPE_BLEND)
    {
        return KFM_ERR_TRANSITION_TYPE;
    }

    // Check for null pointers.
    if (!pcStartKey && !pcTargetKey)
    {
        return KFM_ERR_NULL_TEXT_KEYS;
    }

    // Add blend pair.
    Transition::BlendPair* pkPair = new Transition::BlendPair(pcStartKey,
        pcTargetKey);
    pkTransition->GetBlendPairs().Add(pkPair);

    return KFM_SUCCESS;
}
//---------------------------------------------------------------------------
NiKFMTool::KFM_RC NiKFMTool::AddSequenceToChain(unsigned int uiSrcID,
    unsigned int uiDesID, unsigned int uiSequenceID, float fDuration)
{
    // Get specified sequence.
    Sequence* pkSequence = GetSequenceFromID(uiSrcID);
    if (!pkSequence)
    {
        return KFM_ERR_SEQUENCE;
    }

    // Get specified transition.
    Transition* pkTransition = GetTransitionFromID(uiDesID, pkSequence);
    if (!pkTransition)
    {
        return KFM_ERR_TRANSITION;
    }
    else if (pkTransition->GetType() != TYPE_CHAIN)
    {
        return KFM_ERR_TRANSITION_TYPE;
    }

    // Add chain info.
    Transition::ChainInfo kInfo(uiSequenceID, fDuration);
    pkTransition->GetChainInfo().Add(kInfo);

    if (!IsValidChainTransition(uiSrcID, uiDesID, pkTransition))
    {
        pkTransition->GetChainInfo().RemoveAt(
            pkTransition->GetChainInfo().GetSize());
        return KFM_ERR_INFINITE_CHAIN;
    }

    return KFM_SUCCESS;
}
//---------------------------------------------------------------------------
NiKFMTool::KFM_RC NiKFMTool::AddSequenceGroup(unsigned int uiGroupID,
    const char* pcName)
{
    // Create Sequence group.
    SequenceGroup* pkGroup = new SequenceGroup(uiGroupID, pcName);

    // Add Sequence group to map.
    SequenceGroup* pkOldGroup;
    if (m_mapSequenceGroups.GetAt(uiGroupID, pkOldGroup))
    {
        delete pkOldGroup;
    }
    m_mapSequenceGroups.SetAt(uiGroupID, pkGroup);

    return KFM_SUCCESS;
}
//---------------------------------------------------------------------------
NiKFMTool::KFM_RC NiKFMTool::AddSequenceToGroup(unsigned int uiGroupID,
    unsigned int uiSequenceID, int iPriority, float fWeight,
    float fEaseInTime, float fEaseOutTime, 
    unsigned int uiSynchronizeToSequence)
{
    // Get specified group.
    SequenceGroup* pkGroup = GetSequenceGroupFromID(uiGroupID);
    if (!pkGroup)
    {
        return KFM_ERR_SEQUENCE_GROUP;
    }

    SequenceGroup::SequenceInfo kInfo(uiSequenceID, iPriority, fWeight,
        fEaseInTime, fEaseOutTime, uiSynchronizeToSequence);
    pkGroup->GetSequenceInfo().Add(kInfo);

    return KFM_SUCCESS;
}
//---------------------------------------------------------------------------
// Functions for updating components.
//---------------------------------------------------------------------------
NiKFMTool::KFM_RC NiKFMTool::UpdateSequence(unsigned int uiSequenceID,
    const char* pcName, const char* pcFilename, int iAnimIndex)
{
    // Get specified sequence.
    Sequence* pkSequence = GetSequenceFromID(uiSequenceID);
    if (!pkSequence)
    {
        return KFM_ERR_SEQUENCE;
    }

    // Update data.
    pkSequence->SetName(pcName);
    pkSequence->SetFilename(pcFilename);
    pkSequence->SetAnimIndex(iAnimIndex);

    return KFM_SUCCESS;
}
//---------------------------------------------------------------------------
NiKFMTool::KFM_RC NiKFMTool::UpdateTransition(unsigned int uiSrcID,
    unsigned int uiDesID, TransitionType eType, float fDuration)
{
    // Get specified sequence.
    Sequence* pkSequence = GetSequenceFromID(uiSrcID);
    if (!pkSequence)
    {
        return KFM_ERR_SEQUENCE;
    }

    // Get specified transition.
    Transition* pkTransition = GetTransitionFromID(uiDesID, pkSequence);
    if (!pkTransition)
    {
        return KFM_ERR_TRANSITION;
    }

    // Update data.
    if (pkTransition->GetStoredType() != eType)
    {
        if (eType == TYPE_DEFAULT_SYNC)
        {
            if (pkTransition != m_pkDefaultSyncTrans &&
                pkTransition != m_pkDefaultNonSyncTrans)
            {
                delete pkTransition;
            }
            pkTransition = m_pkDefaultSyncTrans;
            pkSequence->GetTransitions().SetAt(uiDesID, pkTransition);
        }
        else if (eType == TYPE_DEFAULT_NONSYNC)
        {
            if (pkTransition != m_pkDefaultSyncTrans &&
                pkTransition != m_pkDefaultNonSyncTrans)
            {
                delete pkTransition;
            }
            pkTransition = m_pkDefaultNonSyncTrans;
            pkSequence->GetTransitions().SetAt(uiDesID, pkTransition);
        }
        else
        {
            if (pkTransition == m_pkDefaultSyncTrans ||
                pkTransition == m_pkDefaultNonSyncTrans)
            {
                pkTransition = 
                    new Transition(eType, pkTransition->GetDuration());

                pkSequence->GetTransitions().SetAt(uiDesID, pkTransition);
            }
            else
            {
                pkTransition->m_eType = eType;
            }
        }
    }

    // Duration set only if not going to a sync or nonsync
    if (eType != TYPE_DEFAULT_SYNC && eType != TYPE_DEFAULT_NONSYNC)
    {
        pkTransition->SetDuration(fDuration);
    }

    return KFM_SUCCESS;
}
//---------------------------------------------------------------------------
NiKFMTool::KFM_RC NiKFMTool::UpdateSequenceID(unsigned int uiOldID,
    unsigned int uiNewID)
{
    // Get specified sequence.
    Sequence* pkSequence = GetSequenceFromID(uiOldID);
    if (!pkSequence)
    {
        return KFM_ERR_SEQUENCE;
    }

    // Remove sequence and add it again with new event code.
    m_mapSequences.RemoveAt(uiOldID);
    pkSequence->SetSequenceID(uiNewID);
    m_mapSequences.SetAt(uiNewID, pkSequence);

     // Update all transitions that contain the sequence.
    UpdateTransitionsContainingSequence(uiOldID, uiNewID);

    // Update all sequence groups that contain the sequence.
    UpdateSequenceGroupsContainingSequence(uiOldID, uiNewID);

    return KFM_SUCCESS;
}
//---------------------------------------------------------------------------
void NiKFMTool::UpdateTransitionsContainingSequence(unsigned int uiOldID,
    unsigned int uiNewID)
{
    unsigned int uiSrcID;
    Sequence* pkSequence;
    NiTMapIterator spos = m_mapSequences.GetFirstPos();
    while (spos)
    {
        m_mapSequences.GetNext(spos, uiSrcID, pkSequence);

        unsigned int uiDesID;
        Transition* pkTransition;
        NiTMapIterator tpos = pkSequence->GetTransitions().GetFirstPos();
        while (tpos)
        {
            pkSequence->GetTransitions().GetNext(tpos, uiDesID,
                pkTransition);

            if (uiDesID == uiOldID)
            {
                pkSequence->GetTransitions().RemoveAt(uiOldID);
                pkSequence->GetTransitions().SetAt(uiNewID, pkTransition);
            }

            for (unsigned int ui=0;
                ui < pkTransition->GetChainInfo().GetSize(); ui++)
            {
                Transition::ChainInfo& kChainInfo =
                    pkTransition->GetChainInfo().GetAt(ui);
                
                if (kChainInfo.GetSequenceID() == uiOldID)
                {
                    kChainInfo.SetSequenceID(uiNewID);
                }
            }
        }
    }
}
//---------------------------------------------------------------------------
void NiKFMTool::UpdateSequenceGroupsContainingSequence(unsigned int uiOldID,
    unsigned int uiNewID)
{
    unsigned int uiGroupID;
    SequenceGroup* pkGroup;
    NiTMapIterator pos = m_mapSequenceGroups.GetFirstPos();
    while (pos)
    {
        m_mapSequenceGroups.GetNext(pos, uiGroupID, pkGroup);

        for (unsigned int ui = 0; ui < pkGroup->GetSequenceInfo().GetSize();
            ui++)
        {
            if (pkGroup->GetSequenceInfo().GetAt(ui).GetSequenceID() ==
                uiOldID)
            {
                pkGroup->GetSequenceInfo().GetAt(ui).SetSequenceID(uiNewID);
            }

            if (pkGroup->GetSequenceInfo().GetAt(ui)
                .GetSynchronizeSequenceID() == uiOldID)
            {
                pkGroup->GetSequenceInfo().GetAt(ui).SetSynchronizeSequenceID(
                    uiNewID);
            }
        }
    }
}
//---------------------------------------------------------------------------
NiKFMTool::KFM_RC NiKFMTool::UpdateGroupID(unsigned int uiOldID,
    unsigned int uiNewID)
{
    // Get specified layer group.
    SequenceGroup* pkGroup = GetSequenceGroupFromID(uiOldID);
    if (!pkGroup)
    {
        return KFM_ERR_SEQUENCE_GROUP;
    }

    // Remove sequence group and add it again with the new ID.
    m_mapSequenceGroups.RemoveAt(uiOldID);
    pkGroup->SetGroupID(uiNewID);
    m_mapSequenceGroups.SetAt(uiNewID, pkGroup);

    return KFM_SUCCESS;
}
//---------------------------------------------------------------------------
// Functions for removing components.
//---------------------------------------------------------------------------
NiKFMTool::KFM_RC NiKFMTool::RemoveSequence(unsigned int uiSequenceID)
{
    // Get specified sequence.
    Sequence* pkSequence = GetSequenceFromID(uiSequenceID);
    if (!pkSequence)
    {
        return KFM_ERR_SEQUENCE;
    }

    // Remove sequence and delete object.
    m_mapSequences.RemoveAt(uiSequenceID);
    delete pkSequence;

    // Remove all transitions that contain the deleted sequence.
    RemoveTransitionsContainingSequence(uiSequenceID);

    // Remove the deleted sequence from all sequence groups.
    RemoveSequenceFromSequenceGroups(uiSequenceID);

    return KFM_SUCCESS;
}
//---------------------------------------------------------------------------
void NiKFMTool::RemoveTransitionsContainingSequence(
    unsigned int uiSequenceID)
{
    unsigned int uiSrcID;
    Sequence* pkSequence;
    NiTMapIterator spos = m_mapSequences.GetFirstPos();
    while (spos)
    {
        m_mapSequences.GetNext(spos, uiSrcID, pkSequence);

        unsigned int uiDesID;
        Transition* pkTransition;
        NiTMapIterator tpos = pkSequence->GetTransitions().GetFirstPos();
        while (tpos)
        {
            pkSequence->GetTransitions().GetNext(tpos, uiDesID,
                pkTransition);

            if (uiSrcID == uiSequenceID || uiDesID == uiSequenceID)
            {
                pkSequence->GetTransitions().RemoveAt(uiDesID);
                if (pkTransition != m_pkDefaultSyncTrans &&
                    pkTransition != m_pkDefaultNonSyncTrans)
                {
                    delete pkTransition;
                }
            }
            else if (pkTransition->GetType() == TYPE_CHAIN)
            {
                for (unsigned int ui = 0;
                    ui < pkTransition->GetChainInfo().GetSize(); ui++)
                {
                    if (pkTransition->GetChainInfo().GetAt(ui).GetSequenceID()
                        == uiSequenceID)
                    {
                        pkSequence->GetTransitions().RemoveAt(uiDesID);
                        if (pkTransition != m_pkDefaultSyncTrans &&
                            pkTransition != m_pkDefaultNonSyncTrans)
                        {
                            delete pkTransition;
                        }
                        break;
                    }
                }
            }
        }
    }
}
//---------------------------------------------------------------------------
void NiKFMTool::RemoveSequenceFromSequenceGroups(unsigned int uiSequenceID)
{
    unsigned int uiGroupID;
    SequenceGroup* pkGroup;
    NiTMapIterator pos = m_mapSequenceGroups.GetFirstPos();
    while (pos)
    {
        m_mapSequenceGroups.GetNext(pos, uiGroupID, pkGroup);

        for (unsigned int ui = 0; ui < pkGroup->GetSequenceInfo().GetSize();
            ui++)
        {
            if (pkGroup->GetSequenceInfo().GetAt(ui).GetSequenceID() ==
                uiSequenceID)
            {
                pkGroup->GetSequenceInfo().RemoveAt(ui);
                break;
            }
        }
    }
}
//---------------------------------------------------------------------------
NiKFMTool::KFM_RC NiKFMTool::RemoveTransition(unsigned int uiSrcID,
    unsigned int uiDesID)
{
    // Get specified sequence.
    Sequence* pkSequence = GetSequenceFromID(uiSrcID);
    if (!pkSequence)
    {
        return KFM_ERR_SEQUENCE;
    }

    // Get specified transition.
    Transition* pkTransition = GetTransitionFromID(uiDesID, pkSequence);
    if (!pkTransition)
    {
        return KFM_ERR_TRANSITION;
    }

    // Remove transition and delete object.
    pkSequence->GetTransitions().RemoveAt(uiDesID);
    if (pkTransition != m_pkDefaultSyncTrans &&
        pkTransition != m_pkDefaultNonSyncTrans)
    {
        delete pkTransition;
    }

    return KFM_SUCCESS;
}
//---------------------------------------------------------------------------
NiKFMTool::KFM_RC NiKFMTool::RemoveBlendPair(unsigned int uiSrcID,
    unsigned int uiDesID, const char* pcStartKey, const char* pcTargetKey)
{
    // Get specified sequence.
    Sequence* pkSequence = GetSequenceFromID(uiSrcID);
    if (!pkSequence)
    {
        return KFM_ERR_SEQUENCE;
    }

    // Get specified transition.
    Transition* pkTransition = GetTransitionFromID(uiDesID, pkSequence);
    if (!pkTransition)
    {
        return KFM_ERR_TRANSITION;
    }

    // Check for null pointers.
    if (!pcStartKey && !pcTargetKey)
    {
        return KFM_ERR_NULL_TEXT_KEYS;
    }

    bool bFound = false;
    for (unsigned int ui = 0; ui < pkTransition->GetBlendPairs().GetSize();
        ui++)
    {
        Transition::BlendPair* pkPair = pkTransition->GetBlendPairs().GetAt(
            ui);
        assert(pkPair);

        bool bStartSame = false;
        if ((!pkPair->GetStartKey() && !pcStartKey) ||
            (pkPair->GetStartKey() && pcStartKey && 
                strcmp(pkPair->GetStartKey(), pcStartKey) == 0))
        {
            bStartSame = true;
        }

        bool bTargetSame = false;
        if ((!pkPair->GetTargetKey() && !pcTargetKey) ||
            (pkPair->GetTargetKey() && pcTargetKey && 
                strcmp(pkPair->GetTargetKey(), pcTargetKey) == 0))
        {
            bTargetSame = true;
        }

        if (bStartSame && bTargetSame)
        {
            pkTransition->GetBlendPairs().RemoveAt(ui);
            delete pkPair;
            bFound = true;
            break;
        }
    }

    if (!bFound)
    {
        return KFM_ERR_BLEND_PAIR;
    }

    return KFM_SUCCESS;
}
//---------------------------------------------------------------------------
NiKFMTool::KFM_RC NiKFMTool::RemoveAllBlendPairs(unsigned int uiSrcID,
    unsigned int uiDesID)
{
    // Get specified sequence.
    Sequence* pkSequence = GetSequenceFromID(uiSrcID);
    if (!pkSequence)
    {
        return KFM_ERR_SEQUENCE;
    }

    // Get specified transition.
    Transition* pkTransition = GetTransitionFromID(uiDesID, pkSequence);
    if (!pkTransition)
    {
        return KFM_ERR_TRANSITION;
    }

    pkTransition->ClearBlendPairs();

    return KFM_SUCCESS;
}
//---------------------------------------------------------------------------
NiKFMTool::KFM_RC NiKFMTool::RemoveSequenceFromChain(unsigned int uiSrcID,
    unsigned int uiDesID, unsigned int uiSequenceID)
{
    // Get specified sequence.
    Sequence* pkSequence = GetSequenceFromID(uiSrcID);
    if (!pkSequence)
    {
        return KFM_ERR_SEQUENCE;
    }

    // Get specified transition.
    Transition* pkTransition = GetTransitionFromID(uiDesID, pkSequence);
    if (!pkTransition)
    {
        return KFM_ERR_TRANSITION;
    }

    bool bFound = false;
    for (unsigned int ui = 0; ui < pkTransition->GetChainInfo().GetSize();
        ui++)
    {
        unsigned int uiID = pkTransition->GetChainInfo().GetAt(ui)
            .GetSequenceID();

        if (uiID == uiSequenceID)
        {
            pkTransition->GetChainInfo().OrderedRemoveAt(ui);
            bFound = true;
            break;
        }
    }

    if (!bFound)
    {
        return KFM_ERR_CHAIN_SEQUENCE;
    }

    return KFM_SUCCESS;
}
//---------------------------------------------------------------------------
NiKFMTool::KFM_RC NiKFMTool::RemoveAllSequencesFromChain(unsigned int uiSrcID,
    unsigned int uiDesID)
{
    // Get specified sequence.
    Sequence* pkSequence = GetSequenceFromID(uiSrcID);
    if (!pkSequence)
    {
        return KFM_ERR_SEQUENCE;
    }

    // Get specified transition.
    Transition* pkTransition = GetTransitionFromID(uiDesID, pkSequence);
    if (!pkTransition)
    {
        return KFM_ERR_TRANSITION;
    }

    pkTransition->ClearChainInfo();

    return KFM_SUCCESS;
}
//---------------------------------------------------------------------------
NiKFMTool::KFM_RC NiKFMTool::RemoveSequenceGroup(unsigned int uiGroupID)
{
    // Get specified sequence group.
    SequenceGroup* pkGroup = GetSequenceGroupFromID(uiGroupID);
    if (!pkGroup)
    {
        return KFM_ERR_SEQUENCE_GROUP;
    }

    // Remove sequence group and delete object.
    m_mapSequenceGroups.RemoveAt(uiGroupID);
    delete pkGroup;

    return KFM_SUCCESS;
}
//---------------------------------------------------------------------------
NiKFMTool::KFM_RC NiKFMTool::RemoveSequenceFromGroup(unsigned int uiGroupID,
    unsigned int uiSequenceID)
{
    // Get specified sequence group.
    SequenceGroup* pkGroup = GetSequenceGroupFromID(uiGroupID);
    if (!pkGroup)
    {
        return KFM_ERR_SEQUENCE_GROUP;
    }

    // Remove sequence from group.
    for (unsigned int ui = 0; ui < pkGroup->GetSequenceInfo().GetSize(); ui++)
    {
        if (pkGroup->GetSequenceInfo().GetAt(ui).GetSequenceID() ==
            uiSequenceID)
        {
            pkGroup->GetSequenceInfo().RemoveAt(ui);
            break;
        }
    }

    return KFM_SUCCESS;
}
//---------------------------------------------------------------------------
NiKFMTool::KFM_RC NiKFMTool::RemoveAllSequencesFromGroup(
    unsigned int uiGroupID)
{
    // Get specified sequence group.
    SequenceGroup* pkGroup = GetSequenceGroupFromID(uiGroupID);
    if (!pkGroup)
    {
        return KFM_ERR_SEQUENCE_GROUP;
    }

    // Remove all sequences from group.
    pkGroup->GetSequenceInfo().RemoveAll();

    return KFM_SUCCESS;
}
//---------------------------------------------------------------------------
// Functions for retrieving identifier codes.
//---------------------------------------------------------------------------
void NiKFMTool::GetSequenceIDs(unsigned int*& puiSequenceIDs,
    unsigned int& uiNumIDs) const
{
    // Get number of IDs.
    uiNumIDs = m_mapSequences.GetCount();

    if (uiNumIDs == 0)
    {
        puiSequenceIDs = NULL;
        return;
    }

    // Retrieve sequence IDs.
    puiSequenceIDs = new unsigned int[uiNumIDs];
    unsigned int ui = 0;
    NiTMapIterator pos = m_mapSequences.GetFirstPos();
    while (pos)
    {
        unsigned int uiID;
        Sequence* pkSequence;
        m_mapSequences.GetNext(pos, uiID, pkSequence);
        puiSequenceIDs[ui++] = uiID;
    }
}
//---------------------------------------------------------------------------
void NiKFMTool::GetGroupIDs(unsigned int*& puiGroupIDs,
    unsigned int& uiNumIDs) const
{
    // Get number of codes.
    uiNumIDs = m_mapSequenceGroups.GetCount();

    if (uiNumIDs == 0)
    {
        puiGroupIDs = NULL;
        return;
    }

    // Retrieve group IDs.
    puiGroupIDs = new unsigned int[uiNumIDs];
    unsigned int ui = 0;
    NiTMapIterator pos = m_mapSequenceGroups.GetFirstPos();
    while (pos)
    {
        unsigned int uiGroupID;
        SequenceGroup* pkGroup;
        m_mapSequenceGroups.GetNext(pos, uiGroupID, pkGroup);
        puiGroupIDs[ui++] = uiGroupID;
    }
}
//---------------------------------------------------------------------------
unsigned int NiKFMTool::FindUnusedSequenceID() const
{
    if (m_mapSequences.GetCount() == 0)
    {
        return 0;
    }

    unsigned int uiTryNumber = 0;
    bool bKeepGoing = true;
    while (bKeepGoing && uiTryNumber < 60000)
    {
        bool bFoundMatch = false;
        NiTMapIterator pos = m_mapSequences.GetFirstPos();
        while (pos != NULL && !bFoundMatch)
        {
            unsigned int uiID;
            Sequence* pkSeq;
            m_mapSequences.GetNext(pos, uiID, pkSeq);
            if (uiID == uiTryNumber)
                bFoundMatch = true;
        }

        if (!bFoundMatch)
            return uiTryNumber;
        else
            uiTryNumber++;
    }

    return (unsigned int) -1;
}
//---------------------------------------------------------------------------
unsigned int NiKFMTool::FindUnusedGroupID() const
{
    if (m_mapSequenceGroups.GetCount() == 0)
    {
        return 0;
    }

    unsigned int uiTryNumber = 0;
    bool bKeepGoing = true;
    while (bKeepGoing && uiTryNumber < 60000)
    {
        bool bFoundMatch = false;
        NiTMapIterator pos = m_mapSequenceGroups.GetFirstPos();
        while (pos != NULL && !bFoundMatch)
        {
            unsigned int uiGroupID;
            SequenceGroup* pkGroup;
            m_mapSequenceGroups.GetNext(pos, uiGroupID, pkGroup);
            if (uiGroupID == uiTryNumber)
                bFoundMatch = true;
        }

        if (!bFoundMatch)
            return uiTryNumber;
        else
            uiTryNumber++;
    }

    return (unsigned int) -1;
}
//---------------------------------------------------------------------------
bool NiKFMTool::IsValidChainTransition(unsigned int uiSrcID,
    unsigned int uiDesID, Transition* pkTransition)
{
    NiTSet<unsigned int> kChainIDs;
    GatherChainIDs(uiSrcID, uiDesID, pkTransition, kChainIDs);
    if (kChainIDs.GetSize() > MAX_NUM_CHAIN_IDS)
    {
        // No chain should have MAX_NUM_CHAIN_IDS entries.
        return false;
    }

    return true;
}
//---------------------------------------------------------------------------
// Functions for getting fully qualified paths.
//---------------------------------------------------------------------------
const char* NiKFMTool::GetFullModelPath()
{
    if (m_pcModelPath)
    {
        if (strstr(m_pcModelPath, ":") ||
            strncmp(m_pcModelPath, "\\\\", 2) == 0)
        {
            // m_pcModelPath is already an absolute path; just return it.
            return m_pcModelPath;
        }
        else if (m_pcBaseKFMPath)
        {
            // Construct and return an absolute path.
            return ConstructAbsolutePath(m_pcModelPath, m_pcBaseKFMPath);
        }
    }

    return NULL;
}
//---------------------------------------------------------------------------
const char* NiKFMTool::GetFullKFFilename(unsigned int uiSequenceID)
{
    Sequence* pkSequence = GetSequenceFromID(uiSequenceID);
    if (!pkSequence)
    {
        return NULL;
    }

    if (pkSequence->GetFilename())
    {
        if (strstr(pkSequence->GetFilename(), ":") ||
            strncmp(pkSequence->GetFilename(), "\\\\", 2) == 0)
        {
            // The filename is already an absolute path; just return it.
            return pkSequence->GetFilename();
        }
        else if (m_pcBaseKFMPath)
        {
            // Construct and return an absolute path.
            return ConstructAbsolutePath(pkSequence->GetFilename(),
                m_pcBaseKFMPath);
        }
    }

    return NULL;
}
//---------------------------------------------------------------------------
// Internal protected functions.
//---------------------------------------------------------------------------
void NiKFMTool::GatherChainIDs(unsigned int uiSrcID, unsigned int uiDesID,
    Transition* pkTransition, NiTSet<unsigned int>& kChainIDs)
{
    if (pkTransition->GetType() != TYPE_CHAIN)
    {
        return;
    }

    if (kChainIDs.GetSize() > MAX_NUM_CHAIN_IDS)
    {
        return;
    }

    unsigned int uiChainCount = pkTransition->GetChainInfo().GetSize();
    if (uiChainCount == 0)
    {
        return;
    }

    kChainIDs.Add(uiSrcID);
    for (unsigned int ui = 0; ui < uiChainCount; ui++)
    {
        unsigned int uiDesID = pkTransition->GetChainInfo().GetAt(ui)
            .GetSequenceID();
        Transition* pkTempTrans = GetTransition(uiSrcID, uiDesID);
        if (pkTempTrans && pkTempTrans->GetType() == TYPE_CHAIN)
        {
            GatherChainIDs(uiSrcID, uiDesID, pkTempTrans, kChainIDs);
        }
        else
        {
            kChainIDs.Add(uiDesID);
        }
        uiSrcID = uiDesID;
    }
    kChainIDs.Add(uiDesID);
}
//---------------------------------------------------------------------------
const char* NiKFMTool::ConstructAbsolutePath(const char* pcRelativePath,
    const char* pcBasePath)
{
    // This function will allocate m_pcFullPathBuffer, deleting the previous
    // contents.

    assert(pcRelativePath && pcBasePath);

    delete[] m_pcFullPathBuffer;

    unsigned int uiBaseLen = strlen(pcBasePath);
    unsigned int uiRelLen = strlen(pcRelativePath);

    if (uiBaseLen == 0)
    {
        unsigned int uiLen = uiRelLen + 1;
        m_pcFullPathBuffer = new char[uiLen];
        strcpy(m_pcFullPathBuffer, pcRelativePath);
    }
    else
    {
        unsigned int uiLen = uiBaseLen + uiRelLen + 2;
        m_pcFullPathBuffer = new char[uiLen];

        // concatenate relative path to the base path and insert a slash
        // in between both.
        strcpy(m_pcFullPathBuffer, pcBasePath);
        char c = m_pcFullPathBuffer[uiBaseLen - 1];
        if (c != '\\' && c != '/')
        {
#ifdef PS2
            m_pcFullPathBuffer[uiBaseLen] = '/';
#else
            m_pcFullPathBuffer[uiBaseLen] = '\\';
#endif
        }
        else
        {
            uiBaseLen--;
        }
        m_pcFullPathBuffer[uiBaseLen + 1] = 0;
        strcat(m_pcFullPathBuffer, pcRelativePath);
    }

    return m_pcFullPathBuffer;
}
//---------------------------------------------------------------------------
void NiKFMTool::ConvertRelativePaths(const char* pcNewBaseKFMPath)
{
    char acNewBaseKFMPath[NI_MAX_PATH];
    if (pcNewBaseKFMPath)
    {
        strcpy(acNewBaseKFMPath, pcNewBaseKFMPath);
    }
    else
    {
        assert(m_pcBaseKFMPath);
        strcpy(acNewBaseKFMPath, m_pcBaseKFMPath);
    }

    char* pcFullModelPath = (char *)GetFullModelPath();
    char* pcPtr = NULL;
    unsigned int uiCount = 0;
    bool bAbsolutePath = false;
    do
    {
        pcPtr = strstr(pcFullModelPath, acNewBaseKFMPath);
        if (!pcPtr)
        {
            pcPtr = strrchr(acNewBaseKFMPath, '\\');
            if (pcPtr && strlen(pcPtr) == 1)
            {
                *pcPtr = '\0';
                pcPtr = strrchr(acNewBaseKFMPath, '\\');
            }
            if (!pcPtr)
            {
                // Reached end of path.
                bAbsolutePath = true;
                break;
            }
            pcPtr++;
            *pcPtr = '\0';
            pcPtr = NULL;
            uiCount++;
        }
    }
    while(!pcPtr);

    char acModelPath[NI_MAX_PATH];
    if (bAbsolutePath)
    {
        strcpy(acModelPath, pcFullModelPath);
    }
    else
    {
        acModelPath[0] = '\0';
        for (unsigned int ui = 0; ui < uiCount; ui++)
        {
            strcat(acModelPath, "..\\");
        }
        strcat(acModelPath, pcFullModelPath + strlen(acNewBaseKFMPath));
    }
    SetModelPath(acModelPath);

    NiTMapIterator pos = m_mapSequences.GetFirstPos();
    while (pos)
    {
        unsigned int uiSequenceID;
        Sequence* pkSequence;
        m_mapSequences.GetNext(pos, uiSequenceID, pkSequence);

        if (pcNewBaseKFMPath)
        {
            strcpy(acNewBaseKFMPath, pcNewBaseKFMPath);
        }
        else
        {
            strcpy(acNewBaseKFMPath, m_pcBaseKFMPath);
        }

        char* pcFullKFPath = (char*)GetFullKFFilename(uiSequenceID);
        pcPtr = NULL;
        uiCount = 0;
        bAbsolutePath = false;
        do
        {
            pcPtr = strstr(pcFullKFPath, acNewBaseKFMPath);
            if (!pcPtr)
            {
                pcPtr = strrchr(acNewBaseKFMPath, '\\');
                if (pcPtr && strlen(pcPtr) == 1)
                {
                    *pcPtr = '\0';
                    pcPtr = strrchr(acNewBaseKFMPath, '\\');
                }
                if (!pcPtr)
                {
                    // Reached end of path.
                    bAbsolutePath = true;
                    break;
                }
                pcPtr++;
                *pcPtr = '\0';
                pcPtr = NULL;
                uiCount++;
            }
        }
        while(!pcPtr);

        char acKFPath[NI_MAX_PATH];
        if (bAbsolutePath)
        {
            strcpy(acKFPath, pcFullKFPath);
        }
        else
        {
            acKFPath[0] = '\0';
            for (unsigned int ui = 0; ui < uiCount; ui++)
            {
                strcat(acKFPath, "..\\");
            }
            strcat(acKFPath, pcFullKFPath + strlen(acNewBaseKFMPath));
        }
        pkSequence->SetFilename(acKFPath);
    }

    if (pcNewBaseKFMPath)
    {
        SetBaseKFMPath(pcNewBaseKFMPath);
    }
}
//---------------------------------------------------------------------------
// Functions for streaming data to a file.
//---------------------------------------------------------------------------
NiKFMTool::KFM_RC NiKFMTool::LoadFile(const char* pcFilename)
{
    char acStdFilename[NI_MAX_PATH];
    strcpy(acStdFilename, pcFilename);
    NiStandardizeFilePath(acStdFilename);

    // Load file.
    NiFile* pkFile = NiFile::GetFile(acStdFilename,  NiFile::READ_ONLY);
    if (!pkFile || !(*pkFile))
    {
        delete pkFile;
        return KFM_ERR_FILE_IO;
    }

    // Read file header.
    char acBuf[256];
    pkFile->GetLine(acBuf, 256);
    char acVersion[6];
    unsigned int uiVersionEnd = 3;
    bool bAnImmerseFile = false;
    bool bBinary = false;
    if (strncmp(acBuf, ";Gamebryo KFM File Version ", 27) == 0)
    {
        if (strlen(acBuf) > 32)
        {
            if (acBuf[32] == 'b')
            {
                bBinary = true;
                uiVersionEnd = 5;
            }
        }
        else if (strlen(acBuf) > 30)
        {
            if (acBuf[30] == 'b')
            {
                bBinary = true;
            }
        }
        strncpy(acVersion, &acBuf[27], uiVersionEnd);
    }
    else if (strncmp(acBuf, ";AnImmerse Version ", 19) == 0)
    {
        strncpy(acVersion, &acBuf[19], 3);
        bAnImmerseFile = true;
    }
    else
    {
        delete pkFile;
        return KFM_ERR_FILE_VERSION;
    }
    acVersion[uiVersionEnd] = '\0';

    // Check version.
    bool bOldVersion = false;
    unsigned int uiVersion = NiStream::GetVersionFromString(acVersion);
    if (bAnImmerseFile && (uiVersion < NiStream::GetVersion(1, 1, 0, 0) ||
        uiVersion > NiStream::GetVersion(5, 0, 0, 0)))
    {
        delete pkFile;
        return KFM_ERR_FILE_VERSION;
    }
    else if (!bAnImmerseFile)
    {
        if (uiVersion < NiStream::GetVersion(1, 2, 0, 0))
        {
            bOldVersion = true;
        }
        else if (uiVersion > NiStream::GetVersionFromString(
            g_pcCurrentKFMVersion))
        {
            delete pkFile;
            return KFM_ERR_FILE_VERSION;
        }
    }

    // Store base KFM path.
    char* pcPtr = strrchr(acStdFilename, '\\');
    if (pcPtr)
    {
        pcPtr++;
        *pcPtr = '\0';
        SetBaseKFMPath(acStdFilename);
    }
    else
    {
        SetBaseKFMPath(NULL);
    }

    KFM_RC eResult;
    if (bAnImmerseFile || bOldVersion)
    {
        eResult = ReadOldVersionAscii(*pkFile, uiVersion, bAnImmerseFile);
    }
    else if (bBinary)
    {
        eResult = ReadBinary(*pkFile, uiVersion);
    }
    else
    {
        eResult = ReadAscii(*pkFile, uiVersion);
    }

    delete pkFile;
    return eResult;
}
//---------------------------------------------------------------------------
NiKFMTool::KFM_RC NiKFMTool::SaveFile(const char* pcFilename, bool bUseBinary)
{
    char acStdFilename[NI_MAX_PATH];
    strcpy(acStdFilename, pcFilename);
    NiStandardizeFilePath(acStdFilename);

    // Create file.
    NiFile* pkFile = NiFile::GetFile(acStdFilename,  NiFile::WRITE_ONLY);
    if (!pkFile || !(*pkFile))
    {
        delete pkFile;
        return KFM_ERR_FILE_IO;
    }

    // Write file header.
    char acBuf[255];
    sprintf(acBuf, ";Gamebryo KFM File Version %s%s\n",
        g_pcCurrentKFMVersion, bUseBinary ? "b" : "a");
    pkFile->Write(acBuf, strlen(acBuf));

    // Convert relative paths.
    char* pcPtr = strrchr(acStdFilename, '\\');
    if (pcPtr)
    {
        pcPtr++;
        *pcPtr = '\0';
        if (!m_pcBaseKFMPath)
        {
            SetBaseKFMPath(acStdFilename);
        }
        ConvertRelativePaths(acStdFilename);
    
    }

    KFM_RC eResult;
    if (bUseBinary)
    {
        eResult = WriteBinary(*pkFile);
    }
    else
    {
        eResult = WriteAscii(*pkFile);
    }

    delete pkFile;
    return eResult;
}
//---------------------------------------------------------------------------
NiKFMTool::KFM_RC NiKFMTool::WriteBinary(NiFile& kFile)
{
    SaveCString(kFile, m_pcModelPath);
    SaveCString(kFile, m_pcModelRoot);

    // Save default transition settings.
    NiBinaryStreamSaveEnum(kFile, m_pkDefaultSyncTrans->m_eType);
    NiBinaryStreamSaveEnum(kFile, m_pkDefaultNonSyncTrans->m_eType);
    NiStreamSaveBinary(kFile, m_pkDefaultSyncTrans->m_fDuration);
    NiStreamSaveBinary(kFile, m_pkDefaultNonSyncTrans->m_fDuration);

    // Save sequences.
    unsigned int uiNumSequences = m_mapSequences.GetCount();
    NiStreamSaveBinary(kFile, uiNumSequences);
    NiTMapIterator spos = m_mapSequences.GetFirstPos();
    while (spos)
    {
        unsigned int uiSrcID;
        Sequence* pkSequence;
        m_mapSequences.GetNext(spos, uiSrcID, pkSequence);

        NiStreamSaveBinary(kFile, pkSequence->m_uiSequenceID);
        SaveCString(kFile, pkSequence->m_pcName);
        SaveCString(kFile, pkSequence->m_pcFilename);
        NiStreamSaveBinary(kFile, pkSequence->m_iAnimIndex);

        // Save transitions.
        unsigned int uiNumTransitions =
            pkSequence->m_mapTransitions.GetCount();
        NiStreamSaveBinary(kFile, uiNumTransitions);
        unsigned int uiDesID;
        Transition* pkTransition;
        NiTMapIterator tpos = pkSequence->m_mapTransitions.GetFirstPos();
        while (tpos)
        {
            pkSequence->m_mapTransitions.GetNext(tpos, uiDesID,
                pkTransition);

            NiStreamSaveBinary(kFile, uiDesID);

            TransitionType eStoredType = pkTransition->GetStoredType();
            NiBinaryStreamSaveEnum(kFile, eStoredType);

            if (eStoredType != TYPE_DEFAULT_SYNC &&
                eStoredType != TYPE_DEFAULT_NONSYNC)
            {
                NiStreamSaveBinary(kFile, pkTransition->m_fDuration);

                unsigned int uiNumBlendPairs =
                    pkTransition->m_aBlendPairs.GetSize();
                NiStreamSaveBinary(kFile, uiNumBlendPairs);
                unsigned int ui;
                for (ui = 0; ui < uiNumBlendPairs; ui++)
                {
                    Transition::BlendPair* pkPair =
                        pkTransition->m_aBlendPairs.GetAt(ui);
                    SaveCString(kFile, pkPair->m_pcStartKey);
                    SaveCString(kFile, pkPair->m_pcTargetKey);
                }

                unsigned int uiNumChainSequences =
                    pkTransition->m_aChainInfo.GetSize();
                NiStreamSaveBinary(kFile, uiNumChainSequences);
                for (ui = 0; ui < uiNumChainSequences; ui++)
                {
                    Transition::ChainInfo& kInfo =
                        pkTransition->m_aChainInfo.GetAt(ui);
                    NiStreamSaveBinary(kFile, kInfo.m_uiSequenceID);
                    NiStreamSaveBinary(kFile, kInfo.m_fDuration);
                }
            }
        }
    }

    // Save sequence groups.
    unsigned int uiNumSequenceGroups = m_mapSequenceGroups.GetCount();
    NiStreamSaveBinary(kFile, uiNumSequenceGroups);
    NiTMapIterator gpos = m_mapSequenceGroups.GetFirstPos();
    while (gpos)
    {
        unsigned int uiGroupID;
        SequenceGroup* pkGroup;
        m_mapSequenceGroups.GetNext(gpos, uiGroupID, pkGroup);

        NiStreamSaveBinary(kFile, pkGroup->m_uiGroupID);
        SaveCString(kFile, pkGroup->m_pcName);

        unsigned int uiNumSequences = pkGroup->m_aSequenceInfo.GetSize();
        NiStreamSaveBinary(kFile, uiNumSequences);
        for (unsigned int ui = 0; ui < uiNumSequences; ui++)
        {
            SequenceGroup::SequenceInfo& kInfo =
                pkGroup->m_aSequenceInfo.GetAt(ui);
            NiStreamSaveBinary(kFile, kInfo.m_uiSequenceID);
            NiStreamSaveBinary(kFile, kInfo.m_iPriority);
            NiStreamSaveBinary(kFile, kInfo.m_fWeight);
            NiStreamSaveBinary(kFile, kInfo.m_fEaseInTime);
            NiStreamSaveBinary(kFile, kInfo.m_fEaseOutTime);
            NiStreamSaveBinary(kFile, kInfo.m_uiSynchronizeSequenceID);
        }
    }

    return KFM_SUCCESS;
}
//---------------------------------------------------------------------------
NiKFMTool::KFM_RC NiKFMTool::WriteAscii(NiFile& kFile)
{
    // ASCII KFM files are not supported.
    assert(false);
    return KFM_ERR_FILE_FORMAT;
}
//---------------------------------------------------------------------------
NiKFMTool::KFM_RC NiKFMTool::ReadBinary(NiFile& kFile,
    unsigned int uiVersion)
{
    char* pcDefaultNIFPath = NULL;
    char* pcDefaultKFPath = NULL;
    if (uiVersion < NiStream::GetVersion(1, 2, 3, 0))
    {
        NiBool bDefaultPaths;
        NiStreamLoadBinary(kFile, bDefaultPaths);
        if (bDefaultPaths != 0)
        {
            LoadCString(kFile, pcDefaultNIFPath);
            LoadCString(kFile, pcDefaultKFPath);
        }
    }

    LoadCString(kFile, m_pcModelPath);
    if (pcDefaultNIFPath)
    {
        // Convert old default paths.
        char acModelPath[NI_MAX_PATH];
        strcpy(acModelPath, pcDefaultNIFPath);
        strcat(acModelPath, m_pcModelPath);
        SetModelPath(acModelPath);
    }

    LoadCString(kFile, m_pcModelRoot);

    if (uiVersion >= NiStream::GetVersion(1, 2, 2, 0))
    {
        // Load default transition settings.
        NiBinaryStreamLoadEnum(kFile, &m_pkDefaultSyncTrans->m_eType);
        NiBinaryStreamLoadEnum(kFile, &m_pkDefaultNonSyncTrans->m_eType);
        NiStreamLoadBinary(kFile, m_pkDefaultSyncTrans->m_fDuration);
        NiStreamLoadBinary(kFile, m_pkDefaultNonSyncTrans->m_fDuration);
    }

    // Load sequences.
    unsigned int uiNumSequences;
    NiStreamLoadBinary(kFile, uiNumSequences);
    unsigned int ui;
    for (ui = 0; ui < uiNumSequences; ui++)
    {
        Sequence* pkSequence = new Sequence;
        NiStreamLoadBinary(kFile, pkSequence->m_uiSequenceID);
        LoadCString(kFile, pkSequence->m_pcName);
        
        LoadCString(kFile, pkSequence->m_pcFilename);
        if (pcDefaultKFPath)
        {
            // Convert old default paths.
            char acFilename[NI_MAX_PATH];
            strcpy(acFilename, pcDefaultKFPath);
            strcat(acFilename, pkSequence->GetFilename());
            pkSequence->SetFilename(acFilename);
        }

        NiStreamLoadBinary(kFile, pkSequence->m_iAnimIndex);

        // Load transitions.
        unsigned int uiNumTransitions;
        NiStreamLoadBinary(kFile, uiNumTransitions);
        for (unsigned int uj = 0; uj < uiNumTransitions; uj++)
        {
            unsigned int uiDesID;
            NiStreamLoadBinary(kFile, uiDesID);
            TransitionType eType;
            NiBinaryStreamLoadEnum(kFile, &eType);

            Transition* pkTransition;
            if (eType == TYPE_DEFAULT_SYNC)
            {
                pkTransition = m_pkDefaultSyncTrans;
            }
            else if (eType == TYPE_DEFAULT_NONSYNC)
            {
                pkTransition = m_pkDefaultNonSyncTrans;
            }
            else
            {
                pkTransition = new Transition;
                pkTransition->m_eType = eType;

                NiStreamLoadBinary(kFile, pkTransition->m_fDuration);

                unsigned int uiNumBlendPairs;
                NiStreamLoadBinary(kFile, uiNumBlendPairs);
                unsigned int uk;
                for (uk = 0; uk < uiNumBlendPairs; uk++)
                {
                    Transition::BlendPair* pkPair = new Transition::BlendPair;
                    LoadCString(kFile, pkPair->m_pcStartKey);
                    LoadCString(kFile, pkPair->m_pcTargetKey);
                    pkTransition->m_aBlendPairs.Add(pkPair);
                }

                unsigned int uiNumChainSequences;
                NiStreamLoadBinary(kFile, uiNumChainSequences);
                if (uiVersion < NiStream::GetVersion(1, 2, 4, 0) &&
                    uiNumChainSequences > 0)
                {
                    // The source sequence used to be stored in chains.
                    // This is no longer the case. Thus, we ignore the first
                    // item in the array and decrement the array count here.
                    assert(uiNumChainSequences > 1);
                    Transition::ChainInfo kTemp;
                    NiStreamLoadBinary(kFile, kTemp.m_uiSequenceID);
                    NiStreamLoadBinary(kFile, kTemp.m_fDuration);
                    uiNumChainSequences--;
                }
                for (uk = 0; uk < uiNumChainSequences; uk++)
                {
                    Transition::ChainInfo kInfo;
                    NiStreamLoadBinary(kFile, kInfo.m_uiSequenceID);
                    NiStreamLoadBinary(kFile, kInfo.m_fDuration);
                    pkTransition->m_aChainInfo.Add(kInfo);
                }
            }

            pkSequence->m_mapTransitions.SetAt(uiDesID, pkTransition);
        }

        m_mapSequences.SetAt(pkSequence->m_uiSequenceID, pkSequence);
    }

    // Load sequence groups.
    unsigned int uiNumSequenceGroups;
    NiStreamLoadBinary(kFile, uiNumSequenceGroups);
    for (ui = 0; ui < uiNumSequenceGroups; ui++)
    {
        SequenceGroup* pkGroup = new SequenceGroup;
        NiStreamLoadBinary(kFile, pkGroup->m_uiGroupID);
        LoadCString(kFile, pkGroup->m_pcName);

        unsigned int uiNumSequences;
        NiStreamLoadBinary(kFile, uiNumSequences);
        for (unsigned int uj = 0; uj < uiNumSequences; uj++)
        {
            SequenceGroup::SequenceInfo kInfo;
            NiStreamLoadBinary(kFile, kInfo.m_uiSequenceID);
            NiStreamLoadBinary(kFile, kInfo.m_iPriority);
            NiStreamLoadBinary(kFile, kInfo.m_fWeight);
            NiStreamLoadBinary(kFile, kInfo.m_fEaseInTime);
            NiStreamLoadBinary(kFile, kInfo.m_fEaseOutTime);
            if (uiVersion >= NiStream::GetVersion(1, 2, 1, 0))
            {
                NiStreamLoadBinary(kFile, kInfo.m_uiSynchronizeSequenceID);
            }
            else
            {
                kInfo.m_uiSynchronizeSequenceID = SYNC_SEQUENCE_ID_NONE;
            }
            pkGroup->m_aSequenceInfo.Add(kInfo);
        }

        m_mapSequenceGroups.SetAt(pkGroup->m_uiGroupID, pkGroup);
    }

    delete[] pcDefaultNIFPath;
    delete[] pcDefaultKFPath;

    return KFM_SUCCESS;
}
//---------------------------------------------------------------------------
NiKFMTool::KFM_RC NiKFMTool::ReadAscii(NiFile& kFile,
    unsigned int uiVersion)
{
    // ASCII KFM files are not supported.
    assert(false);
    return KFM_ERR_FILE_FORMAT;
}
//---------------------------------------------------------------------------
NiKFMTool::KFM_RC NiKFMTool::ReadOldVersionAscii(NiFile& kFile,
    unsigned int uiVersion, bool bOldFile)
{
    unsigned int uiVersion20 = NiStream::GetVersion(2, 0, 0, 0);
    unsigned int uiVersion21 = NiStream::GetVersion(2, 1, 0, 0);

    char acBuf[256];
    char acSeps[] = "#\n";
    char* pcToken;

    bool bFoundDefaultPaths = false;
    char* pcDefaultNIFPath = NULL;
    char* pcDefaultKFPath = NULL;
    unsigned int uiCurID;
    while (kFile.GetLine(acBuf, 256) > 0)
    {
        pcToken = strtok(acBuf, acSeps);

        if (pcToken && pcToken[0] != ';')
        {              
            if (strcmp(pcToken, "END_KFM_FILE") == 0)
            {
                break;
            }

            if (strcmp(pcToken, "DEFAULTPATHS") == 0)
            {
                // Get default paths.
                char* pcDefaultPaths = strtok(NULL, acSeps);
                if (!pcDefaultPaths)
                {
                    return KFM_ERR_FILE_FORMAT;
                }

                bool bDefaultPaths = (atoi(pcDefaultPaths) == 1) ?
                    true : false;
                bFoundDefaultPaths = true;

                if (bDefaultPaths && (!bOldFile ||
                    (bOldFile && uiVersion >= uiVersion21)))
                {
                    if (kFile.GetLine(acBuf, 256) == 0)
                    {
                        return KFM_ERR_FILE_FORMAT;
                    }
                    char* pcTempDefaultNIFPath = strtok(acBuf, acSeps);
                    if (!pcTempDefaultNIFPath ||
                        strcmp(pcTempDefaultNIFPath, "DEFAULTNIFPATH") != 0)
                    {
                        return KFM_ERR_FILE_FORMAT;
                    }
                    pcTempDefaultNIFPath = strtok(NULL, acSeps);
                    if (!pcTempDefaultNIFPath)
                    {
                        return KFM_ERR_FILE_FORMAT;
                    }
                    else if (strcmp(pcTempDefaultNIFPath, "NULL") == 0)
                    {
                        pcTempDefaultNIFPath = NULL;
                    }
                    if (pcTempDefaultNIFPath)
                    {
                        pcDefaultNIFPath = new char[
                            strlen(pcTempDefaultNIFPath) + 1];
                        strcpy(pcDefaultNIFPath, pcTempDefaultNIFPath);
                    }

                    if (kFile.GetLine(acBuf, 256) == 0)
                    {
                        return KFM_ERR_FILE_FORMAT;
                    }
                    char* pcTempDefaultKFPath = strtok(acBuf, "#");
                    if (!pcTempDefaultKFPath ||
                        strcmp(pcTempDefaultKFPath, "DEFAULTKFPATH") != 0)
                    {
                        return KFM_ERR_FILE_FORMAT;
                    }
                    pcTempDefaultKFPath = strtok(NULL, acSeps);
                    if (!pcTempDefaultKFPath)
                    {
                        return KFM_ERR_FILE_FORMAT;
                    }
                    else if (strcmp(pcTempDefaultKFPath, "NULL") == 0)
                    {
                        pcTempDefaultKFPath = NULL;
                    }
                    if (pcTempDefaultKFPath)
                    {
                        pcDefaultKFPath = new char[strlen(pcTempDefaultKFPath)
                            + 1];
                        strcpy(pcDefaultKFPath, pcTempDefaultKFPath);
                    }
                }
            }
            else if (strcmp(pcToken, "MODEL") == 0)
            {
                // Get model path.
                char* pcModelPath = strtok(NULL, acSeps);
                if (!pcModelPath)
                {
                    return KFM_ERR_FILE_FORMAT;
                }
                else if (strcmp(pcModelPath, "NULL") == 0)
                {
                    pcModelPath = NULL;
                }

                // Set model path.
                if (pcDefaultNIFPath)
                {
                    // Convert old default paths.
                    char acModelPath[NI_MAX_PATH];
                    strcpy(acModelPath, pcDefaultNIFPath);
                    strcat(acModelPath, pcModelPath);
                    SetModelPath(acModelPath);
                }
                else
                {
                    SetModelPath(pcModelPath);
                }

                // Get model root.
                char* pcModelRoot = strtok(NULL, acSeps);
                if (!pcModelRoot)
                {
                    return KFM_ERR_FILE_FORMAT;
                }
                else if (strcmp(pcModelRoot, "NULL") == 0)
                {
                    pcModelRoot = NULL;
                }

                // Set model root.
                SetModelRoot(pcModelRoot);
            }
            else if (strcmp(pcToken, "ANIMATION") == 0)
            {
                // Get event code.
                char* pcSequenceID = strtok(NULL, " \n");
                if (!pcSequenceID || strcmp(pcSequenceID,
                    "EVENTCODE") != 0)
                {
                    return KFM_ERR_FILE_FORMAT;
                }
                pcSequenceID = strtok(NULL, acSeps);
                if (!pcSequenceID)
                {
                    return KFM_ERR_FILE_FORMAT;
                }
                unsigned int uiSequenceID = atoi(pcSequenceID);

                // Get animation name.
                char* pcName = strtok(NULL, acSeps);
                if (!pcName)
                {
                    return KFM_ERR_FILE_FORMAT;
                }
                else if (strcmp(pcName, "NULL") == 0)
                {
                    pcName = NULL;
                }

                // Get animation filename.
                char* pcFilename = strtok(NULL, acSeps);
                if (!pcFilename)
                {
                    return KFM_ERR_FILE_FORMAT;
                }
                else if (strcmp(pcFilename, "NULL") == 0)
                {
                    pcFilename = NULL;
                }
                char acFilename[NI_MAX_PATH];
                if (pcDefaultKFPath)
                {
                    // Convert old default paths.
                    strcpy(acFilename, pcDefaultKFPath);
                    strcat(acFilename, pcFilename);
                }
                else
                {
                    strcpy(acFilename, pcFilename);
                }

                // Get animation animation index.
                char* pcAnimIndex = strtok(NULL, " \n");
                if (!pcAnimIndex || strcmp(pcAnimIndex, "INDEX") != 0)
                {
                    return KFM_ERR_FILE_FORMAT;
                }
                pcAnimIndex = strtok(NULL, acSeps);
                if (!pcAnimIndex)
                {
                    return KFM_ERR_FILE_FORMAT;
                }
                int iAnimIndex = atoi(pcAnimIndex);

                // Add the animation.
                AddSequence(uiSequenceID, pcName, acFilename, iAnimIndex);

                uiCurID = uiSequenceID;
            }
            else if (strcmp(pcToken, "\tTRANSITION") == 0)
            {
                // Get event code.
                char* pcSequenceID = strtok(NULL, " \n");
                if (!pcSequenceID || strcmp(pcSequenceID, "EVENTCODE") != 0)
                {
                    return KFM_ERR_FILE_FORMAT;
                }
                pcSequenceID = strtok(NULL, acSeps);
                if (!pcSequenceID)
                {
                    return KFM_ERR_FILE_FORMAT;
                }
                unsigned int uiSequenceID = atoi(pcSequenceID);

                // Get type.
                char* pcType = strtok(NULL, " \n");
                if (!pcType || strcmp(pcType, "TYPE") != 0)
                {
                    return KFM_ERR_FILE_FORMAT;
                }
                pcType = strtok(NULL, acSeps);
                if (!pcType)
                {
                    return KFM_ERR_FILE_FORMAT;
                }
                bool bBlend;
                if (strcmp(pcType, "BLEND") == 0)
                {
                    bBlend = true;
                }
                else if (strcmp(pcType, "MORPH") == 0)
                {
                    bBlend = false;
                }
                else
                {
                    return KFM_ERR_FILE_FORMAT;
                }
                // Get duration.
                char* pcDuration = strtok(NULL, " \n");
                if (!pcDuration || strcmp(pcDuration, "DURATION") != 0)
                {
                    return KFM_ERR_FILE_FORMAT;
                }
                pcDuration = strtok(NULL, acSeps);
                if (!pcDuration)
                {
                    return KFM_ERR_FILE_FORMAT;
                }
                float fDuration = (float) atof(pcDuration);

                // Add the transition.
                TransitionType eType;
                if (bBlend)
                {
                    eType = TYPE_BLEND;
                }
                else
                {
                    eType = TYPE_MORPH;
                }
                AddTransition(uiCurID, uiSequenceID, eType, fDuration);

                // Get intermediate animations.
                unsigned int uiNumAnims = 0;
                if (!bOldFile || (bOldFile && uiVersion >= uiVersion20))
                {
                    char* pcNumAnims = strtok(NULL, " \n");
                    if (!pcNumAnims || strcmp(pcNumAnims,
                        "INTERMEDIATEANIMS") != 0)
                    {
                        return KFM_ERR_FILE_FORMAT;
                    }
                    pcNumAnims = strtok(NULL, acSeps);
                    if (!pcNumAnims)
                    {
                        return KFM_ERR_FILE_FORMAT;
                    }
                    uiNumAnims = atoi(pcNumAnims);
                }

                // If intermediate animations exist, this transition is
                // really a chain. Change its type here.
                if (uiNumAnims > 0)
                {
                    Transition* pkTransition = GetTransition(uiCurID,
                        uiSequenceID);
                    assert(pkTransition);
                    pkTransition->m_eType = TYPE_CHAIN;
                }

                // Add intermediate animations.
                unsigned int ui;
                for (ui = 0; ui < uiNumAnims; ui++)
                {
                    char* pcChainID = strtok(NULL, acSeps);
                    if (!pcChainID)
                    {
                        return KFM_ERR_FILE_FORMAT;
                    }

                    unsigned int uiChainID = atoi(pcChainID);
                    AddSequenceToChain(uiCurID, uiSequenceID, uiChainID,
                        MAX_DURATION);
                }

                // Get text keys.
                unsigned int uiNumPairs = 1;
                if (!bOldFile || (bOldFile && uiVersion >= uiVersion20))
                {
                    char* pcNumPairs = strtok(NULL, " \n");
                    if (!pcNumPairs ||
                        strcmp(pcNumPairs, "TEXTKEYPAIRS") != 0)
                    {
                        return KFM_ERR_FILE_FORMAT;
                    }
                    pcNumPairs = strtok(NULL, acSeps);
                    if (!pcNumPairs)
                    {
                        return KFM_ERR_FILE_FORMAT;
                    }
                    uiNumPairs = atoi(pcNumPairs);
                }

                for (ui = 0; ui < uiNumPairs; ui++)
                {
                    // Get start key.
                    char* pcStartKey = strtok(NULL, acSeps);
                    if (!pcStartKey)
                    {
                        return KFM_ERR_FILE_FORMAT;
                    }
                    else if (strcmp(pcStartKey, "NULL") == 0)
                        pcStartKey = NULL;

                    // Get target key.
                    char* pcTargetKey = strtok(NULL, acSeps);
                    if (!pcTargetKey)
                    {
                        return KFM_ERR_FILE_FORMAT;
                    }
                    else if (strcmp(pcTargetKey, "NULL") == 0)
                    {
                        pcTargetKey = NULL;
                    }

                    if (pcStartKey || pcTargetKey)
                    {
                        AddBlendPair(uiCurID, uiSequenceID,
                            pcStartKey, pcTargetKey);
                    }
                }
            }
            else if (strcmp(pcToken, "LAYERGROUP") == 0)
            {
                // Get group ID.
                char* pcGroupID = strtok(NULL, " \n");
                if (!pcGroupID || strcmp(pcGroupID, "GROUPID") != 0)
                {
                    return KFM_ERR_FILE_FORMAT;
                }
                pcGroupID = strtok(NULL, acSeps);
                if (!pcGroupID)
                {
                    return KFM_ERR_FILE_FORMAT;
                }
                unsigned int uiGroupID = atoi(pcGroupID);

                // Get group name.
                char* pcName = strtok(NULL, acSeps);
                if (!pcName)
                {
                    return KFM_ERR_FILE_FORMAT;
                }
                else if (strcmp(pcName, "NULL") == 0)
                {
                    pcName = NULL;
                }

                // Add the layer group.
                AddSequenceGroup(uiGroupID, pcName);

                // Add layers.
                char* pcNumLayers = strtok(NULL, " \n");
                if (!pcNumLayers || strcmp(pcNumLayers, "LAYERS") != 0)
                {
                    return KFM_ERR_FILE_FORMAT;
                }
                pcNumLayers = strtok(NULL, acSeps);
                if (!pcNumLayers)
                {
                    return KFM_ERR_FILE_FORMAT;
                }
                unsigned int uiNumLayers = atoi(pcNumLayers);

                for (unsigned int ui = 0; ui < uiNumLayers; ui++)
                {
                    // Get event code.
                    char* pcSequenceID = strtok(NULL, acSeps);
                    if (!pcSequenceID)
                    {
                        return KFM_ERR_FILE_FORMAT;
                    }
                    unsigned int uiSequenceID = atoi(pcSequenceID);

                    // Get priority.
                    char* pcPriority = strtok(NULL, acSeps);
                    if (!pcPriority)
                    {
                        return KFM_ERR_FILE_FORMAT;
                    }
                    int iPriority = atoi(pcPriority);

                    // Add layer to group.
                    KFM_RC eRC = AddSequenceToGroup(uiGroupID, uiSequenceID,
                        iPriority, 1.0f, 0.0f, 0.0f);
                    assert(eRC == KFM_SUCCESS);
                }
            }
            else
            {
                return KFM_ERR_FILE_FORMAT;
            }
        }
    }

    delete[] pcDefaultNIFPath;
    delete[] pcDefaultKFPath;

    HandleDelayedBlendsInChains();

    return KFM_SUCCESS;
}
//---------------------------------------------------------------------------
void NiKFMTool::HandleDelayedBlendsInChains()
{
    NiTMapIterator spos = m_mapSequences.GetFirstPos();
    while (spos)
    {
        unsigned int uiSrcID;
        Sequence* pkSequence;
        m_mapSequences.GetNext(spos, uiSrcID, pkSequence);

        NiTMapIterator tpos = pkSequence->GetTransitions().GetFirstPos();
        while (tpos)
        {
            unsigned int uiDesID;
            Transition* pkTransition;
            pkSequence->GetTransitions().GetNext(tpos, uiDesID, pkTransition);

            if (pkTransition->GetType() == TYPE_CHAIN)
            {
                for (unsigned int ui = 0;
                    ui < pkTransition->GetChainInfo().GetSize(); ui++)
                {
                    Transition::ChainInfo& kInfo1 =
                        pkTransition->GetChainInfo().GetAt(ui);
                    if (kInfo1.GetDuration() != MAX_DURATION)
                    {
                        continue;
                    }

                    unsigned int uiChainID2;
                    if (ui + 1 < pkTransition->GetChainInfo().GetSize())
                    {
                        uiChainID2 = pkTransition->GetChainInfo()
                            .GetAt(ui + 1).GetSequenceID();
                    }
                    else
                    {
                        uiChainID2 = uiDesID;
                    }

                    Transition* pkChainTrans = GetTransition(
                        kInfo1.GetSequenceID(), uiChainID2);
                    if (pkChainTrans && pkChainTrans->GetType() == TYPE_BLEND
                        && pkChainTrans->GetBlendPairs().GetSize() == 1)
                    {
                        Transition::BlendPair* pkPair =
                            pkChainTrans->GetBlendPairs().GetAt(0);
                        if (pkPair->GetStartKey() &&
                            strcmp(pkPair->GetStartKey(), "end") == 0)
                        {
                            kInfo1.SetDuration(0.0f);
                        }
                    }
                }
            }
        }
    }
}
//---------------------------------------------------------------------------
void NiKFMTool::SaveCString(NiFile& kFile, const char* pcString)
{
    unsigned int uiLength = (pcString ? strlen(pcString) : 0);
    NiStreamSaveBinary(kFile, uiLength);
    if (uiLength > 0)
    {
        kFile.Write(pcString, uiLength);
    }
}
//---------------------------------------------------------------------------
void NiKFMTool::LoadCString(NiFile& kFile, char*& pcString)
{
    int iLength;
    NiStreamLoadBinary(kFile, iLength);
    if (iLength > 0)
    {
        pcString = new char[iLength + 1];
        assert(pcString);
        kFile.Read(pcString, iLength);
        pcString[iLength] = 0;
    }
    else
    {
        pcString = NULL;
    }
}
//---------------------------------------------------------------------------
