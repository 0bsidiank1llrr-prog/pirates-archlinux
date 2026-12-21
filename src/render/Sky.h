#ifndef RENDER_SKY_H
#define RENDER_SKY_H

#include <NiCamera.h>
#include <NiNode.h>
#include <NiPointLight.h>
#include <NiRenderedTexture.h>

#include "game/GameTypes.h"
#include "render/FEntity.h"
#include "render/GameCamera.h"
#include "render/Renderer.h"
#include "render/SkyBox.h"

class SceneModel;
typedef NiPointer<SceneModel> SceneModelPtr;

// The world's sky (g_pSkyDome): a sky box with its own far plane, and a ring of clouds turning slowly inside it,
// lit by a light of their own. Each cloud is a clone of one of five models under a node of its own, whose name is
// its turning speed.
class SkyDome : public SkyBox {
public:
    // The sky box part: SkyBox(path, viewCamera, scale, height, fixedHeight).
    SkyDome(NiCamera* viewCamera, const char* path, float scale, bool fixedHeight, float height);
    ~SkyDome();

    // Loads another sky model (the clouds stay).
    void SetModel(const char* path, float scale);
    // As SkyBox::Render, with the dome's far plane.
    void Render();
    // Turns each cloud by time times its speed; no more often than 30 times a second of time.
    void MoveClouds(float time);

    // NULL while the model is not loaded.
    NiNode* GetRoot() const {
        if (m_pEntity == NULL) {
            return NULL;
        }
        return m_pEntity->GetRoot();
    }

    float m_farPlane;
    NiNodePtr m_spClouds;  // on the sky model's root
    NiPointLightPtr m_spCloudLight;  // lights only the clouds
    float m_cloudTime;  // since the clouds last turned

private:
    void CreateClouds();
};

// The telescope (g_pSpyGlass): "SpyGlass.nif" on the interface, whose lens ("Rendered") shows a 256 x 256 texture
// rendered from a camera of its own, through a stencil its "Stencil" part writes. The texture shows the world from
// the placed camera, or a model set with SetViewedModel, lit from the camera.
class SpyGlass {
public:
    // viewCamera: the camera the glass's camera takes its frustum from.
    explicit SpyGlass(NiPointer<NiCamera> viewCamera);
    ~SpyGlass();

    // Places the glass's camera: position in world units, three headings (turned about y, then z, then x of the
    // camera's base rotation) and the field of view as a heading. Only what changed is set.
    void PlaceCamera(int x, int y, int z, int heading, int pitch, int roll, int fov);
    // Shows the glass this frame with its centre at (x, y) on the screen, depth into it, size in percent.
    void Show(int x, int y, int size, int depth);
    // The next Render shows a copy of the model, turned by three headings (about z, x, y) at size percent, in place
    // of the world.
    void SetViewedModel(SceneModel* model, int angleZ, int angleX, int angleY, int size);
    // Once a frame: renders the lens texture and draws the glass when Show was called since the last frame, else
    // clears the lens's texture.
    void Render();

    NiRenderedTexturePtr m_spTexture;
    GameCameraPtr m_spCamera;
    NiPointer<NiCamera> m_spViewCamera;
    SceneModel* m_pModel;  // "SpyGlass.nif"
    bool m_bShown;
    // Where Show put the glass: SceneModel placement (x, depth, y) and size.
    int m_frameX;
    int m_depth;
    int m_frameY;
    int m_size;
    int m_position[3];  // what PlaceCamera last set
    int m_angles[3];
    int m_fov;
    bool m_bViewModelPending;
    SceneModelPtr m_spViewedModel;  // the copy SetViewedModel made
    SceneModel* m_pViewedModelSource;
    int m_viewAngleZ;
    int m_viewAngleX;
    int m_viewAngleY;
    int m_viewSize;

private:
    void CreateModel();
    void SetCamera(NiPointer<NiCamera> viewCamera);
    void CreateTexture();
    void ClearLensTexture();
    void RenderViewedModel();
};

#endif
