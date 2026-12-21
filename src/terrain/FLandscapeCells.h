#ifndef TERRAIN_FLANDSCAPECELLS_H
#define TERRAIN_FLANDSCAPECELLS_H

// The render modes' cell classes (terrain/LandscapeTypes.h: FLandscapeCell, LandscapeRenderMode): a fixed-function
// cell draws one mesh per surface type, alpha-blended by vertex colour; a shader cell draws one mesh whose vertices
// carry the surface weights for a TTerrain shader. Also the mesh builders they use, and the batches of cell geometry.

#include <NiAlphaProperty.h>
#include <NiGeometry.h>
#include <NiNode.h>
#include <NiRendererExtraData.h>
#include <NiRendererSpecificProperty.h>
#include <NiTMap.h>
#include <NiTPointerList.h>
#include <NiTPointerMap.h>
#include <NiTriShape.h>

#include "game/GameTypes.h"
#include "render/FShadowManager.h"
#include "terrain/LandscapeTypes.h"

class NiGeometry;
class NiPoint2;

// What the cells' Build returns when the cell has no surface types (and so no geometry).
enum {
    CELL_BUILD_NO_SURFACES = 8,
};

// ---- Fixed-function cells

// One surface type's mesh of a fixed-function cell: the quads that type covers, with its weight at each vertex as
// the vertex alpha. Made for every type the cell has, deleted once the cell's geometry is built.
class CellLayerBuilder : public QuadMeshBuilder {
public:
    CellLayerBuilder(unsigned short vertexCount, unsigned int maxTriangles, int type, unsigned char surfaceType)
        : QuadMeshBuilder(vertexCount, maxTriangles, type) {
        m_surfaceType = surfaceType;
        m_weights = new float[m_vertexCount];
        memset(m_weights, 0, m_vertexCount * sizeof(float));
    }
    ~CellLayerBuilder() {
        if (m_weights != NULL) {
            delete[] m_weights;
            m_weights = NULL;
        }
    }

    // The mesh, white with the weights as alpha, blended, with the surface type's texturing property from the
    // texture table (a clone of it with g_bCloneCellTextures).
    virtual NiTriBasedGeom* Create(unsigned int gridVertices, const NiPoint3* positions, const NiPoint3* normals,
                                   const NiPoint2* uvs, unsigned int uvSets, NiTexturingPropertyPtr* textures);
    // Each corner's output vertex keeps the largest weight it is given (the quad is added already).
    void AddWeights(const unsigned short* corners, const float* weights);

    float* m_weights;  // by output vertex
    unsigned char m_surfaceType;
};

// A cell drawn with the fixed-function pipeline: one CellLayerBuilder mesh per surface type under its node.
class FixedFunctionCell : public FLandscapeCell {
public:
    __forceinline FixedFunctionCell(FLandscape* landscape, unsigned int width, unsigned int height, unsigned int x,
                                    unsigned int y)
        : FLandscapeCell(landscape, width, height, x, y) {
        m_layers.SetSize(1);
    }
    virtual ~FixedFunctionCell();
    virtual int Build(unsigned char* heights, unsigned char* terrainMap, unsigned char* normals,
                      const unsigned int* blendMap, NiTexturingPropertyPtr* textures);
    virtual void SetShadow(LandscapeShadowMap* shadow) {
        SetLayerShadows(shadow);
    }
    virtual void AddToBatches(const CellLayerGeometry* layer) {
        AddLayerToBatches(layer);
    }
    virtual void RemoveFromBatches() {
        RemoveLayersFromBatches();
    }
    // Makes the layers and their meshes under the node; 0, or 8 when the cell has no surface types.
    virtual int CreateGeometry(NiTexturingPropertyPtr* textures, const unsigned char* normalMap,
                               const unsigned int* blendMap);
    virtual void FillVertices(NiPoint3* vertices);
    // The texture coordinates of the cell's vertices, 0..1 over a cell scaled and offset by the landscape's texture
    // scale and offset; with a second set unscaled (HasUnscaledTexCoords).
    virtual void FillTexCoords(NiPoint2* texCoords);
    // AddQuad for every quad of the cell.
    virtual void AddQuads(const unsigned int* blendMap);
    // vertices and normalMap are not used.
    virtual void FillNormals(NiPoint3* normals, const NiPoint3* vertices, const unsigned char* normalMap) {
        FillNormalsFromMap(normals);
    }
    // The quad of the cell's samples (x, y) .. (x + 1, y + 1), whose vertices are the four indices (corner c is
    // sample (x + c / 2, y + c % 2)): one AddTypeQuad per surface type its corners have, the lowest type at full
    // weight.
    virtual void AddQuad(int x, int y, unsigned short index0, unsigned short index1, unsigned short index2,
                         unsigned short index3, const unsigned int* blendMap);
    // The quad's triangles for one surface type, with its weight at each corner; odd (0 or 1) alternates by
    // landscape sample, a checkerboard.
    virtual void AddTypeQuad(const unsigned short* indices, const float* weights, unsigned char type,
                             unsigned char odd);
    // One layer per surface type of the cell and the two samples around it, in type order; returns how many.
    virtual int CreateLayers(unsigned short vertexCount, unsigned short maxTriangles);

