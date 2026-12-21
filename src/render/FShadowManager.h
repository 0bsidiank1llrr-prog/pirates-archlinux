#ifndef RENDER_FSHADOWMANAGER_H
#define RENDER_FSHADOWMANAGER_H

#include <string.h>

#include <NiAlphaProperty.h>
#include <NiCamera.h>
#include <NiColor.h>
#include <NiPoint3.h>
#include <NiRenderedTexture.h>
#include <NiScreenPolygon.h>
#include <NiStencilProperty.h>
#include <NiTArray.h>
#include <NiTexturingProperty.h>
#include <NiTriShape.h>
#include <NiZBufferProperty.h>

#include "game/GameGlobals.h"
#include "game/GameTypes.h"

class NiPoint2;
class NiTriBasedGeom;

#ifdef PIRATES_BUGFIX
typedef unsigned short ShadowVertexIndex;
#else
// A vertex index past 32767 is read as negative (BuildVolume).
typedef short ShadowVertexIndex;
#endif

// An edge of the silhouette: two vertices of the geometry.
struct ShadowEdge {
    ShadowVertexIndex from;
    ShadowVertexIndex to;
};

// One shadow of a scene model (SceneModel::m_pShadows): a shadow volume cast from one piece of geometry along the
// light's direction, drawn into the stencil buffer (z-pass: its front faces increment, its back faces decrement).
// The volume is the geometry's triangles that face the light (the cap) and, from each edge of the silhouette of the
// ones that face away, a triangle to one point extruded far along the light.
struct SceneModelShadow {
    explicit SceneModelShadow(NiAVObject* node);
    ~SceneModelShadow();

    // Rebuilds the volume when it is dirty, else moves it to the geometry, and draws it into the stencil buffer.
    void Render(NiCamera* camera);

    // Sorts the triangles: those facing the light go to the cap, the edges of the others to the silhouette. One for
    // each kind of geometry: a list with its face normals, a skinned list (normals of the deformed triangles), strips.
    void FindSilhouette();
    void FindSkinnedSilhouette();
    void FindStripSilhouette();
    // Adds the edge to the silhouette, or takes it off when it is there already (either way round): an edge two
    // triangles facing away share is not on the silhouette.
    void ToggleEdge(ShadowVertexIndex from, ShadowVertexIndex to);
    // Makes the volume from the cap and the silhouette (reusing its data when it is large enough), places it on the
    // geometry, and frees both lists.
    void BuildVolume();
    // The face normals of a list (unskinned), once.
    void BuildFaceNormals();
    // The first strip's triangles, degenerate ones left out, and their normals, once.
    void BuildStripFaces();

    bool m_bDirty;    // the volume is rebuilt before it is drawn next
    bool m_bStrips;   // the geometry is a NiTriStrips
    bool m_bSkinned;  // the geometry has a skin instance: rebuilt every frame
    float m_unused04;  // 2 from the constructor, 0.5 from SceneModel::AddShadows; nothing reads it
    NiTriBasedGeom* m_pNode;  // the geometry the shadow is cast from (NULL unless it is a NiTriBasedGeom)
    unsigned int m_edgeCount;
    ShadowEdge* m_edges;            // the silhouette, room for three per triangle; freed by BuildVolume
    NiPoint3 m_direction;           // the light's direction in the world, unit length
    // m_direction in the geometry's model space (Render); once the volume is built, times the extrusion
    NiPoint3 m_modelDirection;
    NiPoint3* m_pDeformedVertices;  // the skinned geometry's vertices and normals this frame
    NiPoint3* m_pDeformedNormals;
    unsigned int m_volumeVertexCount;
    unsigned short m_volumeTriangleCount;
    NiPoint3* m_pVolumeVertices;    // the volume's data's arrays
    unsigned short* m_pVolumeTriangles;
    unsigned int m_faceCount;       // strips: the triangles in m_faceIndices
    NiPoint3* m_faceNormals;        // in model space, not unit length; one per triangle
    unsigned short* m_faceIndices;  // strips: three per triangle
    unsigned int m_capIndexCount;
    unsigned short* m_capIndices;   // three per triangle; freed by BuildVolume
    NiTriShapePtr m_spVolume;  // its local rotation is the geometry's world rotation when it was built
    NiStencilPropertyPtr m_spStencil;
    NiAlphaPropertyPtr m_spAlpha;
    NiZBufferPropertyPtr m_spZBuffer;
};

