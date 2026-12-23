#include "render/FShadowManager.h"

#include <math.h>
#include <new>

#include <NiAlphaProperty.h>
#include <NiMaterialProperty.h>
#include <NiMath.h>
#include <NiSkinInstance.h>
#include <NiStencilProperty.h>
#include <NiTriShape.h>
#include <NiTriShapeDynamicData.h>
#include <NiTriStrips.h>
#include <NiTriStripsData.h>
#include <NiZBufferProperty.h>

#include "core/Profiler.h"
#include "render/EngineExtras.h"
#include "render/Renderer.h"

FShadowManager* g_pShadowManager;

// One degree in radians: a shadow's volume is rebuilt when its geometry has turned further.
static const float s_shadowTurnThreshold = 0.017453292f;
// The shadow polygon is drawn with this near and far plane.
static const float s_shadowNearPlane = 0.1f;
static const float s_shadowFarPlane = 10000.0f;
// The queue's first size and growth.
#define SHADOW_QUEUE_SIZE 100
// The shadow polygon's depth in the screen.
#define SHADOW_POLYGON_DEPTH 0.01f

FShadowManager::FShadowManager(NiCamera* camera, const NiColorA& colour) {
    m_bDisabled = false;
    m_shadowColor = colour;
    NiPoint3 corners[4] = {
        NiPoint3(0.0f, 1.0f, SHADOW_POLYGON_DEPTH),
        NiPoint3(0.0f, 0.0f, SHADOW_POLYGON_DEPTH),
        NiPoint3(1.0f, 0.0f, SHADOW_POLYGON_DEPTH),
        NiPoint3(1.0f, 1.0f, SHADOW_POLYGON_DEPTH),
    };
    m_spPolygon = new NiScreenPolygon(4, corners, NULL, NULL);
    m_spCamera = camera;
    m_bCameraChanged = true;

    NiMaterialPropertyPtr spMaterial = new NiMaterialProperty;
    spMaterial->SetAmbientColor(NiColor(colour.r, colour.g, colour.b));
    spMaterial->SetDiffuseColor(NiColor(colour.r, colour.g, colour.b));
    spMaterial->SetEmittance(NiColor(colour.r, colour.g, colour.b));
    spMaterial->SetAlpha(colour.a);
    NiAlphaPropertyPtr spAlpha = new NiAlphaProperty;
    spAlpha->SetAlphaBlending(true);
    spAlpha->SetAlphaTesting(false);
    spAlpha->SetNoSorter(true);
    NiZBufferPropertyPtr spZBuffer = new NiZBufferProperty;
    spZBuffer->SetZBufferTest(false);
    spZBuffer->SetZBufferWrite(false);
    NiStencilPropertyPtr spStencil = new NiStencilProperty;
    spStencil->SetStencilOn(true);
    spStencil->SetStencilFunction(NiStencilProperty::TEST_LESSEQUAL);
    spStencil->SetStencilPassAction(NiStencilProperty::ACTION_KEEP);
    spStencil->SetStencilFailAction(NiStencilProperty::ACTION_KEEP);
    spStencil->SetStencilPassZFailAction(NiStencilProperty::ACTION_KEEP);
    spStencil->SetStencilReference(1);
    m_spPolygon->AttachProperty(spStencil);
    m_spPolygon->AttachProperty(spAlpha);
    m_spPolygon->AttachProperty(spZBuffer);
    m_spPolygon->AttachProperty(spMaterial);

    m_pShadows = new NiTArray<SceneModelShadow*>(SHADOW_QUEUE_SIZE, SHADOW_QUEUE_SIZE);
    m_cosTurnThreshold = (float)cos(s_shadowTurnThreshold);
}

FShadowManager::~FShadowManager() {
    if (m_pShadows != NULL) {
        delete m_pShadows;
        m_pShadows = NULL;
    }
    m_spPolygon = NULL;
}

