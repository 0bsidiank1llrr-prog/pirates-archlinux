#include "render/FTrail.h"

#include <string.h>

#include "render/Renderer.h"

// The list's first size and its growth.
static const unsigned int TRAIL_LIST_GROWTH = 10;

TrailList* g_pTrailList;

template <class T> static inline T Lerp(const T& from, const T& to, float f) {
    return (to - from) * f + from;
}

__declspec(noinline) NiPoint3 FTrail::CatmullRom(const NiPoint3& p0, const NiPoint3& p1, const NiPoint3& p2,
                                                const NiPoint3& p3, float t) {
    float t2 = t * t;
    float t3 = t * t2;
    return (p1 * 2.0f + (-p0 + p2) * t + (p0 * 2.0f - p1 * 5.0f + p2 * 4.0f - p3) * t2 +
            (-p0 + p1 * 3.0f - p2 * 3.0f + p3) * t3) * 0.5f;
}

FTrail::FTrail(NiAVObject* top, NiAVObject* bottom, const char* texture) {
    m_pBottom = bottom;
    m_pTop = top;
    m_bOn = false;
    m_spGeometry = NULL;
    m_spTexture = NULL;
    m_startColor = NiColorA(1.0f, 1.0f, 1.0f, 1.0f);
    m_pTexturePath = texture;
    m_endColor = NiColorA(1.0f, 1.0f, 1.0f, 0.0f);
    m_maxTriangles = 0;
    m_maxVertices = 0;
    m_lastTime = 0.0f;
    SetLifetime(0.1f);

    m_spStencil = new NiStencilProperty;
    m_spStencil->SetStencilOn(false);
    m_spStencil->SetDrawMode(NiStencilProperty::DRAW_BOTH);

    m_spAlpha = new NiAlphaProperty;
    m_spAlpha->SetAlphaBlending(true);
    m_spAlpha->SetSrcBlendMode(NiAlphaProperty::ALPHA_SRCALPHA);
    m_spAlpha->SetDestBlendMode(NiAlphaProperty::ALPHA_INVSRCALPHA);
    m_spAlpha->SetAlphaTesting(false);
    m_spAlpha->SetNoSorter(true);

    m_spZBuffer = new NiZBufferProperty;
    m_spZBuffer->SetZBufferTest(true);
    m_spZBuffer->SetZBufferWrite(false);

    m_spVertexColor = new NiVertexColorProperty;
    m_spVertexColor->SetSourceMode(NiVertexColorProperty::SOURCE_EMISSIVE);
    m_spVertexColor->SetLightingMode(NiVertexColorProperty::LIGHTING_E);

    NiTexture::FormatPrefs prefs;
    prefs.m_ePixelLayout = NiTexture::FormatPrefs::COMPRESSED;
    prefs.m_eMipMapped = NiTexture::FormatPrefs::YES;
    prefs.m_eAlphaFmt = NiTexture::FormatPrefs::SMOOTH;
    m_spTexture = LoadTexture(m_pTexturePath, &prefs);

    m_spTexturing = new NiTexturingProperty;
    m_spTexturing->SetBaseTexture(m_spTexture);
    m_spTexturing->SetBaseClampMode(NiTexturingProperty::CLAMP_S_CLAMP_T);
    m_spTexturing->SetApplyMode(NiTexturingProperty::APPLY_HILIGHT);
    m_spTexturing->SetBaseFilterMode(NiTexturingProperty::FILTER_TRILERP);
    m_spTexturing->SetBaseTextureIndex(0);
}

FTrail::~FTrail() {
    m_pTop = NULL;
    m_pBottom = NULL;
    ReleaseGeometry();
    m_spTexture = NULL;
    m_spTexturing = NULL;
    m_spStencil = NULL;
    m_spAlpha = NULL;
    m_spZBuffer = NULL;
    m_spVertexColor = NULL;
    m_spGeometry = NULL;
    m_bOn = false;
}

