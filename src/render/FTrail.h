#ifndef RENDER_FTRAIL_H
#define RENDER_FTRAIL_H

#include <NiMain.h>

// A trail behind a moving pair of nodes (SceneModel::m_pTrail: the sword trail between the sword model's
// "fx_dummy_trail_top" and "fx_dummy_trail_bottom"). While it is on, each update lays a segment at the nodes'
// positions and smooths the two before it along a Catmull-Rom curve; every segment fades from the start colour and
// texture column to the end ones over the lifetime, and the faded segments at the old end are dropped.
//
// A segment is TRAIL_STEPS (bottom, top) vertex pairs: the first at the nodes, the others filled in between the
// segment and the next one when that is laid. The geometry's triangle count counts two per segment (one pair's
// worth), not two per pair.

enum {
    TRAIL_STEPS = 6,
    TRAIL_SEGMENT_VERTICES = TRAIL_STEPS * 2,
    TRAIL_TRIANGLES_PER_SECOND = 720,   // the triangle budget per second of lifetime (plus one second)
};

// The element the trail's vertex arrays are allocated in (one segment's worth of one attribute).
template <class T> struct TrailSegment {
    T v[TRAIL_SEGMENT_VERTICES];
};

class FTrail {
public:
    // The trail between the two nodes, drawn with the texture (a path; the trail keeps the pointer).
    FTrail(NiAVObject* top, NiAVObject* bottom, const char* texture);
    ~FTrail();

    // How long a segment takes to fade, in seconds; sizes the geometry, and remakes it if there is one.
    void SetLifetime(float lifetime);
    // Makes the geometry when there is none (empty and culled).
    void CreateGeometry();
    // Switches the trail on, unless it is on: starts it empty, making the geometry when there is none.
    void Start();
    // Ages, fades and drops segments to the time (and lays a new one while on); true when the newest segment has
    // fully faded.
    bool Update(float time);

    void ReleaseGeometry() {
        if (m_spGeometry != NULL) {
            m_spGeometry = NULL;
            if (m_pAges != NULL) {
#ifdef PIRATES_BUGFIX
                // made with new[]
                delete[] m_pAges;
#else
                delete m_pAges;
#endif
                m_pAges = NULL;
            }
        }
    }

    // The point at t in [0, 1] between p1 and p2 of the Catmull-Rom spline through p0..p3.
    static NiPoint3 CatmullRom(const NiPoint3& p0, const NiPoint3& p1, const NiPoint3& p2, const NiPoint3& p3,
                               float t);
    void AddSegment(int segment, const NiPoint3& bottom, const NiPoint3& top, NiPoint3* vertices, NiColorA* colors,
                    NiPoint2* uvs);
    void Fade(float elapsed, int count, NiColorA* colors, NiPoint2* uvs);
    int Trim(int count, NiPoint3* vertices, NiColorA* colors, NiPoint2* uvs);

    NiTriStripsPtr m_spGeometry;                // named "FTrail"
    NiStencilPropertyPtr m_spStencil;
    NiAlphaPropertyPtr m_spAlpha;
    NiZBufferPropertyPtr m_spZBuffer;
    NiVertexColorPropertyPtr m_spVertexColor;
    NiTexturingPropertyPtr m_spTexturing;
    bool m_bOn;                                 // laying segments
    NiAVObject* m_pTop;
    NiAVObject* m_pBottom;
    float* m_pAges;                             // per vertex pair, seconds, up to m_lifetime
    NiTexturePtr m_spTexture;
    const char* m_pTexturePath;
    NiColorA m_startColor;
    NiColorA m_endColor;
    float m_lastTime;
    float m_lifetime;
    int m_maxVertices;                          // the geometry's vertex count; the arrays hold this many segments
    int m_maxTriangles;
};

// The trails being drawn (the duel's sword trails): their geometry hangs under one node the frame draws, and each
// frame updates them. A trail stays listed until it has faded; the list does not own the trails.
class TrailList {
public:
    TrailList();
    ~TrailList() {
        if (m_pTrails != NULL) {
            delete m_pTrails;
            m_pTrails = NULL;
        }
        m_spNode = NULL;
    }

    // Lists the trail (once) and hangs its geometry under the node.
    void Add(FTrail* trail);
    // Takes the trail's geometry off the node and the trail off the list.
    void Remove(FTrail* trail);
    // Updates every trail to the time; one that has faded is taken off and loses its geometry.
    void Update(float time);

    NiTArray<FTrail*>* m_pTrails;
    NiNodePtr m_spNode;
};

extern TrailList* g_pTrailList;

#endif