void FShadowManager::SetShadowColor(NiColorA colour) {
    NiMaterialProperty* material = m_spPolygon->GetPropertyState()->GetMaterial();
    material->SetAmbientColor(NiColor(colour.r, colour.g, colour.b));
    material->SetDiffuseColor(NiColor(colour.r, colour.g, colour.b));
    material->SetEmittance(NiColor(colour.r, colour.g, colour.b));
    material->SetAlpha(colour.a);
    m_shadowColor = colour;
}

void FShadowManager::Render(bool inPaint) {
    static ProfileRecord s_profile("FShadowManager::Render");
    Profiler::Get()->Begin(&s_profile);
    if (!m_bDisabled) {
        if (!inPaint) {
            g_spRenderer->BeginPaint();
        }
        NiAccumulator* sorter = g_spRenderer->GetSorter();
        g_spRenderer->SetSorter(NULL);
        for (unsigned int i = 0; i < m_pShadows->GetEffectiveSize(); i++) {
            SceneModelShadow* shadow = m_pShadows->GetAt(i);
            if (HasTurned(shadow) || m_bCameraChanged) {
                shadow->m_bDirty = true;
            }
            shadow->Render(m_spCamera);
        }
        NiCamera* camera = m_spCamera;
        NiFrustum frustum = camera->GetViewFrustum();
        frustum.m_fNear = s_shadowNearPlane;
        frustum.m_fFar = s_shadowFarPlane;
        g_spRenderer->SetCameraData(camera->GetWorldLocation(), camera->GetWorldDirection(),
                                    camera->GetWorldUpVector(), camera->GetWorldRightVector(), frustum,
                                    camera->GetViewPort());
        m_spPolygon->Draw(g_spRenderer);
        camera = m_spCamera;
        g_spRenderer->SetCameraData(camera->GetWorldLocation(), camera->GetWorldDirection(),
                                    camera->GetWorldUpVector(), camera->GetWorldRightVector(),
                                    camera->GetViewFrustum(), camera->GetViewPort());
        g_spRenderer->SetSorter(sorter);
        if (!inPaint) {
            g_spRenderer->EndPaint();
        }
        m_bCameraChanged = false;
    }
    Profiler::Get()->End(&s_profile);
}

// The dot product of column col of the two rotations: the cosine of the angle that axis has turned through.
static inline float RotationColumnDot(const NiMatrix3& a, const NiMatrix3& b, int col) {
    return a.GetEntry(2, col) * b.GetEntry(2, col) + a.GetEntry(1, col) * b.GetEntry(1, col) +
           a.GetEntry(0, col) * b.GetEntry(0, col);
}

bool FShadowManager::HasTurned(const SceneModelShadow* shadow) const {
    if (shadow->m_bSkinned || shadow->m_spVolume == NULL) {
        return true;
    }
    NiMatrix3 built = shadow->m_spVolume->GetRotate();
    NiMatrix3 now = shadow->m_pNode->GetWorldRotate();
    if (RotationColumnDot(now, built, 0) <= m_cosTurnThreshold) {
        return true;
    }
    if (RotationColumnDot(now, built, 1) <= m_cosTurnThreshold) {
        return true;
    }
    if (RotationColumnDot(now, built, 2) <= m_cosTurnThreshold) {
        return true;
    }
    return false;
}

RenderTexture::~RenderTexture() {
    m_spTexture = NULL;
    m_spScene = NULL;
    m_pCamera = NULL;
    m_draw = NULL;
}

void RenderTexture::Create(DrawFunction draw, unsigned int width, unsigned int height) {
    m_time = 0.0f;
    m_spScene = NULL;
    m_pCamera = NULL;
    m_spTexture = NULL;
    m_draw = draw;
    m_spTexture = NiRenderedTexture::Create(width, height, g_spRenderer);
    if (m_spTexture == NULL) {
        GetD3DDevice()->EvictManagedResources();
        m_spTexture = NiRenderedTexture::Create(width, height, g_spRenderer);
    }
}

