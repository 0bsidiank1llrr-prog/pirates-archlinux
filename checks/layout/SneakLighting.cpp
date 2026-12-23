// Layout of the town sneak's lighting as the original's instructions address it (render/SneakLighting: the
// constructor db5d0 writes the arrays, the list, the fog pointers and the lights; SetLightLevels db9a0, the passes and
// ClearFrameLists the rest; 914e0 news 0x2f4). Compiles to nothing; a wrong offset is a compile error.
#include <stddef.h>

#include "render/SneakLighting.h"

#define LAYOUT_CHECK(name, cond) typedef char name[(cond) ? 1 : -1]

LAYOUT_CHECK(SneakShadowsSize, sizeof(SneakShadows) == 0x2f4);
LAYOUT_CHECK(SneakShadowsLightRange, offsetof(SneakShadows, m_lightRange) == 0x000);
LAYOUT_CHECK(SneakShadowsReach, offsetof(SneakShadows, m_lightReachSquared) == 0x004);
LAYOUT_CHECK(SneakShadowsLightPos, offsetof(SneakShadows, m_lightPos) == 0x008);
LAYOUT_CHECK(SneakShadowsLightRot, offsetof(SneakShadows, m_lightRot) == 0x068);
LAYOUT_CHECK(SneakShadowsDirLight, offsetof(SneakShadows, m_dirLight) == 0x188);
LAYOUT_CHECK(SneakShadowsBackground, offsetof(SneakShadows, m_backgroundColor) == 0x194);
LAYOUT_CHECK(SneakShadowsIntensity, offsetof(SneakShadows, m_intensityMod) == 0x1a0);
LAYOUT_CHECK(SneakShadowsRedGreen, offsetof(SneakShadows, m_redGreenMod) == 0x1b0);
LAYOUT_CHECK(SneakShadowsAmbient, offsetof(SneakShadows, m_ambient) == 0x1c0);
LAYOUT_CHECK(SneakShadowsGuards, offsetof(SneakShadows, m_guards) == 0x1d0);
LAYOUT_CHECK(SneakShadowsBuildings, offsetof(SneakShadows, m_buildings) == 0x1e8);
LAYOUT_CHECK(SneakShadowsProps, offsetof(SneakShadows, m_props) == 0x200);
LAYOUT_CHECK(SneakShadowsCrew, offsetof(SneakShadows, m_crew) == 0x218);
LAYOUT_CHECK(SneakShadowsGround, offsetof(SneakShadows, m_pGround) == 0x230);
LAYOUT_CHECK(SneakShadowsPlayer, offsetof(SneakShadows, m_pPlayer) == 0x234);
LAYOUT_CHECK(SneakShadowsShadersLoaded, offsetof(SneakShadows, m_bShadersLoaded) == 0x238);
LAYOUT_CHECK(SneakShadowsShaders, offsetof(SneakShadows, m_shaders) == 0x23c);
LAYOUT_CHECK(SneakShadowsEnabled, offsetof(SneakShadows, m_bEnabled) == 0x24c);
LAYOUT_CHECK(SneakShadowsFogLength, offsetof(SneakShadows, m_fogLength) == 0x250);
LAYOUT_CHECK(SneakShadowsFogTimes, offsetof(SneakShadows, m_fogTimes) == 0x254);
LAYOUT_CHECK(SneakShadowsFog, offsetof(SneakShadows, m_spFog) == 0x2a4);
