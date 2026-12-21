#include "render/FAnimation.h"

#include <NiKFMTool.h>
#include <NiMessageBox.h>
#include <stdio.h>
#include <string.h>
#include <windows.h>

#include "core/IniFile.h"
#include "core/Profiler.h"
#include "render/AnimTagHandler.h"

NiTStringMap<NiControllerSequencePtr>* FAnimation::ms_pSequences;
NiTStringMap<NiKFMTool*>* FAnimation::ms_pKFMTools;

FAnimation::FAnimation() {
    if (ms_pSequences == NULL) {
        ms_pSequences = new NiTStringMap<NiControllerSequencePtr>;
        ms_pKFMTools = new NiTStringMap<NiKFMTool*>;
    }
    m_spManager = NULL;
    m_pMorphTimes = NULL;
    m_pLastFinished = NULL;
    m_pKFMTool = NULL;
    m_modelPath = NULL;
    m_kfDir = NULL;
    m_kfmPath = NULL;
    m_tagsCached = false;
}

FAnimation::~FAnimation() {
    if (g_pAnimTagHandler != NULL && m_tagsCached) {
        NiTListIterator pos = m_active.GetHeadPos();
        while (pos != NULL) {
            g_pAnimTagHandler->Invalidate(m_active.GetNext(pos));
        }
    }
    Unload();
}

void FAnimation::ReleaseCaches() {
    if (ms_pSequences != NULL && ms_pSequences->GetCount() != 0) {
        NiTMapIterator pos = ms_pSequences->GetFirstPos();
        while (pos != NULL) {
            const char* path;
            NiControllerSequencePtr spSequence = NULL;
            ms_pSequences->GetNext(pos, path, spSequence);
            char text[1024];
            wsprintfA(text, "\nERROR: %s still in sequence map, refCnt=%d\n", path, spSequence->GetRefCount());
            OutputDebugStringA(text);
#ifndef PIRATES_BUGFIX
            // The map and spSequence still hold it: both release freed memory afterwards.
            delete (NiControllerSequence*)spSequence;
#endif
        }
    }
    if (ms_pKFMTools != NULL) {
        NiTMapIterator pos = ms_pKFMTools->GetFirstPos();
        while (pos != NULL) {
            const char* path;
            NiKFMTool* tool;
            ms_pKFMTools->GetNext(pos, path, tool);
            delete tool;
        }
        if (ms_pKFMTools != NULL) {
            delete ms_pKFMTools;
            ms_pKFMTools = NULL;
        }
    }
    if (ms_pSequences != NULL) {
        delete ms_pSequences;
        ms_pSequences = NULL;
    }
}

void FAnimation::ClearMorphs() {
    while (m_morphs.GetSize() != 0) {
        delete m_morphs.RemoveHead();
    }
}

void FAnimation::Unload() {
    if (m_spManager != NULL) {
        m_spManager->DeactivateAll();
        m_spManager->RemoveAllSequences();
    }
    ClearMorphs();
    ClearSequences();
    ReleaseCachedSequences();
    m_spManager = NULL;
    m_pKFMTool = NULL;
    if (m_kfmPath != NULL) {
        delete[] m_kfmPath;
        m_kfmPath = NULL;
    }
    if (m_modelPath != NULL) {
        delete[] m_modelPath;
        m_modelPath = NULL;
    }
    if (m_kfDir != NULL) {
        delete[] m_kfDir;
        m_kfDir = NULL;
    }
}

void FAnimation::ClearSequences() {
    m_queue.RemoveAll();
    m_pending.RemoveAll();
    m_active.RemoveAll();
    m_pLastFinished = NULL;
    NiTMapIterator pos = m_sequences.GetFirstPos();
    while (pos != NULL) {
        unsigned int eventCode;
        FAnimSequence* sequence;
        m_sequences.GetNext(pos, eventCode, sequence);
        m_sequences.RemoveAt(eventCode);
        delete sequence;
    }
}