void RenderTexture::Render(float deltaTime) {
    if (m_draw == NULL) {
        m_time += deltaTime;
        m_spScene->Update(m_time);
        g_spRenderer->SetRenderTarget(m_spTexture);
        g_spRenderer->SetBackgroundColor(NiColor(0.0f, 0.0f, 0.0f));
        m_pCamera->Clear(NiRenderer::CLEAR_BACKBUFFER | NiRenderer::CLEAR_ZBUFFER);
        m_pCamera->Click();
        g_spRenderer->SetRenderTarget(NULL);
        g_spRenderer->SetBackgroundColor(NiColor(0.0f, 0.0f, 0.0f));
        return;
    }
    g_spRenderer->SetRenderTarget(m_spTexture);
    m_draw();
    g_spRenderer->SetRenderTarget(NULL);
}

#ifdef PIRATES_MODERN
unsigned int NextPowerOfTwo(unsigned int value) {
    unsigned int power = 1;
    while (power < value) {
        power <<= 1;
    }
    return power;
}

void GetFrameCaptureSize(unsigned int* width, unsigned int* height) {
    *width = 0x400;
    *height = 0x400;
    LPDIRECT3DDEVICE9 device = GetD3DDevice();
    IDirect3DSurface9* back = NULL;
    if (device == NULL || FAILED(device->GetBackBuffer(0, 0, D3DBACKBUFFER_TYPE_MONO, &back))) {
        return;
    }
    D3DSURFACE_DESC desc;
    HRESULT result = back->GetDesc(&desc);
    back->Release();
    D3DCAPS9 caps;
    if (FAILED(result) || FAILED(device->GetDeviceCaps(&caps))) {
        return;
    }
    unsigned int w = desc.Width;
    unsigned int h = desc.Height;
    if (g_spRenderer->GetFlags() & NiRenderer::CAPS_POW2_TEXT) {
        w = NextPowerOfTwo(w);
        h = NextPowerOfTwo(h);
    }
    if (w > caps.MaxTextureWidth || h > caps.MaxTextureHeight) {
        return;
    }
    *width = w;
    *height = h;
}
#endif

void BlurRenderedTexture(NiRenderedTexture* texture, unsigned int shift) {
    NiTexture::FormatPrefs prefs;
    prefs.m_ePixelLayout = NiTexture::FormatPrefs::TRUE_COLOR_32;
    NiRenderedTexture* reduced =
        NiRenderedTexture::Create(texture->GetWidth() >> shift, texture->GetHeight() >> shift, g_spRenderer, prefs);
    if (reduced == NULL) {
        GetD3DDevice()->EvictManagedResources();
        reduced = NiRenderedTexture::Create(texture->GetWidth() >> shift, texture->GetHeight() >> shift, g_spRenderer,
                                          prefs);
        if (reduced == NULL) {
            return;
        }
    }
    NiRenderedTexturePtr spReduced = reduced;
    RECT fullRect = {0, 0, texture->GetWidth() - 1, texture->GetHeight() - 1};
    RECT reducedRect = {0, 0, reduced->GetWidth() - 1, reduced->GetHeight() - 1};
    LPDIRECT3DSURFACE9 fullSurface = GetRenderedTextureSurface(texture);
    LPDIRECT3DSURFACE9 reducedSurface = GetRenderedTextureSurface(reduced);
    LPDIRECT3DDEVICE9 device = GetD3DDevice();
    device->StretchRect(fullSurface, &fullRect, reducedSurface, &reducedRect, D3DTEXF_LINEAR);
    device->StretchRect(reducedSurface, &reducedRect, fullSurface, &fullRect, D3DTEXF_LINEAR);
}

