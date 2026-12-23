#ifndef TERRAIN_TERRAIN_H
#define TERRAIN_TERRAIN_H

#include <string.h>

#include <NiCamera.h>
#include <NiExtraData.h>
#include <NiGeometry.h>
#include <NiNode.h>
#include <NiTArray.h>
#include <NiTMap.h>
#include <NiTexture.h>

#include "terrain/LandscapeTypes.h"

class CanopyPool;

// The files a terrain gives the background loader, by index (FLandscape's own maps come first).
enum eTerrainFile {
    TF_CanopyMap = 5,  // three of them: 5, 6, 7
    TF_SurfModel = 8,
    TF_TreeModel = 9,
    TF_CausticModel = 10,
};

enum {
    TERRAIN_CANOPY_MAPS = 3,
    TERRAIN_CANOPY_CELL = 8,  // canopy map samples per side of a canopy cell
};

// m_canopyCellUses: a canopy cell with no canopy (no sample dense enough); never made again.
#define CANOPY_CELL_EMPTY ((signed char)0x80)

// One canopy map sample of a canopy cell, as the canopy shader takes it (one f4Canopy constant: x, y, z, w).
struct CanopySample {
    float height;   // canopy map 0, -128..127, in canopy units scaled to the terrain's height scale
    float density;  // canopy map 1 (the density map), 0..1; the shader culls the canopy where it is below 0.5
    float shadow;   // canopy map 2, 0..1: the light the canopy gets (the shader adds the ambient)
    float unused;   // 0; the shader does not read it
};

// A canopy cell's samples, attached to its geometry as "CXD" and sent to the shader before it is drawn.
class CanopyCellData : public NiExtraData {
public:
    CanopyCellData() : NiExtraData("CXD") {
        memset(m_samples, 0, sizeof(m_samples));
    }

    // [x][TERRAIN_CANOPY_CELL - 1 - y] for the cell's sample (x, y)
    CanopySample m_samples[TERRAIN_CANOPY_CELL][TERRAIN_CANOPY_CELL];
};

// ---- The game's terrain: a landscape with surf, trees, caustics and a canopy

class Terrain : public FLandscape {
public:
    Terrain();
    virtual ~Terrain();
    virtual void SetScaleZ(float scale);
    virtual void SetTextureOffsetX(float offset);
    virtual void SetTextureOffsetY(float offset);
    virtual void AttachModels();
    virtual void DetachModels();
    // Make the canopy cells over the cell, or count one more use of them; and drop a use.
    virtual void OnCellLoaded(FLandscapeCell* cell);
    virtual void OnCellUnloading(FLandscapeCell* cell);
    virtual int OnContextLoaded();

    void SetSurfModel(const char* path);
    void LoadSurfLines(const char* path);
    void SetTreeModel(const char* path);
    void SetCausticModel(const char* path);
    void LoadCanopyMap(const char* path);
    // The canopy map's value at a landscape position, 0..1.
    float GetCanopyDensity(float x, float y);
    // Whether the terrain type at a world position is one of the characters of types; with matchUntyped, a
    // position without a type matches too.
    bool IsSurfaceType(float x, float y, const char* types, bool matchUntyped);
    // Draws the canopy cells in view of the camera (they are app-culled otherwise).
    void DrawCanopy(NiCamera* camera);
    void SetCanopyHidden(bool hidden);
    // Animates the surf, the animated model and the caustics.
    void UpdateModels(float time);
    // Sends the texture offset and scale and the height scale to the terrain shader (and keeps them on the node
    // as "LM_SHADER" / "LM_SHADER2" for drawing).
    void UpdateShaderConstants();
    // The canopy cells over the landscape cell at (column, row) of m_cells: made the first time, then counted.
    void AddCanopyCells(unsigned int column, unsigned int row);
    void ReleaseCanopyCells(unsigned int column, unsigned int row);
    // False when the canopy cell has no canopy (it is marked CANOPY_CELL_EMPTY).
    bool CreateCanopyCell(unsigned int column, unsigned int row);
    // Reads the canopy heights again (after the canopy maps changed) and moves the cells.
    void UpdateCanopyHeights();
    // Keep the texture table's textures as this terrain's, and put them back into the table.
    void SaveTextures();
    void RestoreTextures();
    // Draws the trees (with drawTrees, from world detail 2 and once a cell is loaded), the caustics (detail 4)
    // and the surf (detail 1).
    void DrawModels(bool drawTrees, NiCamera* camera);
    // Level the heightmap around the manager's flat spots; around its features, keeping what they cover so that
    // RestoreFeatures puts it back.
    void FlattenSpots();
    void FlattenFeatures();
    void RestoreFeatures();

    NiAVObjectPtr GetSurfModel() const {
        return m_spSurfModel;
    }
    NiTArray<float>* GetSurfLines() {
        return &m_surfLines;
    }

    NiNodePtr m_spCanopyNode;            // the canopy cells' parent, under m_spNode
    NiGeometryPtr** m_canopyCells;       // [column][row], one per TERRAIN_CANOPY_CELL square of the canopy map
    // The same shape: how many loaded landscape cells use each canopy cell, or CANOPY_CELL_EMPTY.
    signed char** m_canopyCellUses;
    unsigned int m_canopyWidth;          // in canopy map samples
    unsigned int m_canopyHeight;
    bool m_bCanopyDirty;                 // the canopy node is updated before it is next drawn
    bool m_bCanopyHidden;
    unsigned int m_loadedCells;
    void* m_canopyMaps[TERRAIN_CANOPY_MAPS];  // the loader's buffers of files TF_CanopyMap..; [1] is the density map
    unsigned char m_fadeStart;
    unsigned char m_fadeEnd;
    char* m_surfModel;
    char* m_treeModel;
    char* m_animatedModel;  // nothing sets it; the destructor frees it
    char* m_causticModel;
    NiAVObjectPtr m_spTreeModel;
    NiAVObjectPtr m_spSurfModel;
    // A model played as a 6-frame loop (UpdateModels) and detached with the others; nothing loads it, so it stays
    // NULL.
    NiAVObjectPtr m_spAnimatedModel;
    NiGeometryPtr m_spCausticGeometry;
    // Landscape.ini Surflines: four floats per line (start x, y, end x, y), relative to the surf model.
    NiTArray<float> m_surfLines;
    unsigned int m_causticFrame;  // two frames per caustic texture
    NiTMap<unsigned char, NiTexturePtr> m_textures;
};

// ---- The water caustics: Landscape.ini [Global] CausticImages (a format with one %d) and NumCausticImages

extern NiTexturePtr* g_causticTextures;
extern unsigned int g_causticTextureCount;

// Loads the caustic textures (format with one %d for 0..count-1); false, after a message box, at the first one
// that does not load.
bool LoadCausticImages(const char* format, unsigned int count);
void DeleteCausticImages();
// Sends a canopy cell's samples to the canopy shader (f4Canopy<i><j>).
void SetCanopyShaderConstants(CanopyCellData* data);

// ---- The canopy (Landscape.ini [Canopy]): instances of one model laid over each terrain's canopy map

extern float g_canopyDimX;             // CanopyDimX
extern float g_canopyDimY;             // CanopyDimY
extern float g_canopyScale;            // CanopyScale
extern bool g_bCanopyShaders;          // false when the card lacks 1.1 vertex or pixel shaders
extern CanopyPool* g_pCanopy;

void InitCanopy(CanopyPool* canopy, float dimX, float dimY, float scale);

#endif
