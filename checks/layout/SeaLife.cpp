// Layout of sailing/SeaLife's classes as the original's instructions address them (the constructors' operator new
// sizes, Update's field accesses). Compiles to nothing; a wrong offset is a compile error.
#include <stddef.h>

#include "sailing/SeaLife.h"

#define LAYOUT_CHECK(name, cond) typedef char name[(cond) ? 1 : -1]

LAYOUT_CHECK(SeaCreaturePosition, offsetof(SeaCreature, m_position) == 0xc);
LAYOUT_CHECK(SeaCreatureDirection, offsetof(SeaCreature, m_direction) == 0x18);
LAYOUT_CHECK(SeaCreatureKind, offsetof(SeaCreature, m_kind) == 0x28);
LAYOUT_CHECK(SeaCreatureDone, offsetof(SeaCreature, m_bDone) == 0x30);
LAYOUT_CHECK(SeaDolphinSize, sizeof(SeaDolphin) == 0x6c);
LAYOUT_CHECK(SeaDolphinOffset, offsetof(SeaDolphin, m_offset) == 0x38);
LAYOUT_CHECK(SeaDolphinOpacity, offsetof(SeaDolphin, m_opacity) == 0x50);
LAYOUT_CHECK(SeaDolphinSplashStart, offsetof(SeaDolphin, m_splashStartMs) == 0x58);
LAYOUT_CHECK(SeaDolphinSplashPosition, offsetof(SeaDolphin, m_splashPosition) == 0x60);
LAYOUT_CHECK(SeaGullSize, sizeof(SeaGull) == 0x50);
LAYOUT_CHECK(SeaGullStateStart, offsetof(SeaGull, m_stateStartMs) == 0x40);
LAYOUT_CHECK(SeaGullGoingHome, offsetof(SeaGull, m_bGoingHome) == 0x4c);