void QuadMeshBuilder::AddQuad(const unsigned short* corners, bool flip) {
    unsigned short v0 = UseVertex(corners[0]);
    unsigned short v1 = UseVertex(corners[1]);
    unsigned short v2 = UseVertex(corners[2]);
    unsigned short v3 = UseVertex(corners[3]);
    switch (m_type) {
        case QMB_List:
        case QMB_LevelsOfDetail:
            m_indices[m_indexCount++] = v0;
            if (flip) {
                m_indices[m_indexCount++] = v1;
                m_indices[m_indexCount++] = v3;
                m_indices[m_indexCount++] = v0;
            } else {
                m_indices[m_indexCount++] = v1;
                m_indices[m_indexCount++] = v2;
                m_indices[m_indexCount++] = v1;
            }
            m_indices[m_indexCount++] = v3;
            m_indices[m_indexCount++] = v2;
            break;
        case QMB_Strips:
            if (v0 == m_lastQuad[1] && v2 == m_lastQuad[3]) {
                // The quad continues the last one along the row: two more triangles.
                m_triangleCount += 2;
                m_stripLengths[m_stripCount - 1] += 2;
            } else {
                if (m_triangleCount == 0) {
                    m_triangleCount = 2;
                    m_stripCount = 1;
                    m_stripLengths[0] = 4;
                    m_indices[m_indexCount++] = v2;
                } else {
                    // Joined to the strip by repeating its last index and the quad's first.
                    m_triangleCount += 6;
                    m_stripLengths[m_stripCount - 1] += 6;
                    m_indices[m_indexCount++] = m_lastQuad[1];
                    m_indices[m_indexCount++] = v2;
                    m_indices[m_indexCount++] = v2;
                }
                m_indices[m_indexCount++] = v0;
            }
            m_indices[m_indexCount++] = v3;
            m_indices[m_indexCount++] = v1;
            break;
    }
    m_lastQuad[0] = v0;
    m_lastQuad[1] = v1;
    m_lastQuad[2] = v2;
    m_lastQuad[3] = v3;
}

NiTriBasedGeom* QuadMeshBuilder::Create(unsigned int gridVertices, const NiPoint3* positions,
                                        const NiPoint3* normals, const NiPoint2* uvs, unsigned int uvSets,
                                        NiTexturingPropertyPtr* textures) {
    if (m_usedVertices == 0) {
        return NULL;
    }
    NiPoint3* outPositions = new NiPoint3[m_usedVertices];
    NiPoint3* outNormals = new NiPoint3[m_usedVertices];
    NiPoint2* outUvs = NULL;
    if (uvSets != 0) {
        outUvs = new NiPoint2[m_usedVertices * uvSets];
    }
    unsigned short* indices = new unsigned short[m_indexCount];
    memcpy(indices, m_indices, m_indexCount * sizeof(unsigned short));
    for (int i = 0; i < m_usedVertices; i++) {
        outPositions[i] = positions[m_vertices[i]];
        outNormals[i] = normals[m_vertices[i]];
        unsigned int offset = 0;
        for (unsigned int set = 0; set < uvSets; set++) {
            outUvs[m_usedVertices * set + i] = uvs[m_vertices[i] + offset];
            offset += gridVertices;
        }
    }
#ifdef PIRATES_BUGFIX
    // A builder of another type made no geometry and returned an uninitialised pointer.
    NiTriBasedGeom* geometry = NULL;
#else
    NiTriBasedGeom* geometry;
#endif
    switch (m_type) {
        case QMB_List:
            geometry = new NiTriShape(m_usedVertices, outPositions, outNormals, NULL, outUvs,
                                      (unsigned short)uvSets, NiGeometryData::NBT_METHOD_NONE, m_indexCount / 3,
                                      indices);
            break;
        case QMB_Strips: {
            unsigned short* stripLengths = new unsigned short[m_stripCount];
            memcpy(stripLengths, m_stripLengths, m_stripCount * sizeof(unsigned short));
            geometry = new NiTriStrips(m_usedVertices, outPositions, outNormals, NULL, outUvs,
                                       (unsigned short)uvSets, NiGeometryData::NBT_METHOD_NONE, m_triangleCount,
                                       m_stripCount, stripLengths, indices);
            break;
        }
    }
    m_pGeometry = geometry;
    return geometry;
}

// How far the silhouette is extruded along the light: the volume's far point. Also the radius of its bound, so it
// is never culled.
#define SHADOW_EXTRUSION 1.0e9f

// The arrays a shadow keeps are made with new[].
template <class T> static inline void FreeShadowArray(T* array) {
#ifdef PIRATES_BUGFIX
    // The original freed them with the scalar delete.
    delete[] array;
#else
    delete array;
#endif
}

