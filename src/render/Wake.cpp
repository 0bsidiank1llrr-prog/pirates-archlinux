#include "render/Wake.h"

#include "terrain/LandscapeConfig.h"

#include <math.h>
#include <stdarg.h>
#include <stdio.h>

#include "core/IniFile.h"
#include "core/MathUtil.h"
#include "core/Remarks.h"
#include "terrain/FLandscapeCells.h"

const char* g_pirateGraphicsRemarkGroup = "PiratesGraphics";
// Registered when the program starts, as the original's static initialiser does (the id is not used).
static const char* s_pirateGraphicsRemarkGroupId = RegisterRemarkGroup(g_pirateGraphicsRemarkGroup);
float g_wakeCreateTime = 0.05f;
float g_wakeDestroyTime = 1.95f;
float g_wakeTextureScaling = 1000.0f;
float g_wakeCreateDistance = 1.0f;
float g_wakeMaximumWidth = 300.0f;
char g_wakeTexture[512];
bool g_bRenderWaypointLines;
WakeFunction g_wakeFunctions[WAKE_FUNCTION_COUNT] = {{NULL, 1.0f, 0.0f}, {NULL, 1.0f, 0.0f}};
ShipWake* g_shipWakes[SHIP_WAKE_COUNT];

// The ini keys of g_wakeFunctions; each also has <key>Scale and <key>Offset.
static const char* s_wakeFunctionKeys[WAKE_FUNCTION_COUNT] = {"WakeSpreadFunc", "WakeAlphaFunc"};

bool OutputPirateGraphicsRemarksF(int level, const char* format, ...) {
    if (!g_bOutputRemarks || (level != RL_Always && g_remarkLevels == 0)) {
        return false;
    }
    va_list args;
    va_start(args, format);
    return OutputRemarksVF(g_pirateGraphicsRemarkGroup, level, format, args);
}

bool WakeFunction::Load(const char* path, float scale, float offset) {
    NiImageConverter* converter = NiImageConverter::GetImageConverter();
    m_scale = scale;
    m_offset = offset;
    m_spImage = converter->ReadImageFile(path, NULL);
    if (m_spImage == NULL) {
        OutputPirateGraphicsRemarksF(RL_Info, "Could not load wake function image: %s", path);
        return false;
    }
    if (m_spImage->GetPixelFormat().GetBitsPerPixel() != 8) {
        OutputPirateGraphicsRemarksF(RL_Info, "Expecting 8BPP function image: %s", path);
        m_spImage = NULL;
        return false;
    }
    return true;
}

float WakeFunction::SampleNearest(float t) const {
    if (m_spImage == NULL) {
        return m_offset;
    }
    double whole;
    double fraction = modf((float)(m_spImage->GetWidth() - 1) * t, &whole);
    if (fraction >= 0.0) {
        whole += (int)(fraction > 0.5);
    } else {
        whole -= (int)(fraction < -0.5);
    }
    const unsigned char* row = m_spImage->GetPixels();
    return row[X87Ftol(whole)] / 255.0f * m_scale + m_offset;
}

float WakeFunction::Sample(float t) const {
    if (m_spImage == NULL) {
        return m_offset;
    }
    float x = (float)(m_spImage->GetWidth() - 1) * t;
    float below = (float)floor(x);
    float fraction = fmod(x, 1.0f);
    // X87Ftol: ShipWake::Update passes NaN for a wake's first point; the original reads pixel 0 and returns NaN.
    float low = m_spImage->GetPixels()[X87Ftol(below)] * (1.0f - fraction);
#ifdef PIRATES_BUGFIX
    // At t = 1 the pixel after x is one past the end of the row (its weight is 0 there).
    int next = X87Ftol(floor(x) + 1.0f);
    if (next > (int)m_spImage->GetWidth() - 1) {
        next = (int)m_spImage->GetWidth() - 1;
    }
    float high = m_spImage->GetPixels()[next] * fraction;
#else
    float high = m_spImage->GetPixels()[X87Ftol(floor(x) + 1.0f)] * fraction;
#endif
    return (high + low) / 255.0f * m_scale + m_offset;
}

