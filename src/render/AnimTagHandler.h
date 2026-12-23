#ifndef RENDER_ANIMTAGHANDLER_H
#define RENDER_ANIMTAGHANDLER_H

#include <NiMain.h>
#include <NiAnimation.h>

#include "core/String.h"

class FAnimation;
struct FAnimSequence;

// One playing sequence's text keys not yet handed out, in time order.
struct FAnimTagCache {
    float m_time;                       // the sequence time the keys have been handed out up to
    NiTPointerList<NiTextKey*> m_keys;  // pointers into the sequence's NiTextKeyExtraData
    unsigned int m_flags;               // FATC_New until ProcessTags has looked at it once
};

enum {
    FATC_New = 0x1,
};

// Hands the text keys of FAnimation's playing sequences to HandleTag as their times are passed ("FAnimTagHandler",
// its remarks' group), keeping an FAnimTagCache per sequence.
//
// An interface: the image has no class implementing it (no vtable with these members) and nothing sets
// g_pAnimTagHandler, which FAnimation tests before every call. The text keys the game acts on are read elsewhere
// (SceneModel::PlayTextKeyEffect).
class FAnimTagHandler {
public:
    // A key of the sequence was passed; time is the sequence's time now (not the key's).
    virtual void HandleTag(FAnimation* animation, FAnimSequence* sequence, float time, String tag) = 0;
    virtual FAnimTagCache* NewCache() = 0;
    virtual void DeleteCache(FAnimTagCache* cache) = 0;

    // Hands out the keys of each active sequence of the animation up to the time (the animation's clock).
    void ProcessTags(FAnimation* animation, float time);
    // Drops the sequence's cache ("Attempt to invalidate cache for uncached animation" when it has none).
    void Invalidate(FAnimSequence* sequence);
    // A cache of all the sequence's keys, at the time.
    FAnimTagCache* CreateCache(FAnimSequence* sequence, float time);

    NiTPointerMap<FAnimSequence*, FAnimTagCache*> m_caches;
};

extern FAnimTagHandler* g_pAnimTagHandler;

// The remark wrapper for the group "FAnimTagHandler".
bool OutputAnimTagHandlerRemarksF(int level, const char* format, ...);

#endif
