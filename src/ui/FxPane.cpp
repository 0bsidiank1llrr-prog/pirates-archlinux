#include "ui/FxPane.h"

#include <string.h>

#include <NiAlphaProperty.h>
#include <NiParticles.h>
#include <NiProcessor.h>
#include <NiStream.h>

#include "render/Renderer.h"
#include "ui/FxText.h"

NiImplementRTTI(FxPane, FxWidget);
NiImplementRTTI(FxScrollableArea, FxWidget);

static const float s_boundingBoxStart = 9999999.0f;

FxBoundingBox::FxBoundingBox()
    : m_max(-s_boundingBoxStart, -s_boundingBoxStart, -s_boundingBoxStart),
      m_min(s_boundingBoxStart, s_boundingBoxStart, s_boundingBoxStart) {
}

void FxBoundingBox::AddObject(NiAVObject* object, bool recurse) {
    if (object == NULL) {
        return;
    }
    if (NiIsKindOf(NiGeometry, object) && !NiIsKindOf(NiParticles, object)) {
        NiGeometry* geometry = static_cast<NiGeometry*>(object);
        unsigned short count = geometry->GetVertexCount();
        NiPoint3* points = NULL;
        if (count != 0) {
            points = new NiPoint3[count];
        }
        NiProcessorSpecificCode::TransformPoints(count, (const float*)geometry->GetVertices(), (float*)points,
                                                 &geometry->GetWorldTransform());
        for (int i = 0; i < count; i++) {
            const NiPoint3& point = points[i];
#ifdef PIRATES_BUGFIX
            // A point that raised the maximum never lowered the minimum: the first point (and any point that was a
            // new maximum) was missing from the low side of the box.
            if (point.x > m_max.x) {
                m_max.x = point.x;
            }
            if (point.x < m_min.x) {
                m_min.x = point.x;
            }
            if (point.y > m_max.y) {
                m_max.y = point.y;
            }
            if (point.y < m_min.y) {
                m_min.y = point.y;
            }
            if (point.z > m_max.z) {
                m_max.z = point.z;
            }
            if (point.z < m_min.z) {
                m_min.z = point.z;
            }
#else
            if (point.x > m_max.x) {
                m_max.x = point.x;
            } else if (point.x < m_min.x) {
                m_min.x = point.x;
            }
            if (point.y > m_max.y) {
                m_max.y = point.y;
            } else if (point.y < m_min.y) {
                m_min.y = point.y;
            }
            if (point.z > m_max.z) {
                m_max.z = point.z;
            } else if (point.z < m_min.z) {
                m_min.z = point.z;
            }
#endif
        }
        if (points != NULL) {
            delete[] points;
        }
    }
    if (NiIsKindOf(NiNode, object) && recurse) {
        NiNode* node = static_cast<NiNode*>(object);
        for (unsigned int i = 0; i < node->GetArrayCount(); i++) {
            NiAVObject* child = node->GetAt(i);
            if (child != NULL) {
                AddObject(child, recurse);
            }
        }
    }
}

FxPane::FxPane(const char* name, const char* texturePath, float x, float y, float z, float scale, FxWidget* parent)
    : FxWidget(name, texturePath, x, y, z, scale, parent) {
    m_shown = true;
    m_color = NiColorA(0.0f, 0.0f, 0.0f, 0.0f);
    // FxWidget's constructor cannot load a .dds as a model, so it returned before placing the widget: done here.
    if (texturePath == NULL || _stricmp(texturePath + strlen(texturePath) - 4, ".dds") != 0) {
        return;
    }
    NiRect<float> rect(0.0f, 0.0f, 0.0f, 0.0f);
    NiTexture* texture = LoadTexture(texturePath, NULL);
    if (texture == NULL) {
        return;
    }
    rect.m_top = (float)texture->GetHeight();
    rect.m_right = (float)texture->GetWidth();
    SetImage(texture, rect, NULL, NiColorA::WHITE);
    SetTranslate(NiPoint3(x, z, -y));
    SetScale(NiAbs(scale));
    if (parent != NULL) {
        AttachTo(parent);
    }
    UpdateProperties();
    UpdateEffects();
    Update(0.0f, true);
}

