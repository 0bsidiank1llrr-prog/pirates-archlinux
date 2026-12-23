// Layout of u129's types as the original's instructions address them (FAnimTagHandler::ProcessTags / CreateCache,
// FInterfaceAccumulator's members). Compiles to nothing; a wrong offset is a compile error.
#include <stddef.h>

#include "render/AnimTagHandler.h"
#include "ui/FxWidgets.h"

#define LAYOUT_CHECK(name, cond) typedef char name[(cond) ? 1 : -1]

LAYOUT_CHECK(FAnimTagCacheSize, sizeof(FAnimTagCache) == 0x18);
LAYOUT_CHECK(FAnimTagCacheKeys, offsetof(FAnimTagCache, m_keys) == 0x4);
LAYOUT_CHECK(FAnimTagCacheFlags, offsetof(FAnimTagCache, m_flags) == 0x14);
LAYOUT_CHECK(FAnimTagHandlerCaches, offsetof(FAnimTagHandler, m_caches) == 0x4);

LAYOUT_CHECK(FInterfaceAccumulatorClipRects, offsetof(FInterfaceAccumulator, m_clipRects) == 0x38);
LAYOUT_CHECK(FInterfaceAccumulatorSortedClipRects, offsetof(FInterfaceAccumulator, m_pClipRects) == 0x50);
LAYOUT_CHECK(FInterfaceAccumulatorSize, sizeof(FInterfaceAccumulator) == 0x54);
