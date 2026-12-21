#ifndef TERRAIN_LANDSCAPETYPES_H
#define TERRAIN_LANDSCAPETYPES_H

// The terrain lane's shared types: a landscape (FLandscape, the image's own name; the game's Terrain on it is in
// terrain/Terrain.h), how landscapes are drawn, the thread that streams their maps and cells in, and the texture
// table they share.

#include <NiCamera.h>
#include <NiColor.h>
#include <NiGeometry.h>
#include <NiNode.h>
#include <NiPoint3.h>
#include <NiRefObject.h>
#include <NiSmartPointer.h>
#include <NiTArray.h>
#include <NiTMap.h>
#include <NiTPointerMap.h>
#include <NiTexture.h>
#include <NiTexturingProperty.h>

#include "core/BackgroundLoader.h"
#include "core/Thread.h"

// ---- Shared by the landscapes and their streaming

// Held while the stream controller's landscapes and paging radii are read or changed.
extern Mutex g_landscapeMutex;

// ---- How a landscape is drawn

enum eLandscapeRenderMode {
    LRM_FixedFunction = 0,
    LRM_VertexChannels = 1,  // the surface weights in the vertex colour and texture coordinates; the game never asks for it
    LRM_Shader = 2,  // vertex and pixel shaders, when the card has both and the terrain shader is not switched off
    LRM_BlendTexture = 3,  // the game never asks for it
};

class FLandscape;
class FLandscapeCell;
class LandscapeShadowMap;

// How a landscape's cells are made: a stateless object whose one virtual function makes a cell of the kind the
// mode draws. The usual ones are shared instances; with fading enabled (Landscape.ini, Global FadingEnabled) the
// landscape manager makes its own and deletes them. They have no destructor of their own.
class LandscapeRenderMode {
public:
    // The cell of width x height samples from sample (x, y) of the landscape.
    virtual FLandscapeCell* CreateCell(FLandscape* landscape, unsigned int width, unsigned int height,
                                       unsigned int x, unsigned int y) = 0;
};

// Cells drawn with the fixed-function pipeline (FixedFunctionCell), and with the terrain shaders (ShaderCell).
class FixedFunctionRenderMode : public LandscapeRenderMode {
public:
    virtual FLandscapeCell* CreateCell(FLandscape* landscape, unsigned int width, unsigned int height,
                                       unsigned int x, unsigned int y);
};

class ShaderRenderMode : public LandscapeRenderMode {
public:
    virtual FLandscapeCell* CreateCell(FLandscape* landscape, unsigned int width, unsigned int height,
                                       unsigned int x, unsigned int y);
};

// The same, with the surface faded out towards the water by height (the terrain's m_fadeStart / m_fadeEnd); the
// landscape must be a Terrain.
class FadingFixedFunctionRenderMode : public LandscapeRenderMode {
public:
    virtual FLandscapeCell* CreateCell(FLandscape* landscape, unsigned int width, unsigned int height,
                                       unsigned int x, unsigned int y);
};

class FadingShaderRenderMode : public LandscapeRenderMode {
public:
    virtual FLandscapeCell* CreateCell(FLandscape* landscape, unsigned int width, unsigned int height,
                                       unsigned int x, unsigned int y);
};

// Cells drawn with the blend textures (BlendTextureCell), and with the weights in the vertex channels
// (VertexChannelCell; terrain/FLandscapeCells.h).
class BlendTextureRenderMode : public LandscapeRenderMode {
public:
    virtual FLandscapeCell* CreateCell(FLandscape* landscape, unsigned int width, unsigned int height,
                                       unsigned int x, unsigned int y);
};

class VertexChannelRenderMode : public LandscapeRenderMode {
public:
    virtual FLandscapeCell* CreateCell(FLandscape* landscape, unsigned int width, unsigned int height,
                                       unsigned int x, unsigned int y);
};

// The shared instances, made on first use; render/Renderer's FreeLandscapeObjects frees them.
extern LandscapeRenderMode* g_pFixedFunctionRenderMode;
extern LandscapeRenderMode* g_pVertexChannelRenderMode;
extern LandscapeRenderMode* g_pShaderRenderMode;
extern LandscapeRenderMode* g_pBlendTextureRenderMode;
LandscapeRenderMode* GetFixedFunctionRenderMode();
LandscapeRenderMode* GetVertexChannelRenderMode();
LandscapeRenderMode* GetShaderRenderMode();
LandscapeRenderMode* GetBlendTextureRenderMode();

// ---- The texture table: Landscape.ini's [Texture%d] TextureMap files, by TextureID

enum {
    LANDSCAPE_TEXTURE_COUNT = 256,
    LANDSCAPE_TEXTURE_SAND = 48,      // its Color is the sand colour
    LANDSCAPE_TEXTURE_WET_SAND = 49,  // its Color is the wet sand colour
};