void FAnimation::ReleaseCachedSequences() {
    unsigned int* eventCodes = NULL;
    unsigned int count = 0;
    if (m_pKFMTool != NULL) {
        m_pKFMTool->GetEventCodes(eventCodes, count);
    }
    for (unsigned int i = 0; i < count; i++) {
        NiControllerSequencePtr spSequence = NULL;
        const char* filename;
        int index;
        const char* name;
        m_pKFMTool->GetFilename(eventCodes[i], filename, index);
        m_pKFMTool->GetName(eventCodes[i], name);
        char path[512];
        if (m_kfDir != NULL) {
            strcpy(path, m_kfDir);
        } else {
            path[0] = '\0';
        }
        strcat(path, filename);
        if (ms_pSequences->GetAt(path, spSequence)) {
            // The cache and this hold it: nobody else plays it any more.
            if (spSequence->GetRefCount() == 2) {
                ms_pSequences->RemoveAt(path);
            } else {
                spSequence->DecRefCount();
            }
        }
    }
    if (eventCodes != NULL) {
        delete[] eventCodes;
    }
}

void FAnimation::Load(const char* kfmPath, bool freeRunning, bool loadSequences) {
    m_kfmPath = new char[strlen(kfmPath) + 1];
    strcpy(m_kfmPath, kfmPath);
    m_freeRunning = freeRunning;
    m_time = 0.0f;
    m_pKFMTool = GetKFMTool(kfmPath);

    // The morph times are in a file next to the .kfm, with the extension ".Time".
    char timePath[512];
    strcpy(timePath, kfmPath);
    strcpy(timePath + strlen(kfmPath) - 4, ".Time");
    FILE* file = fopen(timePath, "rb");
    if (file != NULL) {
        fclose(file);
        m_pMorphTimes = new IniFile;
        m_pMorphTimes->Load(timePath);
        m_pMorphTimes->SetGroup("MORPH");
    }

    if (m_pKFMTool->GetDefaultPaths()) {
        char directory[512];
        strcpy(directory, kfmPath);
        char* slash = strrchr(directory, '\\');
        if (slash == NULL && (slash = strrchr(directory, '/')) == NULL) {
            directory[0] = '\0';
        } else {
            slash[1] = '\0';
        }
        size_t nifPathLength = m_pKFMTool->GetDefaultNIFPath() != NULL ? strlen(m_pKFMTool->GetDefaultNIFPath()) : 0;
        size_t modelPathLength = m_pKFMTool->GetModelPath() != NULL ? strlen(m_pKFMTool->GetModelPath()) : 0;
        m_modelPath = new char[strlen(directory) + nifPathLength + modelPathLength + 1];
        strcpy(m_modelPath, directory);
        if (m_pKFMTool->GetDefaultNIFPath() != NULL) {
            strcat(m_modelPath, m_pKFMTool->GetDefaultNIFPath());
        }
        if (m_pKFMTool->GetModelPath() != NULL) {
            strcat(m_modelPath, m_pKFMTool->GetModelPath());
        }
        size_t kfPathLength = m_pKFMTool->GetDefaultKFPath() != NULL ? strlen(m_pKFMTool->GetDefaultKFPath()) : 0;
        m_kfDir = new char[strlen(directory) + kfPathLength + 1];
        strcpy(m_kfDir, directory);
        if (kfPathLength != 0) {
            strcat(m_kfDir, m_pKFMTool->GetDefaultKFPath());
        }
    }
    if (loadSequences) {
        LoadSequences();
    }
}

NiKFMTool* FAnimation::GetKFMTool(const char* path) {
    NiKFMTool* tool = NULL;
    if (ms_pKFMTools->GetAt(path, tool)) {
        return tool;
    }
    tool = new NiKFMTool;
    tool->StreamFile(false, path, false);
    ms_pKFMTools->SetAt(path, tool);
    return tool;
}

void FAnimation::SetTarget(NiAVObject* root) {
    if (m_spManager == NULL) {
        m_spManager = new NiControllerManager(root);
    }
    m_spManager->SetCumulativeAnimations(true);
    AddSequences();
    m_spManager->SetCumulativeAnimations(true);
    m_spManager->SetGlobalTransform(NiMatrix3::IDENTITY, NiPoint3::ZERO);
}