FxPane::FxPane(const char* name, const char* texturePath, const NiRect<float>& rect, const NiRect<float>* uv,
               FxWidget* parent)
    : FxWidget(name, NULL, 0.0f, 0.0f, 0.0f, 1.0f, NULL) {
    m_shown = true;
    m_color = NiColorA(0.0f, 0.0f, 0.0f, 0.0f);
    if (texturePath != NULL && _stricmp(texturePath + strlen(texturePath) - 4, ".dds") != 0
        && _stricmp(texturePath + strlen(texturePath) - 4, ".tga") != 0) {
        return;
    }
    SetImage(texturePath, rect, uv, NiColorA::WHITE);
    if (parent != NULL) {
        AttachTo(parent);
    }
    UpdateProperties();
    UpdateEffects();
    Update(0.0f, true);
}

FxPane::~FxPane() {
    DetachChild(m_spQuad);
    m_spQuad = NULL;
    m_spTexturing = NULL;
    m_spMaterial = NULL;
}

// The quad's four corners in the x / z plane, as one strip: (left, bottom), (right, bottom), (left, top), (right, top);
// uv in texels of the texture (NULL: all of it).
static NiTriStrips* CreatePaneQuad(const NiRect<float>& rect, const NiRect<float>* uv, NiTexture* texture) {
    NiPoint3* vertices = new NiPoint3[4];
    NiPoint2* texCoords = new NiPoint2[4];
    float width = 1.0f;
    float height = 1.0f;
    if (texture != NULL) {
        width = (float)texture->GetWidth();
        height = (float)texture->GetHeight();
    }
    vertices[2] = NiPoint3(rect.m_left, 0.0f, rect.m_top);
    vertices[0] = NiPoint3(rect.m_left, 0.0f, rect.m_bottom);
    vertices[1] = NiPoint3(rect.m_right, 0.0f, rect.m_bottom);
    vertices[3] = NiPoint3(rect.m_right, 0.0f, rect.m_top);
    if (uv == NULL) {
        texCoords[2] = NiPoint2(0.0f, 0.0f);
        texCoords[0] = NiPoint2(0.0f, 1.0f);
        texCoords[1] = NiPoint2(1.0f, 1.0f);
        texCoords[3] = NiPoint2(1.0f, 0.0f);
    } else {
        float u = 1.0f / width;
        float v = 1.0f / height;
        texCoords[2] = NiPoint2(u * uv->m_left, v * uv->m_top);
        texCoords[0] = NiPoint2(u * uv->m_left, v * uv->m_bottom);
        texCoords[1] = NiPoint2(u * uv->m_right, v * uv->m_bottom);
        texCoords[3] = NiPoint2(u * uv->m_right, v * uv->m_top);
    }
    unsigned short* stripLengths = new unsigned short(4);
    unsigned short* stripIndices = new unsigned short[4];
    for (int i = 0; i < *stripLengths; i++) {
        stripIndices[i] = (unsigned short)i;
    }
    return new NiTriStrips(4, vertices, NULL, NULL, texCoords, 1, NiGeometryData::NBT_METHOD_NONE, 2, 1,
                           stripLengths, stripIndices);
}

// The quad's properties: the texture, the colour as ambient, diffuse and emissive with its alpha, and alpha
// blending with a test that drops fully transparent texels.
static __forceinline void AttachPaneProperties(FxPane* pane, const NiColorA& color) {
    pane->m_spTexturing = new NiTexturingProperty;
    pane->m_spTexturing->SetBaseTexture(pane->m_spTexture);
    pane->m_spMaterial = new NiMaterialProperty;
    NiColor rgb(color.r, color.g, color.b);
    pane->m_spMaterial->SetAmbientColor(rgb);
    pane->m_spMaterial->SetDiffuseColor(rgb);
    pane->m_spMaterial->SetEmittance(rgb);
    pane->m_spMaterial->SetAlpha(color.a);
    NiAlphaPropertyPtr spAlpha = new NiAlphaProperty;
    spAlpha->SetAlphaBlending(true);
    spAlpha->SetSrcBlendMode(NiAlphaProperty::ALPHA_SRCALPHA);
    spAlpha->SetDestBlendMode(NiAlphaProperty::ALPHA_INVSRCALPHA);
    spAlpha->SetAlphaTesting(true);
    spAlpha->SetTestMode(NiAlphaProperty::TEST_NOTEQUAL);
    spAlpha->SetTestRef(0);
    pane->m_spQuad->AttachProperty(pane->m_spMaterial);
    pane->m_spQuad->AttachProperty(pane->m_spTexturing);
    pane->m_spQuad->AttachProperty(spAlpha);
    pane->AttachChild(pane->m_spQuad, true);
    pane->Update(0.0f, true);
    pane->UpdateProperties();
}

