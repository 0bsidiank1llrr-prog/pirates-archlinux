// Layout of SceneModel and its animation as the original's instructions address them (render/SceneModel: Reset
// baae0 writes every field, Clone bb500, Unload baf50; the animation's constructors b9f20 / ba190). Compiles to
// nothing; a wrong offset is a compile error.
#include <stddef.h>

#include "render/FShadowManager.h"
#include "render/FTrail.h"
#include "render/SceneModel.h"
#include "render/ShadowProjector.h"
#include "terrain/FLandscape.h"

#define LAYOUT_CHECK(name, cond) typedef char name[(cond) ? 1 : -1]

LAYOUT_CHECK(SceneModelSize, sizeof(SceneModel) == 0xc0);
LAYOUT_CHECK(SceneModelMagic, offsetof(SceneModel, m_magic) == 0x08);
LAYOUT_CHECK(SceneModelCreatedMs, offsetof(SceneModel, m_createdMs) == 0x0c);
LAYOUT_CHECK(SceneModelNextInstance, offsetof(SceneModel, m_pNextInstance) == 0x10);
LAYOUT_CHECK(SceneModelPrevInstance, offsetof(SceneModel, m_pPrevInstance) == 0x14);
LAYOUT_CHECK(SceneModelParent, offsetof(SceneModel, m_pParent) == 0x18);
LAYOUT_CHECK(SceneModelRoot, offsetof(SceneModel, m_pRoot) == 0x1c);
LAYOUT_CHECK(SceneModelFlags, offsetof(SceneModel, m_flags) == 0x20);
LAYOUT_CHECK(SceneModelDrawn, offsetof(SceneModel, m_bDrawn) == 0x24);
LAYOUT_CHECK(SceneModelLightsScene, offsetof(SceneModel, m_bLightsScene) == 0x25);
LAYOUT_CHECK(SceneModelTime, offsetof(SceneModel, m_time) == 0x28);
LAYOUT_CHECK(SceneModelDuration, offsetof(SceneModel, m_duration) == 0x2c);
LAYOUT_CHECK(SceneModelAnimationId, offsetof(SceneModel, m_animation) == 0x30);
LAYOUT_CHECK(SceneModelWidth, offsetof(SceneModel, m_width) == 0x34);
LAYOUT_CHECK(SceneModelHeight, offsetof(SceneModel, m_height) == 0x38);
LAYOUT_CHECK(SceneModelShipOptions, offsetof(SceneModel, m_shipOptions) == 0x3c);
LAYOUT_CHECK(SceneModelHullDamage, offsetof(SceneModel, m_hullDamage) == 0x40);
LAYOUT_CHECK(SceneModelSailDamage, offsetof(SceneModel, m_sailDamage) == 0x44);
LAYOUT_CHECK(SceneModelSailSpread, offsetof(SceneModel, m_sailSpread) == 0x48);
LAYOUT_CHECK(SceneModelHullShader, offsetof(SceneModel, m_bHullShader) == 0x4c);
LAYOUT_CHECK(SceneModelRopesHidden, offsetof(SceneModel, m_bRopesHidden) == 0x4d);
LAYOUT_CHECK(SceneModelLoading, offsetof(SceneModel, m_pLoading) == 0x50);
LAYOUT_CHECK(SceneModelOnLoaded, offsetof(SceneModel, m_pfnOnLoaded) == 0x54);
LAYOUT_CHECK(SceneModelLitNode, offsetof(SceneModel, m_pLitNode) == 0x58);
LAYOUT_CHECK(SceneModelLightSet, offsetof(SceneModel, m_lightSet) == 0x5c);
LAYOUT_CHECK(SceneModelAnimationRoot, offsetof(SceneModel, m_pAnimationRoot) == 0x60);
LAYOUT_CHECK(SceneModelKfm, offsetof(SceneModel, m_spKfm) == 0x64);
LAYOUT_CHECK(SceneModelTrail, offsetof(SceneModel, m_pTrail) == 0x68);
LAYOUT_CHECK(SceneModelLightDirection, offsetof(SceneModel, m_lightDirection) == 0x6c);
LAYOUT_CHECK(SceneModelShadowPoint, offsetof(SceneModel, m_shadowPoint) == 0x78);
LAYOUT_CHECK(SceneModelShadows, offsetof(SceneModel, m_pShadows) == 0x84);
LAYOUT_CHECK(SceneModelLights, offsetof(SceneModel, m_pLights) == 0x88);
LAYOUT_CHECK(SceneModelSails, offsetof(SceneModel, m_pSails) == 0x8c);
LAYOUT_CHECK(SceneModelShadowProjector, offsetof(SceneModel, m_pShadowProjector) == 0x90);
LAYOUT_CHECK(SceneModelParts, offsetof(SceneModel, m_parts) == 0x94);
LAYOUT_CHECK(SceneModelAnimations, offsetof(SceneModel, m_pAnimations) == 0xa4);
LAYOUT_CHECK(SceneModelOpacity, offsetof(SceneModel, m_opacity) == 0xa8);
LAYOUT_CHECK(SceneModelProjected, offsetof(SceneModel, m_bProjected) == 0xac);
LAYOUT_CHECK(SceneModelProjectedX, offsetof(SceneModel, m_projectedX) == 0xb0);
LAYOUT_CHECK(SceneModelProjectedY, offsetof(SceneModel, m_projectedY) == 0xb4);
LAYOUT_CHECK(SceneModelUnusedB8, offsetof(SceneModel, m_unusedB8) == 0xb8);
LAYOUT_CHECK(SceneModelLowDetail, offsetof(SceneModel, m_pLowDetail) == 0xbc);