// The shadow manager (FShadowManager::Render names the class): the scene models' shadow volumes are drawn into the
// stencil buffer from the world camera, then one screen-sized polygon in the shadow colour darkens what they marked.
class FShadowManager {
public:
    FShadowManager(NiCamera* camera, const NiColorA& colour);
    ~FShadowManager();

    // Sets the colour the shadows are drawn in (the polygon's material: ambient, diffuse and emissive, and alpha).
    void SetShadowColor(NiColorA colour);
    // Draws the queued shadows. inPaint: the caller is between the renderer's BeginPaint and EndPaint already.
    void Render(bool inPaint);
    // Whether the shadow's geometry has turned more than a degree about any axis since its volume was built (or it
    // must be rebuilt anyway: skinned, or no volume yet).
    bool HasTurned(const SceneModelShadow* shadow) const;
    // Takes the shadow off the queue (the last one takes its place).
    void RemoveShadow(SceneModelShadow* shadow);

    bool m_bDisabled;           // Render does nothing
    bool m_bCameraChanged;      // set when PushCamera / PopCamera give it a camera; every volume is rebuilt
    float m_cosTurnThreshold;   // the cosine of one degree (HasTurned)
    NiCameraPtr m_spCamera;     // the world camera
    NiScreenPolygonPtr m_spPolygon;  // the whole screen, drawn where the stencil buffer is 1 or more
    NiColorA m_shadowColor;
    NiTArray<SceneModelShadow*>* m_pShadows;  // queued for this frame (SceneModel::QueueShadows)
};

// A texture the scene is drawn into (the screen flash's capture, the advanced lighting's passes): either a scene
// with its camera (m_spScene, m_pCamera, set by the owner) or, when there is one, a draw function that renders
// whatever it likes while the texture is the render target.
class RenderTexture {
public:
    typedef void (*DrawFunction)();

    ~RenderTexture();

    // Makes the width x height texture (on failure once more after evicting the managed resources); draw is what
    // Render draws into it.
    void Create(DrawFunction draw, unsigned int width, unsigned int height);
    // Draws into the texture now; a scene is advanced by deltaTime first.
    void Render(float deltaTime);
    NiRenderedTexturePtr GetTexture() {
        return m_spTexture;
    }

    NiRenderedTexturePtr m_spTexture;
    NiAVObjectPtr m_spScene;
    NiCamera* m_pCamera;
    DrawFunction m_draw;
    float m_time;  // the scene's
};

#ifdef PIRATES_MODERN
// The size of a render target a whole frame is captured into (the screen flash's capture, the SNAP pictures): the
// back buffer's, so a capture is shown 1:1; the powers of two that hold it where the renderer requires them
// (CAPS_POW2_TEXT: the device reports D3DPTEXTURECAPS_POW2; engine_changes.md 17), the frame then drawn over the
// whole target and shown scaled. 1024 x 1024 when the device cannot make the size. Vanilla captures into 1024 x 1024
// whatever the screen. Asked when a capture is made, so a resolution change or device reset is picked up by the next.
void GetFrameCaptureSize(unsigned int* width, unsigned int* height);
// The smallest power of two at or above the value (1 for 0).
unsigned int NextPowerOfTwo(unsigned int value);
#endif

// Blurs the rendered texture: copies it into one 2^shift times smaller and back, both with linear filtering.
void BlurRenderedTexture(NiRenderedTexture* texture, unsigned int shift);