// The normal of a triangle, not unit length: the opposite of the right-hand rule's (p1 - p0) x (p2 - p1), so the
// faces whose normal points against the light (m_modelDirection) are the ones the cap is made of.
static inline NiPoint3 FaceNormal(const NiPoint3& p0, const NiPoint3& p1, const NiPoint3& p2) {
    return (p2 - p1).Cross(p1 - p0);
}

SceneModelShadow::SceneModelShadow(NiAVObject* node) {
    m_pNode = NiDynamicCast(NiTriBasedGeom, node);
    m_spStencil = new NiStencilProperty;
    m_spStencil->SetStencilOn(true);
    m_spStencil->SetStencilFunction(NiStencilProperty::TEST_ALWAYS);
    m_spStencil->SetStencilPassAction(NiStencilProperty::ACTION_INCREMENT);
    m_spStencil->SetStencilFailAction(NiStencilProperty::ACTION_KEEP);
    m_spStencil->SetStencilPassZFailAction(NiStencilProperty::ACTION_KEEP);
    m_spStencil->SetStencilReference(1);
    m_spStencil->SetDrawMode(NiStencilProperty::DRAW_CCW);
    m_spAlpha = new NiAlphaProperty;
    m_spAlpha->SetAlphaBlending(true);
    m_spAlpha->SetSrcBlendMode(NiAlphaProperty::ALPHA_ZERO);
    m_spAlpha->SetDestBlendMode(NiAlphaProperty::ALPHA_ONE);
    m_spAlpha->SetAlphaTesting(false);
    m_spAlpha->SetNoSorter(true);
    m_spZBuffer = new NiZBufferProperty;
    m_spZBuffer->SetZBufferWrite(false);
    m_unused04 = 2.0f;
    m_bStrips = NiIsKindOf(NiTriStrips, node);
    m_bSkinned = m_pNode->GetSkinInstance() != NULL;
    // Straight down until the model gives its light.
    m_direction = NiPoint3(0.0f, 0.0f, -1.0f);
    m_direction.Unitize();
    m_bDirty = true;
    m_faceNormals = NULL;
    m_faceIndices = NULL;
    m_pDeformedVertices = NULL;
    m_pDeformedNormals = NULL;
    m_capIndices = NULL;
    if (!m_bSkinned) {
        if (m_bStrips) {
            BuildStripFaces();
        } else {
            BuildFaceNormals();
        }
    }
    m_spVolume = NULL;
}

SceneModelShadow::~SceneModelShadow() {
    m_spVolume = NULL;
    m_spStencil = NULL;
    m_spAlpha = NULL;
    m_spZBuffer = NULL;
    if (m_faceNormals != NULL) {
        FreeShadowArray(m_faceNormals);
        m_faceNormals = NULL;
    }
    if (m_faceIndices != NULL) {
        FreeShadowArray(m_faceIndices);
        m_faceIndices = NULL;
    }
    if (m_pDeformedVertices != NULL) {
        FreeShadowArray(m_pDeformedVertices);
        m_pDeformedVertices = NULL;
    }
    if (m_pDeformedNormals != NULL) {
        FreeShadowArray(m_pDeformedNormals);
        m_pDeformedNormals = NULL;
    }
}

void SceneModelShadow::Render(NiCamera* camera) {
    NiMatrix3 rotate = m_pNode->GetWorldRotate();
    m_modelDirection = m_direction * rotate;
    if (m_bDirty) {
        if (m_bStrips) {
            FindStripSilhouette();
        } else if (m_bSkinned) {
            FindSkinnedSilhouette();
        } else {
            FindSilhouette();
        }
        BuildVolume();
        m_bDirty = false;
    } else {
        m_spVolume->SetTranslate(m_pNode->GetWorldTranslate());
        m_spVolume->SetScale(NiAbs(m_pNode->GetWorldScale()));
        m_spVolume->Update(0.0f, true);
    }
    if (m_edgeCount != 0) {
        m_spVolume->Display(camera);
        m_spStencil->SetStencilFunction(NiStencilProperty::TEST_ALWAYS);
        m_spStencil->SetStencilPassAction(NiStencilProperty::ACTION_DECREMENT);
        m_spStencil->SetStencilFailAction(NiStencilProperty::ACTION_KEEP);
        m_spStencil->SetStencilPassZFailAction(NiStencilProperty::ACTION_KEEP);
        m_spStencil->SetDrawMode(NiStencilProperty::DRAW_CW);
        m_spVolume->Display(camera);
        m_spStencil->SetStencilFunction(NiStencilProperty::TEST_ALWAYS);
        m_spStencil->SetStencilPassAction(NiStencilProperty::ACTION_INCREMENT);
        m_spStencil->SetStencilFailAction(NiStencilProperty::ACTION_KEEP);
        m_spStencil->SetStencilPassZFailAction(NiStencilProperty::ACTION_KEEP);
        m_spStencil->SetDrawMode(NiStencilProperty::DRAW_CCW);
    }
}

