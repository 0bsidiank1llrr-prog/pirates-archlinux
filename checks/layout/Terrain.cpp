// Layout of the terrain lane's types as the original's instructions address them (terrain/LandscapeConfig's
// functions, Terrain's constructor, FLandscape::InitLandscape, the stream controller's accessors). Compiles to
// nothing; a wrong offset is a compile error.
#include <stddef.h>

#include "render/FPropertyOverrideAccumulator.h"
#include "render/ShadowProjector.h"
#include "terrain/FLandscape.h"
#include "terrain/LandscapeConfig.h"
#include "terrain/LandscapeStreaming.h"
#include "terrain/LandscapeTypes.h"
#include "terrain/Terrain.h"
#include "terrain/TerrainShader.h"

#define LAYOUT_CHECK(name, cond) typedef char name[(cond) ? 1 : -1]

LAYOUT_CHECK(FLandscapeSize, sizeof(FLandscape) == 0xac);
LAYOUT_CHECK(FLandscapeHeights, offsetof(FLandscape, m_heights) == 0x54);
LAYOUT_CHECK(FLandscapeWidth, offsetof(FLandscape, m_width) == 0x6c);
LAYOUT_CHECK(FLandscapeScaleX, offsetof(FLandscape, m_scaleX) == 0x84);
LAYOUT_CHECK(FLandscapeTextureScaleX, offsetof(FLandscape, m_textureScaleX) == 0x90);
LAYOUT_CHECK(FLandscapeLoaded, offsetof(FLandscape, m_bLoaded) == 0xa0);
LAYOUT_CHECK(FLandscapeUnscaledTexCoords, offsetof(FLandscape, m_bUnscaledTexCoords) == 0xa4);
LAYOUT_CHECK(FLandscapeRenderMode, offsetof(FLandscape, m_pRenderMode) == 0xa8);
LAYOUT_CHECK(TerrainSize, sizeof(Terrain) == 0x124);
LAYOUT_CHECK(TerrainCanopyNode, offsetof(Terrain, m_spCanopyNode) == 0xac);
LAYOUT_CHECK(TerrainCanopyDirty, offsetof(Terrain, m_bCanopyDirty) == 0xc0);
LAYOUT_CHECK(TerrainLoadedCells, offsetof(Terrain, m_loadedCells) == 0xc4);
LAYOUT_CHECK(TerrainCanopyCells, offsetof(Terrain, m_canopyCells) == 0xb0);
LAYOUT_CHECK(TerrainCanopyCellUses, offsetof(Terrain, m_canopyCellUses) == 0xb4);
LAYOUT_CHECK(TerrainCanopyWidth, offsetof(Terrain, m_canopyWidth) == 0xb8);
LAYOUT_CHECK(CanopyCellDataSize, sizeof(CanopyCellData) == 0x410);
LAYOUT_CHECK(CanopyCellDataSamples, offsetof(CanopyCellData, m_samples) == 0x10);
LAYOUT_CHECK(FLandscapeCells, offsetof(FLandscape, m_cells) == 0x8);
LAYOUT_CHECK(FLandscapeNormals, offsetof(FLandscape, m_normals) == 0x5c);
LAYOUT_CHECK(FLandscapeSurfaceTypes, offsetof(FLandscape, m_pSurfaceTypes) == 0x64);
LAYOUT_CHECK(FLandscapeCellNode, offsetof(FLandscapeCell, m_spNode) == 0x8);
LAYOUT_CHECK(FLandscapeCellWidth, offsetof(FLandscapeCell, m_width) == 0x14);
LAYOUT_CHECK(FLandscapeCellX, offsetof(FLandscapeCell, m_x) == 0x24);
LAYOUT_CHECK(LandscapeSurfaceTypesSize, sizeof(LandscapeSurfaceTypes) == 5);
LAYOUT_CHECK(TerrainCanopyMaps, offsetof(Terrain, m_canopyMaps) == 0xc8);
LAYOUT_CHECK(TerrainTreeModel, offsetof(Terrain, m_spTreeModel) == 0xe8);
LAYOUT_CHECK(TerrainCausticGeometry, offsetof(Terrain, m_spCausticGeometry) == 0xf4);
LAYOUT_CHECK(TerrainSurfLines, offsetof(Terrain, m_surfLines) == 0xf8);
LAYOUT_CHECK(TerrainCausticFrame, offsetof(Terrain, m_causticFrame) == 0x110);
LAYOUT_CHECK(TerrainTextures, offsetof(Terrain, m_textures) == 0x114);
LAYOUT_CHECK(TerrainFadeStart, offsetof(Terrain, m_fadeStart) == 0xd4);
LAYOUT_CHECK(TerrainSurfModel, offsetof(Terrain, m_surfModel) == 0xd8);
LAYOUT_CHECK(TerrainCausticModel, offsetof(Terrain, m_causticModel) == 0xe4);
LAYOUT_CHECK(TerrainConfigSize, sizeof(TerrainConfig) == 0x2cc);
LAYOUT_CHECK(TerrainConfigShadowMap, offsetof(TerrainConfig, shadowMap) == 0x200);
LAYOUT_CHECK(TerrainConfigCellWidth, offsetof(TerrainConfig, cellWidth) == 0x280);
LAYOUT_CHECK(TerrainConfigScaleX, offsetof(TerrainConfig, scaleX) == 0x288);
LAYOUT_CHECK(TerrainConfigIniZPos, offsetof(TerrainConfig, iniZPos) == 0x2a0);
LAYOUT_CHECK(TerrainConfigXPos, offsetof(TerrainConfig, xPos) == 0x2a4);
LAYOUT_CHECK(TerrainConfigFadeStart, offsetof(TerrainConfig, fadeStart) == 0x2b0);
LAYOUT_CHECK(TerrainConfigTextureOffX, offsetof(TerrainConfig, textureOffX) == 0x2b8);
LAYOUT_CHECK(TerrainConfigLpTextureScale, offsetof(TerrainConfig, lpTextureScale) == 0x2c8);
LAYOUT_CHECK(LandscapeManagerSize, sizeof(LandscapeManager) == 0xcc);
LAYOUT_CHECK(LandscapeManagerWorldDetail, offsetof(LandscapeManager, m_worldDetail) == 0xc);
LAYOUT_CHECK(LandscapeManagerUnitsX, offsetof(LandscapeManager, m_unitsX) == 0x20);
LAYOUT_CHECK(LandscapeManagerScale, offsetof(LandscapeManager, m_scale) == 0x2c);
LAYOUT_CHECK(LandscapeManagerLpTextureScaling, offsetof(LandscapeManager, m_lpTextureScaling) == 0x38);
LAYOUT_CHECK(LandscapeManagerWaterLevel, offsetof(LandscapeManager, m_waterLevel) == 0x44);
LAYOUT_CHECK(LandscapeManagerShadowMaps, offsetof(LandscapeManager, m_shadowMaps) == 0x4c);
LAYOUT_CHECK(LandscapeManagerLoaded, offsetof(LandscapeManager, m_bLoaded) == 0x54);
LAYOUT_CHECK(LandscapeManagerTerrainCount, offsetof(LandscapeManager, m_terrainCount) == 0x58);
LAYOUT_CHECK(LandscapeManagerUnused60, offsetof(LandscapeManager, m_unused60) == 0x60);
LAYOUT_CHECK(LandscapeManagerGroundNormal, offsetof(LandscapeManager, m_groundNormal) == 0x6c);
LAYOUT_CHECK(LandscapeManagerActive, offsetof(LandscapeManager, m_bActive) == 0x78);
LAYOUT_CHECK(LandscapeManagerForceStreaming, offsetof(LandscapeManager, m_bForceStreaming) == 0x80);
LAYOUT_CHECK(LandscapeManagerHighDetail, offsetof(LandscapeManager, m_bHighDetail) == 0x81);
LAYOUT_CHECK(LandscapeManagerCanopy, offsetof(LandscapeManager, m_pCanopy) == 0x84);
LAYOUT_CHECK(LandscapeManagerStreamController, offsetof(LandscapeManager, m_pStreamController) == 0x88);
LAYOUT_CHECK(LandscapeManagerLbTextureNames, offsetof(LandscapeManager, m_lbTextureNames) == 0x8c);
LAYOUT_CHECK(LandscapeManagerLpTextureNames, offsetof(LandscapeManager, m_lpTextureNames) == 0x9c);
LAYOUT_CHECK(LandscapeManagerFlatSpots, offsetof(LandscapeManager, m_flatSpots) == 0xac);
LAYOUT_CHECK(LandscapeManagerTerrainShader, offsetof(LandscapeManager, m_bTerrainShader) == 0x7e);
LAYOUT_CHECK(LandscapeManagerUnitsZ, offsetof(LandscapeManager, m_unitsZ) == 0x28);
LAYOUT_CHECK(LandscapeManagerWaterLevel, offsetof(LandscapeManager, m_waterLevel) == 0x44);
LAYOUT_CHECK(LandscapeFlatSpotSize, sizeof(LandscapeFlatSpot) == 0x10);
LAYOUT_CHECK(LandscapeManagerFeatures, offsetof(LandscapeManager, m_features) == 0xbc);
LAYOUT_CHECK(StreamControllerSize, sizeof(FLandscapeStreamController) == 0x180);
LAYOUT_CHECK(StreamControllerControlMode, offsetof(FLandscapeStreamController, m_controlMode) == 0x70);
LAYOUT_CHECK(StreamControllerLandscapes, offsetof(FLandscapeStreamController, m_landscapes) == 0x74);
LAYOUT_CHECK(StreamControllerPaging, offsetof(FLandscapeStreamController, m_pagingParams) == 0xa4);
LAYOUT_CHECK(StreamControllerMutex, offsetof(FLandscapeStreamController, m_mutex) == 0xbc);
LAYOUT_CHECK(StreamControllerFullPassPending, offsetof(FLandscapeStreamController, m_bFullPassPending) == 0xcd);
// u123 (the destructor 115680 and constructor 1180f0 address every member)
LAYOUT_CHECK(StreamControllerPosition, offsetof(FLandscapeStreamController, m_position) == 0x8c);
LAYOUT_CHECK(StreamControllerLastPosition, offsetof(FLandscapeStreamController, m_lastPosition) == 0x98);
LAYOUT_CHECK(StreamControllerRequireMutex, offsetof(FLandscapeStreamController, m_requireMutex) == 0xc4);
LAYOUT_CHECK(StreamControllerRequiring, offsetof(FLandscapeStreamController, m_bRequiring) == 0xcc);
LAYOUT_CHECK(StreamControllerFullPass, offsetof(FLandscapeStreamController, m_bFullPassPending) == 0xcd);
LAYOUT_CHECK(StreamControllerAttachMutex, offsetof(FLandscapeStreamController, m_attachMutex) == 0xd0);
LAYOUT_CHECK(StreamControllerUnloadCellsMutex, offsetof(FLandscapeStreamController, m_unloadCellsMutex) == 0xd8);
LAYOUT_CHECK(StreamControllerMapsLoadedMutex, offsetof(FLandscapeStreamController, m_mapsLoadedMutex) == 0xe0);
LAYOUT_CHECK(StreamControllerUnloadMapsMutex, offsetof(FLandscapeStreamController, m_unloadMapsMutex) == 0xe8);
LAYOUT_CHECK(StreamControllerLoadedCellsMutex, offsetof(FLandscapeStreamController, m_loadedCellsMutex) == 0xf0);
LAYOUT_CHECK(StreamControllerCellsToAttach, offsetof(FLandscapeStreamController, m_cellsToAttach) == 0xf8);
LAYOUT_CHECK(StreamControllerCellsToUnload, offsetof(FLandscapeStreamController, m_cellsToUnload) == 0x108);
LAYOUT_CHECK(StreamControllerMapsLoaded, offsetof(FLandscapeStreamController, m_mapsLoaded) == 0x118);
LAYOUT_CHECK(StreamControllerMapsToUnload, offsetof(FLandscapeStreamController, m_mapsToUnload) == 0x128);
LAYOUT_CHECK(StreamControllerLoadedCells, offsetof(FLandscapeStreamController, m_loadedCells) == 0x138);
LAYOUT_CHECK(StreamControllerCellPool, offsetof(FLandscapeStreamController, m_cellPool) == 0x148);
LAYOUT_CHECK(StreamControllerCellQueue, offsetof(FLandscapeStreamController, m_cellQueue) == 0x160);
LAYOUT_CHECK(StreamControllerCellContexts, offsetof(FLandscapeStreamController, m_cellContexts) == 0x170);
LAYOUT_CHECK(StreamedCellSize, sizeof(StreamedCell) == 0xc);
LAYOUT_CHECK(StreamedCellInUse, offsetof(StreamedCell, m_bInUse) == 0x8);
LAYOUT_CHECK(CellLoadContextSize, sizeof(CellLoadContext) == 0x24);
LAYOUT_CHECK(CellLoadContextContext, offsetof(CellLoadContext, m_pContext) == 0x20);
LAYOUT_CHECK(FLandscapeName, offsetof(FLandscape, m_name) == 0x14);
LAYOUT_CHECK(LandscapeManagerStraddleHeight, offsetof(LandscapeManager, m_straddleHeight) == 0x48);
LAYOUT_CHECK(LandscapeManagerDrawTrees, offsetof(LandscapeManager, m_bDrawTrees) == 0x7f);
LAYOUT_CHECK(LandscapeFeatureSize, sizeof(LandscapeFeature) == 0x24);
LAYOUT_CHECK(LandscapeFeatureColumns, offsetof(LandscapeFeature, columns) == 0x12);
LAYOUT_CHECK(LandscapeFeatureRows, offsetof(LandscapeFeature, rows) == 0x16);
LAYOUT_CHECK(LandscapeFeatureApplied, offsetof(LandscapeFeature, bApplied) == 0x18);
LAYOUT_CHECK(LandscapeFeatureSavedNormals, offsetof(LandscapeFeature, savedNormals) == 0x20);
LAYOUT_CHECK(CanopyPoolList, offsetof(CanopyPool, m_pool) == 0x8);
LAYOUT_CHECK(CanopyPoolSize, sizeof(CanopyPool) == 0x18);

