#include "terrain/FLandscapeCells.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <NiAlphaProperty.h>
#include <NiMatrix3.h>
#include <NiShaderFactory.h>
#include <NiSortAdjustNode.h>
#include <NiSourceTexture.h>
#include <NiTexturingProperty.h>
#include <NiTriShapeData.h>
#include <NiTriStrips.h>
#include <NiVertexColorProperty.h>

#include "core/AssetIndex.h"
#include "render/AnimTagHandler.h"
#include "render/EngineExtras.h"
#include "render/Renderer.h"
#include "terrain/TerrainShader.h"

NiTPointerMap<unsigned char, CellGeometryArray*>* g_pCellGeometryByType;
NiAlphaPropertyPtr g_spCellAlphaProperty;
bool g_bCloneCellTextures = true;

// ---- FLandscapeCell

FLandscapeCell::FLandscapeCell(FLandscape* landscape, unsigned int width, unsigned int height, unsigned int x,
                               unsigned int y) {
    m_originProduct = 7;
    m_width = width;
    m_height = height;
    m_heights = NULL;
    m_terrainMap = NULL;
    m_blendMap = NULL;
    m_pLandscape = landscape;
    m_x = x;
    m_y = y;
    m_renderModeId = landscape->m_renderModeId;
    m_meshType = landscape->m_meshType;
    m_landscapeWidth = landscape->m_width;
    m_landscapeHeight = landscape->m_height;
    m_scaleX = landscape->m_scaleX;
    m_scaleY = landscape->m_scaleY;
    m_scaleZ = landscape->m_scaleZ;
    m_cellWidth = landscape->m_cellWidth;
    m_cellHeight = landscape->m_cellHeight;
    NiSortAdjustNode* node = new NiSortAdjustNode;
    m_spNode = node;
    node->SetSortingMode(NiSortAdjustNode::SORTING_OFF);
    m_originProduct = m_x * m_y;
}

FLandscapeCell::~FLandscapeCell() {
    m_spNode = NULL;
}

// The weight of the index-th surface type of a blend map sample: a nibble from bit 12 on, 0..15 for 0..1.
static float GetSurfaceBlendWeight(unsigned char index, const unsigned int* sample) {
    unsigned int shift;
    unsigned int mask;
    switch (index) {
        case 0:
            shift = 12;
            mask = 0xf000;
            break;
        case 1:
            shift = 16;
            mask = 0xf0000;
            break;
        case 2:
            shift = 20;
            mask = 0xf00000;
            break;
        case 3:
            shift = 24;
            mask = 0xf000000;
            break;
        case 4:
            shift = 28;
            mask = 0xf0000000;
            break;
    }
    return (float)((*sample & mask) >> shift) * (1.0f / 15.0f);
}

unsigned int FLandscapeCell::GetSampleBlend(int x, int y, char* types, float* weights, const unsigned int* blendMap,
                                            bool normalize) {
    int sample = (m_y + y) * m_landscapeWidth + m_x + x;
    const unsigned int* blend = &blendMap[sample];
    unsigned int count = 0;
    float total = 0.0f;
    LandscapeSurfaceTypes* surface = NULL;
    if (m_pLandscape->m_pSurfaceTypes->GetAt(blendMap[sample] & 0xfff, surface)) {
        types[0] = surface->types[0];
        types[1] = surface->types[1];
        types[2] = surface->types[2];
        types[3] = surface->types[3];
        types[4] = surface->types[4];
    }
    weights[0] = 0.0f;
    weights[1] = 0.0f;
    weights[2] = 0.0f;
    weights[3] = 0.0f;
    weights[4] = 0.0f;
    if (types[0] == 0) {
        count = 0;
    } else {
        do {
            if (count >= LANDSCAPE_SAMPLE_TYPES) {
                break;
            }
            float weight = GetSurfaceBlendWeight((unsigned char)count, blend);
            weights[count] = weight;
            total += weight;
            count++;
#ifdef PIRATES_BUGFIX
            // types has five entries: after the fifth the original reads the byte past them.
        } while (count < LANDSCAPE_SAMPLE_TYPES && types[count] != 0);
#else
        } while (types[count] != 0);
#endif
    }
    if (normalize) {
        for (unsigned int i = 0; i < count; i++) {
            weights[i] *= 1.0f / total;
        }
    }
    return count;
}

unsigned int FLandscapeCell::GetSampleTypes(int x, int y, char* types, const unsigned int* blendMap) {
    unsigned int count = 0;
    LandscapeSurfaceTypes* surface = NULL;
    if (m_pLandscape->m_pSurfaceTypes->GetAt(blendMap[(m_y + y) * m_landscapeWidth + m_x + x] & 0xfff, surface)) {
        types[0] = surface->types[0];
        types[1] = surface->types[1];
        types[2] = surface->types[2];
        types[3] = surface->types[3];
        types[4] = surface->types[4];
    }
    if (types[0] != 0) {
        do {
            if (count >= LANDSCAPE_SAMPLE_TYPES) {
                break;
            }
            count++;
#ifdef PIRATES_BUGFIX
            // As GetSampleBlend: the original reads the byte past the five types.
        } while (count < LANDSCAPE_SAMPLE_TYPES && types[count] != 0);
#else
        } while (types[count] != 0);
#endif
    }
    return count;
}

unsigned int FLandscapeCell::GetShaderMapCount() {
    unsigned int count = 0;
    for (unsigned int i = 0; i < m_spNode->GetArrayCount(); i++) {
        NiAVObject* child = m_spNode->GetAt(i);
        if (child != NULL && NiIsKindOf(NiGeometry, child)) {
            NiTexturingProperty* texturing =
                NiStaticCast(NiTexturingProperty, child->GetProperty(NiProperty::TEXTURING));
            count += texturing->GetShaderMapCount();
        }
    }
    return count;
}

unsigned char FLandscapeCell::GetSampleType(int x, int y) {
    int column = m_x + x;
    int row = m_y + y;
    if (column < 0) {
        column = 0;
    } else if (column > m_landscapeWidth - 1) {
        column = m_landscapeWidth - 1;
    }
    if (row < 0) {
        row = 0;
    } else if (row > m_landscapeHeight - 1) {
        row = m_landscapeHeight - 1;
    }
    if (m_terrainMap == NULL) {
        char types[8];
#ifdef PIRATES_BUGFIX
        // GetSampleTypes takes the cell's coordinates; the original gives it the landscape's (only reached without a
        // terrain map, which no caller does).
        GetSampleTypes(column - m_x, row - m_y, types, m_blendMap);
#else
        GetSampleTypes(column, row, types, m_blendMap);
#endif
        return types[0];
    }
    return m_terrainMap[m_landscapeWidth * row + column];
}

int FLandscapeCell::Build(unsigned char* heights, unsigned char* terrainMap, unsigned char* normals,
                          const unsigned int* blendMap, NiTexturingPropertyPtr* textures) {
    m_heights = heights;
    m_terrainMap = terrainMap;
    m_normals = normals;
    if (terrainMap == NULL) {
        m_blendMap = blendMap;
    }
    return 0;
}

void DestroyLandscapeCellGlobals() {
    if (g_pCellGeometryByType != NULL) {
        NiTMapIterator pos = g_pCellGeometryByType->GetFirstPos();
        while (pos != NULL) {
            unsigned char type;
            CellGeometryArray* geometry;
            g_pCellGeometryByType->GetNext(pos, type, geometry);
            if (geometry != NULL) {
                delete geometry;
            }
        }
        g_pCellGeometryByType->RemoveAll();
        if (g_pCellGeometryByType != NULL) {
            delete g_pCellGeometryByType;
            g_pCellGeometryByType = NULL;
        }
    }
    DestroyVertexChannelCellGlobals();
    if (g_pTerrainShaderChoice != NULL) {
        delete g_pTerrainShaderChoice;
        g_pTerrainShaderChoice = NULL;
    }
    g_spCellAlphaProperty = NULL;
    g_pCurrentTerrainShaderChoice = NULL;
}

// ---- The surface type table

enum {
    SURFACE_TYPE_FILE_BUFFER_SIZE = 0x8000,
};

LandscapeSurfaceTypeMap::LandscapeSurfaceTypeMap() {
    RemoveAll();
}

LandscapeSurfaceTypeMap::LandscapeSurfaceTypeMap(const char* path) {
    // Not a call of the other constructor: a temporary table, made and destroyed (harmless, this one is empty).
    LandscapeSurfaceTypeMap();
    Load(path);
}

int LandscapeSurfaceTypeMap::Load(const char* path) {
    AssetStream file;
    if (file.Open(path, FM_Read, FF_None, SURFACE_TYPE_FILE_BUFFER_SIZE) != 0) {
        return LE_NO_MAP_INFO;
    }
    DeleteTypes();
    unsigned int count;
    if (file.Read(&count, sizeof(count)) == 0) {
        file.Close();
        return LE_MAP_NOT_LOADED;
    }
    while (file.Seek(0, FILE_CURRENT) < file.GetLength()) {
        LandscapeSurfaceTypes* types = new LandscapeSurfaceTypes[1];
        unsigned int code;
        file.Read(&code, sizeof(code));
        if (file.Read(types, sizeof(LandscapeSurfaceTypes)) == sizeof(LandscapeSurfaceTypes)) {
            SetAt(code, types);
        } else {
            delete[] types;
        }
    }
    file.Close();
    return 0;
}

void LandscapeSurfaceTypeMap::DeleteTypes() {
    NiTMapIterator pos = GetFirstPos();
    while (pos != NULL) {
        unsigned int code;
        LandscapeSurfaceTypes* types;
        GetNext(pos, code, types);
        if (types != NULL) {
            delete[] types;
        }
    }
    RemoveAll();
}

// ---- Fixed-function cells