void FAnimation::LoadSequences() {
    unsigned int* eventCodes;
    unsigned int count;
    m_pKFMTool->GetEventCodes(eventCodes, count);
    for (unsigned int i = 0; i < count; i++) {
        NiControllerSequencePtr spSequence = NULL;
        const char* filename;
        int index;
        const char* name;
        m_pKFMTool->GetFilename(eventCodes[i], filename, index);
        m_pKFMTool->GetName(eventCodes[i], name);
        char path[512];
        strcpy(path, m_kfDir);
        strcat(path, filename);
        if (!ms_pSequences->GetAt(path, spSequence)) {
            spSequence = NiControllerSequence::CreateSequenceFromFile(path, index);
            if (spSequence == NULL) {
                char text[512];
                sprintf(text, "Can't create animation sequence from file %s", path);
                NiMessageBox(text, "ERROR", NULL);
            }
            ms_pSequences->SetAt(path, spSequence);
        }
        NiObjectNET::SetCopyType(NiObjectNET::COPY_EXACT);
        spSequence = (NiControllerSequence*)spSequence->Clone();
        m_sequences.SetAt(eventCodes[i], CreateSequence(eventCodes[i], spSequence));
    }
    delete[] eventCodes;
    FAnimSequence* none = new FAnimSequence(NULL, (unsigned int)-1);
    m_sequences.SetAt((unsigned int)-1, none);
    if (m_pMorphTimes != NULL) {
        delete m_pMorphTimes;
        m_pMorphTimes = NULL;
    }
}

void FAnimation::FinishOverlayMorph(unsigned int eventCode) {
    NiTListIterator pos = m_morphs.GetHeadPos();
    while (pos != NULL) {
        FAnimMorph* morph = m_morphs.GetNext(pos);
        if (morph->m_pTo->m_eventCode == eventCode) {
            unsigned int pairs = 0;
            const char* startKey = NULL;
            const char* targetKey = NULL;
            m_spManager->DeactivateSequence(morph->m_pTo->m_spSequence);
            m_pKFMTool->GetNumTransTextKeyPairs(morph->m_pFrom->m_eventCode, morph->m_pTo->m_eventCode, pairs);
            if (pairs != 0) {
                m_pKFMTool->GetTransTextKeyPair(morph->m_pFrom->m_eventCode, morph->m_pTo->m_eventCode, 0, startKey,
                    targetKey);
            }
            m_spManager->Blend(morph->m_pFrom->m_spSequence, targetKey, 1.0f, morph->m_pTo->m_layer,
                morph->m_pFrom->m_spSequence);
            return;
        }
    }
}

void FAnimation::Stop(unsigned int eventCode) {
    FAnimSequence* sequence = NULL;
    if (!m_sequences.GetAt(eventCode, sequence)) {
        return;
    }
    if (g_pAnimTagHandler != NULL && m_tagsCached) {
        g_pAnimTagHandler->Invalidate(sequence);
    }
    NiTListIterator pos = m_active.GetHeadPos();
    while (pos != NULL) {
        NiTListIterator current = pos;
        if (m_active.GetNext(pos) == sequence) {
            m_spManager->DeactivateSequence(sequence->m_spSequence);
            m_active.RemovePos(current);
            return;
        }
    }
    pos = m_morphs.GetHeadPos();
    while (pos != NULL) {
        NiTListIterator current = pos;
        FAnimMorph* morph = m_morphs.GetNext(pos);
        if (morph->m_pTo->m_spSequence == sequence->m_spSequence) {
            if (morph->m_pTo->m_flags & FASF_Overlay) {
                FinishOverlayMorph(morph->m_pTo->m_eventCode);
            } else if (morph->m_blend) {
                m_spManager->StopBlend(morph->m_pTo->m_spSequence);
            } else {
                m_spManager->StopMorph(morph->m_pFrom->m_spSequence, morph->m_pTo->m_spSequence);
            }
            m_morphs.RemovePos(current);
            delete morph;
            return;
        }
    }
}

bool FAnimation::StopAll() {
    if (m_pKFMTool == NULL) {
        return false;
    }
    unsigned int* eventCodes = NULL;
    unsigned int count = 0;
    m_pKFMTool->GetEventCodes(eventCodes, count);
    for (unsigned int i = 0; i < count; i++) {
        // Stops event codes 0..count - 1, not the .kfm's codes. Kept, not fixed: the buttons' codes are 0-3, 7, 9, so
        // highlight (7) and dimmed (9) survive, and the fleet page's per-frame StopAll + Play(7) relies on it (bugfix audit).
        Stop(i);
    }
    if (eventCodes != NULL) {
        delete[] eventCodes;
    }
    return true;
}