void SceneModelShadow::FindSilhouette() {
    NiTriShapeData* data = static_cast<NiTriShapeData*>(m_pNode->GetModelData());
    unsigned int triangles = data->GetTriangleCount();
    const unsigned short* triangle = data->GetTriList();
    m_edges = new ShadowEdge[triangles * 3];
    m_edgeCount = 0;
    m_capIndexCount = 0;
    m_capIndices = new unsigned short[triangles * 3];
    for (unsigned int i = 0; i < triangles; i++, triangle += 3) {
        unsigned short i0 = triangle[0];
        unsigned short i1 = triangle[1];
        unsigned short i2 = triangle[2];
        if (m_faceNormals[i] * m_modelDirection < 0.0f) {
            m_capIndices[m_capIndexCount++] = i0;
            m_capIndices[m_capIndexCount++] = i1;
            m_capIndices[m_capIndexCount++] = i2;
        } else {
            ToggleEdge(i0, i1);
            ToggleEdge(i1, i2);
            ToggleEdge(i2, i0);
        }
    }
}

void SceneModelShadow::FindSkinnedSilhouette() {
    NiTriShapeData* data = static_cast<NiTriShapeData*>(m_pNode->GetModelData());
    const NiPoint3* vertices = data->GetVertices();
    const unsigned short* triangle = data->GetTriList();
    unsigned int triangles = data->GetTriangleCount();
    unsigned int vertexCount = data->GetVertexCount();
    if (m_bSkinned) {
        if (m_pDeformedVertices == NULL) {
            m_pDeformedVertices = new NiPoint3[vertexCount];
            m_pDeformedNormals = new NiPoint3[vertexCount];
        }
        m_pNode->GetSkinInstance()->Deform(vertices, data->GetNormals(), vertexCount, m_pDeformedVertices,
                                           m_pDeformedNormals, NULL, NULL, sizeof(NiPoint3));
        vertices = m_pDeformedVertices;
    }
    m_edges = new ShadowEdge[triangles * 3];
    m_edgeCount = 0;
    m_capIndexCount = 0;
    m_capIndices = new unsigned short[triangles * 3];
    for (unsigned int i = 0; i < triangles; i++, triangle += 3) {
        unsigned short i0 = triangle[0];
        unsigned short i1 = triangle[1];
        unsigned short i2 = triangle[2];
        if (FaceNormal(vertices[i0], vertices[i1], vertices[i2]) * m_modelDirection < 0.0f) {
            m_capIndices[m_capIndexCount++] = i0;
            m_capIndices[m_capIndexCount++] = i1;
            m_capIndices[m_capIndexCount++] = i2;
        } else {
            ToggleEdge(i0, i1);
            ToggleEdge(i1, i2);
            ToggleEdge(i2, i0);
        }
    }
}

void SceneModelShadow::FindStripSilhouette() {
    if (m_pNode->GetModelData()->GetVertices() == NULL) {
        return;
    }
    m_edges = new ShadowEdge[m_faceCount * 3];
    m_edgeCount = 0;
    m_capIndexCount = 0;
    m_capIndices = new unsigned short[m_faceCount * 3];
    for (unsigned int i = 0; i < m_faceCount; i++) {
        const unsigned short* face = &m_faceIndices[i * 3];
        if (m_faceNormals[i] * m_modelDirection < 0.0f) {
            m_capIndices[m_capIndexCount++] = face[0];
            m_capIndices[m_capIndexCount++] = face[1];
            m_capIndices[m_capIndexCount++] = face[2];
        } else {
            ToggleEdge(face[0], face[1]);
            ToggleEdge(face[1], face[2]);
            ToggleEdge(face[2], face[0]);
        }
    }
}