NiTriBasedGeom* CellLayerBuilder::Create(unsigned int gridVertices, const NiPoint3* positions,
                                         const NiPoint3* normals, const NiPoint2* uvs, unsigned int uvSets,
                                         NiTexturingPropertyPtr* textures) {
    QuadMeshBuilder::Create(gridVertices, positions, normals, uvs, uvSets, textures);
    if (m_pGeometry == NULL) {
        return NULL;
    }
    m_pGeometry->GetModelData()->CreateColors(false);
    NiColorA* colors = m_pGeometry->GetModelData()->GetColors();
    for (unsigned int i = 0; i < m_usedVertices; i++) {
        colors[i] = NiColorA(1.0f, 1.0f, 1.0f, m_weights[i]);
    }
    NiVertexColorProperty* vertexColor = new NiVertexColorProperty;
    NiAlphaProperty* alpha = new NiAlphaProperty;
    alpha->SetAlphaBlending(true);
    alpha->SetNoSorter(true);
    vertexColor->SetLightingMode(NiVertexColorProperty::LIGHTING_E_A_D);
    vertexColor->SetSourceMode(NiVertexColorProperty::SOURCE_AMB_DIFF);
    m_pGeometry->AttachProperty(vertexColor);
    m_pGeometry->AttachProperty(alpha);
    NiTexturingProperty* texturing = textures[m_surfaceType];
    if (texturing != NULL) {
        if (g_bCloneCellTextures) {
            NiObjectPtr spClone = texturing->Clone();
            NiTexturingPropertyPtr spTexturing = NiDynamicCast(NiTexturingProperty, spClone);
            m_pGeometry->AttachProperty(spTexturing);
        } else {
            m_pGeometry->AttachProperty(texturing);
        }
    }
    return m_pGeometry;
}

FixedFunctionCell::~FixedFunctionCell() {
    if (m_spNode != NULL) {
        m_spNode->DetachParent();
        m_spNode = NULL;
    }
    m_layers.SetSize(0);
}

int FixedFunctionCell::Build(unsigned char* heights, unsigned char* terrainMap, unsigned char* normals,
                             const unsigned int* blendMap, NiTexturingPropertyPtr* textures) {
    g_bCloneCellTextures = m_pLandscape->m_bCloneCellTextures;
    FLandscapeCell::Build(heights, terrainMap, normals, blendMap, textures);
    int result = CreateGeometry(textures, normals, blendMap);
    if (result != 0) {
        return result;
    }
    if (m_pLandscape->m_bBatchCells) {
        for (int i = 0; i < (int)m_layers.GetSize(); i++) {
            CellLayerBuilder* layer = m_layers.GetAt(i);
            if (layer != NULL) {
                CellLayerGeometry entry;
                entry.type = layer->m_surfaceType;
                entry.geometry = layer->m_pGeometry;
                AddToBatches(&entry);
            }
        }
    }
    for (unsigned int i = 0; i < m_layers.GetSize(); i++) {
        CellLayerBuilder* layer = m_layers.GetAt(i);
        if (layer != NULL) {
            delete layer;
        }
    }
    m_layers.RemoveAll();
    return 0;
}

void FLandscapeCell::SetLayerShadows(LandscapeShadowMap* shadow) {
    for (int i = 0; i < (int)m_spNode->GetArrayCount(); i++) {
        NiAVObject* child = m_spNode->GetAt(i);
        if (child == NULL || !NiIsKindOf(NiGeometry, child)) {
            continue;
        }
        NiTexturingProperty* texturing = NiDynamicCast(
            NiTexturingProperty, NiDynamicCast(NiGeometry, child)->GetProperty(NiProperty::TEXTURING));
        if (shadow == NULL) {
            texturing->SetDarkMap(NULL);
        } else {
            NiSourceTexturePtr spTexture = shadow->GetCellTexture(m_x / (m_pLandscape->m_cellWidth - 1),
                                                                  m_y / (m_pLandscape->m_cellHeight - 1));
            if (texturing != NULL &&
                (texturing->GetDarkMap() == NULL || texturing->GetDarkMap()->GetTexture() != spTexture)) {
                texturing->SetDarkMap(new NiTexturingProperty::Map(spTexture, 1, NiTexturingProperty::CLAMP_S_CLAMP_T,
                                                                   NiTexturingProperty::FILTER_BILERP_MIPNEAREST));
            }
        }
    }
}

int FixedFunctionCell::CreateGeometry(NiTexturingPropertyPtr* textures, const unsigned char* normalMap,
                                      const unsigned int* blendMap) {
    unsigned short width = (unsigned short)m_width;
    unsigned short height = (unsigned short)m_height;
    unsigned short vertexCount = width * height;
    if (CreateLayers(width * height, (width - 1) * (height - 1) * 2) < 1) {
        return CELL_BUILD_NO_SURFACES;
    }
    unsigned int texCoordSets = HasUnscaledTexCoords() + 1;
    NiPoint3* vertices = new NiPoint3[vertexCount];
    NiPoint2* texCoords = new NiPoint2[vertexCount * texCoordSets];
    NiPoint3* normals = new NiPoint3[vertexCount];
    FillVertices(vertices);
    FillTexCoords(texCoords);
    AddQuads(blendMap);
    FillNormals(normals, vertices, normalMap);
    for (unsigned int i = 0; i < m_layers.GetSize(); i++) {
        NiTriBasedGeom* geometry =
            m_layers.GetAt(i)->Create(vertexCount, vertices, normals, texCoords, texCoordSets, textures);
        if (geometry != NULL) {
            m_spNode->AttachChild(geometry, true);
        }
    }
    NiNode* node = m_spNode;
    NiStaticCast(NiSortAdjustNode, node)->SetSortingMode(NiSortAdjustNode::SORTING_OFF);
    if (vertices != NULL) {
        delete[] vertices;
    }
    if (texCoords != NULL) {
        delete[] texCoords;
    }
    if (normals != NULL) {
        delete[] normals;
    }
    return 0;
}

int FixedFunctionCell::CreateLayers(unsigned short vertexCount, unsigned short maxTriangles) {
    unsigned char types[128];
    int typeCount = 0;
    if (m_terrainMap != NULL) {
        types[0] = GetSampleType(0, 0);
        if (types[0] != 0) {
            typeCount = 1;
        }
        for (int y = -2; y < (int)m_height + 2; y++) {
            for (int x = -2; x < (int)m_width + 2; x++) {
                unsigned char type = GetSampleType(x, y);
                if (type == 0) {
                    continue;
                }
                int k;
                for (k = 0; k < typeCount; k++) {
                    if (type == types[k]) {
                        break;
                    }
                }
                if (k == typeCount) {
                    types[typeCount++] = type;
                }
            }
        }
    } else {
        for (int y = 0; y < (int)m_height; y++) {
            for (int x = 0; x < (int)m_width; x++) {
                char sampleTypes[8];
                int count = GetSampleTypes(x, y, sampleTypes, m_blendMap);
                for (int i = 0; i < count; i++) {
                    unsigned char type = sampleTypes[i];
                    if (type == 0) {
                        continue;
                    }
                    int k;
                    for (k = 0; k < typeCount; k++) {
                        if (type == types[k]) {
                            break;
                        }
                    }
                    if (k == typeCount) {
                        types[typeCount++] = type;
                    }
                }
            }
        }
    }
    if (typeCount > 0) {
        for (int pass = typeCount; pass != 0; pass--) {
            for (int j = 0; j < typeCount - 1; j++) {
                unsigned char type = types[j];
                if (type > types[j + 1]) {
                    types[j] = types[j + 1];
                    types[j + 1] = type;
                }
            }
        }
    }
    for (int i = 0; i < typeCount; i++) {
        m_layers.Add(new CellLayerBuilder(vertexCount, maxTriangles, m_renderModeId, types[i]));
    }
    return typeCount;
}

void FixedFunctionCell::FillVertices(NiPoint3* vertices) {
    FillHeightVertices(vertices);
}

void FixedFunctionCell::FillTexCoords(NiPoint2* texCoords) {
    float scaleX = m_pLandscape->m_textureScaleX;
    float scaleY = m_pLandscape->m_textureScaleY;
    float offsetX = m_pLandscape->m_textureOffsetX;
    float offsetY = m_pLandscape->m_textureOffsetY;
    bool unscaled = HasUnscaledTexCoords();
    unsigned int count = m_width * m_height;
    unsigned int i = 0;
    for (unsigned int x = 0; x < m_width; x++) {
        for (unsigned int y = 0; y < m_height; y++) {
            texCoords[i].x = (float)x / (m_cellWidth - 1) * scaleX + offsetX;
            texCoords[i].y = (float)y / (m_cellHeight - 1) * scaleY + offsetY;
            if (unscaled) {
                texCoords[count + i].x = (float)x / (m_cellWidth - 1) + offsetX;
                texCoords[count + i].y = (float)y / (m_cellHeight - 1) + offsetY;
            }
            i++;
        }
    }
}

void FixedFunctionCell::AddQuad(int x, int y, unsigned short index0, unsigned short index1, unsigned short index2,
                                unsigned short index3, const unsigned int* blendMap) {
    // By surface type and corner.
    float weights[LANDSCAPE_SAMPLE_TYPES][4] = {0};
    char cornerTypes[4][LANDSCAPE_SAMPLE_TYPES];
    float cornerWeights[4][LANDSCAPE_SAMPLE_TYPES];
    int cornerCounts[4];
    char types[LANDSCAPE_SAMPLE_TYPES];
    int typeCount = 0;
    unsigned int lowestType = 0xff;
    int lowestTypeIndex = 0;
    int typeIndex;
    int sample;
    for (unsigned int corner = 0; corner < 4; corner++) {
        int count = cornerCounts[corner] = GetSampleBlend(x + (corner >> 1), y + (corner & 1), cornerTypes[corner],
                                                          cornerWeights[corner], blendMap, true);
        for (int j = 0; j < count; j++) {
            int k;
            for (k = 0; k < typeCount; k++) {
                if (cornerTypes[corner][j] == types[k]) {
                    break;
                }
            }
            if (k < typeCount) {
                typeIndex = k;
                sample = j;
            } else if (typeCount < sizeof(types)) {
                types[typeCount] = cornerTypes[corner][j];
                typeIndex = typeCount;
                sample = j;
                if ((unsigned char)cornerTypes[corner][j] < lowestType) {
                    lowestType = (unsigned char)cornerTypes[corner][j];
                    lowestTypeIndex = typeCount;
                }
                typeCount++;
            }
#ifdef PIRATES_BUGFIX
            // A sixth type has no slot: left out, instead of storing again with the last type and sample (at a new
            // corner, a weight of another type into that type's slot).
            else {
                continue;
            }
#endif
            weights[typeIndex][corner] = cornerWeights[corner][sample];
        }
    }
    weights[lowestTypeIndex][0] = 1.0f;
    weights[lowestTypeIndex][1] = 1.0f;
    weights[lowestTypeIndex][2] = 1.0f;
    weights[lowestTypeIndex][3] = 1.0f;
    unsigned short indices[4] = {index0, index1, index2, index3};
    for (unsigned int k = 0; k < (unsigned int)typeCount; k++) {
        AddTypeQuad(indices, weights[k], types[k], ((m_x + x) ^ (m_y + y)) & 1);
    }
}

