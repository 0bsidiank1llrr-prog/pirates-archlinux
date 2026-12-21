#ifndef TERRAIN_FLANDSCAPE_H
#define TERRAIN_FLANDSCAPE_H

// The landscape class the image names by its source file (".\FLandscape.cpp"): a heightmap with its terrain, normal
// and blend maps, cut into cells that its render mode makes and the stream controller streams in, with an optional
// shadow map. The game's landscape on it is terrain/Terrain.h's Terrain.

#include <NiNode.h>
#include <NiPalette.h>
#include <NiPoint3.h>
#include <NiSourceTexture.h>

#include "core/BackgroundLoader.h"
#include "terrain/LandscapeTypes.h"

class FLandscape;

// What the landscape's functions return: 0, or one of these.
enum eLandscapeError {
    LE_OK = 0,
    LE_CELL_OUT_OF_RANGE = 5,  // UnloadCell: the column or row is outside the landscape
    LE_NO_MAP_INFO = 9,        // the height map's header could not be read
    LE_MAP_NOT_LOADED = 13,    // a map file did not load
    LE_NO_CELL = 14,           // UnloadCell: no cell there
};

// The files a landscape gives the background loader, by index (a Terrain adds its own after them).
enum eLandscapeFile {
    LF_HeightMap = 0,
    LF_NormalMap = 1,
    LF_BlendMap = 2,
    LF_ShadowMap = 4,
    LF_COUNT = 5,  // index 3 is not used
};

enum {
    LANDSCAPE_NAME_LENGTH = 0x40,
    // InterpolateHeight's diagonals: the side of the square each sample square is cut along.
    LANDSCAPE_DIAGONALS_ALTERNATING = 0,  // a checkerboard of both; also 2
    LANDSCAPE_DIAGONALS_ONE_WAY = 1,
};

// A landscape's shadow map (Landscape.ini Shadowmap, with ShadowMaps on): an 8-bit palettized image of m_resolution
// x m_resolution pixels per heightmap sample, cut into one texture per cell as the cells ask for them.
class LandscapeShadowMap {
public:
    LandscapeShadowMap(FLandscape* landscape, int resolution) {
        m_pLandscape = landscape;
        m_resolution = resolution;
        m_pixels = NULL;
        m_spPalette = NULL;
        m_textures = NULL;
    }
    ~LandscapeShadowMap() {
        Unload();
    }

    // Reads the image now (a landscape that loads its maps directly).
    void Load(const char* path);
    // The pixels, made on first use; the background loader copies a streamed image into them.
    unsigned char* GetPixels();
    void SetPalette(NiPalettePtr spPalette);
    // The texture of the landscape's cell at (column, row), made on first use.
    NiSourceTexturePtr GetCellTexture(int column, int row);
    NiSourceTexturePtr CreateCellTexture(int column, int row);
    void ReleaseCellTexture(unsigned int column, unsigned int row);
    // Frees the cells' textures and the pixels.
    void Unload();

    FLandscape* m_pLandscape;
    unsigned char* m_pixels;
    NiSourceTexturePtr** m_textures;  // [column][row] of the landscape's cells; NULL until a cell asks
    NiPalettePtr m_spPalette;
    int m_resolution;  // pixels per heightmap sample, along each side
};

class FLandscape {
public:
    FLandscape();
    virtual ~FLandscape() {}
    virtual void SetScaleZ(float scale);
    // Set the texture scale, keeping the texture where it is (the offset is rescaled); true while the landscape has
    // no cells yet.
    virtual bool SetTextureScaleX(float scale, bool unscaledTexCoords);
    virtual bool SetTextureScaleY(float scale, bool unscaledTexCoords);
    // Kept as offset * texture scale, in 0..1.
    virtual void SetTextureOffsetX(float offset);
    virtual void SetTextureOffsetY(float offset);
    // Hang the landscape's models into the scene once its maps are in, and take them out again.
    virtual void AttachModels() {}
    virtual void DetachModels() {}
    // A cell has streamed in; a cell is about to be dropped.
    virtual void OnCellLoaded(FLandscapeCell* cell) {}
    virtual void OnCellUnloading(FLandscapeCell* cell) {}
    // The background loader has the landscape's files: takes the maps (and the shadow map's pixels), then
    // AttachModels. Does nothing once the maps are in. Returns 0.
    virtual int OnContextLoaded();

    // Sets up the landscape: the sizes and scales, its node, its render mode (unless it has one), the surface type
    // table (the blend map's ".BHI"), and its maps: read now with direct, otherwise their headers now and the files
    // given to the background loader (the terrain map is not then). cellsX / cellsY get the cell counts. Returns 0
    // or an eLandscapeError.
    int InitLandscape(const char* heightMap, const char* terrainMap, const char* normalMap, const char* blendMap,
                      float scaleX, float scaleY, float scaleZ, unsigned int cellWidth, unsigned int cellHeight,
                      unsigned int* cellsX, unsigned int* cellsY, int renderMode, int meshType, bool direct,
                      bool batchCells);
    // Frees everything InitLandscape and the streaming made (LandscapeManager's destructor). Returns 0.
    int Shutdown();
    // The landscape's name: the height map's file name without its directory and extension, unless it has one.
    void SetName(const char* name);
    // Gives every cell the texture table's textures, then updates the node's properties.
    void UpdateCellTextures();
    // Replaces the shadow map with the image at path, loaded now with direct, otherwise by the background loader;
    // then gives it to the cells. Returns 0.
    int SetShadowMap(const char* path, int resolution);
    // Gives the cells the shadow map, or takes it away.
    void EnableShadows(bool enable);
    // The height map's size and the cell counts, from the file's header; 0 or LE_NO_MAP_INFO.
    int ReadMapInfo(const char* heightMap);
    // Reads the four maps now (a message box for each that does not load); 0 or LE_MAP_NOT_LOADED.
    int LoadFileData(const char* heightMap, const char* terrainMap, const char* normalMap, const char* blendMap);