    NiTArray<CellLayerBuilder*> m_layers;
    unsigned int m_unused6C;  // nothing reads it
};

inline bool FLandscapeCell::HasUnscaledTexCoords() const {
    FLandscape* landscape = m_pLandscape;
    if (!landscape->m_bUnscaledTexCoords || (0.995f < landscape->m_textureScaleX && landscape->m_textureScaleX < 1.005f &&
                                 0.995f < landscape->m_textureScaleY && landscape->m_textureScaleY < 1.005f)) {
        return false;
    }
    return true;
}

// ---- Shader cells

// Which blend layer and which of its four channels hold a surface type's weights: channel | layer << 8.
typedef NiTMap<unsigned char, unsigned short> SurfaceTypeChannels;

// What a shader cell's geometry is made by: the quads with any weight; the mesh gets the layers' weights as renderer
// extra data streams, and a shader map per surface type (the type's texture, at the shader choice's index for its
// layer and channel).
class ShaderCellBuilder : public QuadMeshBuilder {
public:
    ShaderCellBuilder(unsigned int width, unsigned int height, NiTArray<float*>* layers,
                      SurfaceTypeChannels* channels, const unsigned int* blendMap, int type);

    virtual NiTriBasedGeom* Create(unsigned int gridVertices, const NiPoint3* positions, const NiPoint3* normals,
                                   const NiPoint2* uvs, unsigned int uvSets, NiTexturingPropertyPtr* textures);
    void AddQuads();

    const unsigned int* m_blendMap;
    unsigned int m_width;
    unsigned int m_height;
    NiTArray<float*>* m_pLayers;
    SurfaceTypeChannels* m_pChannels;
};

// The renderer data a shader cell's geometry carries: its weight streams.
class CellRendererData : public NiRendererSpecificProperty::RendererData {
public:
    virtual ~CellRendererData();
    virtual unsigned int GetRendererTypeID() const {
        return 8;
    }
    virtual RendererData* CreateClone(NiCloningProcess& cloning) const;

    NiRendererExtraDataPtr m_spData;
};