bool LoadWakeSettings(const char* iniPath) {
    IniFile ini;
    ini.Load(iniPath);
    if (!ini.SetGroup("WAKE")) {
        NiMessageBox("Error loading wake .ini file!", "Error", NULL);
        return false;
    }
    ini.GetFloat("WakeCreateTime", &g_wakeCreateTime);
    ini.GetFloat("WakeDestroyTime", &g_wakeDestroyTime);
    ini.GetText("WakeTexture", g_wakeTexture);
    int renderWaypointLines;
    if (ini.GetInt("RenderWaypointLines", &renderWaypointLines)) {
        g_bRenderWaypointLines = renderWaypointLines != 0;
    }
    ini.GetFloat("WakeTextureScaling", &g_wakeTextureScaling);
    ini.GetFloat("WakeCreateDistance", &g_wakeCreateDistance);
    ini.GetFloat("WakeMaximumWidth", &g_wakeMaximumWidth);
    for (unsigned int i = 0; i < WAKE_FUNCTION_COUNT; i++) {
        char path[512];
        char key[512];
        float scale;
        float offset;
        ini.GetText(s_wakeFunctionKeys[i], path);
        sprintf(key, "%sScale", s_wakeFunctionKeys[i]);
        ini.GetFloat(key, &scale);
        sprintf(key, "%sOffset", s_wakeFunctionKeys[i]);
        ini.GetFloat(key, &offset);
        g_wakeFunctions[i].Load(path, scale, offset);
    }
    return true;
}

void DestroyShipWakes() {
    for (int i = 0; i < SHIP_WAKE_COUNT; i++) {
        if (g_shipWakes[i] != NULL) {
            delete g_shipWakes[i];
            g_shipWakes[i] = NULL;
        }
    }
}

void ShutdownWakes() {
    DestroyShipWakes();
    for (int i = 0; i < WAKE_FUNCTION_COUNT; i++) {
        g_wakeFunctions[i].m_spImage = NULL;
    }
}

ShipWake::ShipWake(NiAVObject* ship, float shipScale) {
    NiAVObject* emitter = ship->GetObjectByName("Dummy_Wake");
    if (emitter == NULL) {
        OutputPirateGraphicsRemarksF(RL_Warning, "[Wake] couldn't find \"Dummy_Wake\" node on the ship!");
        emitter = ship;
    }
    m_head = 0;
    NiPoint3 start = emitter->GetWorldTranslate();
    m_shipScale = shipScale;
    m_pointsAdded = 0;
#ifdef PIRATES_BUGFIX
    // Update compares the time with this before anything has set it.
    m_lastTime = 0.0f;
#endif
    unsigned int i;
    for (i = 0; i < WAKE_POINT_COUNT - 1; i++) {
        m_points[i].active = false;
        m_points[i].position = start;
        m_points[i].time = i * g_wakeCreateTime;
        m_points[i].textureV = g_wakeCreateDistance / g_wakeTextureScaling;
    }
    m_points[i].active = false;

    NiPoint3* vertices = new NiPoint3[WAKE_ALLOCATED_VERTICES];
    NiPoint3* normals = new NiPoint3[WAKE_ALLOCATED_VERTICES];
    NiPoint2* textures = new NiPoint2[WAKE_ALLOCATED_VERTICES];
    NiColorA* colors = new NiColorA[WAKE_ALLOCATED_VERTICES];
    for (i = 0; i < WAKE_ALLOCATED_VERTICES; i++) {
        vertices[i] = NiPoint3(0.0f, 0.0f, 0.0f);
        normals[i] = NiPoint3(0.0f, 0.0f, 1.0f);
        textures[i] = NiPoint2((i & 1) ? 1.0f : 0.0f, i * 0.5f);
        colors[i] = NiColorA::WHITE;
    }
    m_pEmitter = emitter;
    m_spGeometry = new NiTriStrips(WAKE_VERTEX_COUNT, vertices, normals, colors, textures, 1,
        NiGeometryData::NBT_METHOD_NONE, 0, 0, NULL, NULL);
    m_spGeometry->SetConsistency(NiGeometryData::VOLATILE);
    m_spGeometry->SetActiveVertexCount(0);

    NiTexturingPropertyPtr spTexturing = new NiTexturingProperty(g_wakeTexture);
    NiVertexColorPropertyPtr spVertexColor = new NiVertexColorProperty;
    NiAlphaPropertyPtr spAlpha = new NiAlphaProperty;
    NiZBufferPropertyPtr spZBuffer = new NiZBufferProperty;
    if (spTexturing->GetBaseMap() == NULL) {
        spTexturing->SetBaseMap(new NiTexturingProperty::Map);
    }
    spTexturing->GetBaseMap()->SetClampMode(NiTexturingProperty::CLAMP_S_WRAP_T);
    if (spTexturing->GetBaseMap() == NULL) {
        spTexturing->SetBaseMap(new NiTexturingProperty::Map);
    }
    spTexturing->GetBaseMap()->SetFilterMode(NiTexturingProperty::FILTER_TRILERP);
    spVertexColor->SetSourceMode(NiVertexColorProperty::SOURCE_AMB_DIFF);
    spVertexColor->SetLightingMode(NiVertexColorProperty::LIGHTING_E_A_D);
    spAlpha->SetAlphaBlending(true);
    spAlpha->SetSrcBlendMode(NiAlphaProperty::ALPHA_SRCALPHA);
    spAlpha->SetDestBlendMode(NiAlphaProperty::ALPHA_INVSRCALPHA);
    spAlpha->SetAlphaTesting(false);
    spAlpha->SetNoSorter(true);
    spZBuffer->SetZBufferTest(true);
    spZBuffer->SetZBufferWrite(false);
    m_spGeometry->AttachProperty(spVertexColor);
    m_spGeometry->AttachProperty(spAlpha);
    m_spGeometry->AttachProperty(spTexturing);
    m_spGeometry->AttachProperty(spZBuffer);
    static_cast<NiTriBasedGeomData*>(m_spGeometry->GetModelData())->SetTriangleCount(WAKE_TRIANGLE_COUNT);
    g_spSceneRoot->AttachChild(m_spGeometry, true);
    m_spGeometry->UpdateProperties();
    m_spGeometry->UpdateEffects();
    m_spUnused358 = NULL;
}