void FixedFunctionCell::AddQuads(const unsigned int* blendMap) {
    for (unsigned int x = 0; x < m_width - 1; x++) {
        for (unsigned int y = 0; y < m_height - 1; y++) {
            unsigned int index = m_height * x + y;
            AddQuad(x, y, index, index + 1, index + m_height, index + m_height + 1, blendMap);
        }
    }
}

void FixedFunctionCell::AddTypeQuad(const unsigned short* indices, const float* weights, unsigned char type,
                                    unsigned char odd) {
    for (unsigned int i = 0; i < m_layers.GetSize(); i++) {
        if (type == m_layers.GetAt(i)->m_surfaceType) {
            m_layers.GetAt(i)->AddQuad(indices, odd != 0);
            m_layers.GetAt(i)->AddWeights(indices, weights);
            return;
        }
    }
}

void FLandscapeCell::AddLayerToBatches(const CellLayerGeometry* layer) {
    if (g_pCellGeometryByType == NULL) {
        g_pCellGeometryByType = new NiTPointerMap<unsigned char, CellGeometryArray*>;
    }
    CellGeometryArray* batch;
    if (!g_pCellGeometryByType->GetAt(layer->type, batch)) {
        batch = new CellGeometryArray;
        g_pCellGeometryByType->SetAt(layer->type, batch);
    }
    batch->Add(layer->geometry);
    layer->geometry->SetAppCulled(true);
}

void FLandscapeCell::RemoveLayersFromBatches() {
    NiTMapIterator pos = g_pCellGeometryByType->GetFirstPos();
    while (pos != NULL) {
        unsigned char type;
        CellGeometryArray* batch;
        g_pCellGeometryByType->GetNext(pos, type, batch);
        for (unsigned int i = 0; i < m_spNode->GetArrayCount(); i++) {
            NiAVObject* child = m_spNode->GetAt(i);
            if (child == NULL || !NiIsKindOf(NiGeometry, child)) {
                continue;
            }
            for (unsigned int j = 0; j < batch->GetSize(); j++) {
#ifdef PIRATES_BUGFIX
                // The original looks at the batch's entry of the child's index (i) on every pass, reading past the
                // batch when the node has more children than it has entries.
                unsigned int entry = j;
#else
                unsigned int entry = i;
#endif
                NiGeometry* geometry = batch->GetAt(entry);
                if (geometry != NULL && geometry == child) {
                    batch->SetAt(entry, NULL);
                    break;
                }
            }
        }
    }
}

void CellLayerBuilder::AddWeights(const unsigned short* corners, const float* weights) {
    for (unsigned int i = 0; i < 4; i++) {
        unsigned short vertex = UseVertex(corners[i]);
        if (m_weights[vertex] < weights[i]) {
            m_weights[vertex] = weights[i];
        }
    }
}

// ---- Shader cells

CellRendererData::~CellRendererData() {
}

NiRendererSpecificProperty::RendererData* CellRendererData::CreateClone(NiCloningProcess& cloning) const {
    CellRendererData* clone = new CellRendererData;
    clone->m_spData = m_spData;
    return clone;
}

ShaderCellBuilder::ShaderCellBuilder(unsigned int width, unsigned int height, NiTArray<float*>* layers,
                                     SurfaceTypeChannels* channels, const unsigned int* blendMap, int type)
    : QuadMeshBuilder(width * height, (width - 1) * (height - 1) * 2, type) {
    m_pChannels = channels;
    m_type = type;
    m_blendMap = blendMap;
    m_width = width;
    m_height = height;
    m_pLayers = layers;
    m_pGeometry = NULL;
}

NiTriBasedGeom* ShaderCellBuilder::Create(unsigned int gridVertices, const NiPoint3* positions,
                                          const NiPoint3* normals, const NiPoint2* uvs, unsigned int uvSets,
                                          NiTexturingPropertyPtr* textures) {
    AddQuads();
    QuadMeshBuilder::Create(gridVertices, positions, normals, uvs, uvSets, textures);
    if (m_usedVertices == 0) {
        return NULL;
    }
    // The layers' weights of the vertices the mesh uses, one stream per layer.
    unsigned int layerCount = m_pLayers->GetSize();
    float** blocks = new float*[layerCount];
    for (unsigned int k = 0; k < layerCount; k++) {
        blocks[k] = new float[m_usedVertices * 4];
        const float* layer = m_pLayers->GetAt(k);
        for (unsigned int i = 0; i < m_usedVertices; i++) {
            const float* weights = &layer[m_vertices[i] * 4];
            blocks[k][i * 4 + 0] = weights[0];
            blocks[k][i * 4 + 1] = weights[1];
            blocks[k][i * 4 + 2] = weights[2];
            blocks[k][i * 4 + 3] = weights[3];
        }
    }
    NiRendererExtraData* data = NiRendererExtraData::Create(layerCount);
    for (unsigned int k = 0; k < layerCount; k++) {
        data->SetDataBlock(k, reinterpret_cast<unsigned char*>(blocks[k]), m_usedVertices * 4 * sizeof(float));
        // The layer's stream holds as many floats per vertex as it has channels in use.
        unsigned char maxChannel = 0;
        NiTMapIterator pos = m_pChannels->GetFirstPos();
        while (pos != NULL) {
            unsigned char type;
            unsigned short slot;
            m_pChannels->GetNext(pos, type, slot);
            if ((unsigned char)(slot >> 8) == k) {
                if ((unsigned char)slot > maxChannel) {
                    maxChannel = (unsigned char)slot;
                }
                if (maxChannel == 3) {
                    break;
                }
            }
        }
        unsigned int dataType;
        switch (maxChannel) {
            case 0:
                dataType = NiRendererExtraData::RED_NITYPE_FLOAT1;
                break;
            case 1:
                dataType = NiRendererExtraData::RED_NITYPE_FLOAT2;
                break;
            case 2:
                dataType = NiRendererExtraData::RED_NITYPE_FLOAT3;
                break;
            case 3:
                dataType = NiRendererExtraData::RED_NITYPE_FLOAT4;
                break;
        }
        unsigned int size;
        const unsigned char* block = data->GetDataBlock(k, size);
        data->SetDataStream(k, const_cast<unsigned char*>(block), dataType, m_usedVertices,
                            (maxChannel + 1) * sizeof(float), 4 * sizeof(float));
    }
    for (unsigned int k = 0; k < layerCount; k++) {
        if (blocks[k] != NULL) {
            delete[] blocks[k];
            blocks[k] = NULL;
        }
    }
    if (blocks != NULL) {
        delete[] blocks;
    }
    CellRendererData* rendererData = new CellRendererData;
    rendererData->m_spData = data;
    NiRendererSpecificProperty* specific = new NiRendererSpecificProperty;
    specific->SetRendererData(rendererData);
    NiVertexColorProperty* vertexColor = new NiVertexColorProperty;
    vertexColor->SetSourceMode(NiVertexColorProperty::SOURCE_AMB_DIFF);
    vertexColor->SetLightingMode(NiVertexColorProperty::LIGHTING_E_A_D);
    if (g_spCellAlphaProperty == NULL) {
        g_spCellAlphaProperty = new NiAlphaProperty;
        g_spCellAlphaProperty->SetNoSorter(true);
    }
    m_pGeometry->AttachProperty(vertexColor);
    m_pGeometry->AttachProperty(new NiTexturingProperty);
    m_pGeometry->AttachProperty(specific);
    m_pGeometry->AttachProperty(g_spCellAlphaProperty);
    NiTexturingProperty* texturing =
        NiDynamicCast(NiTexturingProperty, m_pGeometry->GetProperty(NiProperty::TEXTURING));
    NiTMapIterator pos = m_pChannels->GetFirstPos();
    while (pos != NULL) {
        unsigned char type;
        unsigned short slot;
        m_pChannels->GetNext(pos, type, slot);
        unsigned char index = g_pCurrentTerrainShaderChoice->GetIndex((unsigned char)slot, (unsigned char)(slot >> 8));
        NiTexturingProperty::ShaderMap* map = new NiTexturingProperty::ShaderMap(
            textures[type]->GetBaseTexture(), 0, NiTexturingProperty::WRAP_S_WRAP_T, NiTexturingProperty::FILTER_NEAREST,
            index);
        texturing->SetShaderMap(index, map);
    }
    m_pGeometry->UpdateProperties();
    return m_pGeometry;
}

void ShaderCellBuilder::AddQuads() {
    for (unsigned int x = 0; x < m_width - 1; x++) {
        for (unsigned int y = 0; y < m_height - 1; y++) {
            unsigned short corners[4];
            corners[0] = (unsigned short)m_height * x + y;
            corners[1] = corners[0] + 1;
            corners[2] = (unsigned short)m_height + corners[0];
            corners[3] = corners[2] + 1;
            float weights[4] = {0.0f, 0.0f, 0.0f, 0.0f};
            for (unsigned int c = 0; c < 4; c++) {
                for (unsigned int k = 0; k < m_pLayers->GetSize(); k++) {
                    const float* layer = &m_pLayers->GetAt(k)[corners[c] * 4];
                    weights[c] += layer[3] + layer[2] + layer[1] + layer[0];
                }
            }
            unsigned int count = 0;
            for (unsigned int c = 0; c < 4; c++) {
                if (weights[c] > 0.0f) {
                    count++;
                }
            }
            if (count != 0) {
                AddQuad(corners, ((unsigned char)x ^ (unsigned char)y) & 1);
            }
        }
    }
}