// u106: the cells (base ctor 118960, the render modes' CreateCell sizes), the shader choice, the packing parameters.
LAYOUT_CHECK(CellLandscape, offsetof(FLandscapeCell, m_pLandscape) == 0x4);
LAYOUT_CHECK(CellLandscapeWidth, offsetof(FLandscapeCell, m_landscapeWidth) == 0x2c);
LAYOUT_CHECK(CellHeights, offsetof(FLandscapeCell, m_heights) == 0x40);
LAYOUT_CHECK(CellBlendMap, offsetof(FLandscapeCell, m_blendMap) == 0x48);
LAYOUT_CHECK(CellOriginProduct, offsetof(FLandscapeCell, m_originProduct) == 0x50);
// Landscape lane, u124 / u125: the rest of the cells and their builders.
LAYOUT_CHECK(CellNode, offsetof(FLandscapeCell, m_spNode) == 0x8);
LAYOUT_CHECK(CellCellWidth, offsetof(FLandscapeCell, m_cellWidth) == 0x1c);
LAYOUT_CHECK(CellScaleX, offsetof(FLandscapeCell, m_scaleX) == 0x34);
LAYOUT_CHECK(CellTerrainMap, offsetof(FLandscapeCell, m_terrainMap) == 0x44);
LAYOUT_CHECK(CellNormals, offsetof(FLandscapeCell, m_normals) == 0x4c);
LAYOUT_CHECK(FixedFunctionCellLayers, offsetof(FixedFunctionCell, m_layers) == 0x54);
LAYOUT_CHECK(QuadMeshBuilderUsedVertices, offsetof(QuadMeshBuilder, m_usedVertices) == 0x18);
LAYOUT_CHECK(QuadMeshBuilderGeometry, offsetof(QuadMeshBuilder, m_pGeometry) == 0x30);
LAYOUT_CHECK(CellLayerBuilderWeights, offsetof(CellLayerBuilder, m_weights) == 0x34);
LAYOUT_CHECK(CellLayerBuilderType, offsetof(CellLayerBuilder, m_surfaceType) == 0x38);
LAYOUT_CHECK(CellLayerBuilderSize, sizeof(CellLayerBuilder) == 0x3c);
LAYOUT_CHECK(ShaderCellBuilderBlendMap, offsetof(ShaderCellBuilder, m_blendMap) == 0x34);
LAYOUT_CHECK(ShaderCellBuilderChannels, offsetof(ShaderCellBuilder, m_pChannels) == 0x44);
LAYOUT_CHECK(ShaderCellBuilderSize, sizeof(ShaderCellBuilder) == 0x48);
LAYOUT_CHECK(CellRendererDataSize, sizeof(CellRendererData) == 0x8);
LAYOUT_CHECK(SurfaceTypeMapSize, sizeof(LandscapeSurfaceTypeMap) == 0x10);
LAYOUT_CHECK(CellSize, sizeof(FLandscapeCell) == 0x54);
LAYOUT_CHECK(FixedFunctionCellSize, sizeof(FixedFunctionCell) == 0x70);
LAYOUT_CHECK(FadingFixedFunctionCellFade, offsetof(FadingFixedFunctionCell, m_fadeStart) == 0x70);
LAYOUT_CHECK(ShaderCellVertexCount, offsetof(ShaderCell, m_vertexCount) == 0x54);
LAYOUT_CHECK(ShaderCellMaker, offsetof(ShaderCell, m_pGeometryMaker) == 0x64);
LAYOUT_CHECK(ShaderCellLayers, offsetof(ShaderCell, m_layers) == 0x68);
LAYOUT_CHECK(ShaderCellChannels, offsetof(ShaderCell, m_channels) == 0x80);
LAYOUT_CHECK(ShaderCellSize, sizeof(ShaderCell) == 0x90);
LAYOUT_CHECK(FadingShaderCellFade, offsetof(FadingShaderCell, m_fadeStart) == 0x90);
LAYOUT_CHECK(TerrainFadeStart, offsetof(Terrain, m_fadeStart) == 0xd4);
LAYOUT_CHECK(TerrainShaderChoiceName, offsetof(TerrainShaderChoice, m_name) == 0xc);
LAYOUT_CHECK(TerrainShaderChoiceSize, sizeof(TerrainShaderChoice) == 0x10c);
LAYOUT_CHECK(TerrainShaderChoiceUCSize, sizeof(TerrainShaderChoiceUC) == 0x110);
// The image's PackingParameters (engine change 8): the SDK's fields, each 4 further on.
LAYOUT_CHECK(PackInput, offsetof(PackingParameters, m_eInput) == 0x0);
LAYOUT_CHECK(PackPackType, offsetof(PackingParameters, m_ePackType) == 0x4);
LAYOUT_CHECK(PackDataType, offsetof(PackingParameters, m_uiDataType) == 0x8);
LAYOUT_CHECK(PackCount, offsetof(PackingParameters, m_usCount) == 0xc);
LAYOUT_CHECK(PackVertexMap, offsetof(PackingParameters, m_pusVertexMap) == 0x10);
LAYOUT_CHECK(PackInData, offsetof(PackingParameters, m_pvInData) == 0x14);
LAYOUT_CHECK(PackInSize, offsetof(PackingParameters, m_uiInSize) == 0x18);
LAYOUT_CHECK(PackInStride, offsetof(PackingParameters, m_uiInStride) == 0x1c);
LAYOUT_CHECK(PackOutSize, offsetof(PackingParameters, m_uiOutSize) == 0x20);
LAYOUT_CHECK(PackOutStride, offsetof(PackingParameters, m_uiOutStride) == 0x24);
LAYOUT_CHECK(PackOutData, offsetof(PackingParameters, m_pvOutData) == 0x28);
LAYOUT_CHECK(PackSize, sizeof(PackingParameters) == 0x2c);