void FTrail::AddSegment(int segment, const NiPoint3& bottom, const NiPoint3& top, NiPoint3* vertices,
                        NiColorA* colors, NiPoint2* uvs) {
    int first = segment * TRAIL_STEPS;
    for (int k = 0; k < TRAIL_STEPS; k++) {
        int i = first + k;
        vertices[i * 2] = bottom;
        vertices[i * 2 + 1] = top;
        colors[i * 2] = m_startColor;
        colors[i * 2 + 1] = m_startColor;
        uvs[i * 2] = NiPoint2(0.0f, 1.0f);
        uvs[i * 2 + 1] = NiPoint2(0.0f, 0.0f);
        m_pAges[i] = 0.0f;
    }

    // The previous segment's in-between pairs: colours, texture and age from its first pair to this one's.
    if (segment != 0) {
        int previous = first - TRAIL_STEPS;
        NiColorA topColor = colors[previous * 2 + 1];
        NiColorA bottomColor = colors[previous * 2];
        NiPoint2 topUV = uvs[previous * 2 + 1];
        NiPoint2 bottomUV = uvs[previous * 2];
        float age = m_pAges[previous];
        NiPoint2 topTargetUV(0.0f, 0.0f);
        NiPoint2 bottomTargetUV(0.0f, 1.0f);
        for (int k = 1; k < TRAIL_STEPS; k++) {
            float f = k * (1.0f / TRAIL_STEPS);
            int i = previous + k;
            colors[i * 2 + 1] = Lerp(topColor, m_startColor, f);
            colors[i * 2] = Lerp(bottomColor, m_startColor, f);
            uvs[i * 2 + 1] = Lerp(topUV, topTargetUV, f);
            uvs[i * 2] = Lerp(bottomUV, bottomTargetUV, f);
            m_pAges[i] = -age * f + age;
        }
    }

    // The two segments before this one: their in-between pairs on the curve through the first pairs around them.
    for (int s = segment - 2; s < segment; s++) {
        if (s >= 0) {
            int s0 = s - 1 > 0 ? s - 1 : 0;
            int s2 = s + 1 < segment ? s + 1 : segment;
            int s3 = s + 2 < segment ? s + 2 : segment;
            for (int k = 1; k < TRAIL_STEPS; k++) {
                float t = k * (1.0f / TRAIL_STEPS);
                int i = s * TRAIL_STEPS + k;
                vertices[i * 2] = CatmullRom(vertices[s0 * TRAIL_SEGMENT_VERTICES], vertices[s * TRAIL_SEGMENT_VERTICES],
                                             vertices[s2 * TRAIL_SEGMENT_VERTICES],
                                             vertices[s3 * TRAIL_SEGMENT_VERTICES], t);
                vertices[i * 2 + 1] = CatmullRom(vertices[s0 * TRAIL_SEGMENT_VERTICES + 1],
                                                 vertices[s * TRAIL_SEGMENT_VERTICES + 1],
                                                 vertices[s2 * TRAIL_SEGMENT_VERTICES + 1],
                                                 vertices[s3 * TRAIL_SEGMENT_VERTICES + 1], t);
            }
        }
    }
}

void FTrail::Fade(float elapsed, int count, NiColorA* colors, NiPoint2* uvs) {
    NiPoint2 bottomEndUV(1.0f, 1.0f);
    NiPoint2 bottomStartUV(0.0f, 1.0f);
    NiPoint2 topEndUV(1.0f, 0.0f);
    NiPoint2 topStartUV(0.0f, 0.0f);
    for (int s = count - 1; s >= 0; s--) {
        for (int k = 0; k < TRAIL_STEPS; k++) {
            int i = s * TRAIL_STEPS + k;
            float age = elapsed + m_pAges[i];
            if (age > m_lifetime) {
                age = m_lifetime;
            }
            m_pAges[i] = age;
            float f = age / m_lifetime;
            uvs[i * 2] = Lerp(bottomStartUV, bottomEndUV, f);
            uvs[i * 2 + 1] = Lerp(topStartUV, topEndUV, f);
            colors[i * 2] = Lerp(m_startColor, m_endColor, f);
            colors[i * 2 + 1] = Lerp(m_startColor, m_endColor, f);
        }
    }
}

// Drops the faded segments at the old end (keeping one, and at least two segments) once there are five of them;
// returns the triangle count of the segments left.
int FTrail::Trim(int count, NiPoint3* vertices, NiColorA* colors, NiPoint2* uvs) {
    for (int first = 0; first < count; first++) {
        if (m_pAges[first * TRAIL_STEPS + TRAIL_STEPS - 1] < m_lifetime) {
            first--;
            if (first >= 5) {
                int kept = count - first;
                if (kept < 2) {
                    kept = 2;
                    first = count - 2;
                }
                memmove(m_pAges, m_pAges + first * TRAIL_STEPS, kept * TRAIL_STEPS * sizeof(float));
                memmove(vertices, vertices + first * TRAIL_SEGMENT_VERTICES,
                        kept * TRAIL_SEGMENT_VERTICES * sizeof(NiPoint3));
                memmove(colors, colors + first * TRAIL_SEGMENT_VERTICES,
                        kept * TRAIL_SEGMENT_VERTICES * sizeof(NiColorA));
                memmove(uvs, uvs + first * TRAIL_SEGMENT_VERTICES, kept * TRAIL_SEGMENT_VERTICES * sizeof(NiPoint2));
                return kept * 2 - 2;
            }
            break;
        }
    }
    return count * 2 - 2;
}