// Each slot is a texturing property whose base map is the texture.
extern NiTexturingPropertyPtr g_landscapeTextures[LANDSCAPE_TEXTURE_COUNT];
extern NiColor g_sandColor;
extern NiColor g_sandWetColor;

// Loads the texture file as the base map of the table's slot, replacing what it held (an empty slot gets its
// property, named after the file, and a trilinear base map first). ".dds" files keep their compression and mipmaps.
// Returns 0.
int LoadLandscapeTexture(const char* path, int id);
// Makes the texture the base map of the table's slot (making the slot's property and map when it has none).
// Returns 0.
int SetLandscapeTexture(unsigned char id, NiTexture* texture);

// The texture in the table's slot, if it has one.
inline NiTexturePtr GetLandscapeTexture(unsigned int id)
{
    NiTexturingProperty* property = g_landscapeTextures[id];
    if (property == NULL) {
        return NULL;
    }
    return property->GetBaseTexture();
}
// Sends the sand colours to the shaders.
void UpdateSandColorConstants();

// ---- A landscape: a heightmap with its terrain, normal and blend maps, cut into cells that stream in

enum {
    // The most surface types a landscape sample has (a terrain code's types, a blend map dword's weights).
    LANDSCAPE_SAMPLE_TYPES = 5,
};

// A cell's layer geometry of one surface type, for the batches (FixedFunctionCell::AddToBatches).
struct CellLayerGeometry {
    unsigned char type;
    NiGeometry* geometry;
};

// A cell of a landscape: m_width x m_height heightmap samples from (m_x, m_y), under a node of its own. The render
// mode's cell class (terrain/FLandscapeCells.h) makes its geometry; the base's functions are in
// terrain/FLandscapeCells.cpp too.
class FLandscapeCell {
public:
    // Copies the landscape's sizes and scales; makes the node (an NiSortAdjustNode, sorting off).
    FLandscapeCell(FLandscape* landscape, unsigned int width, unsigned int height, unsigned int x,
                   unsigned int y);
    virtual ~FLandscapeCell();
    // Makes the cell from the landscape's maps (FLandscape::CreateCell); 0 when it did (only then does the cell get
    // the shadow map). terrainMap is one surface type per landscape sample; without it the cell reads the types
    // from blendMap. The base only keeps the maps.
    virtual int Build(unsigned char* heights, unsigned char* terrainMap, unsigned char* normals,
                      const unsigned int* blendMap, NiTexturingPropertyPtr* textures);
    // The landscape's shadow map, or NULL to take it away (FLandscape::EnableShadows).
    virtual void SetShadow(LandscapeShadowMap* shadow) = 0;
    // The surface types of the cell's sample (x, y) (from the landscape's terrain codes) and their weights (from
    // blendMap, one dword per landscape sample); with normalize the weights add up to 1. Returns how many, up to
    // five; types and weights take five.
    virtual unsigned int GetSampleBlend(int x, int y, char* types, float* weights, const unsigned int* blendMap,
                                        bool normalize);
    // The surface types alone (types takes five); returns how many.
    virtual unsigned int GetSampleTypes(int x, int y, char* types, const unsigned int* blendMap);
    // The shader maps of the geometry under the cell's node, added up.
    virtual unsigned int GetShaderMapCount();
    // The texture table's texture for a surface type (FLandscape::UpdateCellTextures, for each filled slot).
    virtual void SetTexture(int type, NiTexture* texture) {}
    // Put the cell's geometry into g_pCellGeometryByType's batches (and hide it), and take it out again; only for a
    // landscape with m_bBatchCells.
    virtual void AddToBatches(const CellLayerGeometry* layer) = 0;
    virtual void RemoveFromBatches() = 0;

    // The surface type of the sample (x, y) of the cell, the nearest one inside the landscape for one outside: the
    // terrain map's, or the first of GetSampleTypes'.
    unsigned char GetSampleType(int x, int y);

    // The bodies the fixed-function and the blend-texture cells share (each is one function their two vtables
    // hold): SetShadow, AddToBatches, RemoveFromBatches and FillNormals.
    // The shadow map's texture for the cell as each geometry's dark map, or no dark map without one.
    void SetLayerShadows(LandscapeShadowMap* shadow);
    void AddLayerToBatches(const CellLayerGeometry* layer);
    void RemoveLayersFromBatches();
    // The vertices' normals from the cell's m_normals (bytes 0..255 for -1..1, y first), column by column of m_height.
    void FillNormalsFromMap(NiPoint3* normals);
    // A second set of texture coordinates, unscaled: the landscape's m_bUnscaledTexCoords with a texture scale that
    // is not 1 (terrain/FLandscapeCells.h).
    bool HasUnscaledTexCoords() const;