ShaderCell::ShaderCell(FLandscape* landscape, unsigned int width, unsigned int height, unsigned int x,
                       unsigned int y)
    : FLandscapeCell(landscape, width, height, x, y) {
    m_vertexCount = 0;
    m_unused58[0] = 0;
    m_unused58[1] = 0;
    m_unused58[2] = 0;
}

ShaderCell::~ShaderCell() {
}

int ShaderCell::Build(unsigned char* heights, unsigned char* terrainMap, unsigned char* normals,
                      const unsigned int* blendMap, NiTexturingPropertyPtr* textures) {
    FLandscapeCell::Build(heights, terrainMap, normals, blendMap, textures);
    m_blendMap = blendMap;
    switch (m_meshType) {
        case QMB_List:
            m_pGeometryMaker = new ShaderCellBuilder(m_width, m_height, &m_layers, &m_channels, m_blendMap, QMB_List);
            break;
        case QMB_Strips:
            m_pGeometryMaker = new ShaderCellBuilder(m_width, m_height, &m_layers, &m_channels, m_blendMap, QMB_List);
            break;
    }
    if (CreateGeometry(textures) == NULL) {
        if (m_pGeometryMaker != NULL) {
            delete m_pGeometryMaker;
            m_pGeometryMaker = NULL;
        }
        return CELL_BUILD_NO_SURFACES;
    }
    if (m_pGeometryMaker != NULL) {
        delete m_pGeometryMaker;
        m_pGeometryMaker = NULL;
    }
    GetNode()->UpdateProperties();
    GetNode()->Update(0.0f, true);
    if (m_pLandscape->m_bBatchCells) {
        AddToBatches(NULL);
    }
    return 0;
}

NiGeometry* ShaderCell::CreateGeometry(NiTexturingPropertyPtr* textures) {
    BuildLayers(m_layers, m_channels);
    if (m_layers.GetSize() == 0 || m_layers.GetAt(0) == NULL) {
        return NULL;
    }
    m_vertexCount = m_height * m_width;
    NiPoint3* vertices = new NiPoint3[m_vertexCount];
    NiPoint3* normals = new NiPoint3[m_vertexCount];
    NiPoint2* texCoords = new NiPoint2[m_vertexCount];
    FillVertices(vertices);
    FillNormals(normals);
    FillTexCoords(texCoords);
    if (g_pTerrainShaderChoice == NULL) {
        g_pTerrainShaderChoice = new TerrainShaderChoice(16);
    }
    g_pCurrentTerrainShaderChoice = g_pTerrainShaderChoice;
    NiGeometry* geometry = m_pGeometryMaker->Create(m_vertexCount, vertices, normals, texCoords, 1, textures);
    for (unsigned int i = 0; i < m_layers.GetSize(); i++) {
#ifdef PIRATES_BUGFIX
        // BuildLayers makes the layers with new[].
        delete[] m_layers.GetAt(i);
#else
        operator delete(m_layers.GetAt(i));
#endif
    }
    m_layers.RemoveAll();
    if (vertices != NULL) {
        delete[] vertices;
    }
    if (normals != NULL) {
        delete[] normals;
    }
    if (texCoords != NULL) {
        delete[] texCoords;
    }
    if (geometry == NULL) {
        return NULL;
    }
    GetNode()->AttachChild(geometry, false);
    NiTexturingProperty* texturing =
        NiDynamicCast(NiTexturingProperty, geometry->GetProperty(NiProperty::TEXTURING));
    g_pTerrainShaderChoice->Attach(geometry, texturing->GetShaderMapCount());
    OnGeometryCreated(geometry);
    return geometry;
}

void ShaderCell::FillVertices(NiPoint3* vertices) {
    FillHeightVertices(vertices);
}

void ShaderCell::FillNormals(NiPoint3* normals) {
    for (unsigned int x = 0; x < m_width; x++) {
        for (unsigned int y = 0; y < m_height; y++) {
            const unsigned char* normal = &m_normals[((m_y + y) * m_landscapeWidth + x + m_x) * 3];
            normals->y = (normal[0] - 128) * (1.0f / 127.0f);
            normals->x = (normal[1] - 128) * (1.0f / 127.0f);
            normals->z = (normal[2] - 128) * (1.0f / 127.0f);
            normals++;
        }
    }
}

void ShaderCell::FillTexCoords(NiPoint2* texCoords) {
    float width = (float)(m_cellWidth - 1);
    float height = (float)(m_cellHeight - 1);
    for (unsigned int x = 0; x < m_width; x++) {
        for (unsigned int y = 0; y < m_height; y++) {
            texCoords->x = x * (1.0f / width);
            texCoords->y = y * (1.0f / height);
            texCoords++;
        }
    }
}

void ShaderCell::BuildLayers(NiTArray<float*>& layers, SurfaceTypeChannels& channels) {
    unsigned char channel = 0;
    unsigned char layer = 0;
    bool first = true;
    layers.RemoveAll();
    channels.RemoveAll();
    unsigned int sample = 0;
    for (unsigned int x = 0; x < m_width; x++) {
        for (unsigned int y = 0; y < m_height; y++, sample++) {
            char types[LANDSCAPE_SAMPLE_TYPES];
            float weights[LANDSCAPE_SAMPLE_TYPES];
            unsigned int count = GetSampleBlend(x, y, types, weights, m_blendMap, false);
            for (unsigned int i = 0; i < count; i++) {
                unsigned char slotChannel;
                unsigned char slotLayer;
                unsigned short slot;
                if (channels.GetAt(types[i], slot)) {
                    slotChannel = (unsigned char)slot;
                    slotLayer = (unsigned char)(slot >> 8);
                } else {
                    // Four types to a layer; a new layer when the last is full.
                    if (first || ++channel >= 4) {
                        if (channel >= 4) {
                            layer++;
                            channel = 0;
                        }
                        layers.SetAtGrow(layer, new float[m_width * m_height * 4]);
                        memset(layers.GetAt(layer), 0, m_width * m_height * 4 * sizeof(float));
                    }
                    first = false;
                    channels.SetAt(types[i], channel | layer << 8);
                    slotChannel = channel;
                    slotLayer = layer;
                }
                layers.GetAt(slotLayer)[sample * 4 + slotChannel] = weights[i];
            }
        }
    }
}

// A shader map index and the texture it gets.
struct ShaderMapTexture {
    unsigned char index;
    NiTexture* texture;
};

static void SetShaderMapTexture(NiGeometry* geometry, const ShaderMapTexture& entry) {
    NiTexturingProperty* texturing =
        NiStaticCast(NiTexturingProperty, geometry->GetProperty(NiProperty::TEXTURING));
    if (texturing != NULL && entry.index < texturing->GetShaderArrayCount() &&
        texturing->GetShaderMap(entry.index) != NULL) {
        texturing->GetShaderMap(entry.index)->SetTexture(entry.texture);
    }
}

// To every geometry at or under object.
static void SetShaderMapTextures(NiAVObject* object, ShaderMapTexture entry) {
    if (object == NULL) {
        return;
    }
    if (NiIsKindOf(NiGeometry, object)) {
        SetShaderMapTexture(NiStaticCast(NiGeometry, object), entry);
    }
    if (NiIsKindOf(NiNode, object)) {
        NiNode* node = NiStaticCast(NiNode, object);
        for (unsigned int i = 0; i < node->GetArrayCount(); i++) {
            SetShaderMapTextures(node->GetAt(i), entry);
        }
    }
}

void ShaderCell::SetTexture(int type, NiTexture* texture) {
    unsigned short slot;
    if (m_channels.GetAt((unsigned char)type, slot)) {
        ShaderMapTexture entry;
        entry.index = g_pTerrainShaderChoice->GetIndex((unsigned char)slot, (unsigned char)(slot >> 8));
        entry.texture = texture;
        SetShaderMapTextures(m_spNode, entry);
    }
}

void ShaderCell::AddToBatches(const CellLayerGeometry* layer) {
    NiGeometryPtr spGeometry;
    if (g_pCellGeometryByType == NULL) {
        g_pCellGeometryByType = new NiTPointerMap<unsigned char, CellGeometryArray*>;
    }
    for (unsigned int i = 0; i < m_spNode->GetArrayCount(); i++) {
        NiAVObject* child = m_spNode->GetAt(i);
        if (child == NULL || !NiIsKindOf(NiGeometry, child)) {
            continue;
        }
        spGeometry = NiDynamicCast(NiGeometry, child);
        NiTexturingProperty* texturing =
            NiDynamicCast(NiTexturingProperty, child->GetProperty(NiProperty::TEXTURING));
        unsigned int key = texturing->GetShaderMapCount();
        while (true) {
            CellGeometryArray* batch;
            if (!g_pCellGeometryByType->GetAt(key, batch)) {
                batch = new CellGeometryArray;
                batch->SetGrowBy(CELL_BATCH_GROW_BY);
                batch->Add(spGeometry);
                spGeometry->SetAppCulled(true);
                g_pCellGeometryByType->SetAt(key, batch);
                break;
            }
            // The batch takes the geometry when the shader maps of its first geometry have the same textures.
            NiGeometry* firstGeometry = NULL;
            for (unsigned int j = 0; j < batch->GetSize(); j++) {
                firstGeometry = batch->GetAt(j);
                if (firstGeometry != NULL) {
                    break;
                }
            }
            NiTexturingProperty* firstTexturing =
                NiDynamicCast(NiTexturingProperty, firstGeometry->GetProperty(NiProperty::TEXTURING));
            if (firstTexturing->GetShaderMapCount() == texturing->GetShaderMapCount()) {
                unsigned int k;
                for (k = 0; k < firstTexturing->GetShaderMapCount(); k++) {
                    if (texturing->GetShaderMap(k)->GetTexture() != firstTexturing->GetShaderMap(k)->GetTexture()) {
                        break;
                    }
                }
                if (k == firstTexturing->GetShaderMapCount()) {
                    batch->Add(spGeometry);
                    break;
                }
            }
#ifdef PIRATES_BUGFIX
            // The original looks the same key up again, forever: the geometry stays out of the batches.
            break;
#endif
        }
    }
}