    // What the stream controller calls: makes m_cells (all NULL); drops every cell left (a remark for each) and
    // m_cells; frees the maps, the cells and the shadow textures once the landscape is no longer near.
    int AllocateTerrainCells();
    int DeleteCells();
    int UnloadMaps();
    // Makes the cell at (column, row); with direct, also puts it in m_cells and attaches it.
    FLandscapeCell* LoadCell(unsigned int column, unsigned int row);
    // The cell of width x height samples at (column, row), placed under the landscape's origin and given the shadow
    // map.
    FLandscapeCell* CreateCell(unsigned int column, unsigned int row, unsigned int width, unsigned int height);
    // Drops the cell at (column, row): OnCellUnloading, its node detached, deleted, its shadow texture released;
    // 0, LE_CELL_OUT_OF_RANGE or LE_NO_CELL.
    int UnloadCell(unsigned int column, unsigned int row);
    // Hangs the cell's node under the landscape's and updates it.
    void AttachCell(unsigned int column, unsigned int row);

    // The heightmap sample under a world position; false (and 0, 0) outside the landscape.
    bool WorldToCell(float x, float y, int* column, int* row);
    // The height at a world position (x and y used; relative to the landscape's node), optionally with the surface
    // normal there; 0 until the maps are in.
    float GetHeight(const NiPoint3& position, NiPoint3* normal);
    // The blend map's dword at a world position (x and y used; the nearest sample); false outside the landscape.
    bool GetTerrainCode(const NiPoint3& position, unsigned int* code);
    // The height of the triangle under position (x, y relative to the heightmap's first sample, y negative) on a
    // width x height heightmap, the sample squares cut along their diagonals as `diagonals` says; normal (when not
    // NULL) gets the triangle's upward normal. 0 outside the heightmap.
    static float InterpolateHeight(const NiPoint3& position, unsigned int width, unsigned int height,
                                   const unsigned char* heights, float scaleX, float scaleY, float scaleZ,
                                   int diagonals, NiPoint3* normal);

    // The blend map as the file has it: one dword per sample.
    const unsigned int* GetBlendMap() const {
        return reinterpret_cast<const unsigned int*>(m_blendMap);
    }
    void UpdateCellCounts() {
        m_cellsX = (m_cellWidth + m_width - 3) / (m_cellWidth - 1);
        m_cellsY = (m_cellHeight + m_height - 3) / (m_cellHeight - 1);
    }

    NiNodePtr m_spNode;
    FLandscapeCell*** m_cells;  // [column][row], m_cellsX x m_cellsY; NULL until the first cell streams in
    int m_renderModeId;         // eLandscapeRenderMode
    // The eQuadMeshType of the blend-texture and triangle cells' meshes (QMB_Strips from LandscapeManager); the cells
    // copy it. The shader cells build lists either way, the fixed-function ones take m_renderModeId.
    int m_meshType;
    char m_name[LANDSCAPE_NAME_LENGTH];  // the stream controller's messages print it
    unsigned char* m_heights;     // m_width * m_height samples, 0..255
    unsigned char* m_terrainMap;  // only when the maps are read directly (the background loader is not given it)
    unsigned char* m_normals;     // three bytes per sample
    unsigned char* m_blendMap;    // one dword per sample (GetBlendMap)
    LandscapeSurfaceTypeMap* m_pSurfaceTypes;
    LandscapeShadowMap* m_pShadow;
    unsigned int m_width;
    unsigned int m_height;
    unsigned int m_cellsX;
    unsigned int m_cellsY;
    unsigned int m_cellWidth;  // in samples; neighbouring cells share their edge samples
    unsigned int m_cellHeight;
    float m_scaleX;  // world units between two samples
    float m_scaleY;
    float m_scaleZ;
    float m_textureScaleX;
    float m_textureScaleY;
    float m_textureOffsetX;
    float m_textureOffsetY;
    bool m_bLoaded;   // the maps are in
    bool m_bDirect;   // the maps are read when it is set up and its cells attached as they are made
    bool m_bBatchCells;
    bool m_bShadowsEnabled;
    bool m_bUnscaledTexCoords;
    bool m_bCloneCellTextures;
    // The vertex-channel cells' lists cut each sample square along the diagonal that misses its lowest corner, not
    // always from (x, y) to (x + 1, y + 1). Nothing sets it.
    bool m_bDiagonalsByHeight;
    LandscapeRenderMode* m_pRenderMode;
};

// The loader factory made with the landscapes' texture table (render/Renderer's CreateRenderer) and deleted with it.
extern FFileLoaderFactory* g_pLandscapeLoaderFactory;

// Empties the texture table and makes the loader factory (CreateRenderer). Returns the factory.
FFileLoaderFactory* InitLandscapes();
// DestroyRenderer's: DestroyLandscapeCellGlobals, FreeLandscapeObjects, deletes the factory, empties the texture table.
// Returns 0.
int ShutdownLandscapes();

bool OutputLandscapeRemarksF(int level, const char* format, ...);

#endif
