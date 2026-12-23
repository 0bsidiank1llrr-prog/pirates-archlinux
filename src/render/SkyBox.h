#ifndef RENDER_SKYBOX_H
#define RENDER_SKYBOX_H

#include <NiCamera.h>

#include "render/GameCamera.h"

class FEntity;

// A model drawn with a camera of its own that turns with another camera, so that it stays around the viewer at any
// distance (the reflected sky box, render/Sky's dome). FEntity loads and holds the model; it is drawn without
// writing depth and scaled to the view camera's far plane.
class SkyBox {
public:
    // scale is a fraction of the view camera's far plane. With fixedHeight the camera sits at (0, 0, height) (the
    // model too); else at the view camera's height.
    SkyBox(const char* path, NiCamera* viewCamera, float scale, float height, bool fixedHeight);
    ~SkyBox();

    // Loads another model (path NULL: none) at the scale; nothing happens without a model loaded first.
    void SetModel(const char* path, float scale);
    // Turns the camera with the view camera and draws the model.
    void Render();

    GameCameraPtr m_spCamera;
    NiCamera* m_pViewCamera;
    float m_scale;
    float m_height;
    bool m_bFixedHeight;
    FEntity* m_pEntity;
};

#endif