// A cell drawn with the terrain shaders: one geometry whose vertices carry, per blend layer, four surface type
// weights; the shader is TTerrain_<layers>B.
class ShaderCell : public FLandscapeCell {
public:
    ShaderCell(FLandscape* landscape, unsigned int width, unsigned int height, unsigned int x, unsigned int y);
    virtual ~ShaderCell();
    virtual int Build(unsigned char* heights, unsigned char* terrainMap, unsigned char* normals,
                      const unsigned int* blendMap, NiTexturingPropertyPtr* textures);
    virtual void SetShadow(LandscapeShadowMap* shadow) {}
    // The shader map of the surface type's layer and channel gets the texture, in every geometry under the node.
    virtual void SetTexture(int type, NiTexture* texture);
    virtual void AddToBatches(const CellLayerGeometry* layer);
    virtual void RemoveFromBatches();
    // Makes the cell's geometry, attaches it under the cell's node and gives it its shader; NULL when the cell has
    // no surface types.
    virtual NiGeometry* CreateGeometry(NiTexturingPropertyPtr* textures);
    virtual void FillVertices(NiPoint3* vertices);
    // From the landscape's normal map (bytes 0..255 for -1..1, y first).
    virtual void FillNormals(NiPoint3* normals);
    virtual void FillTexCoords(NiPoint2* texCoords);
    // Fills the blend layers (m_width * m_height samples of four weights each) and which layer and channel each
    // surface type went to.
    virtual void BuildLayers(NiTArray<float*>& layers, SurfaceTypeChannels& channels);
    // Called with the geometry CreateGeometry made, once it has its shader.
    virtual void OnGeometryCreated(NiGeometry* geometry) {}

    unsigned int m_vertexCount;
    unsigned int m_unused58[3];  // zeroed by the constructor, nothing reads them
    ShaderCellBuilder* m_pGeometryMaker;  // while Build runs
    NiTArray<float*> m_layers;
    SurfaceTypeChannels m_channels;
};

// ---- What the cell classes share

// The cells' geometry batched by surface type (fixed-function cells) or by shader map count (shader cells), made
// on first use (only for a landscape with m_bBatchCells).
typedef NiTArray<NiGeometryPtr> CellGeometryArray;
// A batch grows by this many entries.
enum {
    CELL_BATCH_GROW_BY = 5,
};
extern NiTPointerMap<unsigned char, CellGeometryArray*>* g_pCellGeometryByType;
// The alpha property every shader cell geometry shares, made on first use.
extern NiAlphaPropertyPtr g_spCellAlphaProperty;
// The cells' layer meshes get clones of the texture table's properties (the last Build's landscape's m_bCloneCellTextures).
extern bool g_bCloneCellTextures;
// Frees the above, the vertex-channel cells' globals and the terrain shader choice (the renderer's and the
// landscape's shutdown).
void DestroyLandscapeCellGlobals();
// Frees the vertex-channel cells' mesh cache and shader name parts.
void DestroyVertexChannelCellGlobals();

// ---- Blend-texture cells (render mode LRM_BlendTexture)

enum {
    // The cell's four quadrants, each a bit of a layer's quadrant mask: 0 (-x, -y), 1 (+x, -y), 2 (-x, +y),
    // 3 (+x, +y), in cell samples (y grows down the landscape).
    BLEND_QUADRANT_COUNT = 4,
    BLEND_ALL_QUADRANTS = (1 << BLEND_QUADRANT_COUNT) - 1,
    // The alpha masks ./art/Terrain/Blends/TerrainAlpha01..15.tga, by quadrant mask (none for 0).
    BLEND_ALPHA_TEXTURE_COUNT = BLEND_ALL_QUADRANTS + 1,
    // The cell's texture coordinate sets: scaled, unscaled (FillTexCoords), the alpha mask's.
    BLEND_TEX_COORD_SETS = 3,
};

// One surface type's mesh of a blend-texture cell: every quad of the cell, with the type's texture as shader map 0.
class BlendLayerBuilder : public QuadMeshBuilder {
public:
    BlendLayerBuilder(unsigned short vertexCount, unsigned int maxTriangles, int type, unsigned char surfaceType)
        : QuadMeshBuilder(vertexCount, maxTriangles, type) {
        m_surfaceType = surfaceType;
    }

    // The mesh, blended, with a texturing property whose base map and shader map 0 are the surface type's texture.
    virtual NiTriBasedGeom* Create(unsigned int gridVertices, const NiPoint3* positions, const NiPoint3* normals,
                                   const NiPoint2* uvs, unsigned int uvSets, NiTexturingPropertyPtr* textures);