// Builds a mesh from quads over a grid of vertices (land/LandBattleGrid's decals, the terrain cells, the entities):
// AddQuad takes the four corners' grid indices, keeps only the vertices the quads use and appends two triangles of a
// list or, with QMB_Strips, the quad to one strip (degenerate triangles join the runs); Create makes the geometry
// from the grid's arrays.
enum eQuadMeshType {
    QMB_List = 0,    // a NiTriShape
    QMB_Strips = 1,  // a NiTriStrips
    QMB_LevelsOfDetail = 2,  // the terrain cells' FTerrainTriShape: a list with room for every level of detail (16
                             // times the strip's indices); Create makes no geometry
};

class QuadMeshBuilder {
public:
    QuadMeshBuilder(unsigned short vertexCount, unsigned int maxTriangles, int type) {
        m_type = type;
        m_vertexCount = vertexCount;
        m_maxTriangles = maxTriangles;
        m_usedVertices = 0;
        m_indexCount = 0;
        m_stripCount = 0;
        m_triangleCount = 0;
        m_pGeometry = NULL;
        m_remap = new int[m_vertexCount];
        memset(m_remap, 0xff, m_vertexCount * sizeof(int));
        m_vertices = new unsigned short[m_vertexCount];
        switch (type) {
            case QMB_List:
                m_indices = new unsigned short[m_maxTriangles * 3];
                m_stripLengths = NULL;
                break;
            case QMB_Strips:
                m_indices = new unsigned short[m_maxTriangles * 2];
                m_stripLengths = new unsigned short[m_maxTriangles / 2];
                break;
            case QMB_LevelsOfDetail:
                m_indices = new unsigned short[m_maxTriangles * 32];
                m_stripLengths = new unsigned short[m_maxTriangles / 2];
                break;
        }
    }
    ~QuadMeshBuilder() {
        if (m_vertices != NULL) {
            delete[] m_vertices;
            m_vertices = NULL;
        }
        if (m_remap != NULL) {
            delete[] m_remap;
            m_remap = NULL;
        }
        if (m_indices != NULL) {
            delete[] m_indices;
            m_indices = NULL;
        }
        if (m_stripLengths != NULL) {
            delete[] m_stripLengths;
            m_stripLengths = NULL;
        }
    }

    // corners: the grid indices of the quad's corners, two along a row, then the two below them. flip: split the
    // quad along the other diagonal (lists only).
    void AddQuad(const unsigned short* corners, bool flip);
    // The geometry over the grid's arrays (gridVertices entries each; uvSets sets of UVs one after the other), also
    // kept in m_pGeometry. textures is not used here; the landscape cells' builders (terrain/FLandscapeCells.h)
    // override Create and take their surface textures from it (the texture table, g_landscapeTextures).
    virtual NiTriBasedGeom* Create(unsigned int gridVertices, const NiPoint3* positions, const NiPoint3* normals,
                                   const NiPoint2* uvs, unsigned int uvSets, NiTexturingPropertyPtr* textures);

    // The output vertex of a grid vertex, given the next one when the grid vertex is not used yet.
    unsigned short UseVertex(unsigned short gridIndex) {
        if (m_remap[gridIndex] == -1) {
            m_remap[gridIndex] = m_usedVertices;
            m_vertices[m_usedVertices] = gridIndex;
            m_usedVertices++;
            return (unsigned short)(m_usedVertices - 1);
        }
        return (unsigned short)m_remap[gridIndex];
    }

    unsigned short m_vertexCount;
    unsigned int m_maxTriangles;
    int* m_remap;                    // the grid index's output vertex, -1 while unused
    unsigned short* m_vertices;      // the output vertex's grid index
    unsigned short* m_indices;
    unsigned short m_usedVertices;
    unsigned short m_indexCount;
    unsigned short m_triangleCount;  // the strip's, degenerate ones included
    unsigned short m_stripCount;
    unsigned short* m_stripLengths;
    unsigned short m_lastQuad[4];    // the last quad's output vertices
    int m_type;                      // eQuadMeshType
    NiTriBasedGeom* m_pGeometry;     // what Create made last
};

#endif