ShipWake::~ShipWake() {
    if (m_spGeometry != NULL) {
        if (m_spGeometry->GetParent() != NULL) {
            m_spGeometry->GetParent()->DetachChild(m_spGeometry);
        }
        m_spGeometry = NULL;
    }
    m_spUnused358 = NULL;
}

inline void ShipWake::ClearPoints() {
    for (int i = 0; i < WAKE_POINT_COUNT; i++) {
        m_points[i].active = false;
    }
}

void ShipWake::Update(NiAVObject* ship, float time, bool keep) {
    if (g_pLandscapeManager->m_worldDetail <= 0) {
        return;
    }
    m_unused364 = keep;
    if (time < m_lastTime) {
        return;
    }
    if (ship->GetWorldTranslate() == NiPoint3::ZERO) {
        return;
    }
    NiAVObject* emitter = ship->GetObjectByName("Dummy_Wake");
    if (emitter == NULL) {
        OutputPirateGraphicsRemarksF(RL_Warning, "[Wake] couldn't find \"Dummy_Wake\" node on the ship!");
        emitter = ship;
    }
    if (m_pEmitter != emitter) {
        ClearPoints();
    }
    m_lastTime = time;
    m_pEmitter = emitter;

    NiTriBasedGeomData* data = static_cast<NiTriBasedGeomData*>(m_spGeometry->GetModelData());
    unsigned int sections = data->GetTriangleCount() >> 1;
    NiPoint3* vertices = data->GetVertices();
    NiColorA* colors = data->GetColors();
    NiPoint2* textures = data->GetTextureSet(0);
    const NiPoint3& emitterPosition = emitter->GetWorldTranslate();

    if ((m_points[m_head].position - emitterPosition).SqrLength() > 1000000.0f) {
        ClearPoints();
    }
    unsigned int previous = m_head;
    if (!m_points[m_head].active) {
        m_points[m_head].active = true;
        m_points[m_head].position = emitterPosition;
        m_points[m_head].time = time;
        m_points[m_head].length = 0.0f;
        m_points[m_head].textureV = 0.0f;
        m_totalLength = 0.0f;
        sections++;
    } else {
        float distance = (m_points[m_head].position - emitterPosition).Length();
        if (distance <= g_wakeCreateDistance * m_shipScale) {
            return;
        }
        m_head = (previous + 1) % WAKE_POINT_COUNT;
        if (m_points[m_head].active) {
            OutputPirateGraphicsRemarksF(RL_Warning, "Wake [0x%x] - destroying active point (buffer is full).\n", this);
            m_totalLength -= m_points[m_head].length;
        } else {
            sections++;
        }
        m_points[m_head].active = true;
        m_points[m_head].position = m_pEmitter->GetWorldTranslate();
        m_points[m_head].time = time;
        m_points[m_head].length = (m_points[m_head].position - m_points[previous].position).Length();
        m_points[m_head].textureV = m_points[m_head].length / g_wakeTextureScaling + m_points[previous].textureV;
        m_totalLength += m_points[m_head].length;
    }
    m_pointsAdded++;
    unsigned int activeVertices = sections * 2;
    if (activeVertices != data->GetTriangleCount()) {
        data->SetActiveVertexCount(min(max(2, activeVertices), WAKE_TRIANGLE_COUNT));
    }

    // The newest point first: each point's cross-section is two vertices across its direction of travel.
    float headDistance = (m_points[m_head].position - emitterPosition).Length();
    float distanceAlong = headDistance;
    for (int step = WAKE_POINT_COUNT; step > 0; step--) {
        unsigned int index = (m_head + step) % WAKE_POINT_COUNT;
        unsigned int v = (WAKE_POINT_COUNT - step) * 2;
        WakePoint& point = m_points[index];
        if (!point.active) {
            if (v != 0) {
                vertices[v] = vertices[v - 2];
                vertices[v + 1] = vertices[v - 1];
            } else {
                vertices[v] = emitterPosition;
                vertices[v + 1] = emitterPosition;
            }
            colors[v] = NiColorA(1.0f, 1.0f, 1.0f, 0.0f);
            colors[v + 1] = NiColorA(1.0f, 1.0f, 1.0f, 0.0f);
            continue;
        }

        float age = (time - point.time) / g_wakeDestroyTime;
        float along = distanceAlong / (headDistance + m_totalLength);
        distanceAlong += point.length;
        if (age < 0.0f) {
            age = 0.0f;
        } else if (age > 1.0f) {
            age = 1.0f;
        }
        // A wake's first point is 0 / 0 here (headDistance and m_totalLength are both 0): NaN, which the original's
        // compares leave as it is, so the point's spread is NaN (Sample) and its vertices too, at alpha 0.
        if (!IsNanUnderFastMath(along)) {
            if (along < 0.0f) {
                along = 0.0f;
            } else if (along > 1.0f) {
                along = 1.0f;
            }
        }
        NiPoint3 direction;
        if (index == m_head) {
            direction = m_pEmitter->GetWorldTranslate() - point.position;
        } else {
            direction = index == 0 ? point.position - m_points[WAKE_POINT_COUNT - 1].position
                                   : point.position - m_points[index - 1].position;
        }
        if (step == 1) {
            direction = -direction;
        }
        direction.Unitize();
        NiPoint3 across(-direction.y, direction.x, direction.z);
        g_wakeFunctions[WF_Spread].m_scale = distanceAlong * 0.0025f * 250.0f;
        float spread = g_wakeFunctions[WF_Spread].Sample(1.0f - along * age);
        if (m_shipScale < 0.4f) {
            vertices[v] = point.position - across * (g_wakeMaximumWidth * m_shipScale);
            vertices[v + 1] = across * (g_wakeMaximumWidth * m_shipScale) + point.position;
        } else {
            vertices[v] = point.position - across * ((g_wakeMaximumWidth + spread) * m_shipScale);
            vertices[v + 1] = across * ((spread + g_wakeMaximumWidth) * m_shipScale) + point.position;
        }
        if (v == 2) {
            vertices[0] = vertices[2] - direction * point.length;
            vertices[1] = vertices[3] - direction * point.length;
        }
        float fadeIn = min(max(m_pointsAdded - WAKE_POINT_COUNT, 0) * 0.05f, 1.0f);
        float alpha = (WAKE_VERTEX_COUNT - v) * fadeIn / 60.0f;
        if (v > 2) {
            colors[v] = NiColorA(1.0f, 1.0f, 1.0f, alpha);
            colors[v + 1] = NiColorA(1.0f, 1.0f, 1.0f, alpha);
        } else {
            colors[v] = NiColorA(1.0f, 1.0f, 1.0f, 0.0f);
            colors[v + 1] = NiColorA(1.0f, 1.0f, 1.0f, 0.0f);
        }
        g_wakeFunctions[WF_Spread].Sample(1.0f - age);
        textures[v] = NiPoint2(0.0f, point.textureV);
        textures[v + 1] = NiPoint2(1.0f, point.textureV);
    }

    int first = 4;
    for (int section = 1; section < WAKE_POINT_COUNT; section++, first += 2) {
        NiPoint2 start(vertices[first - 2].x, vertices[first - 2].y);
        // A zero-length segment (left vertex to itself), so the fold below never happens. Kept, not fixed: the
        // shipped wake never ran it; with the right vertex it moves vertices nobody has seen moved (bugfix audit).
        NiPoint2 end(vertices[first - 2].x, vertices[first - 2].y);
        for (int i = first; i < WAKE_VERTEX_COUNT && i < first + 6; i += 2) {
            NiPoint2 left(vertices[i].x, vertices[i].y);
            NiPoint2 right(vertices[i + 1].x, vertices[i + 1].y);
            NiPoint2 hit;
            if (IntersectSegments2D(start, end, left, right, &hit)) {
                if ((left - hit).SqrLength() < (right - hit).SqrLength()) {
                    vertices[first - 2] = vertices[first - 4];
                } else {
                    vertices[first - 1] = vertices[first - 3];
                }
            }
        }
    }

    NiBound bound;
    bound.ComputeFromData(m_spGeometry->GetModelData()->GetActiveVertexCount(), vertices);
    m_spGeometry->SetModelBound(bound);
    m_spGeometry->Update(time);
    m_spGeometry->GetModelData()->MarkAsChanged(NiGeometryData::VERTEX_MASK | NiGeometryData::COLOR_MASK);
}