void FxPane::SetImage(const char* texturePath, const NiRect<float>& rect, const NiRect<float>* uv, NiColorA color) {
    m_rect = rect;
    if (texturePath != NULL) {
        m_spTexture = LoadTexture(texturePath, NULL);
    } else {
        m_spTexture = NULL;
    }
    NiPoint3 center((m_rect.m_left + m_rect.m_right) * 0.5f, 0.0f, (m_rect.m_top + m_rect.m_bottom) * 0.5f);
    m_rect.m_left -= center.x;
    m_rect.m_right -= center.x;
    m_rect.m_top -= center.z;
    m_rect.m_bottom -= center.z;
    m_spQuad = CreatePaneQuad(m_rect, uv, m_spTexture);
    SetPosition(NiPoint3(center.x, center.z, 0.1f));
    AttachPaneProperties(this, color);
}

void FxPane::SetImage(NiTexturePtr texture, const NiRect<float>& rect, const NiRect<float>* uv, NiColorA color) {
    m_rect = rect;
    m_spTexture = texture;
    NiPoint3 center((m_rect.m_left + m_rect.m_right) * 0.5f, 0.0f, (m_rect.m_top + m_rect.m_bottom) * 0.5f);
    m_rect.m_left -= center.x;
    m_rect.m_right -= center.x;
    m_rect.m_top -= center.z;
    m_rect.m_bottom -= center.z;
    m_spQuad = CreatePaneQuad(m_rect, uv, m_spTexture);
    SetPosition(NiPoint3(center.x, center.z, -1.0f));
    AttachPaneProperties(this, color);
}

void FxPane::SetColor(NiColorA color) {
    NiColor rgb(color.r, color.g, color.b);
    m_spMaterial->SetAmbientColor(rgb);
    m_spMaterial->SetDiffuseColor(rgb);
    m_spMaterial->SetEmittance(rgb);
    m_spMaterial->SetAlpha(color.a);
    m_color = color;
}

bool FxPane::Contains(float x, float y) {
    NiPoint3 position = GetScreenPosition();
    return position.x + m_rect.m_left <= x && x <= position.x + m_rect.m_right && y <= position.z + m_rect.m_top
           && position.z + m_rect.m_bottom <= y && m_shown;
}

bool FxPane::SetRect(const NiRect<float>& rect, bool recenter) {
    NiRect<float> old = m_rect;
    NiPoint3 center = NiPoint3::ZERO;
    m_rect = rect;
    if (recenter) {
        center.x = (m_rect.m_right + m_rect.m_left) * 0.5f;
        center.y = 0.0f;
        center.z = (m_rect.m_top + m_rect.m_bottom) * 0.5f;
        m_rect.m_left -= center.x;
        m_rect.m_right -= center.x;
        m_rect.m_top -= center.z;
        m_rect.m_bottom -= center.z;
    }
    if (old.m_top == m_rect.m_top && old.m_bottom == m_rect.m_bottom && old.m_left == m_rect.m_left
        && old.m_right == m_rect.m_right) {
        return false;
    }
    NiGeometryData* data = m_spQuad->GetModelData();
    NiPoint3* vertices = data->GetVertices();
    vertices[2] = NiPoint3(m_rect.m_left, 0.0f, m_rect.m_top);
    vertices[0] = NiPoint3(m_rect.m_left, 0.0f, m_rect.m_bottom);
    vertices[1] = NiPoint3(m_rect.m_right, 0.0f, m_rect.m_bottom);
    vertices[3] = NiPoint3(m_rect.m_right, 0.0f, m_rect.m_top);
    m_spQuad->GetModelData()->MarkAsChanged(NiGeometryData::VERTEX_MASK);
    if (recenter) {
        SetPosition(NiPoint3(center.x, center.z, -0.1f));
    }
    m_spQuad->Update(0.0f, true);
    return true;
}

bool FxPane::OnMouse(unsigned int x, unsigned int y, unsigned int flags) {
    NiNode* parent = GetParent();
    if (parent != NULL && NiIsKindOf(FxText, parent) && static_cast<FxText*>(parent)->m_pBackground == this) {
        return static_cast<FxText*>(parent)->OnMouse(x, y, flags);
    }
    return FxWidget::OnMouse(x, y, flags);
}

void FxPane::LoadBinary(NiStream& stream) {
    FxWidget::LoadBinary(stream);
    float version;
    stream.Istr().Read(&version, sizeof(version));
}

void FxPane::SaveBinary(NiStream& stream) {
    FxWidget::SaveBinary(stream);
    float version = 1.0f;
    stream.Ostr().Write(&version, sizeof(version));
}