void ShaderCell::RemoveFromBatches() {
    NiGeometryPtr spGeometry;
    for (unsigned int i = 0; i < m_spNode->GetArrayCount(); i++) {
        NiAVObject* child = m_spNode->GetAt(i);
        if (child == NULL || !NiIsKindOf(NiGeometry, child)) {
            continue;
        }
        spGeometry = NiDynamicCast(NiGeometry, child);
        NiTexturingProperty* texturing =
            NiDynamicCast(NiTexturingProperty, child->GetProperty(NiProperty::TEXTURING));
        unsigned int key = texturing->GetShaderMapCount();
        CellGeometryArray* batch;
#ifdef PIRATES_BUGFIX
        // The original loops while the key is in the map, which it always is once found: it never ends.
        if (g_pCellGeometryByType->GetAt(key, batch)) {
#else
        while (g_pCellGeometryByType->GetAt(key, batch)) {
#endif
            for (unsigned int j = 0; j < batch->GetSize(); j++) {
                if (batch->GetAt(j) != NULL && batch->GetAt(j) == spGeometry) {
                    batch->SetAt(j, NULL);
                    break;
                }
            }
        }
    }
}

void FLandscapeCell::FillNormalsFromMap(NiPoint3* normals) {
    for (int x = 0; x < (int)m_width; x++) {
        for (int y = 0; y < (int)m_height; y++) {
            const unsigned char* normal = &m_normals[((m_y + y) * m_landscapeWidth + m_x + x) * 3];
            NiPoint3& out = normals[m_height * x + y];
            out.y = (normal[0] - 128) * (1.0f / 127.0f);
            out.x = (normal[1] - 128) * (1.0f / 127.0f);
            out.z = (normal[2] - 128) * (1.0f / 127.0f);
        }
    }
}

// ---- Blend-texture cells

LandscapeRenderMode* g_pBlendTextureRenderMode;

LandscapeRenderMode* GetBlendTextureRenderMode() {
    if (g_pBlendTextureRenderMode == NULL) {
        g_pBlendTextureRenderMode = new BlendTextureRenderMode;
    }
    return g_pBlendTextureRenderMode;
}

FLandscapeCell* BlendTextureRenderMode::CreateCell(FLandscape* landscape, unsigned int width, unsigned int height,
                                                   unsigned int x, unsigned int y) {
    return new BlendTextureCell(landscape, width, height, x, y);
}

// Loaded by the first blend-texture cell and kept to the end.
static NiSourceTexture* s_terrainAlphaTextures[BLEND_ALPHA_TEXTURE_COUNT];
static const char* s_blendTexShaderName = "TTerrain_BlendTex";

BlendTextureCell::BlendTextureCell(FLandscape* landscape, unsigned int width, unsigned int height, unsigned int x,
                                   unsigned int y)
    : FLandscapeCell(landscape, width, height, x, y) {
    m_layers.SetSize(0);
    if (s_terrainAlphaTextures[1] == NULL) {
        for (unsigned int i = 1; i < BLEND_ALPHA_TEXTURE_COUNT; i++) {
            char path[MAX_PATH];
            sprintf(path, "./art/Terrain/Blends/TerrainAlpha%02d.tga", i);
            s_terrainAlphaTextures[i] = NiSourceTexture::Create(path);
            s_terrainAlphaTextures[i]->SetStatic(true);
#ifdef PIRATES_BUGFIX
            // The table holds no reference: the texture is deleted when the last shader map using it goes (the
            // cell's unloaded), and later cells get a freed texture.
            s_terrainAlphaTextures[i]->IncRefCount();
#endif
        }
    }
}

BlendTextureCell::~BlendTextureCell() {
    if (m_spNode != NULL) {
        for (int i = 0; i < (int)m_spNode->GetArrayCount(); i++) {
            NiAVObject* child = m_spNode->GetAt(i);
            if (child == NULL || !NiIsKindOf(NiGeometry, child)) {
                continue;
            }
            NiTexturingProperty* texturing = NiDynamicCast(
                NiTexturingProperty, NiDynamicCast(NiGeometry, child)->GetProperty(NiProperty::TEXTURING));
            if (texturing != NULL) {
                texturing->SetBaseTexture(NULL);
                texturing->SetDarkMap(NULL);
            }
        }
        m_spNode->DetachParent();
        m_spNode = NULL;
    }
#ifdef PIRATES_BUGFIX
    // The original never frees the layers or their builders (with the builders' index arrays).
    for (unsigned int i = 0; i < m_layers.GetSize(); i++) {
        BlendTextureLayer* layer = m_layers.GetAt(i);
        if (layer != NULL) {
            delete layer->builder;
            delete layer;
        }
    }
#endif
    m_layers.SetSize(0);
}

int BlendTextureCell::Build(unsigned char* heights, unsigned char* terrainMap, unsigned char* normals,
                            const unsigned int* blendMap, NiTexturingPropertyPtr* textures) {
    FLandscapeCell::Build(heights, terrainMap, normals, blendMap, textures);
    return CreateGeometry(textures, normals, blendMap);
}

int BlendTextureCell::CreateGeometry(NiTexturingPropertyPtr* textures, const unsigned char* normalMap,
                                     const unsigned int* blendMap) {
    unsigned short width = (unsigned short)m_width;
    unsigned short height = (unsigned short)m_height;
    unsigned short vertexCount = width * height;
    if (CreateLayers(width * height, (width - 1) * (height - 1) * 2) < 1) {
        return CELL_BUILD_NO_SURFACES;
    }
    NiPoint3* vertices = new NiPoint3[vertexCount];
    NiPoint2* texCoords = new NiPoint2[vertexCount * BLEND_TEX_COORD_SETS];
    NiPoint3* normals = new NiPoint3[vertexCount];
    FillVertices(vertices);
    AddQuads(blendMap);
    FillNormals(normals, vertices, normalMap);
    for (unsigned int i = 0; i < m_layers.GetSize(); i++) {
        FillTexCoords(texCoords, 0.0f);
        NiTriBasedGeom* geometry = m_layers.GetAt(i)->builder->Create(vertexCount, vertices, normals, texCoords,
                                                                       BLEND_TEX_COORD_SETS, textures);
        if (geometry == NULL) {
            continue;
        }
        NiTexturingProperty::ShaderMap* mask = new NiTexturingProperty::ShaderMap(
            s_terrainAlphaTextures[m_layers.GetAt(i)->quadrants], 0, NiTexturingProperty::WRAP_S_WRAP_T,
            NiTexturingProperty::FILTER_BILERP, 0);
        NiTexturingPropertyPtr spTexturing =
            NiStaticCast(NiTexturingProperty, geometry->GetProperty(NiProperty::TEXTURING));
        spTexturing->SetShaderMap(1, mask);
        NiShaderFactory::AttachShader(geometry, s_blendTexShaderName, 0);
        m_spNode->AttachChild(geometry, true);
    }
    NiNode* node = m_spNode;
    NiStaticCast(NiSortAdjustNode, node)->SetSortingMode(NiSortAdjustNode::SORTING_OFF);
    if (vertices != NULL) {
        delete[] vertices;
    }
    if (texCoords != NULL) {
        delete[] texCoords;
    }
    if (normals != NULL) {
        delete[] normals;
    }
    return 0;
}

unsigned char BlendTextureCell::GetDominantType(unsigned int quadrant) {
    unsigned int counts[256];
#ifdef PIRATES_BUGFIX
    // A count for every type: the original clears 256 bytes, the first 64 counts, and the surface types are
    // characters, mostly past them.
    memset(counts, 0, sizeof(counts));
#else
    memset(counts, 0, 256);
#endif
    int width = m_width;
    int height = m_height;
    int offsetX = 0;
    int offsetY = 0;
    switch (quadrant) {
        case 0:
            offsetX = -(width / 2);
            offsetY = -(height / 2);
            break;
        case 1:
            offsetX = width / 2;
            offsetY = -(height / 2);
            break;
        case 2:
            offsetX = -(width / 2);
            offsetY = height / 2;
            break;
        case 3:
            offsetX = width / 2;
            offsetY = height / 2;
            break;
    }
    unsigned int bestCount = 0;
    unsigned char bestType = 0;
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            unsigned char type = GetSampleType(x + offsetX, y + offsetY);
            if (++counts[type] > bestCount) {
                bestCount = counts[type];
                bestType = type;
            }
        }
    }
    return bestType;
}

int BlendTextureCell::CreateLayers(unsigned short vertexCount, unsigned short maxTriangles) {
    struct {
        unsigned int type;
        unsigned int quadrants;
    } found[BLEND_QUADRANT_COUNT];
    int count = 0;
    if (m_terrainMap != NULL) {
        for (unsigned int quadrant = 0; quadrant < BLEND_QUADRANT_COUNT; quadrant++) {
            unsigned char type = GetDominantType(quadrant);
            int i;
            for (i = 0; i < count; i++) {
                if (type == found[i].type) {
                    break;
                }
            }
            if (i < count) {
                found[i].quadrants += 1 << quadrant;
            } else {
                found[count].type = type;
                found[count].quadrants = 1 << quadrant;
                count++;
            }
        }
    }
    if (count > 0) {
        for (int pass = count; pass != 0; pass--) {
            for (int j = 0; j < count - 1; j++) {
                if (found[j].type > found[j + 1].type) {
                    unsigned int type = found[j].type;
                    unsigned int quadrants = found[j].quadrants;
                    found[j].type = found[j + 1].type;
                    found[j].quadrants = found[j + 1].quadrants;
                    found[j + 1].type = type;
                    found[j + 1].quadrants = quadrants;
                }
            }
        }
    }
    // The lowest type is the ground the others are blended onto.
    found[0].quadrants = BLEND_ALL_QUADRANTS;
    for (int i = 0; i < count; i++) {
        BlendTextureLayer* layer = new BlendTextureLayer;
        layer->builder = new BlendLayerBuilder(vertexCount, maxTriangles, m_meshType, (unsigned char)found[i].type);
        layer->quadrants = found[i].quadrants;
        layer->surfaceType = found[i].type;
        layer->unused8 = 0;
        m_layers.Add(layer);
    }
    return count;
}

