#ifndef RENDER_WATER_H
#define RENDER_WATER_H

#include <NiCamera.h>
#include <NiNode.h>
#include <NiRenderedTexture.h>
#include <NiStencilProperty.h>

#include "game/GameTypes.h"
#include "render/GameCamera.h"
#include "render/Renderer.h"
#include "render/SkyBox.h"
#include "render/WaterSparkle.h"

class LandscapeManager;

enum {
    WATER_TILE_ROW = 3,                                 // tiles a side, around the one under the camera
    WATER_TILE_COUNT = WATER_TILE_ROW * WATER_TILE_ROW,
    WATER_SPARKLE_COUNT = 2,
};

// The sea the scenes draw (the overworld, the ship battle, the duel on deck): a 3 x 3 grid of tiles that follows the
// point the camera looks at, snapped to whole tiles, and a basin under it on the scene root. At detail 0 the tiles
// are Water.nif; above it ReflectiveWater.nif with an environment-mapped bump shader, and from detail 2 a reflection
// (the reflected objects and a sky box, drawn mirrored into a texture each frame).
class Water {
public:
    Water();
    ~Water();

    // The camera the sea is drawn for, the node the scene lights affect the sea through, and the scene root.
    void Init(NiCameraPtr camera, NiNodePtr litNode, NiNodePtr sceneRoot);
    void Release();
    // Attaches the sea to the scene once (m_bShown).
    void Show();
    void Hide();
    void Update(float time, LandscapeManager* landscape);
    // An object drawn in the reflection.
    void AddReflectedObject(NiAVObjectPtr object);
    void RemoveReflectedObject(NiAVObjectPtr object);
    // The tiles for detail 0, clones of model (Water.nif when NULL).
    void CreateSimpleWater(NiNodePtr model);
    // A ship battle shows the sparkles at SparkleBattleScale, without swirls if SwirlDisableShipBattle.
    void SetShipBattle(bool shipBattle);
    // 0..3; anything above 3 is 0, and 0 without pixel shaders 1.1.
    void SetDetail(int detail);
    void SetHeight(int height);
    // Turns the sea by three binary angles (a full turn is 2^32), about x, y and z; all 0 puts it back.
    void SetRotation(int angleX, int angleY, int angleZ);
    // The camera the sea is drawn for; returns the one it had.
    NiCameraPtr SetCamera(NiCameraPtr camera);

    NiNodePtr m_spReflectiveWater;      // the ReflectiveWater tiles
    NiNodePtr m_spUnused04;                // only ever cleared
    NiNodePtr m_spRoot;                 // under m_spLitNode: the tiles of the current detail
    NiNodePtr m_spLitNode;
    NiNodePtr m_spSceneRoot;
    NiNodePtr m_spSimpleWater;          // the Water.nif tiles
    NiNodePtr m_spUnused18;                // only ever cleared
    NiNodePtr m_spBasin;                // the WaterBasin.nif tiles, on the scene root
    NiNodePtr m_spSparkleSurface;
    NiNodePtr m_spUnused24;
    int m_scale;                        // percent
    float m_height;
    WaterSparkle m_sparkles[WATER_SPARKLE_COUNT];
    NiNodePtr m_spReflectiveTiles[WATER_TILE_COUNT];
    NiCameraPtr m_spCamera;
    NiPointer<GameCamera> m_spReflectionCamera;
    SkyBox* m_pReflectedSky;
    NiNodePtr m_spReflectedScene;
    NiStencilPropertyPtr m_spStencil;
    NiPointer<NiRenderedTexture> m_spReflectionTexture;
    NiPoint3 m_center;                  // of the middle tile, when the tiles were last moved
    bool m_bShown;
    int m_detail;
    bool m_bRotated;
    int m_rotation[3];                  // SetRotation's

private:
    void CreateReflectiveWater();
    void CreateBasin();
    void CreateReflectionCamera();
    NiRenderedTexture* GetReflectionTexture();
    void SetReflectiveShaders(int detail);
    // Mirrors the reflected objects' children in z for the reflection pass, and back.
    void MirrorReflectedScene(bool mirror);
    void RenderReflection();
    void UpdateReflectionConstants();
    void GetReflectionMatrix(D3DXMATRIX* matrix);
};

extern Water* g_pWater;

// The "fWaterTexScale" shader constant (scale of the water's texture coordinates), or 0 when the shaders have none.
void SetWaterTexScale(float scale);
float GetWaterTexScale();

#endif