void FAnimation::ClearQueue(int layer) {
    if (layer == -1) {
        m_queue.RemoveAll();
        return;
    }
    NiTListIterator pos = m_queue.GetHeadPos();
    while (pos != NULL) {
        NiTListIterator current = pos;
        if (m_queue.GetNext(pos)->m_layer == layer) {
            m_queue.RemovePos(current);
            pos = m_queue.GetHeadPos();
        }
    }
}

void FAnimation::Update(float time, bool absolute) {
    static ProfileRecord s_profile("FAnimation::Update");
    Profiler::Get()->Begin(&s_profile);
    if (absolute) {
        m_time = time;
    } else {
        m_time += time;
    }
    if (!m_freeRunning) {
        // Sequences that have played their part: loops start over unless something is queued.
        NiTListIterator pos = m_active.GetHeadPos();
        while (pos != NULL) {
            NiTListIterator current = pos;
            FAnimSequence* sequence = m_active.GetNext(pos);
            if ((sequence->m_length / sequence->m_frequency) * (sequence->m_end - sequence->m_start) <=
                m_time - sequence->m_startTime) {
                if (!(sequence->m_flags & FASF_Loops) || m_queue.GetSize() != 0) {
                    sequence->m_flags |= FASF_Finished;
                    m_spManager->DeactivateSequence(sequence->m_spSequence);
                    FAnimSequence* removed = m_active.RemovePos(current);
                    if (g_pAnimTagHandler != NULL && m_tagsCached) {
                        g_pAnimTagHandler->ProcessTags(this, sequence->m_length);
                        g_pAnimTagHandler->Invalidate(removed);
                    }
                    m_pLastFinished = sequence;
                } else {
                    if (g_pAnimTagHandler != NULL && m_tagsCached) {
                        g_pAnimTagHandler->ProcessTags(this, sequence->m_length);
                    }
                    sequence->m_startTime = m_time;
                }
            }
        }

        // Morphs that have run their time: the target plays on its own.
        pos = m_morphs.GetHeadPos();
        while (pos != NULL) {
            NiTListIterator current = pos;
            FAnimMorph* morph = m_morphs.GetNext(pos);
            if (m_time - morph->m_startTime >= morph->m_duration) {
                if (morph->m_pTo->m_flags & FASF_Overlay) {
                    Stop(morph->m_pTo->m_eventCode);
                } else {
                    if (morph->m_blend) {
                        m_spManager->StopBlend(morph->m_pTo->m_spSequence);
                    } else {
                        m_spManager->StopMorph(morph->m_pFrom->m_spSequence, morph->m_pTo->m_spSequence);
                        morph->m_pTo->m_flags |= FASF_KeepStartTime;
                    }
                    m_morphs.RemovePos(current);
                    morph->m_pTo->m_flags |= FASF_FromQueue;
                    FAnimSequence* to = morph->m_pTo;
                    Play(to->m_eventCode, to->m_frequency, to->m_layer, to->m_start, to->m_end);
                    delete morph;
                }
                pos = m_morphs.GetHeadPos();
            }
        }

        // Nothing playing: the queue's next on each free layer.
        if (m_pending.GetSize() == 0 && m_active.GetSize() == 0 && m_morphs.GetSize() == 0 &&
            m_queue.GetSize() != 0) {
            pos = m_queue.GetHeadPos();
            while (pos != NULL) {
                NiTListIterator current = pos;
                FAnimSequence* queued = m_queue.GetNext(pos);
                if (GetActiveSequence(queued->m_layer) == (unsigned int)-1) {
                    Play(queued->m_eventCode, queued->m_frequency, queued->m_layer, queued->m_start, queued->m_end);
                    m_queue.RemovePos(current);
                    pos = m_queue.GetHeadPos();
                }
            }
        }

        while (m_pending.GetSize() != 0) {
            FAnimSequence* sequence = m_pending.RemoveHead();
            bool started = false;
            if (sequence->m_eventCode == (unsigned int)-1) {
                // The "none" sequence stops what plays on its layer.
                unsigned int playing = GetActiveSequence(sequence->m_layer);
                if (playing != (unsigned int)-1) {
                    Stop(playing);
                }
            } else if (sequence->m_flags & FASF_Overlay) {
                pos = m_active.GetHeadPos();
                if (pos != NULL) {
                    while (pos != NULL) {
                        FAnimSequence* active = m_active.GetNext(pos);
                        if (active->m_layer == 0) {
                            StartMorph(active, sequence);
                            break;
                        }
                    }
                } else {
                    Activate(sequence, true);
                }
            } else {
                // From what plays on the same layer, when the .kfm allows the transition.
                pos = m_active.GetHeadPos();
                while (pos != NULL) {
                    if (started) {
                        break;
                    }
                    FAnimSequence* active = m_active.GetNext(pos);
                    if (sequence->m_layer == active->m_layer) {
                        Stop(active->m_eventCode);
                        bool allowed;
                        m_pKFMTool->IsTransitionAllowed(active->m_eventCode, sequence->m_eventCode, allowed);
                        if (allowed) {
                            StartMorph(active, sequence);
                            started = true;
                        }
                    }
                }
                if (started) {
                    continue;
                }
                // From a morph on the same layer.
                pos = m_morphs.GetHeadPos();
                while (pos != NULL) {
                    NiTListIterator current = pos;
                    FAnimMorph* morph = m_morphs.GetNext(pos);
                    FAnimSequence* to = morph->m_pTo;
                    if (to->m_layer == sequence->m_layer) {
                        if (to->m_flags & FASF_Overlay) {
                            Stop(to->m_eventCode);
                        } else {
                            if (morph->m_blend) {
                                m_spManager->StopBlend(to->m_spSequence);
                            } else {
                                m_spManager->StopMorph(morph->m_pFrom->m_spSequence, to->m_spSequence);
                                morph->m_pTo->m_flags |= FASF_KeepStartTime;
                            }
                            m_morphs.RemovePos(current);
                            if (morph->m_pFrom == sequence) {
                                Activate(sequence, true);
                            } else {
                                StartMorph(morph->m_pFrom, sequence);
                            }
                            started = true;
                            delete morph;
                        }
                    }
                }
                if (started) {
                    continue;
                }
                // From the one that finished last.
                if (m_pLastFinished != NULL) {
                    bool allowed;
                    m_pKFMTool->IsTransitionAllowed(m_pLastFinished->m_eventCode, sequence->m_eventCode, allowed);
                    if (allowed && !(sequence->m_flags & FASF_FromQueue)) {
                        StartMorph(m_pLastFinished, sequence);
                        continue;
                    }
                    sequence->m_flags &= ~FASF_FromQueue;
                }
                Activate(sequence, false);
            }
        }
        if (g_pAnimTagHandler != NULL && m_tagsCached) {
            g_pAnimTagHandler->ProcessTags(this, m_time);
        }
    }
    Profiler::Get()->End(&s_profile);
}

