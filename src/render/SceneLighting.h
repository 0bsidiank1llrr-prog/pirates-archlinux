#ifndef RENDER_SCENELIGHTING_H
#define RENDER_SCENELIGHTING_H

#include <NiAmbientLight.h>
#include <NiCamera.h>
#include <NiColor.h>
#include <NiDirectionalLight.h>
#include <NiSourceTexture.h>
#include <windows.h>

#include "core/Angles.h"
#include "game/GameGlobals.h"
#include "game/GameTypes.h"
#include "render/SceneModel.h"
#include "render/Sky.h"

class NiCamera;
class NiNode;

// ---- DirectX version (the DirectX SDK sample's GetDXVer code)

// The DirectX version from DxDiag; each pointer may be NULL. S_OK when all three were read.
HRESULT GetDXVersionViaDxDiag(DWORD* major, DWORD* minor, char* letter);
// The installed DirectX version as 0xMMmmLL (0x90003 for 9.0c); 0 when DxDiag does not tell.
void GetDirectXVersion(DWORD* version);

// ---- The world camera

// Puts the world camera at (x, y, z), turned by the three angles (2^32 to a full turn) about the Y, Z and X axes in
// that order, with the field of view (2^32 to a full turn); each part only when it changed since the last call. While
// g_bFreeCamera is set the free camera's angles and position are used instead.
void PlaceCamera(int x, int y, int z, int angleY, int angleZ, int angleX, int fov);
#ifdef PIRATES_MODERN
// PlaceCamera at a position in fractions of a unit, for a camera that follows what moves less than a unit a frame.
void PlaceCameraF(float x, float y, float z, int angleY, int angleZ, int angleX, int fov);
#endif
// PlaceCamera with the position in tenths.
void PlaceCameraTenths(int x, int y, int z, int angleY, int angleZ, int angleX, int fov);
// Draws the camera model at (x, y, z), turned by the three angles, and poses it at the animation's time:
// PoseSceneCamera with a place.
#ifdef PIRATES_MODERN
void PoseSceneCameraAt(SceneModel* camera, int animation, double timeMs, int x, int y, int z, int angleX, int angleY,
                       int angleZ);
#else
void PoseSceneCameraAt(SceneModel* camera, int animation, int timeMs, int x, int y, int z, int angleX, int angleY,
                       int angleZ);
#endif

// The camera stack PushCamera / PopCamera keep.
extern NiCameraPtr g_cameraStack[10];
extern int g_cameraDepth;
// What PlaceCamera last gave the world camera (heading units for the angles and field of view); PushCamera and
// PopCamera reset them to values no call gives, so the next PlaceCamera sets every part.
extern int g_placedCameraX;       // -1 at start
extern int g_placedCameraY;
extern int g_placedCameraZ;
extern int g_placedCameraAngleY;  // -1 at start
extern int g_placedCameraAngleZ;
extern int g_placedCameraAngleX;
extern int g_placedCameraFov;
// Gives to the near and far planes of from (the shadow manager follows to).
void InheritClipPlanes(NiCamera* from, NiCamera* to);
// Makes the camera the world camera (g_spCamera), keeping the current one on the camera stack for PopCamera; the
// camera draws the scene root with the renderer, at 16:9 when g_bWidescreen.
void PushCamera(NiCameraPtr camera);
// Makes the camera on top of the camera stack the world camera again.
void PopCamera();
// Makes the model's camera of that name (or the first camera down the first children of that node) the world camera,
// pushing the current one; nothing when there is none.
void PushModelCamera(SceneModel* model, const char* cameraName);
// The world position and rotation of the first camera at or under object that is not app-culled; false when there is
// none.
bool FindCameraTransform(NiAVObject* object, NiPoint3* position, NiMatrix3* rotation);

