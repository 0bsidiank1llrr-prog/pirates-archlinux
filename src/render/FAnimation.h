#ifndef RENDER_FANIMATION_H
#define RENDER_FANIMATION_H

#include <NiControllerManager.h>
#include <NiControllerSequence.h>
#include <NiTArray.h>
#include <NiTPointerList.h>
#include <NiTPointerMap.h>
#include <NiTStringMap.h>

class NiAVObject;
class NiKFMTool;
struct IniFile;

// FAnimSequence::m_flags.
enum eFAnimSequenceFlags {
    FASF_Loops = 0x1,          // the reference controller cycles (LOOP); a loop runs until it is replaced
    FASF_KeepStartTime = 0x2,  // a morph into it ended: Activate keeps m_startTime
    FASF_Overlay = 0x4,        // played on a layer of 1000 or more: blended in, not morphed
    FASF_Finished = 0x10,      // it ran out and was deactivated
    FASF_FromQueue = 0x20,     // started by the queue after a morph; the last finished one is not morphed from
};

// One sequence of the .kfm as FAnimation plays it (event code -1: the "none" sequence).
struct FAnimSequence {
    FAnimSequence(NiControllerSequence* sequence, unsigned int eventCode) {
        m_spSequence = sequence;
        m_eventCode = eventCode;
        m_flags = 0;
        m_morphTime = -1.0f;
    }

    NiControllerSequencePtr m_spSequence;
    unsigned int m_eventCode;
    float m_startTime;  // FAnimation::m_time when it started
    float m_length;     // end key time - begin key time
    float m_frequency;
    unsigned int m_flags;  // eFAnimSequenceFlags
    float m_start;         // the part of it that plays, as fractions of the length
    float m_end;
    float m_morphTime;  // "MORPHn" of the model's .Time file, -1 without
    int m_layer;        // the controller manager's priority; 1000 and up are overlays
};

// A transition between two sequences in progress (NiControllerManager::Morph, or Blend for an overlay).
struct FAnimMorph {
    FAnimSequence* m_pFrom;
    FAnimSequence* m_pTo;
    float m_startTime;
    float m_duration;
    bool m_blend;
};

// A model's .kfm animation player: the .kfm's sequences on an NiControllerManager, played on layers, queued, and
// morphed into each other as the .kfm's transitions say ("FAnimation::Update"). The FxWidgets and the scene models
// own one each. Sequences are identified by their .kfm event codes.
class FAnimation {
public:
    FAnimation();
    ~FAnimation();

    // Reads the .kfm (shared by path) and the model's .Time file; m_modelPath is then the model's .nif. With
    // loadSequences, the sequences are loaded as well.
    void Load(const char* kfmPath, bool freeRunning, bool loadSequences);
    void LoadSequences();
    // Makes the controller manager on the model's root (the .kfm's model root) and gives it the sequences.
    void SetTarget(NiAVObject* root);
    void Unload();

    // Advances the clock by time (or sets it, with absolute) and runs what ends, morphs and the queue.
    void Update(float time, bool absolute);
    // Plays the sequence on the layer now (morphing from what plays on it when the .kfm allows).
    void Play(unsigned int eventCode, float frequency, int layer, float start, float end);
    // Plays it when what plays on the layer ends.
    void Queue(unsigned int eventCode, float frequency, int layer, float start, float end);
    void Stop(unsigned int eventCode);
    // Stops every sequence of the .kfm; false when there is no .kfm.
    bool StopAll();
    // Drops the queued sequences of the layer, -1: all of them.
    void ClearQueue(int layer);
    // The event code of what plays on the layer, -1 for none.
    unsigned int GetActiveSequence(int layer);

    FAnimSequence* CreateSequence(unsigned int eventCode, NiControllerSequencePtr spSequence);
    void Activate(FAnimSequence* sequence, bool keepStartTime);
    void StartMorph(FAnimSequence* from, FAnimSequence* to);
    void EndMorph(FAnimMorph* morph);
    void FinishOverlayMorph(unsigned int eventCode);
    void ClearMorphs();
    void ClearSequences();
    void ReleaseCachedSequences();
    void AddSequences();

    static NiKFMTool* GetKFMTool(const char* path);
    static void ReleaseCaches();
    // Out of line at every call in the original.
    static __declspec(noinline) float GetSequenceTime(NiControllerSequence* sequence);
    static __declspec(noinline) void SetSequencePhase(NiControllerSequence* sequence, float phase);

    float m_time;
    char* m_kfmPath;
    char* m_modelPath;  // the .kfm's directory + its default .nif path + its model path
    char* m_kfDir;      // the .kfm's directory + its default .kf path
    NiControllerManagerPtr m_spManager;
    NiTPointerList<FAnimSequence*> m_queue;    // Queue's, played one after the other
    NiTPointerList<FAnimSequence*> m_pending;  // Play's, started by the next Update
    NiTPointerList<FAnimSequence*> m_active;
    NiTPointerList<FAnimMorph*> m_morphs;
    FAnimSequence* m_pLastFinished;
    NiKFMTool* m_pKFMTool;  // shared by path (GetKFMTool); its model root names the node the sequences drive
    NiTPointerMap<unsigned int, FAnimSequence*> m_sequences;  // by event code
    NiTArray<void*> m_unused6C;
    IniFile* m_pMorphTimes;  // the model's .Time file while the sequences load
    bool m_freeRunning;            // Load's second argument: Update leaves the lists alone, Activate keeps the phase
    bool m_tagsCached;       // g_pAnimTagHandler has this animation's tags

    static NiTStringMap<NiControllerSequencePtr>* ms_pSequences;  // by .kf path
    static NiTStringMap<NiKFMTool*>* ms_pKFMTools;               // by .kfm path
};

#endif