void FAnimation::Activate(FAnimSequence* sequence, bool keepStartTime) {
    if (sequence->m_flags & FASF_KeepStartTime) {
        sequence->m_flags -= FASF_KeepStartTime;
    } else if (!keepStartTime) {
        sequence->m_startTime = m_time;
    }
    NiControllerSequence* controllers = sequence->m_spSequence;
    float frequency = sequence->m_frequency;
#ifdef PIRATES_MODERN
    // 1.1.2 kept the frequency and phase in each controller of the sequence, and set them on all of them; 1.2.2's
    // sequence has one of each, which scales the time it gives all its interpolators.
    controllers->SetFrequency(frequency);
    controllers->SetPhase(sequence->m_length * sequence->m_start);
#else
    unsigned int i;
    for (i = 0; i < controllers->GetCount(); i++) {
        NiTimeController* controller = controllers->GetControllerAt(i);
        if (controller != NULL) {
            controller->SetFrequency(frequency);
        }
    }
    float phase = sequence->m_length * sequence->m_start;
    for (i = 0; i < controllers->GetCount(); i++) {
        NiTimeController* controller = controllers->GetControllerAt(i);
        if (controller != NULL) {
            controller->SetPhase(phase);
        }
    }
#endif
    if (m_freeRunning) {
        SetSequencePhase(sequence->m_spSequence,
            sequence->m_length * sequence->m_start - GetSequenceTime(sequence->m_spSequence));
    }
    m_spManager->ActivateSequence(sequence->m_spSequence, sequence->m_layer, true);
    m_active.AddTail(sequence);
}