LAYOUT_CHECK(SceneModelAnimationSize, sizeof(SceneModelAnimation) == 0x30);
LAYOUT_CHECK(SceneModelAnimationName, offsetof(SceneModelAnimation, m_spName) == 0x08);
LAYOUT_CHECK(SceneModelAnimationDuration, offsetof(SceneModelAnimation, m_duration) == 0x0c);
LAYOUT_CHECK(SceneModelAnimationLastTime, offsetof(SceneModelAnimation, m_lastTime) == 0x10);
LAYOUT_CHECK(SceneModelAnimationCloneControllers, offsetof(SceneModelAnimation, m_bCloneControllers) == 0x14);
LAYOUT_CHECK(SceneModelAnimationRootNode, offsetof(SceneModelAnimation, m_pRoot) == 0x18);
LAYOUT_CHECK(SceneModelAnimationCycleType, offsetof(SceneModelAnimation, m_cycleType) == 0x1c);
LAYOUT_CHECK(SceneModelAnimationTargets, offsetof(SceneModelAnimation, m_pTargets) == 0x20);
LAYOUT_CHECK(SceneModelAnimationTargetNames, offsetof(SceneModelAnimation, m_pTargetNames) == 0x24);
LAYOUT_CHECK(SceneModelAnimationControllers, offsetof(SceneModelAnimation, m_pControllers) == 0x28);
LAYOUT_CHECK(SceneModelAnimationTextKeys, offsetof(SceneModelAnimation, m_spTextKeys) == 0x2c);

LAYOUT_CHECK(SceneModelNameSize, sizeof(SceneModelName) == 0x0c);
LAYOUT_CHECK(SceneModelLoadModel, offsetof(SceneModelLoad, m_pModel) == 0x10);
LAYOUT_CHECK(SceneModelShadowNode, offsetof(SceneModelShadow, m_pNode) == 0x08);
LAYOUT_CHECK(SceneModelShadowDirection, offsetof(SceneModelShadow, m_direction) == 0x14);
LAYOUT_CHECK(ShadowProjectorSize, sizeof(ShadowProjector) == 0x24);
LAYOUT_CHECK(ShadowProjectorEffect, offsetof(ShadowProjector, m_spEffect) == 0x08);
LAYOUT_CHECK(ShadowProjectorRoot, offsetof(ShadowProjector, m_pRoot) == 0x10);
LAYOUT_CHECK(ShadowProjectorDirection, offsetof(ShadowProjector, m_direction) == 0x14);
LAYOUT_CHECK(ShadowProjectorNode, offsetof(ShadowProjector, m_pNode) == 0x20);
LAYOUT_CHECK(FShadowManagerShadows, offsetof(FShadowManager, m_pShadows) == 0x20);
LAYOUT_CHECK(SceneModelShadowUnused04, offsetof(SceneModelShadow, m_unused04) == 0x04);
LAYOUT_CHECK(SceneModelShadowNode, offsetof(SceneModelShadow, m_pNode) == 0x08);
LAYOUT_CHECK(SceneModelShadowDirection, offsetof(SceneModelShadow, m_direction) == 0x14);
LAYOUT_CHECK(SwordTrailOn, offsetof(FTrail, m_bOn) == 0x18);
LAYOUT_CHECK(SwordTrailTop, offsetof(FTrail, m_pTop) == 0x1c);
LAYOUT_CHECK(SwordTrailBottom, offsetof(FTrail, m_pBottom) == 0x20);
// ApplyLoadFlags bae36 tests it, LoadCharacterModel af680 sets it.
LAYOUT_CHECK(SceneModelNoSorterFlag, SMF_NO_SORTER == 0x40000);
LAYOUT_CHECK(SceneModelLoadLoaded, offsetof(SceneModelLoad, m_pfnLoaded) == 0x04);
LAYOUT_CHECK(SceneModelLoadModel, offsetof(SceneModelLoad, m_pModel) == 0x10);