// A scene starting: its model's camera becomes the current one, for the PopCamera the scene's end does. Inline in
// the original.
inline void PushSceneCamera(SceneModel* model, const char* cameraName)
{
#ifdef PIRATES_BUGFIX
    // The scene's end pops one camera, so push exactly one: the current camera again when there is no scene camera
    // (no model, or no camera node of that name). The original pops with no model and pushes nothing without the
    // node, and the end's pop then runs the stack below its bottom.
    int depth = g_cameraDepth;
    if (model != NULL) {
        PushModelCamera(model, cameraName);
    }
    if (g_cameraDepth == depth) {
        PushCamera(g_spCamera);
    }
#else
    if (model == NULL) {
        PopCamera();
    } else {
        PushModelCamera(model, cameraName);
    }
#endif
}

// Poses the scene's camera model (whose camera PushSceneCamera made current) at the animation's time. Inline in the
// original.
#ifdef PIRATES_MODERN
__forceinline void PoseSceneCamera(SceneModel* camera, int animation, double timeMs)
#else
__forceinline void PoseSceneCamera(SceneModel* camera, int animation, int timeMs)
#endif
{
    camera->Draw(0, 0, 0, MakeEulerRotation(0.0f, 0.0f, 0.0f), 100, -1, 0);
    camera->SetAnimationTime(animation, timeMs);
    camera->Animate();
    camera->m_bDrawn = false;
}

// ---- Fog, sky and the time of day

// The fog property of the scene root (g_spSceneRoot): its colour, and its depth as a percentage (depth =
// (100 - percent) / 100, not below 0). The setters hand the fog to the shaders (UpdateFogShaderConstants).
void SetFogColor(NiColor colour);
NiColor GetFogColor();
void SetFogDepthPercent(int percent);
int GetFogDepthPercent();
// Hands the fog colour and values (1 / far plane, 1 - depth, 1 / depth) to the shaders ("f4FogColor",
// "f3FogValues").
void UpdateFogShaderConstants();
// Paints the sky texture: its upper half (rows) in top, its lower half in bottom.
void PaintSkyGradient(NiSourceTexture* texture, const NiColor* top, const NiColor* bottom);
// The directional light under the named node of the time-of-day model (the node's first child); NULL when there is
// none.
NiDirectionalLight* FindDirectionalLight(NiNodePtr root, const char* name);
// The time-of-day model's ambient light: the root itself, or the last of its children that is one.
NiAmbientLight* FindAmbientLight(NiNodePtr root);
// Hands the sun's direction and colour and the ambient colour (the fog light's diffuse and the ambient light's
// ambient, averaged) to the shaders, and the ambient colour to the water's sparkles.
void SetLightShaderConstants(NiDirectionalLight* sun, NiAmbientLight* ambient, NiDirectionalLight* fogLight);
// The scene's light, fog and sky for the time of day (hhmm, into g_timeOfDay): animates the time-of-day model
// (g_spTimeOfDay) to it and takes its "Fog", "Sky", ambient and "Scene" lights into the fog, the sky, the scene
// lights and the shaders.
void SetTimeOfDay(int timeOfDay);
// The fog colour and the background (horizon), and the sky dome's two cylinders: the lower one from the sky colour
// down to the horizon colour, the upper one all sky colour. SetTimeOfDay passes the "Sky" light's colour, then the
// "Fog" light's (ae0d0: the second argument is the fog's).
void SetSkyColors(const NiColor* sky, const NiColor* horizon);
// Shows the "SNAP" picture for a second, fading to black over it.
void ShowSnapPicture();

// ---- The scene lights (g_pSceneLight / 1)

// Makes the scene's ambient light (ambient 0.5 grey) and directional light (white, tilted 45 degrees down), both
// affecting the scene root, the interface root and g_spBackdropRoot, and attaches them to the scene root.
void CreateSceneLights();
// The scene lights from the ini file's [NavLights]: AmbientLightColor, DirectionalLightAmbientColor / DiffuseColor /
// SpecularColor ("r,g,b" in 0..255), DirectionalLightTilt and DirectionalLightRotate (degrees about y and z),
// AmbientLightDimmer, DirectionalLightDimmer. Nothing changes when the file or the group is missing.
void LoadNavLights(const char* iniPath);

#endif