void FAnimation::Queue(unsigned int eventCode, float frequency, int layer, float start, float end) {
    FAnimSequence* sequence;
    if (m_sequences.GetAt(eventCode, sequence)) {
        sequence->m_start = start;
        sequence->m_end = end;
        sequence->m_frequency = frequency;
        sequence->m_layer = layer;
        m_queue.AddTail(sequence);
    }
}

void FAnimation::Play(unsigned int eventCode, float frequency, int layer, float start, float end) {
    NiTListIterator pos = m_active.GetHeadPos();
    while (pos != NULL) {
        FAnimSequence* active = m_active.GetNext(pos);
        if (active->m_eventCode == eventCode && !(active->m_flags & FASF_Finished) && m_pending.GetSize() == 0) {
            return;
        }
    }
    pos = m_morphs.GetHeadPos();
    while (pos != NULL) {
        if (m_morphs.GetNext(pos)->m_pTo->m_eventCode == eventCode) {
            return;
        }
    }
    // A pending sequence on the layer is replaced.
    pos = m_pending.GetHeadPos();
    while (pos != NULL) {
        FAnimSequence* pending = m_pending.GetNext(pos);
        if (pending->m_eventCode == eventCode) {
            return;
        }
        if (pending->m_layer == layer) {
            m_pending.Remove(pending);
            pos = m_pending.GetHeadPos();
        }
    }
    FAnimSequence* sequence;
    if (m_sequences.GetAt(eventCode, sequence)) {
        if (layer >= 1000) {
            sequence->m_flags |= FASF_Overlay;
        }
        sequence->m_flags &= ~FASF_Finished;
        sequence->m_start = start;
        sequence->m_end = end;
        sequence->m_frequency = frequency;
        sequence->m_layer = layer;
        m_pending.AddTail(sequence);
    }
}

FAnimSequence* FAnimation::CreateSequence(unsigned int eventCode, NiControllerSequencePtr spSequence) {
    FAnimSequence* sequence = new FAnimSequence(spSequence, eventCode);
    if (m_pMorphTimes != NULL) {
        char key[32];
        sprintf(key, "MORPH%d", eventCode);
        m_pMorphTimes->GetFloat(key, &sequence->m_morphTime);
    }
    NiControllerSequence* controllers = sequence->m_spSequence;
    if (controllers != NULL) {
        sequence->m_length = controllers->GetEndKeyTime() - controllers->GetBeginKeyTime();
        if (controllers->GetCycleType() == NiTimeController::LOOP) {
            sequence->m_flags |= FASF_Loops;
        }
    }
    return sequence;
}

void FAnimation::StartMorph(FAnimSequence* from, FAnimSequence* to) {
    const char* startKey = NULL;
    const char* targetKey = NULL;
    // A morph between the same two layers ends first.
    if (m_morphs.GetSize() != 0) {
        NiTListIterator pos = m_morphs.GetHeadPos();
        while (pos != NULL) {
            FAnimMorph* morph = m_morphs.GetNext(pos);
            if (morph->m_pFrom->m_layer == from->m_layer && morph->m_pTo->m_layer == to->m_layer) {
                EndMorph(morph);
                pos = m_morphs.GetHeadPos();
            }
        }
    }
    to->m_startTime = m_time;
    bool blend;
    m_pKFMTool->GetTransType(from->m_eventCode, to->m_eventCode, blend);
    float duration;
    m_pKFMTool->GetTransDuration(from->m_eventCode, to->m_eventCode, duration);
    unsigned int pairs = 0;
    m_pKFMTool->GetNumTransTextKeyPairs(from->m_eventCode, to->m_eventCode, pairs);
    if (pairs != 0) {
        m_pKFMTool->GetTransTextKeyPair(from->m_eventCode, to->m_eventCode, 0, startKey, targetKey);
    }
    if (blend) {
        to->m_spSequence->SetOffset(-NI_INFINITY);
        SetSequencePhase(to->m_spSequence, to->m_start * to->m_length);
        if (to->m_flags & FASF_Overlay) {
            m_spManager->Blend(to->m_spSequence, targetKey, duration, to->m_layer, NULL);
            duration = to->m_length;
        } else {
            m_spManager->Blend(to->m_spSequence, targetKey, duration, to->m_layer, NULL);
        }
    } else {
        m_spManager->Morph(from->m_spSequence, to->m_spSequence, duration, 0);
    }
    FAnimMorph* morph = new FAnimMorph;
    morph->m_pFrom = from;
    morph->m_pTo = to;
    morph->m_startTime = to->m_startTime;
    morph->m_duration = duration;
    morph->m_blend = blend;
    m_morphs.AddTail(morph);
}

