#include "render/AnimTagHandler.h"

#include <stdarg.h>

#include "core/Remarks.h"
#include "game/GameGlobals.h"
#include "render/FAnimation.h"

const char* g_animTagHandlerRemarkGroup = "FAnimTagHandler";
// Registered when the program starts, as the original's static initialiser does (the id is not used).
static const char* s_animTagHandlerRemarkGroupId = RegisterRemarkGroup(g_animTagHandlerRemarkGroup);
FAnimTagHandler* g_pAnimTagHandler;

bool OutputAnimTagHandlerRemarksF(int level, const char* format, ...) {
    if (!g_bOutputRemarks || (level != RL_Always && g_remarkLevels == 0)) {
        return false;
    }
    va_list args;
    va_start(args, format);
    return OutputRemarksVF(g_animTagHandlerRemarkGroup, level, format, args);
}

void FAnimTagHandler::ProcessTags(FAnimation* animation, float time) {
    NiTListIterator pos = animation->m_active.GetHeadPos();
    while (pos != NULL) {
        FAnimSequence* sequence = animation->m_active.GetNext(pos);
        float sequenceTime = time - sequence->m_startTime;
        FAnimTagCache* cache;
        if (!m_caches.GetAt(sequence, cache)) {
            if (sequenceTime > sequence->m_length) {
                continue;
            }
            cache = CreateCache(sequence, sequenceTime);
        }
        if (cache->m_time > sequenceTime) {
            OutputAnimTagHandlerRemarksF(RL_Warning, "Attempt to reverse animation! (anim=0x%x, oldtime=%f, newtime=%f)\n",
                                         animation, cache->m_time, sequenceTime);
            Invalidate(sequence);
            continue;
        }
        if (cache->m_time != sequenceTime || (cache->m_flags & FATC_New)) {
            cache->m_time = sequenceTime;
            cache->m_flags &= ~FATC_New;
            while (cache->m_keys.GetSize() != 0 && cache->m_keys.GetHead()->GetTime() <= sequenceTime) {
                NiTextKey* key = cache->m_keys.RemoveHead();
                HandleTag(animation, sequence, sequenceTime, String(key->GetText()));
            }
        }
    }
}

void FAnimTagHandler::Invalidate(FAnimSequence* sequence) {
    FAnimTagCache* cache;
    if (m_caches.GetAt(sequence, cache)) {
        m_caches.RemoveAt(sequence);
        DeleteCache(cache);
    } else {
        OutputAnimTagHandlerRemarksF(RL_Warning, "Attempt to invalidate cache for uncached animation (anim=0x%x)",
                                     sequence);
    }
}

FAnimTagCache* FAnimTagHandler::CreateCache(FAnimSequence* sequence, float time) {
    FAnimTagCache* cache = NewCache();
    cache->m_time = time;
    cache->m_keys.RemoveAll();
    unsigned int count;
    NiTextKey* keys = sequence->m_spSequence->GetTextKeys()->GetKeys(count);
    for (unsigned int i = 0; i < count; i++) {
        cache->m_keys.AddTail(&keys[i]);
    }
    cache->m_flags = FATC_New;
    m_caches.SetAt(sequence, cache);
    return cache;
}