void BlendTextureCell::FillTexCoords(NiPoint2* texCoords, float angle) {
    float scaleX = m_pLandscape->m_textureScaleX;
    float scaleY = m_pLandscape->m_textureScaleY;
    float offsetX = m_pLandscape->m_textureOffsetX;
    float offsetY = m_pLandscape->m_textureOffsetY;
    bool unscaled = HasUnscaledTexCoords();
    unsigned int count = m_width * m_height;
    // Rows are vectors (u, v, 1): to the middle, rotated, and back.
    NiMatrix3 rotation;
    rotation.MakeZRotation(angle);
    rotation.SetRow(2, 0.5f, 0.5f, 1.0f);
    NiMatrix3 toMiddle;
    toMiddle.MakeIdentity();
    toMiddle.SetRow(2, -0.5f, -0.5f, 1.0f);
    rotation = toMiddle * rotation;
    unsigned int i = 0;
    for (unsigned int x = 0; x < m_width; x++) {
        for (unsigned int y = 0; y < m_height; y++) {
            texCoords[i].x = (float)x / (m_cellWidth - 1) * scaleX + offsetX;
            texCoords[i].y = (float)y / (m_cellHeight - 1) * scaleY + offsetY;
            if (unscaled) {
                texCoords[count + i].x = (float)x / (m_cellWidth - 1) + offsetX;
                texCoords[count + i].y = (float)y / (m_cellHeight - 1) + offsetY;
            }
            NiPoint3 point((float)x / (m_width - 1), (float)y / (m_height - 1), 1.0f);
            NiPoint3 rotated = point * rotation;
            texCoords[2 * count + i].x = rotated.x;
            texCoords[2 * count + i].y = rotated.y;
            i++;
        }
    }
}

void BlendTextureCell::AddQuad(int x, int y, unsigned short index0, unsigned short index1, unsigned short index2,
                               unsigned short index3) {
    unsigned short indices[4] = {index0, index1, index2, index3};
    float weights[4] = {1.0f, 1.0f, 1.0f, 1.0f};
    AddTypeQuad(indices, weights, (((m_y + y) ^ (m_x + x)) & 1) != 0);
}

void BlendTextureCell::AddQuads(const unsigned int* blendMap) {
    for (unsigned int x = 0; x < m_width - 1; x++) {
        for (unsigned int y = 0; y < m_height - 1; y++) {
            unsigned int index = m_height * x + y;
            AddQuad(x, y, index, index + 1, index + m_height, index + m_height + 1);
        }
    }
}

void BlendTextureCell::AddTypeQuad(const unsigned short* indices, const float* weights, bool flip) {
    for (unsigned int i = 0; i < m_layers.GetSize(); i++) {
        m_layers.GetAt(i)->builder->AddQuad(indices, flip);
    }
}

NiTriBasedGeom* BlendLayerBuilder::Create(unsigned int gridVertices, const NiPoint3* positions,
                                          const NiPoint3* normals, const NiPoint2* uvs, unsigned int uvSets,
                                          NiTexturingPropertyPtr* textures) {
    QuadMeshBuilder::Create(gridVertices, positions, normals, uvs, uvSets, textures);
    if (m_pGeometry == NULL) {
        return NULL;
    }
    m_pGeometry->GetModelData()->CreateColors(false);
    NiVertexColorProperty* vertexColor = new NiVertexColorProperty;
    NiAlphaProperty* alpha = new NiAlphaProperty;
    alpha->SetAlphaBlending(true);
    alpha->SetNoSorter(true);
    vertexColor->SetLightingMode(NiVertexColorProperty::LIGHTING_E_A_D);
    vertexColor->SetSourceMode(NiVertexColorProperty::SOURCE_AMB_DIFF);
    m_pGeometry->AttachProperty(vertexColor);
    m_pGeometry->AttachProperty(alpha);
    if (textures[m_surfaceType] != NULL) {
        NiTexturingProperty* texturing = new NiTexturingProperty;
        texturing->SetShaderMap(0, new NiTexturingProperty::ShaderMap(textures[m_surfaceType]->GetBaseTexture(), 0,
                                                                      NiTexturingProperty::WRAP_S_WRAP_T,
                                                                      NiTexturingProperty::FILTER_BILERP, 0));
        texturing->SetBaseTexture(textures[m_surfaceType]->GetBaseTexture());
        m_pGeometry->AttachProperty(texturing);
    }
    return m_pGeometry;
}

// ---- Vertex-channel cells

enum {
    // The shader versions GetSupportedShaderVersions gives (major * 10 + minor) that pick the shader's variant.
    VCC_SHADER_VERSION_1_1 = 11,
    VCC_SHADER_VERSION_1_3 = 13,
    VCC_SHADER_VERSION_2_0 = 20,
    // The next batch key a cell's geometry tries when the batch of its key holds geometry with other textures.
    VCC_BATCH_KEY_STRIDE = 14,
};

LandscapeRenderMode* g_pVertexChannelRenderMode;

// The whole cells' texture coordinates and index lists by cell size, made by the first cell and kept to the end.
static NiTArray<CellMeshCacheEntry*>* s_pCellMeshCache;
// The parts of the cells' shader name, "<prefix><shader maps>B<infix><shader version>". Nothing sets them, so the
// name is printed with "(null)" for both.
static char* s_shaderNamePrefix;
static char* s_shaderNameInfix;
// The levels of detail FillIndices made last (FTerrainTriShape lists only), for the next CreateGeometry.
static unsigned int s_triShapeLevelCount;

LandscapeRenderMode* GetVertexChannelRenderMode() {
    if (g_pVertexChannelRenderMode == NULL) {
        g_pVertexChannelRenderMode = new VertexChannelRenderMode;
    }
    return g_pVertexChannelRenderMode;
}

FLandscapeCell* VertexChannelRenderMode::CreateCell(FLandscape* landscape, unsigned int width, unsigned int height,
                                                    unsigned int x, unsigned int y) {
    return new VertexChannelCell(landscape, width, height, x, y);
}

VertexChannelCell::VertexChannelCell(FLandscape* landscape, unsigned int width, unsigned int height, unsigned int x,
                                     unsigned int y)
    : FLandscapeCell(landscape, width, height, x, y) {
    if (s_pCellMeshCache == NULL) {
        s_pCellMeshCache = new NiTArray<CellMeshCacheEntry*>;
        s_pCellMeshCache->RemoveAll();
    }
    m_vertexCount = width * height;
    if (landscape->m_meshType == QMB_List) {
        m_triangleCount = (m_height - 1) * (m_width - 1) * 2;
        m_indexCount = (m_height - 1) * (m_width - 1) * 6;
    } else if (landscape->m_meshType == QMB_LevelsOfDetail) {
        // Room for every level of detail: less than twice the finest level's.
        m_triangleCount = (m_height - 1) * (m_width - 1) * 4;
        m_indexCount = (m_height - 1) * (m_width - 1) * 12;
    } else {
        // One strip: two triangles per square, four degenerate ones between columns.
        m_triangleCount = ((m_height - 1) * (m_width - 1) + m_width * 2 - 4) * 2;
        m_indexCount = m_triangleCount + 2;
    }
}

int VertexChannelCell::Build(unsigned char* heights, unsigned char* terrainMap, unsigned char* normals,
                             const unsigned int* blendMap, NiTexturingPropertyPtr* textures) {
    FLandscapeCell::Build(heights, terrainMap, normals, blendMap, textures);
    m_blendMap = blendMap;
    if (CreateGeometry(textures) == NULL) {
        NiNode* parent = m_spNode->GetParent();
        if (parent != NULL) {
            parent->DetachChild(m_spNode);
        }
        m_spNode = NULL;
        return CELL_BUILD_NO_SURFACES;
    }
    GetNode()->UpdateProperties();
    GetNode()->UpdateEffects();
    GetNode()->Update(0.0f, true);
    if (m_pLandscape->m_bBatchCells) {
        AddToBatches(NULL);
    }
    return 0;
}

void DestroyVertexChannelCellGlobals() {
    if (s_pCellMeshCache != NULL) {
        for (unsigned int i = 0; i < s_pCellMeshCache->GetSize(); i++) {
            CellMeshCacheEntry* entry = s_pCellMeshCache->GetAt(i);
            if (entry != NULL) {
                if (entry->texCoords != NULL) {
                    delete[] entry->texCoords;
                    entry->texCoords = NULL;
                }
                if (entry->indices != NULL) {
                    delete[] entry->indices;
                    entry->indices = NULL;
                }
#ifdef PIRATES_BUGFIX
                // The original frees the entry's arrays but not the entry.
                delete entry;
#endif
            }
        }
        delete s_pCellMeshCache;
        s_pCellMeshCache = NULL;
    }
    if (s_shaderNamePrefix != NULL) {
        free(s_shaderNamePrefix);
        s_shaderNamePrefix = NULL;
    }
    if (s_shaderNameInfix != NULL) {
        free(s_shaderNameInfix);
        s_shaderNameInfix = NULL;
    }
}

