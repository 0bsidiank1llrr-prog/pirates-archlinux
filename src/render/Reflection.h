#ifndef RENDER_REFLECTION_H
#define RENDER_REFLECTION_H

#include <d3dx9math.h>
#include <NiCamera.h>
#include <NiNode.h>
#include <NiRenderedTexture.h>

// Renders the scene mirrored in a flat surface (water, a polished floor) into a texture the surface's shader reads
// ("TDanceReflections_11"). The caller attaches what is to be mirrored under m_spScene around Render.
class Reflection {
public:
    Reflection() {
        m_spTexture = NULL;
        m_pCamera = NULL;
        m_spCamera = NULL;
        m_spScene = NULL;
        m_pSurface = NULL;
        m_pReflected = NULL;
    }
    ~Reflection() {
        Release();
    }

    // Makes the texture, the mirrored camera (copying camera) and the scene node, and gives the surface the shader.
    void Init(NiAVObject* surface, NiCamera* camera);
    void Release();
    // Draws m_spScene, seen from the mirrored world camera, into the texture, and sets the shader's mtxReflect for
    // the reflected object.
    void Render(NiAVObject* reflected);

    // The surface's shader map 0 becomes the reflection texture, and its shader TDanceReflections_11.
    void SetUpSurface(NiAVObject* surface);
    void CreateCamera();
    // Turns the children of m_spScene's nodes over (z), and their geometry's culling with them; done before and
    // after drawing, so the scene ends as it was.
    void MirrorScene();
    // Swaps the side the stencil property culls on the object's geometry (giving geometry without one a stencil that
    // draws clockwise faces), down the tree.
    void FlipCulling(NiAVObject* object);
    // The world-to-texture matrix of the reflection, transposed for the shader.
    void GetReflectionMatrix(D3DXMATRIX* matrix);

    NiRenderedTexturePtr m_spTexture;
    NiAVObject* m_pSurface;
    NiNodePtr m_spScene;
    NiCamera* m_pCamera;        // the camera mirrored: Init's, then the world camera at each Render
    NiCameraPtr m_spCamera;     // the mirrored camera
    NiObjectPtr m_spUnused14;
    NiAVObject* m_pReflected;
};

enum {
    REFLECTION_TEXTURE_SIZE = 0x200,
};

#endif
