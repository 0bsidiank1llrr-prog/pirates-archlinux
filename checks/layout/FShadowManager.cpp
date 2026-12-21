// Layout of the shadow manager, the render texture, the quad mesh builder, the shadow and the advanced lighting as
// the original's instructions address them (render/FShadowManager: the constructors 10b1d0 / 10be00 write every
// field; InitEngine news 0x24, the callers 0x14 / 0x34 / 0x68, RenderFrame 0x18). Compiles to nothing; a wrong offset
// is a compile error.
#include <stddef.h>

#include "render/AdvancedLighting.h"
#include "render/FShadowManager.h"

#define LAYOUT_CHECK(name, cond) typedef char name[(cond) ? 1 : -1]

LAYOUT_CHECK(FShadowManagerSize, sizeof(FShadowManager) == 0x24);
LAYOUT_CHECK(FShadowManagerDisabled, offsetof(FShadowManager, m_bDisabled) == 0x00);
LAYOUT_CHECK(FShadowManagerCameraChanged, offsetof(FShadowManager, m_bCameraChanged) == 0x01);
LAYOUT_CHECK(FShadowManagerCos, offsetof(FShadowManager, m_cosTurnThreshold) == 0x04);
LAYOUT_CHECK(FShadowManagerCamera, offsetof(FShadowManager, m_spCamera) == 0x08);
LAYOUT_CHECK(FShadowManagerPolygon, offsetof(FShadowManager, m_spPolygon) == 0x0c);
LAYOUT_CHECK(FShadowManagerColor, offsetof(FShadowManager, m_shadowColor) == 0x10);
LAYOUT_CHECK(FShadowManagerShadows, offsetof(FShadowManager, m_pShadows) == 0x20);

LAYOUT_CHECK(RenderTextureSize, sizeof(RenderTexture) == 0x14);
LAYOUT_CHECK(RenderTextureScene, offsetof(RenderTexture, m_spScene) == 0x04);
LAYOUT_CHECK(RenderTextureCamera, offsetof(RenderTexture, m_pCamera) == 0x08);
LAYOUT_CHECK(RenderTextureDraw, offsetof(RenderTexture, m_draw) == 0x0c);
LAYOUT_CHECK(RenderTextureTime, offsetof(RenderTexture, m_time) == 0x10);

LAYOUT_CHECK(QuadMeshBuilderSize, sizeof(QuadMeshBuilder) == 0x34);
LAYOUT_CHECK(QuadMeshBuilderVertexCount, offsetof(QuadMeshBuilder, m_vertexCount) == 0x04);
LAYOUT_CHECK(QuadMeshBuilderMaxTriangles, offsetof(QuadMeshBuilder, m_maxTriangles) == 0x08);
LAYOUT_CHECK(QuadMeshBuilderRemap, offsetof(QuadMeshBuilder, m_remap) == 0x0c);
LAYOUT_CHECK(QuadMeshBuilderVertices, offsetof(QuadMeshBuilder, m_vertices) == 0x10);
LAYOUT_CHECK(QuadMeshBuilderIndices, offsetof(QuadMeshBuilder, m_indices) == 0x14);
LAYOUT_CHECK(QuadMeshBuilderUsed, offsetof(QuadMeshBuilder, m_usedVertices) == 0x18);
LAYOUT_CHECK(QuadMeshBuilderIndexCount, offsetof(QuadMeshBuilder, m_indexCount) == 0x1a);
LAYOUT_CHECK(QuadMeshBuilderTriangles, offsetof(QuadMeshBuilder, m_triangleCount) == 0x1c);
LAYOUT_CHECK(QuadMeshBuilderStrips, offsetof(QuadMeshBuilder, m_stripCount) == 0x1e);
LAYOUT_CHECK(QuadMeshBuilderStripLengths, offsetof(QuadMeshBuilder, m_stripLengths) == 0x20);
LAYOUT_CHECK(QuadMeshBuilderLastQuad, offsetof(QuadMeshBuilder, m_lastQuad) == 0x24);
LAYOUT_CHECK(QuadMeshBuilderType, offsetof(QuadMeshBuilder, m_type) == 0x2c);
LAYOUT_CHECK(QuadMeshBuilderGeometry, offsetof(QuadMeshBuilder, m_pGeometry) == 0x30);