NiGeometry* VertexChannelCell::CreateGeometry(NiTexturingPropertyPtr* textures) {
    NiTriBasedGeom* geometry = NULL;
    unsigned int unusedCount = 0;
    NiTArray<float*> layers;
    SurfaceTypeChannels channels;
    BuildLayers(m_blendMap, &unusedCount, layers, channels);
    if (layers.GetSize() == 0) {
        return NULL;
    }
    NiColorA* colors = reinterpret_cast<NiColorA*>(layers.GetAt(0));
    if (colors == NULL) {
        return NULL;
    }
    NiPoint3* vertices = new NiPoint3[m_vertexCount];
    NiPoint3* normals = new NiPoint3[m_vertexCount];
    unsigned short* indices = new unsigned short[m_indexCount];
    FillVertices(vertices);
    FillNormals(normals);
    FillIndices(indices, m_vertexCount == m_cellWidth * m_cellHeight);
    // Set 0 is the cell's own coordinates, set i the weights of layer i (layer 0 is the colours).
    unsigned int texCoordSets = layers.GetEffectiveSize();
    NiPoint2* texCoords = new NiPoint2[m_vertexCount * texCoordSets];
    FillTexCoords(texCoords, m_vertexCount == m_cellWidth * m_cellHeight);
    for (int i = 1; i < (int)layers.GetSize(); i++) {
        memcpy(&texCoords[m_vertexCount * i], layers.GetAt(i), m_vertexCount * sizeof(NiPoint2));
#ifdef PIRATES_BUGFIX
        // BuildLayers makes the layers with new[].
        delete[] layers.GetAt(i);
#else
        operator delete(layers.GetAt(i));
#endif
    }
    NiVertexColorProperty* vertexColor = new NiVertexColorProperty;
    vertexColor->SetSourceMode(NiVertexColorProperty::SOURCE_AMB_DIFF);
    vertexColor->SetLightingMode(NiVertexColorProperty::LIGHTING_E_A_D);
    // The geometry takes the vertex arrays, the colours and the index list.
    switch (m_meshType) {
        case QMB_List:
            geometry = new NiTriShape((unsigned short)m_vertexCount, vertices, normals, colors, texCoords,
                                      (unsigned short)texCoordSets, NiGeometryData::NBT_METHOD_NONE,
                                      (unsigned short)m_triangleCount, indices);
            break;
        case QMB_Strips: {
            unsigned short* stripLengths = new unsigned short[1];
            stripLengths[0] = (unsigned short)m_indexCount;
            geometry = new NiTriStrips((unsigned short)m_vertexCount, vertices, normals, colors, texCoords,
                                       (unsigned short)texCoordSets, NiGeometryData::NBT_METHOD_NONE,
                                       (unsigned short)m_triangleCount, 1, stripLengths, indices);
            break;
        }
        case QMB_LevelsOfDetail:
            geometry = new FTerrainTriShape((unsigned short)m_vertexCount, vertices, normals, colors, texCoords,
                                            (unsigned short)texCoordSets, NiGeometryData::NBT_METHOD_NONE,
                                            (unsigned short)m_triangleCount, indices, m_width,
                                            (unsigned char)s_triShapeLevelCount);
            break;
    }
    layers.RemoveAll();
    geometry->AttachProperty(vertexColor);
    geometry->AttachProperty(new NiTexturingProperty);
    GetNode()->AttachChild(geometry, false);
    NiTMapIterator pos = channels.GetFirstPos();
    NiTexturingProperty* texturing =
        NiDynamicCast(NiTexturingProperty, geometry->GetProperty(NiProperty::TEXTURING));
    // Each surface type's texture is the shader map of its weight's index among the vertex channels.
    while (pos != NULL) {
        unsigned char type;
        unsigned short slot;
        channels.GetNext(pos, type, slot);
        unsigned char layer = (unsigned char)(slot >> 8);
        unsigned char index = (layer > 0 ? VCC_COLOR_WEIGHTS + (layer - 1) * VCC_TEXCOORD_WEIGHTS : 0) +
                              (unsigned char)slot;
        texturing->SetShaderMap(index, new NiTexturingProperty::ShaderMap(textures[type]->GetBaseTexture(), 0,
                                                                          NiTexturingProperty::WRAP_S_WRAP_T,
                                                                          NiTexturingProperty::FILTER_TRILERP, 0));
    }
    if (texturing->GetShaderMapCount() != 0) {
        unsigned int vertexShaderVersion;
        unsigned int pixelShaderVersion;
        GetSupportedShaderVersions(&vertexShaderVersion, &pixelShaderVersion);
        unsigned int shaderVersion = pixelShaderVersion;
        if (pixelShaderVersion >= VCC_SHADER_VERSION_2_0 && vertexShaderVersion >= VCC_SHADER_VERSION_2_0) {
            shaderVersion = VCC_SHADER_VERSION_2_0;
        } else if (pixelShaderVersion <= VCC_SHADER_VERSION_1_3 && vertexShaderVersion <= VCC_SHADER_VERSION_1_3) {
            shaderVersion = VCC_SHADER_VERSION_1_1;
        }
        char shaderName[256];
        sprintf(shaderName, "%s%dB%s%d", s_shaderNamePrefix, texturing->GetShaderMapCount(), s_shaderNameInfix,
                shaderVersion);
        NiShaderFactory::AttachShader(geometry, shaderName, 0);
    }
    return geometry;
}

void VertexChannelCell::FillVertices(NiPoint3* vertices) {
    for (unsigned int x = 0; x < m_width; x++) {
        for (unsigned int y = 0; y < m_height; y++) {
            unsigned char height = GetHeightClamped(m_x + x, m_y + y);
            vertices->x = x * m_scaleX;
#ifdef PIRATES_BUGFIX
            // The original scales y by the landscape's X scale (the other cells' FillVertices take m_scaleY).
            vertices->y = -(y * m_scaleY);
#else
            vertices->y = -(y * m_scaleX);
#endif
            vertices->z = height * m_scaleZ;
            vertices++;
        }
    }
}

void VertexChannelCell::FillTexCoords(NiPoint2* texCoords, bool fullCell) {
    if (fullCell) {
        for (unsigned int i = 0; i < s_pCellMeshCache->GetSize(); i++) {
            CellMeshCacheEntry* entry = s_pCellMeshCache->GetAt(i);
            if (entry != NULL) {
                if (entry->width == m_width && entry->height == m_height && entry->texCoords != NULL) {
                    entry->age = 0;
                    memcpy(texCoords, entry->texCoords, m_vertexCount * sizeof(NiPoint2));
                    return;
                }
                entry->age++;
            }
        }
    }
    float stepU = 1.0f / (m_cellWidth - 1);
    float stepV = 1.0f / (m_cellHeight - 1);
    float offsetU = m_pLandscape->m_textureOffsetX;
    float offsetV = m_pLandscape->m_textureOffsetY;
    NiPoint2* texCoord = texCoords;
    for (unsigned int x = 0; x < m_width; x++) {
        for (unsigned int y = 0; y < m_height; y++) {
            texCoord->x = x * stepU + offsetU;
            texCoord->y = y * stepV + offsetV;
            texCoord++;
        }
    }
    if (fullCell) {
        for (unsigned int i = 0; i < s_pCellMeshCache->GetSize(); i++) {
            CellMeshCacheEntry* entry = s_pCellMeshCache->GetAt(i);
            if (entry != NULL && entry->width == m_width && entry->height == m_height) {
                entry->age = 0;
                entry->texCoords = new float[m_vertexCount * 2];
                memcpy(entry->texCoords, texCoords, m_vertexCount * sizeof(NiPoint2));
                return;
            }
        }
        CellMeshCacheEntry* entry = new CellMeshCacheEntry;
        entry->texCoords = new float[m_vertexCount * 2];
        memcpy(entry->texCoords, texCoords, m_vertexCount * sizeof(NiPoint2));
        entry->indices = NULL;
        entry->width = m_width;
        entry->height = m_height;
        entry->age = 0;
        s_pCellMeshCache->Add(entry);
    }
}

void VertexChannelCell::FillIndices(unsigned short* indices, bool fullCell) {
    unsigned int count = 0;
    if (fullCell) {
        for (unsigned int i = 0; i < s_pCellMeshCache->GetSize(); i++) {
            CellMeshCacheEntry* entry = s_pCellMeshCache->GetAt(i);
            if (entry != NULL) {
                if (entry->width == m_width && entry->height == m_height && entry->indices != NULL) {
                    entry->age = 0;
                    memcpy(indices, entry->indices, m_indexCount * sizeof(unsigned short));
                    return;
                }
                entry->age++;
            }
        }
    }
    // Vertex (x, y) of the cell is m_height * x + y.
    if (m_pLandscape->m_meshType == QMB_Strips) {
        // Column pair by column pair, joined by degenerate triangles.
        indices[0] = (unsigned short)m_height;
        indices[1] = 0;
        count = 2;
        for (unsigned int x = 0; x < m_width - 1; x++) {
            if (x != 0) {
                indices[count] = indices[count - 1];
                indices[count + 1] = (unsigned short)(m_height * (x + 1));
                count += 2;
                indices[count++] = (unsigned short)(m_height * (x + 1));
                indices[count++] = (unsigned short)(m_height * x);
            }
            for (unsigned int y = 1; y < m_height; y++) {
                indices[count++] = (unsigned short)(m_height * (x + 1) + y);
                indices[count++] = (unsigned short)(m_height * x + y);
            }
        }
    } else if (m_pLandscape->m_meshType == QMB_LevelsOfDetail) {
        // FTerrainTriShape's levels: squares of 1, 2, 4.. samples while they fit in the cell.
        s_triShapeLevelCount = 0;
        unsigned int side = m_width;
        if (m_height < m_width) {
            side = m_height;
        }
        unsigned int maxStep = side - 1;
        for (unsigned int step = 1; step <= maxStep; step *= 2) {
            s_triShapeLevelCount++;
            for (unsigned int x = 0; x < m_width - step; x += step) {
                for (unsigned int y = 0; y < m_height - step; y += step) {
                    indices[count++] = (unsigned short)(m_height * x + y);
                    indices[count++] = (unsigned short)(m_height * x + y + step);
                    indices[count++] = (unsigned short)(m_height * (x + step) + y + step);
                    indices[count++] = (unsigned short)(m_height * x + y);
                    indices[count++] = (unsigned short)(m_height * (x + step) + y + step);
                    indices[count++] = (unsigned short)(m_height * (x + step) + y);
                }
            }
        }
    } else {
        for (unsigned int x = 0; x < m_width - 1; x++) {
            for (unsigned int y = 0; y < m_height - 1; y++) {
                // Corners 0 (x, y), 1 (x + 1, y), 2 (x + 1, y + 1), 3 (x, y + 1).
                bool alongCorners1And3 = false;
                if (m_pLandscape->m_bDiagonalsByHeight) {
                    unsigned char corners[4];
                    corners[0] = GetHeightClamped(m_x + x, m_y + y);
                    corners[1] = GetHeightClamped(m_x + x + 1, m_y + y);
                    corners[2] = GetHeightClamped(m_x + x + 1, m_y + y + 1);
                    corners[3] = GetHeightClamped(m_x + x, m_y + y + 1);
                    unsigned char lowest = corners[0];
                    int lowestCorner = 0;
                    if (corners[1] < lowest) {
                        lowest = corners[1];
                        lowestCorner = 1;
                    }
                    if (corners[2] < lowest) {
                        lowest = corners[2];
                        lowestCorner = 2;
                    }
                    if (corners[3] >= lowest && (lowestCorner == 0 || lowestCorner == 2)) {
                        alongCorners1And3 = true;
                    }
                }
                unsigned short corner0 = (unsigned short)(m_height * x + y);
                unsigned short corner1 = (unsigned short)(m_height * (x + 1) + y);
                unsigned short corner2 = (unsigned short)(m_height * (x + 1) + y + 1);
                unsigned short corner3 = (unsigned short)(m_height * x + y + 1);
                if (alongCorners1And3) {
                    indices[count++] = corner0;
                    indices[count++] = corner3;
                    indices[count++] = corner1;
                    indices[count++] = corner1;
                    indices[count++] = corner3;
                    indices[count++] = corner2;
                } else {
                    indices[count++] = corner0;
                    indices[count++] = corner3;
                    indices[count++] = corner2;
                    indices[count++] = corner0;
                    indices[count++] = corner2;
                    indices[count++] = corner1;
                }
            }
        }
    }
    if (fullCell) {
        for (unsigned int i = 0; i < s_pCellMeshCache->GetSize(); i++) {
            CellMeshCacheEntry* entry = s_pCellMeshCache->GetAt(i);
            if (entry != NULL && entry->width == m_width && entry->height == m_height) {
                entry->age = 0;
                entry->indices = new unsigned short[m_indexCount];
                memcpy(entry->indices, indices, m_indexCount * sizeof(unsigned short));
                return;
            }
        }
        CellMeshCacheEntry* entry = new CellMeshCacheEntry;
        entry->texCoords = NULL;
        entry->indices = new unsigned short[m_indexCount];
        memcpy(entry->indices, indices, m_indexCount * sizeof(unsigned short));
        entry->width = m_width;
        entry->height = m_height;
        entry->age = 0;
        s_pCellMeshCache->Add(entry);
    }
}