// u121: FLandscape, its shadow map, the shadow projector and its accumulator (FLandscape's constructor 111900 and
// InitLandscape 111a00, the shadow map's 112180 / 113880, ShadowProjector's 110e60 / 110ed0, 125140).
LAYOUT_CHECK(FLandscapeRenderModeId, offsetof(FLandscape, m_renderModeId) == 0xc);
LAYOUT_CHECK(FLandscapeMeshType, offsetof(FLandscape, m_meshType) == 0x10);
LAYOUT_CHECK(FLandscapeTerrainMap, offsetof(FLandscape, m_terrainMap) == 0x58);
LAYOUT_CHECK(FLandscapeBlendMap, offsetof(FLandscape, m_blendMap) == 0x60);
LAYOUT_CHECK(FLandscapeShadow, offsetof(FLandscape, m_pShadow) == 0x68);
LAYOUT_CHECK(FLandscapeCellsX, offsetof(FLandscape, m_cellsX) == 0x74);
LAYOUT_CHECK(FLandscapeCellWidth, offsetof(FLandscape, m_cellWidth) == 0x7c);
LAYOUT_CHECK(FLandscapeScaleZ, offsetof(FLandscape, m_scaleZ) == 0x8c);
LAYOUT_CHECK(FLandscapeTextureOffsetY, offsetof(FLandscape, m_textureOffsetY) == 0x9c);
LAYOUT_CHECK(FLandscapeDirect, offsetof(FLandscape, m_bDirect) == 0xa1);
LAYOUT_CHECK(FLandscapeShadowsEnabled, offsetof(FLandscape, m_bShadowsEnabled) == 0xa3);
LAYOUT_CHECK(FLandscapeDiagonalsByHeight, offsetof(FLandscape, m_bDiagonalsByHeight) == 0xa6);
LAYOUT_CHECK(LandscapeShadowMapSize, sizeof(LandscapeShadowMap) == 0x14);
LAYOUT_CHECK(LandscapeShadowMapTextures, offsetof(LandscapeShadowMap, m_textures) == 0x8);
LAYOUT_CHECK(LandscapeShadowMapPalette, offsetof(LandscapeShadowMap, m_spPalette) == 0xc);
LAYOUT_CHECK(LandscapeShadowMapResolution, offsetof(LandscapeShadowMap, m_resolution) == 0x10);
LAYOUT_CHECK(LandscapeSurfaceTypeMapSize, sizeof(LandscapeSurfaceTypeMap) == 0x10);
LAYOUT_CHECK(ShadowProjectorCamera, offsetof(ShadowProjector, m_spCamera) == 0x0);
LAYOUT_CHECK(ShadowProjectorTexture, offsetof(ShadowProjector, m_spTexture) == 0x4);
LAYOUT_CHECK(ShadowProjectorAccumulator, offsetof(ShadowProjector, m_spAccumulator) == 0xc);
LAYOUT_CHECK(FPropertyOverrideAccumulatorSize, sizeof(FPropertyOverrideAccumulator) == 0x30);
LAYOUT_CHECK(FPropertyOverrideAccumulatorProperties, offsetof(FPropertyOverrideAccumulator, m_properties) == 0x10);
LAYOUT_CHECK(FPropertyOverrideAccumulatorObjects, offsetof(FPropertyOverrideAccumulator, m_objects) == 0x20);