    unsigned char m_surfaceType;
};

// A layer of a blend-texture cell: the dominant surface type of some of its quadrants, drawn over the layers before
// it through the alpha mask of those quadrants (the first layer covers the whole cell).
struct BlendTextureLayer {
    unsigned int surfaceType;
    unsigned int quadrants;  // BLEND_QUADRANT_COUNT bits
    unsigned int unused8;    // zeroed, nothing reads it
    BlendLayerBuilder* builder;
};

// A cell drawn with the TTerrain_BlendTex shader: one mesh per surface type that dominates one of its quadrants,
// masked by TerrainAlpha<quadrants>. The game never uses its render mode.
class BlendTextureCell : public FLandscapeCell {
public:
    BlendTextureCell(FLandscape* landscape, unsigned int width, unsigned int height, unsigned int x, unsigned int y);
    virtual ~BlendTextureCell();
    virtual int Build(unsigned char* heights, unsigned char* terrainMap, unsigned char* normals,
                      const unsigned int* blendMap, NiTexturingPropertyPtr* textures);
    virtual void SetShadow(LandscapeShadowMap* shadow) {
        SetLayerShadows(shadow);
    }
    virtual void AddToBatches(const CellLayerGeometry* layer) {
        AddLayerToBatches(layer);
    }
    virtual void RemoveFromBatches() {
        RemoveLayersFromBatches();
    }
    // Makes the layers and their meshes under the node; 0, or CELL_BUILD_NO_SURFACES without a terrain map.
    virtual int CreateGeometry(NiTexturingPropertyPtr* textures, const unsigned char* normalMap,
                               const unsigned int* blendMap);
    virtual void FillVertices(NiPoint3* vertices) {
        FillHeightVertices(vertices);
    }
    // The three sets of BLEND_TEX_COORD_SETS (m_width * m_height each): as the fixed-function cell's two, and 0..1
    // over the cell rotated by angle about its middle (the alpha masks').
    virtual void FillTexCoords(NiPoint2* texCoords, float angle);
    // AddQuad for every quad of the cell (blendMap is not used).
    virtual void AddQuads(const unsigned int* blendMap);
    virtual void FillNormals(NiPoint3* normals, const NiPoint3* vertices, const unsigned char* normalMap) {
        FillNormalsFromMap(normals);
    }
    // The quad of the cell's samples (x, y) .. (x + 1, y + 1) with the four vertex indices, at full weight;
    // alternate diagonals by landscape sample.
    virtual void AddQuad(int x, int y, unsigned short index0, unsigned short index1, unsigned short index2,
                         unsigned short index3);
    // The quad into every layer's mesh (weights is not used).
    virtual void AddTypeQuad(const unsigned short* indices, const float* weights, bool flip);
    // One layer per surface type dominant in a quadrant, in type order; returns how many (0 without a terrain map).
    virtual int CreateLayers(unsigned short vertexCount, unsigned short maxTriangles);

    // The surface type with the most samples in a cell-sized square moved half a cell towards the quadrant (the
    // first of equal counts in sample order).
    unsigned char GetDominantType(unsigned int quadrant);

    NiTArray<BlendLayerBuilder*> m_unused54;  // made and destroyed empty
    unsigned int m_unused6C;                  // nothing writes or reads it
    NiTArray<BlendTextureLayer*> m_layers;
};

// ---- Vertex-channel cells (render mode LRM_VertexChannels)

enum {
    // A vertex-channel cell's surface weights: the first layer is the vertex colour, four weights; every further
    // layer is a texture coordinate set, two weights.
    VCC_COLOR_WEIGHTS = 4,
    VCC_TEXCOORD_WEIGHTS = 2,
};

