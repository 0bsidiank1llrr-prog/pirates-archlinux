#ifndef TERRAIN_LANDSCAPECONFIG_H
#define TERRAIN_LANDSCAPECONFIG_H

#include <NiTMap.h>
#include <NiTPointerList.h>

#include "core/String.h"
#include "terrain/LandscapeTypes.h"
#include "terrain/Terrain.h"

struct IniFile;

// One terrain's settings, from a [Terrain%d] group of assets\data\Landscape.ini. Sizes and positions are scaled
// to the world when the terrains are made; the ini* members keep the values as read.
struct TerrainConfig {
    char heightMap[128];
    char terrainMap[128];
    char normalMap[128];
    char blendMap[128];
    char shadowMap[128];  // empty: no shadow map
    int cellWidth;
    int cellHeight;
    float scaleX;  // XYScale
    float scaleY;  // XYScale
    float scaleZ;  // ZScale
    float iniScaleX;
    float iniScaleY;
    float iniScaleZ;
    float iniZPos;
    float xPos;  // the landscape's top left corner
    float yPos;
    float zPos;
    int fadeStart;
    int fadeEnd;
    float textureOffX;
    float textureOffY;
    float textureScale;
    float lbTextureScale;
    float lpTextureScale;
};

// A place the terrains are levelled at for good (Terrain::FlattenSpots): the heightmap within radius of it is set
// to its height, and between radius and twice that blends back into the terrain. Positions are landscape
// positions; a height below 0 stands for the ground height there.
struct LandscapeFlatSpot {
    float x;
    float y;
    float height;
    float radius;
};

// A place the terrains are levelled at while the land textures are in use (Terrain::FlattenFeatures), as a flat
// spot, with what the levelling covered so that Terrain::RestoreFeatures can put it back.
struct LandscapeFeature {
    float x;
    float y;
    float height;
    float radius;
    // The heightmap rectangle it covered, in samples, and its heights and normals (three bytes each) before.
    unsigned short column;
    unsigned short columns;
    unsigned short row;
    unsigned short rows;
    bool bApplied;
    unsigned char* savedHeights;
    unsigned char* savedNormals;
};

class CanopyPool;

// The world's terrains: every [Terrain%d] of Landscape.ini, made into a Terrain under one root node, with the
// textures, colours and settings they share. Positions passed in are world positions; divided by
// m_worldDivisorX / Y they are landscape positions.
class LandscapeManager {
public:
    // unused10Default: m_unused10Default (the game passes 32000).
    LandscapeManager(float unused10Default, float scalePercent, float unitsX, float unitsY, float unitsZ,
                     float worldDivisorX, float worldDivisorY);
    ~LandscapeManager();

    void LoadLandscape();
    // A bit per sample of a grid of samples x samples over the map cell at (x, y), set where the terrain there is
    // at least half height (land); the first terrain under the cell's centre also raises g_heightMap there to it.
    unsigned char ProbeLand(int x, int y, int samples);
    // The highest ground under a position over sea level, at least 0 with atLeastSeaLevel (else -FLT_MAX where no
    // terrain is loaded); m_groundNormal gets the normal there. With waitForLoad, terrains that are not loaded yet
    // are streamed in first.
    float GetGroundHeight(bool atLeastSeaLevel, float x, float y, bool waitForLoad);
    bool IsSurfaceTypeAt(float x, float y, const char* types, bool matchUntyped);
    float GetCanopyDensityAt(float x, float y);
    // Streams the terrains in around a position, every tenth call unless forced.
    void UpdateStreaming(int x, int y);