    NiNode* GetNode() const {
        return NiDynamicCast(NiNode, m_spNode);
    }
    // The landscape's height at a sample, the nearest one inside the landscape for one outside.
    unsigned char GetHeightClamped(int column, int row) const {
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
        return m_heights[m_landscapeWidth * row + column];
    }
    // Vertex (x, y) of the cell at its sample's height, x along the landscape's X and y down its -Y, row by row of
    // m_height (both cell classes' FillVertices).
    void FillHeightVertices(NiPoint3* vertices) const {
        unsigned int i = 0;
        for (unsigned int x = 0; x < m_width; x++) {
            for (unsigned int y = 0; y < m_height; y++) {
                unsigned char height = GetHeightClamped(m_x + x, m_y + y);
                vertices[i].x = x * m_scaleX;
                vertices[i].y = -(y * m_scaleY);
                vertices[i].z = height * m_scaleZ;
                i++;
            }
        }
    }

    FLandscape* m_pLandscape;
    NiNodePtr m_spNode;
    int m_renderModeId;  // the landscape's; also the fixed-function layers' eQuadMeshType
    int m_meshType;      // the landscape's
    unsigned int m_width;  // in heightmap samples
    unsigned int m_height;
    unsigned int m_cellWidth;  // the landscape's
    unsigned int m_cellHeight;
    unsigned int m_x;  // its first heightmap sample
    unsigned int m_y;
    int m_landscapeWidth;  // in samples
    int m_landscapeHeight;
    float m_scaleX;
    float m_scaleY;
    float m_scaleZ;
    const unsigned char* m_heights;     // the landscape's heightmap, m_landscapeWidth per row (0 until set)
    const unsigned char* m_terrainMap;  // one surface type per landscape sample, or NULL
    const unsigned int* m_blendMap;     // one dword per landscape sample; kept only without m_terrainMap
    const unsigned char* m_normals;     // three bytes per landscape sample
    unsigned int m_originProduct;       // m_x * m_y (sic); nothing reads it
};

// What a terrain code stands for: up to LANDSCAPE_SAMPLE_TYPES surface type characters (Terrain::IsSurfaceType).
struct LandscapeSurfaceTypes {
    char types[LANDSCAPE_SAMPLE_TYPES];
};

// The table of a landscape's surface types by terrain code (the low 12 bits of a blend map dword), read from the
// blend map's ".BHI" file (terrain/FLandscapeCells.cpp).
class LandscapeSurfaceTypeMap : public NiTPointerMap<unsigned int, LandscapeSurfaceTypes*> {
public:
    LandscapeSurfaceTypeMap();
    explicit LandscapeSurfaceTypeMap(const char* path);
    ~LandscapeSurfaceTypeMap() {
        DeleteTypes();
    }

    // The file: a dword (not used), then entries of a dword terrain code and five type bytes to the end. 0, 9 when
    // it does not open, 13 when it is empty.
    int Load(const char* path);
    void DeleteTypes();
};

// FLandscape, the landscape itself, is in terrain/FLandscape.h (included at the end of this header).

// ---- The thread that streams landscapes' maps and cells in around a position

// The distances of Landscape.ini [TerrainPaging], in the order the controller keeps them.
enum eTerrainPaging {
    TP_Recalc = 0,
    TP_UnstreamMap = 1,
    TP_StreamMap = 2,
    TP_UnstreamCell = 3,
    TP_CreateCell = 4,
    TP_StreamCell = 5,
    TP_COUNT = 6,
};

// What is read for each of them: only RADIUS.
enum eTerrainPagingParam {
    TPP_Radius = 0,
    TPP_COUNT = 1,
};

// A streamed cell on its way between the controller's thread and the foreground (terrain/LandscapeStreaming.h),
// and what the thread knows of a landscape's cells.
struct StreamedCell;
struct CellLoadContext;

// The control modes: only 0 (stream around a position) exists; the range tests report any other.
enum {
    LSC_MODE_POSITION = 0,
};

// The thread that streams landscapes in around a position. The thread (Run) decides what is near: it queues the
// maps of landscapes coming near with the background loader (its base, which loads them on this thread too), loads
// the cells near enough and hands them over; the foreground's Update takes the maps and cells into the landscapes
// and drops what the thread queued for unloading. The image names the class in its messages.
class FLandscapeStreamController : public FFileBackgroundLoader {
public:
    FLandscapeStreamController();
    virtual ~FLandscapeStreamController();

    virtual void Run();

    // The one controller, made on first use; every call asks for a full streaming pass.
    static FLandscapeStreamController* GetStreamController();