void SceneModelShadow::BuildVolume() {
    NiPoint3* vertices = m_pNode->GetModelData()->GetVertices();
    if (vertices == NULL) {
        return;
    }
    if (m_bSkinned) {
        vertices = m_pDeformedVertices;
    }
    // The far point, two for each edge and the cap's.
    unsigned int volumeVertices = m_capIndexCount + m_edgeCount * 2 + 1;
    m_volumeVertexCount = 0;
    m_volumeTriangleCount = (unsigned short)(m_capIndexCount / 3 + m_edgeCount);
    bool created = false;
    NiTriShape* volume = m_spVolume;
    if (volume == NULL || volume->GetModelData()->GetVertexCount() < volumeVertices ||
        static_cast<NiTriShapeData*>(volume->GetModelData())->GetTriListLength() <
            (unsigned int)(m_volumeTriangleCount * 3)) {
        created = true;
        m_pVolumeVertices = new NiPoint3[volumeVertices];
        m_pVolumeTriangles = new unsigned short[m_volumeTriangleCount * 3];
    } else {
        NiTriShapeData* data = static_cast<NiTriShapeData*>(volume->GetModelData());
        m_pVolumeVertices = data->GetVertices();
        m_pVolumeTriangles = data->GetTriList();
    }
    m_modelDirection *= SHADOW_EXTRUSION;
    unsigned short index = 0;
    if (m_edgeCount != 0) {
        m_pVolumeVertices[m_volumeVertexCount] = m_modelDirection + vertices[m_edges[0].from];
        m_volumeVertexCount++;
    }
    // Each edge with the far point (vertex 0).
    for (unsigned int i = 0; i < m_edgeCount; i++) {
        m_pVolumeTriangles[index++] = (unsigned short)(m_volumeVertexCount + 1);
        m_pVolumeTriangles[index++] = (unsigned short)m_volumeVertexCount;
        m_pVolumeTriangles[index++] = 0;
        m_pVolumeVertices[m_volumeVertexCount++] = vertices[m_edges[i].from];
        m_pVolumeVertices[m_volumeVertexCount++] = vertices[m_edges[i].to];
    }
    for (unsigned int i = 0; i < m_capIndexCount; i += 3) {
        m_pVolumeTriangles[index++] = (unsigned short)(m_volumeVertexCount + 2);
        m_pVolumeTriangles[index++] = (unsigned short)(m_volumeVertexCount + 1);
        m_pVolumeTriangles[index++] = (unsigned short)m_volumeVertexCount;
        m_pVolumeVertices[m_volumeVertexCount++] = vertices[m_capIndices[i]];
        m_pVolumeVertices[m_volumeVertexCount++] = vertices[m_capIndices[i + 1]];
        m_pVolumeVertices[m_volumeVertexCount++] = vertices[m_capIndices[i + 2]];
    }
    if (m_edges != NULL) {
        delete[] m_edges;
        m_edges = NULL;
    }
    if (m_capIndices != NULL) {
        delete[] m_capIndices;
        m_capIndices = NULL;
    }
    if (created) {
        NiTriShapeDynamicData* data = new NiTriShapeDynamicData(
            (unsigned short)m_volumeVertexCount, m_pVolumeVertices, NULL, NULL, NULL, 0,
            NiGeometryData::NBT_METHOD_NONE, m_volumeTriangleCount, m_pVolumeTriangles,
            (unsigned short)m_volumeVertexCount, m_volumeTriangleCount);
        m_spVolume = new NiTriShape(data);
        m_spVolume->AttachProperty(m_spStencil);
        m_spVolume->AttachProperty(m_spAlpha);
        m_spVolume->AttachProperty(m_spZBuffer);
        m_spVolume->UpdateProperties();
        m_spVolume->UpdateEffects();
        m_spVolume->GetModelData()->GetBound().SetCenterAndRadius(NiPoint3::ZERO, SHADOW_EXTRUSION);
    } else {
        NiTriShapeDynamicData* data = static_cast<NiTriShapeDynamicData*>(volume->GetModelData());
        data->SetActiveVertexCount((unsigned short)m_volumeVertexCount);
        data->SetActiveTriangleCount(m_volumeTriangleCount);
        data->MarkAsChanged(NiGeometryData::VERTEX_MASK);
        data->MarkAsChanged(NiTriBasedGeomData::TRIANGLE_INDEX_MASK | NiTriBasedGeomData::TRIANGLE_COUNT_MASK);
    }
    m_spVolume->SetScale(NiAbs(m_pNode->GetWorldScale()));
    m_spVolume->SetRotate(m_pNode->GetWorldRotate());
    m_spVolume->SetTranslate(m_pNode->GetWorldTranslate());
    m_spVolume->Update(0.0f, true);
}