    static int CountTerrainGroups(IniFile* ini);
    void LoadTerrainConfig(IniFile* ini, int index);
    void LoadTerrainModels(IniFile* ini, int index);
    // reload: drop and load each texture once; else each is loaded once per terrain (all but the first find it
    // loaded).
    void LoadTerrainTextures(IniFile* ini, BOOL reload);
    void LoadLBTextureNames(IniFile* ini);
    void LoadLPTextureNames(IniFile* ini);
    void LoadLandscapeGlobals(IniFile* ini);
    void DeleteFlatSpots();
    void DeleteFeatures();
    // The distance from a world position to the nearest surf line of the terrains whose surf model's bound comes
    // within range of it; range * range + 1 when there is none.
    float GetSurfDistance(float x, float y, float range);
    // The index of the first terrain from first on that holds the world position, or -1.
    int FindTerrainAt(int first, float x, float y);
    int FindTerrainAt(int first, int x, int y) {
        return FindTerrainAt(first, (float)x, (float)y);
    }
    // Switch every terrain to the land battle textures and scale ([LBTexture%d], LBTextureScale), the [LPTexture%d]
    // ones (and list the map's features), or back to the navigation ones, and have them streamed in again.
    void UseLBTextures();
    void UseNavTextures();
    void UseLPTextures();
    void RestoreNavTextures();  // UseNavTextures without setting m_bDrawTrees
    // Adds a flat spot (flatSpot) or a feature (the land battle adds its town, radius 2000, and the native village,
    // 1000).
    void AddFeature(bool flatSpot, float x, float y, float height, float radius);
    // Before sailing: unless in a landing party, the navigation textures back (with atFlagship) and the canopy
    // shown; flat spots at the cities past the major ones and at the treasure temples, levelled into every
    // terrain; then the terrains streamed in around the flagship (atFlagship) or the landing party.
    void PrepareTerrains(bool atFlagship);
#ifdef PIRATES_BUGFIX
    // Drops every terrain's maps and cells and moves the streaming far away, so that each terrain is read from its
    // file again when next streamed in and levelled by the flat spots listed then. Nothing when none is loaded.
    void UnloadTerrains();
#endif
    // Draw the terrain nodes that have children, each with its own shader constants (only with the terrain
    // shader), and the terrains' models.
    void DrawShaderTerrains(NiCamera* camera);
    void DrawTerrainModels(NiCamera* camera);

    NiNodePtr m_spRoot;
    Terrain* m_terrains;
    TerrainConfig* m_configs;
    int m_worldDetail;
    // The sailing frame sets m_unused10 to m_unused10Default times half the map view scale and the battles put it
    // back; nothing reads it.
    float m_unused10;
    float m_unused10Default;
    float m_unused18;  // -1000000 from the constructor; nothing else writes or reads it
    float m_unused1C;  // the same
    // World units per landscape unit, already multiplied by m_scale.
    float m_unitsX;
    float m_unitsY;
    float m_unitsZ;
    float m_scale;
    float m_worldDivisorX;
    float m_worldDivisorY;
    float m_lpTextureScaling;
    float m_lbTextureScaling;
    float m_navTextureScaling;
    float m_waterLevel;  // in heightmap steps (0..255)
    int m_straddleHeight;
    int m_shadowMaps;
    int m_shadowResolution;
    bool m_bLoaded;
    int m_terrainCount;
    unsigned int m_framesSinceStreaming;
    NiPoint3 m_unused60;  // (-1000000, -1000000, 0) from the constructor; nothing else writes or reads it
    NiPoint3 m_groundNormal;
    bool m_bActive;
    bool m_bUnused79;  // cleared while a landing party is ashore, set otherwise; nothing reads it
    bool m_bFadingEnabled;
    bool m_bSurfEnabled;
    bool m_bTerrainsDirty;
    bool m_bOwnsRenderModes;
    bool m_bTerrainShader;
    bool m_bDrawTrees;  // the terrains' tree models are drawn; off while the land battle textures are in use
    bool m_bForceStreaming;
    bool m_bHighDetail;
    CanopyPool* m_pCanopy;
    FLandscapeStreamController* m_pStreamController;
    NiTMap<unsigned char, String*> m_lbTextureNames;  // TextureID -> TextureMap of each [LBTexture%d]
    NiTMap<unsigned char, String*> m_lpTextureNames;  // TextureID -> TextureMap of each [LPTexture%d]
    NiTPointerList<LandscapeFlatSpot*> m_flatSpots;
    NiTPointerList<LandscapeFeature*> m_features;
};

#endif