// The blend-texture cell (11f090 constructor, 11f160 destructor, 11f6e0 / 11f330 the layers, 11fd80 the builder).
LAYOUT_CHECK(FLandscapeCellMeshType, offsetof(FLandscapeCell, m_meshType) == 0x10);
LAYOUT_CHECK(FLandscapeBatchCells, offsetof(FLandscape, m_bBatchCells) == 0xa2);
LAYOUT_CHECK(FLandscapeCloneCellTextures, offsetof(FLandscape, m_bCloneCellTextures) == 0xa5);
LAYOUT_CHECK(BlendTextureCellUnused54, offsetof(BlendTextureCell, m_unused54) == 0x54);
LAYOUT_CHECK(BlendTextureCellUnused6C, offsetof(BlendTextureCell, m_unused6C) == 0x6c);
LAYOUT_CHECK(BlendTextureCellLayers, offsetof(BlendTextureCell, m_layers) == 0x70);
LAYOUT_CHECK(BlendTextureCellSize, sizeof(BlendTextureCell) == 0x88);
LAYOUT_CHECK(BlendTextureLayerQuadrants, offsetof(BlendTextureLayer, quadrants) == 0x4);
LAYOUT_CHECK(BlendTextureLayerBuilder, offsetof(BlendTextureLayer, builder) == 0xc);
LAYOUT_CHECK(BlendTextureLayerSize, sizeof(BlendTextureLayer) == 0x10);
LAYOUT_CHECK(BlendLayerBuilderSurfaceType, offsetof(BlendLayerBuilder, m_surfaceType) == 0x34);
LAYOUT_CHECK(BlendLayerBuilderSize, sizeof(BlendLayerBuilder) == 0x38);