void SceneModelShadow::ToggleEdge(ShadowVertexIndex from, ShadowVertexIndex to) {
    unsigned int count = m_edgeCount;
    for (unsigned int i = 0; i < m_edgeCount; i++) {
        const ShadowEdge& edge = m_edges[i];
        if ((edge.from == from && edge.to == to) || (edge.from == to && edge.to == from)) {
            if (count > 1) {
                m_edges[i] = m_edges[count - 1];
            }
            m_edgeCount--;
            return;
        }
    }
    m_edges[m_edgeCount].from = from;
    m_edges[m_edgeCount].to = to;
    m_edgeCount++;
}

void SceneModelShadow::BuildFaceNormals() {
    NiTriShapeData* data = static_cast<NiTriShapeData*>(m_pNode->GetModelData());
    const NiPoint3* vertices = data->GetVertices();
    const unsigned short* triangle = data->GetTriList();
    unsigned int triangles = data->GetTriangleCount();
    NiPoint3* normals = new NiPoint3[triangles];
    for (unsigned int i = 0; i < triangles; i++, triangle += 3) {
        normals[i] = FaceNormal(vertices[triangle[0]], vertices[triangle[1]], vertices[triangle[2]]);
    }
    m_faceNormals = new NiPoint3[triangles];
    memcpy(m_faceNormals, normals, triangles * sizeof(NiPoint3));
    FreeShadowArray(normals);
}

void SceneModelShadow::BuildStripFaces() {
    NiTriStripsData* data = static_cast<NiTriStripsData*>(m_pNode->GetModelData());
    const NiPoint3* vertices = data->GetVertices();
    if (vertices == NULL) {
        return;
    }
    const unsigned short* strip = data->GetStripLists();
    unsigned int triangles = data->GetStripLengths()[0] - 2;
    m_faceCount = 0;
    NiPoint3* normals = new NiPoint3[triangles];
    unsigned short* faces = new unsigned short[triangles * 3];
    unsigned short position = 0;
    bool even = true;
    for (unsigned int t = 0; t < triangles; t++) {
        unsigned short a;
        unsigned short b;
        unsigned short c;
        if (even) {
            a = strip[position];
            b = strip[position + 1];
            c = strip[position + 2];
            position += 2;
        } else {
            // Every second triangle of a strip turns the other way.
            a = strip[position];
            b = strip[position - 1];
            c = strip[position + 1];
        }
        even = !even;
        if (a != b && b != c && c != a) {
            normals[m_faceCount] = FaceNormal(vertices[a], vertices[b], vertices[c]);
            faces[m_faceCount * 3] = a;
            faces[m_faceCount * 3 + 1] = b;
            faces[m_faceCount * 3 + 2] = c;
            m_faceCount++;
        }
    }
    m_faceNormals = new NiPoint3[m_faceCount];
    memcpy(m_faceNormals, normals, m_faceCount * sizeof(NiPoint3));
    m_faceIndices = new unsigned short[m_faceCount * 3];
    memcpy(m_faceIndices, faces, m_faceCount * 3 * sizeof(unsigned short));
    FreeShadowArray(normals);
    FreeShadowArray(faces);
}