    // The foreground's part around the position (NULL: the last one): drops what the thread queued for unloading
    // (unless the thread holds those queues), takes in the landscapes whose maps have loaded until the thread is
    // not streaming required cells, then attaches the loaded cells. True unless a full pass is still pending.
    bool Update(const NiPoint3* position);
    // Under m_mutex.
    int GetControlMode();
    void SetControlMode(int mode);
    // Under g_landscapeMutex.
    void AddLandscape(FLandscape* landscape);

    // Drops the landscape's cells and asks for a full pass, which streams them in again; then Update.
    bool RefreshLandscape(FLandscape* landscape);
    // RefreshLandscape for every landscape.
    void RefreshAllLandscapes();
    // Drops every loaded cell of every landscape.
    void UnloadAllCells();

    // ---- The thread's
    // One pass, when the position has moved far enough or a full pass was asked for: queues loaded cells that are
    // too far for unloading, landscapes that are too far for unloading their maps, and asks for the maps and cells
    // of those near enough.
    void Recalculate();
    // Asks for the landscape's cells near enough to the position, row by row, stopping after the first row that
    // has none past one that had some.
    void RequestCells(FLandscape* landscape, int mode);
    // Whether the position is within the paging distance of where the last pass was made (squared distance against
    // the distance as Landscape.ini gives it).
    bool IsNearLastPosition(int mode, int paging);
    // Whether the landscape, the loaded cell, the cell at (column, row) of the landscape, as a circle around its
    // middle, reaches the position or comes within the paging distance of it.
    bool IsLandscapeInRange(FLandscape* landscape, int paging, int mode);
    bool IsCellInRange(FLandscapeCell* cell, int paging, int mode);
    bool IsCellAreaInRange(FLandscape* landscape, int paging, unsigned int column, unsigned int row, int mode);
    // The landscape's cell context (made when create is set: with its background loader context; otherwise a
    // missing one is reported); with lock, its background context's mutex is taken.
    CellLoadContext* GetCellContext(FLandscape* landscape, bool create, bool lock);
    // Asks for the cell unless it has been asked for already (starting the landscape's maps if need be).
    void QueueCell(FLandscape* landscape, unsigned short column, unsigned short row);
    // Loads the files of the next queued background context and hands its landscape over; false when none.
    bool LoadNextContext();
    // Loads the cells asked for of the next queued cell context (waiting for its maps) and hands them over; false
    // when none.
    bool LoadNextCells();
    // An unused entry of the pool (made when there is none), marked in use.
    StreamedCell* NewStreamedCell();

    int m_controlMode;
    NiTArray<FLandscape*> m_landscapes;  // under g_landscapeMutex
    NiPoint3 m_position;      // under m_mutex
    NiPoint3 m_lastPosition;  // m_position at the last pass
    // Landscape.ini [TerrainPaging] <name>_RADIUS, by eTerrainPaging; under g_landscapeMutex.
    float m_pagingParams[TP_COUNT][TPP_COUNT];
    Mutex m_mutex;  // the control mode and the position (FFileBackgroundLoader::m_mutex is the base's queue's)
    // Held by the thread while a full pass streams the cells the position requires; Update keeps taking in maps
    // until it can take it.
    Mutex m_requireMutex;
    bool m_bRequiring;  // the thread holds m_requireMutex
    bool m_bFullPassPending;  // set by GetStreamController and RefreshLandscape, cleared after the pass
    Mutex m_attachMutex;       // m_cellsToAttach
    Mutex m_unloadCellsMutex;  // m_cellsToUnload
    Mutex m_mapsLoadedMutex;   // m_mapsLoaded
    Mutex m_unloadMapsMutex;   // m_mapsToUnload
    Mutex m_loadedCellsMutex;  // m_loadedCells
    NiTPointerList<StreamedCell*> m_cellsToAttach;  // loaded by the thread, for Update
    NiTPointerList<StreamedCell*> m_cellsToUnload;  // too far, for Update
    NiTPointerList<FLandscape*> m_mapsLoaded;       // maps loaded by the thread, for Update
    NiTPointerList<FLandscape*> m_mapsToUnload;     // too far, for Update
    NiTPointerList<StreamedCell*> m_loadedCells;    // attached by Update
    NiTArray<StreamedCell*> m_cellPool;             // owned
    NiTPointerList<CellLoadContext*> m_cellQueue;   // with cells asked for; under FFileBackgroundLoader::m_mutex
    NiTPointerMap<FLandscape*, CellLoadContext*> m_cellContexts;  // owned
};

// Under g_landscapeMutex: drops every landscape from the controller, tells its thread to stop and runs a last
// streaming pass (which unloads what the landscapes had streamed in).
void StopLandscapeStreaming();

// The landscape's members are used by most includers of this header.
#include "terrain/FLandscape.h"

#endif