// The vertex-channel cell (1252c0 constructor, 125ce0 / 125f50 the mesh cache, 1254f0 its release) and
// FTerrainTriShape (126e60 constructor: new 0xd4; 126f70 RenderImmediate).
LAYOUT_CHECK(VertexChannelCellVertexCount, offsetof(VertexChannelCell, m_vertexCount) == 0x54);
LAYOUT_CHECK(VertexChannelCellIndexCount, offsetof(VertexChannelCell, m_indexCount) == 0x5c);
LAYOUT_CHECK(VertexChannelCellSize, sizeof(VertexChannelCell) == 0x64);
LAYOUT_CHECK(CellMeshCacheEntryTexCoords, offsetof(CellMeshCacheEntry, texCoords) == 0xc);
LAYOUT_CHECK(CellMeshCacheEntrySize, sizeof(CellMeshCacheEntry) == 0x14);
LAYOUT_CHECK(FTerrainTriShapeUnusedCC, offsetof(FTerrainTriShape, m_unusedCC) == 0xcc);
LAYOUT_CHECK(FTerrainTriShapeLevel, offsetof(FTerrainTriShape, m_level) == 0xce);
LAYOUT_CHECK(FTerrainTriShapeLevels, offsetof(FTerrainTriShape, m_levels) == 0xd0);
LAYOUT_CHECK(FTerrainTriShapeSize, sizeof(FTerrainTriShape) == 0xd4);
LAYOUT_CHECK(FTerrainTriShapeLevelSize, sizeof(FTerrainTriShape::Level) == 0xc);