LAYOUT_CHECK(SceneModelShadowSize, sizeof(SceneModelShadow) == 0x68);
LAYOUT_CHECK(SceneModelShadowStrips, offsetof(SceneModelShadow, m_bStrips) == 0x01);
LAYOUT_CHECK(SceneModelShadowSkinned, offsetof(SceneModelShadow, m_bSkinned) == 0x02);
LAYOUT_CHECK(SceneModelShadowUnused04, offsetof(SceneModelShadow, m_unused04) == 0x04);
LAYOUT_CHECK(SceneModelShadowNode, offsetof(SceneModelShadow, m_pNode) == 0x08);
LAYOUT_CHECK(SceneModelShadowEdgeCount, offsetof(SceneModelShadow, m_edgeCount) == 0x0c);
LAYOUT_CHECK(SceneModelShadowEdges, offsetof(SceneModelShadow, m_edges) == 0x10);
LAYOUT_CHECK(SceneModelShadowDirection, offsetof(SceneModelShadow, m_direction) == 0x14);
LAYOUT_CHECK(SceneModelShadowModelDirection, offsetof(SceneModelShadow, m_modelDirection) == 0x20);
LAYOUT_CHECK(SceneModelShadowDeformedVertices, offsetof(SceneModelShadow, m_pDeformedVertices) == 0x2c);
LAYOUT_CHECK(SceneModelShadowDeformedNormals, offsetof(SceneModelShadow, m_pDeformedNormals) == 0x30);
LAYOUT_CHECK(SceneModelShadowVolumeVertexCount, offsetof(SceneModelShadow, m_volumeVertexCount) == 0x34);
LAYOUT_CHECK(SceneModelShadowVolumeTriangleCount, offsetof(SceneModelShadow, m_volumeTriangleCount) == 0x38);
LAYOUT_CHECK(SceneModelShadowVolumeVertices, offsetof(SceneModelShadow, m_pVolumeVertices) == 0x3c);
LAYOUT_CHECK(SceneModelShadowVolumeTriangles, offsetof(SceneModelShadow, m_pVolumeTriangles) == 0x40);
LAYOUT_CHECK(SceneModelShadowFaceCount, offsetof(SceneModelShadow, m_faceCount) == 0x44);
LAYOUT_CHECK(SceneModelShadowFaceNormals, offsetof(SceneModelShadow, m_faceNormals) == 0x48);
LAYOUT_CHECK(SceneModelShadowFaceIndices, offsetof(SceneModelShadow, m_faceIndices) == 0x4c);
LAYOUT_CHECK(SceneModelShadowCapCount, offsetof(SceneModelShadow, m_capIndexCount) == 0x50);
LAYOUT_CHECK(SceneModelShadowCapIndices, offsetof(SceneModelShadow, m_capIndices) == 0x54);
LAYOUT_CHECK(SceneModelShadowVolume, offsetof(SceneModelShadow, m_spVolume) == 0x58);
LAYOUT_CHECK(SceneModelShadowStencil, offsetof(SceneModelShadow, m_spStencil) == 0x5c);
LAYOUT_CHECK(SceneModelShadowAlpha, offsetof(SceneModelShadow, m_spAlpha) == 0x60);
LAYOUT_CHECK(SceneModelShadowZBuffer, offsetof(SceneModelShadow, m_spZBuffer) == 0x64);

LAYOUT_CHECK(AdvancedLightingSize, sizeof(AdvancedLighting) == 0x18);
LAYOUT_CHECK(AdvancedLightingLists, offsetof(AdvancedLighting, m_pReflectiveLists) == 0x08);
LAYOUT_CHECK(AdvancedLightingDark, offsetof(AdvancedLighting, m_darkAmount) == 0x0c);
LAYOUT_CHECK(AdvancedLightingAdd, offsetof(AdvancedLighting, m_addAmount) == 0x10);
LAYOUT_CHECK(AdvancedLightingShadow, offsetof(AdvancedLighting, m_shadowDarkness) == 0x14);