void VertexChannelCell::BuildLayers(const unsigned int* blendMap, unsigned int* unusedCount, NiTArray<float*>& layers,
                                    SurfaceTypeChannels& channels) {
    unsigned char channel = 0;
    unsigned char layer = 0;
    bool first = true;
    layers.RemoveAll();
    channels.RemoveAll();
    *unusedCount = 0;
    for (unsigned int x = 0; x < m_width; x++) {
        for (unsigned int y = 0; y < m_height; y++) {
            char types[LANDSCAPE_SAMPLE_TYPES];
            float weights[LANDSCAPE_SAMPLE_TYPES];
            unsigned int count = GetSampleBlend(x, y, types, weights, blendMap, true);
            if (layers.GetSize() == 0 && count >= 1 && types[0] != 0) {
                float* colors = new float[m_vertexCount * VCC_COLOR_WEIGHTS];
                for (unsigned int i = 0; i < m_vertexCount * VCC_COLOR_WEIGHTS; i++) {
                    colors[i] = 0.0f;
                }
                layers.SetAtGrow(layer, colors);
            }
            for (unsigned int i = 0; i < count; i++) {
                unsigned char slotLayer;
                unsigned char slotChannel;
                unsigned short slot;
                if (channels.GetAt(types[i], slot)) {
                    slotLayer = (unsigned char)(slot >> 8);
                    slotChannel = (unsigned char)slot;
                } else {
                    // The colour layer takes four types, every other layer two; a new layer when the last is full.
                    if (!first) {
                        channel++;
                        if ((channel >= VCC_COLOR_WEIGHTS && layer == 0) ||
                            (channel >= VCC_TEXCOORD_WEIGHTS && layer > 0)) {
                            layer++;
                            channel = 0;
                            float* texCoordWeights = new float[m_vertexCount * VCC_TEXCOORD_WEIGHTS];
                            for (unsigned int j = 0; j < m_vertexCount * VCC_TEXCOORD_WEIGHTS; j++) {
                                texCoordWeights[j] = 0.0f;
                            }
                            layers.Add(texCoordWeights);
                        }
                    }
                    first = false;
                    channels.SetAt(types[i], channel | layer << 8);
                    slotLayer = layer;
                    slotChannel = channel;
                }
                unsigned int sample = m_height * x + y;
                // Type 0 is no surface.
                if (types[i] == 0) {
                    weights[i] = 0.0f;
                }
                if (slotLayer == 0) {
                    layers.GetAt(0)[sample * VCC_COLOR_WEIGHTS + slotChannel] = weights[i];
                } else {
                    layers.GetAt(slotLayer)[sample * VCC_TEXCOORD_WEIGHTS + slotChannel] = weights[i];
                }
            }
        }
    }
}

void VertexChannelCell::AddToBatches(const CellLayerGeometry* layer) {
    NiGeometryPtr spGeometry;
    if (g_pCellGeometryByType == NULL) {
        g_pCellGeometryByType = new NiTPointerMap<unsigned char, CellGeometryArray*>;
    }
    for (unsigned int i = 0; i < m_spNode->GetArrayCount(); i++) {
        NiAVObject* child = m_spNode->GetAt(i);
        if (child == NULL || !NiIsKindOf(NiGeometry, child)) {
            continue;
        }
        spGeometry = NiDynamicCast(NiGeometry, child);
        NiTexturingProperty* texturing =
            NiDynamicCast(NiTexturingProperty, child->GetProperty(NiProperty::TEXTURING));
        unsigned int key = texturing->GetShaderMapCount();
        while (true) {
            CellGeometryArray* batch;
            if (!g_pCellGeometryByType->GetAt(key, batch)) {
                batch = new CellGeometryArray;
                batch->SetGrowBy(CELL_BATCH_GROW_BY);
                batch->Add(spGeometry);
                spGeometry->SetAppCulled(true);
                g_pCellGeometryByType->SetAt(key, batch);
                break;
            }
            // The batch takes the geometry when the shader maps of its first geometry have the same textures.
            NiGeometry* firstGeometry = NULL;
            for (unsigned int j = 0; j < batch->GetSize(); j++) {
                firstGeometry = batch->GetAt(j);
                if (firstGeometry != NULL) {
                    break;
                }
            }
            NiTexturingProperty* firstTexturing =
                NiDynamicCast(NiTexturingProperty, firstGeometry->GetProperty(NiProperty::TEXTURING));
            if (firstTexturing->GetShaderMapCount() == texturing->GetShaderMapCount()) {
                unsigned int k;
                for (k = 0; k < firstTexturing->GetShaderMapCount(); k++) {
                    if (texturing->GetShaderMap(k)->GetTexture() != firstTexturing->GetShaderMap(k)->GetTexture()) {
                        break;
                    }
                }
                if (k == firstTexturing->GetShaderMapCount()) {
                    batch->Add(spGeometry);
                    break;
                }
            }
            key += VCC_BATCH_KEY_STRIDE;
        }
    }
}

void VertexChannelCell::RemoveFromBatches() {
    NiGeometryPtr spGeometry;
    for (unsigned int i = 0; i < m_spNode->GetArrayCount(); i++) {
        NiAVObject* child = m_spNode->GetAt(i);
        if (child == NULL || !NiIsKindOf(NiGeometry, child)) {
            continue;
        }
        spGeometry = NiDynamicCast(NiGeometry, child);
        NiTexturingProperty* texturing =
            NiDynamicCast(NiTexturingProperty, child->GetProperty(NiProperty::TEXTURING));
        CellGeometryArray* batch;
        for (unsigned int key = texturing->GetShaderMapCount(); g_pCellGeometryByType->GetAt(key, batch);
             key += VCC_BATCH_KEY_STRIDE) {
            for (unsigned int j = 0; j < batch->GetSize(); j++) {
                if (batch->GetAt(j) != NULL && batch->GetAt(j) == spGeometry) {
                    batch->SetAt(j, NULL);
                    break;
                }
            }
        }
    }
}

// ---- FTerrainTriShape

NiImplementRTTI(FTerrainTriShape, NiTriShape);

// The level table is made this many times larger than its levels; only the first m_levelCount are used.
static unsigned char s_levelTableScale = 16;

FTerrainTriShape::FTerrainTriShape(unsigned short vertexCount, NiPoint3* vertices, NiPoint3* normals,
                                   NiColorA* colors, NiPoint2* texCoords, unsigned short textureSets,
                                   NiGeometryData::DataFlags nbtMethod, unsigned short triangles,
                                   unsigned short* indices, unsigned int side, unsigned char levelCount)
    : NiTriShape(vertexCount, vertices, normals, colors, texCoords, textureSets, nbtMethod, triangles, indices) {
    m_levelCount = levelCount;
    m_unusedCC = 0;
    m_level = 0;
    m_levels = new Level[s_levelTableScale * levelCount];
    m_levels[0].startIndex = 0;
    m_levels[0].vertexCount = side * side;
    m_levels[0].triangleCount = (side * 2 - 2) * (side - 1);
    // Each level has every other vertex of the one before along each side.
    for (int i = 1; i < m_levelCount; i++) {
        int levelSide = ((int)sqrt((double)m_levels[i - 1].vertexCount) - 1) / 2 + 1;
        m_levels[i].startIndex = m_levels[i - 1].startIndex + m_levels[i - 1].triangleCount * 3;
        m_levels[i].vertexCount = levelSide * levelSide;
        m_levels[i].triangleCount = (levelSide * 2 - 2) * (levelSide - 1);
    }
}

void FTerrainTriShape::RenderImmediate(NiRenderer* renderer) {
    if (m_level >= m_levelCount) {
        m_level = m_levelCount - 1;
    }
    const Level& level = m_levels[m_level];
    NiGeometryData* data = m_spModelData;
    NiGeometryBufferData* buffer = data->GetRendererData();
    if (buffer != NULL) {
        if (NiIsKindOf(NiTriShapeData, data)) {
            static_cast<NiTriShapeData*>(data)->SetTriangleCount((unsigned short)level.triangleCount);
        }
        SetGeometryStartIndex(buffer, level.startIndex);
    }
    NiTriShape::RenderImmediate(renderer);
}