void FAnimation::EndMorph(FAnimMorph* morph) {
    if (morph->m_pTo->m_flags & FASF_Overlay) {
        Stop(morph->m_pTo->m_eventCode);
        return;
    }
    if (!morph->m_blend) {
        m_spManager->StopMorph(morph->m_pFrom->m_spSequence, morph->m_pTo->m_spSequence);
        morph->m_pTo->m_flags |= FASF_KeepStartTime;
    } else {
        m_spManager->StopBlend(morph->m_pTo->m_spSequence);
    }
    m_morphs.Remove(morph);
    delete morph;
}

unsigned int FAnimation::GetActiveSequence(int layer) {
    NiTListIterator pos = m_active.GetHeadPos();
    while (pos != NULL) {
        FAnimSequence* active = m_active.GetNext(pos);
        if (active->m_layer == layer) {
            return active->m_eventCode;
        }
    }
    pos = m_morphs.GetHeadPos();
    while (pos != NULL) {
        FAnimMorph* morph = m_morphs.GetNext(pos);
        if (morph->m_pTo->m_layer == layer) {
            return morph->m_pTo->m_eventCode;
        }
    }
    return (unsigned int)-1;
}

void FAnimation::AddSequences() {
    NiTMapIterator pos = m_sequences.GetFirstPos();
    while (pos != NULL) {
        unsigned int eventCode;
        FAnimSequence* sequence;
        m_sequences.GetNext(pos, eventCode, sequence);
        if (sequence->m_spSequence != NULL) {
            m_spManager->AddSequence(sequence->m_spSequence, NULL, true);
        }
    }
}

float FAnimation::GetSequenceTime(NiControllerSequence* sequence) {
#ifdef PIRATES_MODERN
    // The time the sequence was last updated at (offset plus the manager's time, before frequency and phase). 1.1.2
    // kept it per controller and the original takes it from one that drove its target; 1.2.2's sequence keeps it.
    return sequence->GetLastTime();
#else
    // The time of the controller that drives its target (the target's highest priority), else of the reference
    // controller.
    for (unsigned int i = 0; i < sequence->GetCount(); i++) {
        NiTimeController* controller = sequence->GetControllerAt(i);
        if (controller != NULL && controller->GetEndKeyTime() != controller->GetBeginKeyTime() &&
            controller->GetManagerUpdate()) {
            NiAVObject* target = NiDynamicCast(NiAVObject, controller->GetTarget());
            if (target == NULL || target->GetSelectiveUpdate()) {
                if (controller->GetPriority() == NiTimeController::FindHighestPriority(controller->GetTarget())) {
                    return controller->GetLastTime();
                }
            }
        }
    }
    return sequence->GetLastTime();
#endif
}

void FAnimation::SetSequencePhase(NiControllerSequence* sequence, float phase) {
#ifdef PIRATES_MODERN
    // 1.1.2: the phase of every controller of the sequence; 1.2.2: the sequence's one phase (Activate).
    sequence->SetPhase(phase);
#else
    for (unsigned int i = 0; i < sequence->GetCount(); i++) {
        NiTimeController* controller = sequence->GetControllerAt(i);
        if (controller != NULL) {
            controller->SetPhase(phase);
        }
    }
#endif
}
