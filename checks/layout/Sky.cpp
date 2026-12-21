// Layout of the sky dome and the spy glass as the original's instructions address them (render/Sky: the
// constructors d94f0 / d9bf0 write every field; u015 news 0x28 and 0x5c bytes). Compiles to nothing; a wrong offset
// is a compile error.
#include <stddef.h>

#include "render/SceneModel.h"
#include "render/Sky.h"

#define LAYOUT_CHECK(name, cond) typedef char name[(cond) ? 1 : -1]

LAYOUT_CHECK(SkyBoxSize, sizeof(SkyBox) == 0x18);
LAYOUT_CHECK(SkyBoxEntity, offsetof(SkyBox, m_pEntity) == 0x14);
LAYOUT_CHECK(SkyDomeSize, sizeof(SkyDome) == 0x28);
LAYOUT_CHECK(SkyDomeFarPlane, offsetof(SkyDome, m_farPlane) == 0x18);
LAYOUT_CHECK(SkyDomeClouds, offsetof(SkyDome, m_spClouds) == 0x1c);
LAYOUT_CHECK(SkyDomeCloudLight, offsetof(SkyDome, m_spCloudLight) == 0x20);
LAYOUT_CHECK(SkyDomeCloudTime, offsetof(SkyDome, m_cloudTime) == 0x24);

LAYOUT_CHECK(SpyGlassSize, sizeof(SpyGlass) == 0x5c);
LAYOUT_CHECK(SpyGlassTexture, offsetof(SpyGlass, m_spTexture) == 0x00);
LAYOUT_CHECK(SpyGlassCamera, offsetof(SpyGlass, m_spCamera) == 0x04);
LAYOUT_CHECK(SpyGlassViewCamera, offsetof(SpyGlass, m_spViewCamera) == 0x08);
LAYOUT_CHECK(SpyGlassModel, offsetof(SpyGlass, m_pModel) == 0x0c);
LAYOUT_CHECK(SpyGlassShown, offsetof(SpyGlass, m_bShown) == 0x10);
LAYOUT_CHECK(SpyGlassFrameX, offsetof(SpyGlass, m_frameX) == 0x14);
LAYOUT_CHECK(SpyGlassDepth, offsetof(SpyGlass, m_depth) == 0x18);
LAYOUT_CHECK(SpyGlassFrameY, offsetof(SpyGlass, m_frameY) == 0x1c);
LAYOUT_CHECK(SpyGlassSizePercent, offsetof(SpyGlass, m_size) == 0x20);
LAYOUT_CHECK(SpyGlassPosition, offsetof(SpyGlass, m_position) == 0x24);
LAYOUT_CHECK(SpyGlassAngles, offsetof(SpyGlass, m_angles) == 0x30);
LAYOUT_CHECK(SpyGlassFov, offsetof(SpyGlass, m_fov) == 0x3c);
LAYOUT_CHECK(SpyGlassViewModelPending, offsetof(SpyGlass, m_bViewModelPending) == 0x40);
LAYOUT_CHECK(SpyGlassViewedModel, offsetof(SpyGlass, m_spViewedModel) == 0x44);
LAYOUT_CHECK(SpyGlassViewedModelSource, offsetof(SpyGlass, m_pViewedModelSource) == 0x48);
LAYOUT_CHECK(SpyGlassViewAngleZ, offsetof(SpyGlass, m_viewAngleZ) == 0x4c);
LAYOUT_CHECK(SpyGlassViewSize, offsetof(SpyGlass, m_viewSize) == 0x58);