bool FTrail::Update(float time) {
    bool faded = false;
    if (m_spGeometry == NULL) {
        return faded;
    }
    float elapsed = time - m_lastTime;
    if (elapsed == 0.0f) {
        return faded;
    }
    m_lastTime = time;
    NiGeometryData* model = m_spGeometry->GetModelData();
    NiTriStripsData* data = NiDynamicCast(NiTriStripsData, model);
    NiPoint3 top = m_pTop->GetWorldTranslate();
    NiPoint3 bottom = m_pBottom->GetWorldTranslate();
    if (data == NULL) {
        return faded;
    }
    NiPoint3* vertices = model->GetVertices();
    NiColorA* colors = model->GetColors();
    NiPoint2* uvs = model->GetTextures();
    unsigned short triangles = data->GetTriangleCount();
    unsigned short segment = triangles / 2 + 1;
    if (triangles + 2 < m_maxTriangles && m_bOn) {
        if (triangles == 0) {
            elapsed = 0.0f;
            AddSegment(0, bottom, top, vertices, colors, uvs);
            segment = 1;
        }
        AddSegment(segment, bottom, top, vertices, colors, uvs);
    }
    Fade(elapsed, segment, colors, uvs);
    triangles = Trim(segment + 1, vertices, colors, uvs);
    if (m_pAges[triangles / 2 * TRAIL_STEPS + TRAIL_STEPS - 1] == m_lifetime) {
        faded = true;
    }
    data->SetTriangleCount(triangles);
    m_spGeometry->SetAppCulled(triangles == 0);
    data->SetData((triangles * 3 + 6) * 2, vertices, NULL, colors, uvs, 1, NiGeometryData::NBT_METHOD_NONE);
    data->MarkAsChanged(NiGeometryData::DIRTY_MASK);
    m_spGeometry->UpdateProperties();
    m_spGeometry->UpdateEffects();
    m_spGeometry->Update(0.0f, true);
    return faded;
}

void FTrail::CreateGeometry() {
    if (m_spGeometry == NULL) {
        NiPoint3* vertices = (new TrailSegment<NiPoint3>[m_maxVertices])->v;
        NiColorA* colors = (new TrailSegment<NiColorA>[m_maxVertices])->v;
        NiPoint2* uvs = (new TrailSegment<NiPoint2>[m_maxVertices])->v;
        m_pAges = new float[m_maxVertices * TRAIL_STEPS];
        memset(m_pAges, 0, m_maxVertices * TRAIL_STEPS * sizeof(float));
        m_spGeometry = new NiTriStrips(m_maxVertices, vertices, NULL, colors, uvs, 0, NiGeometryData::NBT_METHOD_NONE,
                                       0, 0, NULL, NULL);
        NiTriStripsData* data = NiDynamicCast(NiTriStripsData, m_spGeometry->GetModelData());
        if (data != NULL) {
            data->SetTriangleCount(0);
            m_spGeometry->SetAppCulled(true);
        }
        m_spGeometry->SetName("FTrail");
        m_spGeometry->AttachProperty(m_spStencil);
        m_spGeometry->AttachProperty(m_spAlpha);
        m_spGeometry->AttachProperty(m_spZBuffer);
        m_spGeometry->AttachProperty(m_spVertexColor);
        m_spGeometry->AttachProperty(m_spTexturing);
        m_spGeometry->UpdateProperties();
        m_spGeometry->UpdateEffects();
        m_spGeometry->Update(0.0f, true);
    }
}

void FTrail::Start() {
    if (m_bOn) {
        return;
    }
    m_bOn = true;
    if (m_spGeometry == NULL) {
        CreateGeometry();
        if (m_spGeometry == NULL) {
            return;
        }
    }
    NiTriStripsData* data = NiDynamicCast(NiTriStripsData, m_spGeometry->GetModelData());
    if (data != NULL) {
        data->SetTriangleCount(0);
        m_spGeometry->SetAppCulled(true);
    }
}

void FTrail::SetLifetime(float lifetime) {
    m_lifetime = lifetime;
    m_maxTriangles = ((int)(lifetime + 1.0f) + 1) * TRAIL_TRIANGLES_PER_SECOND;
    m_maxVertices = m_maxTriangles * 2 + 2;
    if (m_spGeometry != NULL) {
        ReleaseGeometry();
        CreateGeometry();
    }
}

void TrailList::Add(FTrail* trail) {
    Remove(trail);
    m_pTrails->Add(trail);
    NiAVObjectPtr spGeometry(trail->m_spGeometry);
    m_spNode->AttachChild(spGeometry, true);
}

void TrailList::Remove(FTrail* trail) {
    {
        NiAVObjectPtr spGeometry(trail->m_spGeometry);
        m_spNode->DetachChild(spGeometry);
    }
    unsigned int index = (unsigned int)-1;
    for (unsigned int i = 0; i < m_pTrails->GetAllocatedSize(); i++) {
        if (m_pTrails->GetAt(i) == trail) {
            index = i;
            break;
        }
    }
    m_pTrails->RemoveAtAndFill(index);
}

TrailList::TrailList() {
    m_pTrails = new NiTArray<FTrail*>(TRAIL_LIST_GROWTH, TRAIL_LIST_GROWTH);
    m_spNode = new NiNode;
}

void TrailList::Update(float time) {
    for (unsigned int i = 0; i < m_pTrails->GetEffectiveSize(); i++) {
        FTrail* trail = m_pTrails->GetAt(i);
        if (trail != NULL && trail->Update(time)) {
            Remove(trail);
            trail->ReleaseGeometry();
        }
    }
}
