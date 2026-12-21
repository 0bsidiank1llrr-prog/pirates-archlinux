// Layout of render/FAnimation's types as the original's instructions address them (the constructor, Update,
// Activate, CreateSequence, StartMorph). Compiles to nothing; a wrong offset is a compile error.
#include <stddef.h>

#include "render/AnimTagHandler.h"
#include "render/FAnimation.h"

#define LAYOUT_CHECK(name, cond) typedef char name[(cond) ? 1 : -1]

LAYOUT_CHECK(FAnimSequenceSize, sizeof(FAnimSequence) == 0x28);
LAYOUT_CHECK(FAnimSequenceEventCode, offsetof(FAnimSequence, m_eventCode) == 0x4);
LAYOUT_CHECK(FAnimSequenceStartTime, offsetof(FAnimSequence, m_startTime) == 0x8);
LAYOUT_CHECK(FAnimSequenceLength, offsetof(FAnimSequence, m_length) == 0xc);
LAYOUT_CHECK(FAnimSequenceFrequency, offsetof(FAnimSequence, m_frequency) == 0x10);
LAYOUT_CHECK(FAnimSequenceFlags, offsetof(FAnimSequence, m_flags) == 0x14);
LAYOUT_CHECK(FAnimSequenceStart, offsetof(FAnimSequence, m_start) == 0x18);
LAYOUT_CHECK(FAnimSequenceEnd, offsetof(FAnimSequence, m_end) == 0x1c);
LAYOUT_CHECK(FAnimSequenceMorphTime, offsetof(FAnimSequence, m_morphTime) == 0x20);
LAYOUT_CHECK(FAnimSequenceLayer, offsetof(FAnimSequence, m_layer) == 0x24);

LAYOUT_CHECK(FAnimMorphSize, sizeof(FAnimMorph) == 0x14);
LAYOUT_CHECK(FAnimMorphStartTime, offsetof(FAnimMorph, m_startTime) == 0x8);
LAYOUT_CHECK(FAnimMorphBlend, offsetof(FAnimMorph, m_blend) == 0x10);

LAYOUT_CHECK(FAnimationSize, sizeof(FAnimation) == 0x8c);
LAYOUT_CHECK(FAnimationKfmPath, offsetof(FAnimation, m_kfmPath) == 0x4);
LAYOUT_CHECK(FAnimationModelPath, offsetof(FAnimation, m_modelPath) == 0x8);
LAYOUT_CHECK(FAnimationKfDir, offsetof(FAnimation, m_kfDir) == 0xc);
LAYOUT_CHECK(FAnimationManager, offsetof(FAnimation, m_spManager) == 0x10);
LAYOUT_CHECK(FAnimationQueue, offsetof(FAnimation, m_queue) == 0x14);
LAYOUT_CHECK(FAnimationPending, offsetof(FAnimation, m_pending) == 0x24);
LAYOUT_CHECK(FAnimationActive, offsetof(FAnimation, m_active) == 0x34);
LAYOUT_CHECK(FAnimationMorphs, offsetof(FAnimation, m_morphs) == 0x44);
LAYOUT_CHECK(FAnimationLastFinished, offsetof(FAnimation, m_pLastFinished) == 0x54);
LAYOUT_CHECK(FAnimationKFMTool, offsetof(FAnimation, m_pKFMTool) == 0x58);
LAYOUT_CHECK(FAnimationSequences, offsetof(FAnimation, m_sequences) == 0x5c);
LAYOUT_CHECK(FAnimationUnused6C, offsetof(FAnimation, m_unused6C) == 0x6c);
LAYOUT_CHECK(FAnimationMorphTimes, offsetof(FAnimation, m_pMorphTimes) == 0x84);
LAYOUT_CHECK(FAnimationFreeRunning, offsetof(FAnimation, m_freeRunning) == 0x88);
LAYOUT_CHECK(FAnimationTagsCached, offsetof(FAnimation, m_tagsCached) == 0x89);

LAYOUT_CHECK(FAnimTagHandlerCaches, offsetof(FAnimTagHandler, m_caches) == 0x4);
