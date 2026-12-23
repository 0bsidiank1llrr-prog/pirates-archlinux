// The land battle's ground decals (g_pLandGround): six layers of textured squares laid over the battlefield's cells
// (tree shadows, rock ground, the move and attack squares, the grid, the target marker), each layer one strip mesh
// whose cells are shown or hidden through their vertices' alpha.
#ifndef LAND_LANDBATTLEGRID_H
#define LAND_LANDBATTLEGRID_H

#include <NiMain.h>

#include "game/GameTypes.h"
#include "land/LandBattle.h"

class QuadMeshBuilder;

enum eLandGroundLayer {
    LGL_TreeShadows = 0,  // "lb_treeshadows.dds", under the forest cells
    LGL_Rocks = 1,        // "lb_rockground.dds", under the blocked cells
    LGL_Move = 2,         // "lb_movesquare.dds"
    LGL_Attack = 3,       // "lb_attksquare.dds"
    LGL_Grid = 4,         // "lb_grid.dds"
    LGL_Target = 5,       // "lb_target.dds"
    LGL_COUNT = 6,
};

// A cell's run of the layer mesh's strip indices: [first, end).
struct LandGroundRange {
    unsigned short first;
    unsigned short end;
};

// A pair of texture coordinates in tiles: how many tiles the layer's texture holds across and down, or which tile a
// cell shows.
struct LandGroundTile {
    unsigned short u;
    unsigned short v;
};

struct LandGroundOffset {
    short dx;
    short dy;
};

class LandGroundDecals {
public:
    LandGroundDecals();
    ~LandGroundDecals();

    // Makes the six layer meshes (cells whose layer is locked get none) and attaches them to the scene.
    void Build();
    // Shows the layers that are not hidden (m_layerHidden); hides all of them without show.
    void ShowLayers(bool show);
    __forceinline void HideLayers() {
        for (int i = 0; i < LGL_COUNT; i++) {
            if (m_layers[i] != NULL) {
                m_layers[i]->SetAppCulled(true);
            }
        }
    }
    // Shows a cell of the layer at the alpha, or hides it; nothing for a cell whose layer is locked. Also sets the
    // whole layer's material alpha.
    void SetCell(unsigned short layer, unsigned short gridX, unsigned short gridY, bool on, float alpha);
    // Loads the layer's texture (and puts it on the layer's mesh when there is one).
    void SetLayerTexture(unsigned short layer, const char* path);
    // The vertex positions (relative to the cell's corner, on the ground) and the ground's normals of a cell of the
    // layer, m_resolution squared of each, made with new[].
    void MakeCellPositions(unsigned short layer, unsigned short gridX, unsigned short gridY, NiPoint3** positions,
                           NiPoint3** normals);
    // The texture coordinates of a cell of the layer: its tile of the texture, less the border the layer's size
    // leaves; made with new[].
    void MakeCellUVs(unsigned short layer, unsigned short gridX, unsigned short gridY, NiPoint2** uvs);

    void SetCellOffset(unsigned short layer, unsigned short gridX, unsigned short gridY, short dx, short dy) {
        LandGroundOffset& offset = m_cellOffset[layer][gridX % LAND_GRID_SIZE][gridY % LAND_GRID_SIZE];
        offset.dx = dx;
        offset.dy = dy;
    }
    void SetCellTile(unsigned short layer, unsigned short gridX, unsigned short gridY, unsigned short u,
                     unsigned short v) {
        LandGroundTile& tile = m_cellTile[layer][gridX % LAND_GRID_SIZE][gridY % LAND_GRID_SIZE];
        tile.u = u;
        tile.v = v;
    }
    unsigned short& CellLocks(unsigned short gridX, unsigned short gridY) {
        return m_cellLocks[gridX % LAND_GRID_SIZE][gridY % LAND_GRID_SIZE];
    }

    QuadMeshBuilder* m_pBuilder;  // while Build runs
    bool m_bBuilt;
    bool m_layerHidden[LGL_COUNT];  // kept hidden by ShowLayers
    LandGroundRange m_cellRange[LGL_COUNT][LAND_GRID_SIZE][LAND_GRID_SIZE];
    LandGroundTile m_textureTiles[LGL_COUNT];  // tiles across and down the layer's texture
    LandGroundTile m_cellTile[LGL_COUNT][LAND_GRID_SIZE][LAND_GRID_SIZE];
    unsigned short m_cellLocks[LAND_GRID_SIZE][LAND_GRID_SIZE];   // a bit per layer: the cell has none of it
    unsigned short m_cellLayers[LAND_GRID_SIZE][LAND_GRID_SIZE];  // a bit per layer shown
    unsigned short m_layerSize[LGL_COUNT];        // a cell's square, percent of the cell
    unsigned short m_textureSpan[LGL_COUNT];      // percent of its tile the square shows
    unsigned short m_resolution[LGL_COUNT];       // vertices along a cell's side
    LandGroundOffset m_cellOffset[LGL_COUNT][LAND_GRID_SIZE][LAND_GRID_SIZE];  // world units off the cell's place
    NiTriStrips* m_layers[LGL_COUNT];
    float m_originX;  // world, the corner of cell 0
    float m_originY;
    NiTexturePtr m_textures[LGL_COUNT];
};
typedef char _check_size_LandGroundDecals[sizeof(void*) != 4 || sizeof(LandGroundDecals) == 0x4c80 ? 1 : -1];

extern LandGroundDecals* g_pLandGround;

// Loads the layers' textures, locks the cells that get no tree shadow, rocks or squares, builds the meshes and
// hides every square, the grid and the target layer.
void SetUpLandGround();

#endif