// What the whole vertex-channel cells of one size share, made by the first of them: their texture coordinates and
// their index list (edge cells are smaller and make their own).
struct CellMeshCacheEntry {
    unsigned int age;  // lookups of other entries since this one was last used; counted, never read
    unsigned int width;  // in samples
    unsigned int height;
    float* texCoords;          // width * height coordinate pairs, or NULL until a cell makes them
    unsigned short* indices;   // the cell's index list, or NULL until a cell makes it
};

// A cell drawn with a terrain shader that takes the surface weights from the vertices' own channels: four in the
// vertex colour, two in each texture coordinate set after the first (the shader map of the weight at that index is
// the surface type's texture). Its geometry is a list, a strip or an FTerrainTriShape by the cell's m_meshType. The
// game never uses its render mode, and the shader's name parts are never set.
class VertexChannelCell : public FLandscapeCell {
public:
    VertexChannelCell(FLandscape* landscape, unsigned int width, unsigned int height, unsigned int x, unsigned int y);
    virtual int Build(unsigned char* heights, unsigned char* terrainMap, unsigned char* normals,
                      const unsigned int* blendMap, NiTexturingPropertyPtr* textures);
    virtual void SetShadow(LandscapeShadowMap* shadow) {}
    // As the shader cell's, with another key for a batch whose textures differ.
    virtual void AddToBatches(const CellLayerGeometry* layer);
    virtual void RemoveFromBatches();
    // Makes the cell's geometry, attaches it under the cell's node and gives it its shader; NULL when the cell has
    // no surface types.
    virtual NiGeometry* CreateGeometry(NiTexturingPropertyPtr* textures);
    virtual void FillVertices(NiPoint3* vertices);
    virtual void FillNormals(NiPoint3* normals) {
        FillNormalsFromMap(normals);
    }
    // The first texture coordinate set: 0..1 over a whole cell, offset by the landscape's texture offset. A whole
    // cell (fullCell) takes them from the mesh cache, or puts them there.
    virtual void FillTexCoords(NiPoint2* texCoords, bool fullCell);
    // The index list for the landscape's m_meshType (FTerrainTriShape's levels for QMB_LevelsOfDetail); cached as
    // FillTexCoords.
    virtual void FillIndices(unsigned short* indices, bool fullCell);
    // Fills the weight layers (layer 0 m_vertexCount colours, the others m_vertexCount coordinate pairs) and which
    // layer and channel each surface type went to. unusedCount is set to 0.
    virtual void BuildLayers(const unsigned int* blendMap, unsigned int* unusedCount, NiTArray<float*>& layers,
                             SurfaceTypeChannels& channels);

    unsigned int m_vertexCount;
    unsigned int m_triangleCount;
    unsigned int m_indexCount;
    unsigned int m_unused60;  // nothing writes or reads it
};

// A triangle list that holds several levels of detail of a square grid one after the other, coarser by half each:
// it draws the level m_level. Nothing changes the level, so it draws the finest (level 0). The image names the
// class.
class FTerrainTriShape : public NiTriShape {
    NiDeclareRTTI;

public:
    // A level's part of the index list.
    struct Level {
        int startIndex;
        int vertexCount;
        int triangleCount;
    };

    // side: the grid's vertices along each side.
    FTerrainTriShape(unsigned short vertexCount, NiPoint3* vertices, NiPoint3* normals, NiColorA* colors,
                     NiPoint2* texCoords, unsigned short textureSets, NiGeometryData::DataFlags nbtMethod,
                     unsigned short triangles, unsigned short* indices, unsigned int side, unsigned char levelCount);
#ifdef PIRATES_BUGFIX
    // The original has no destructor of its own: every shape leaks its level table.
    virtual ~FTerrainTriShape() {
        delete[] m_levels;
    }
#endif
    // Draws the level's triangles only.
    virtual void RenderImmediate(NiRenderer* renderer);

    unsigned char m_unusedCC;  // zeroed by the constructor, nothing reads it
    unsigned char m_levelCount;
    unsigned char m_level;
    Level* m_levels;
};

#endif
