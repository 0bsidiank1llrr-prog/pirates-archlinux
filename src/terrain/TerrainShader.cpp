#include "terrain/TerrainShader.h"

#include <stdio.h>
#include <string.h>

#include <NiD3DShaderFactory.h>
#include <NiRendererExtraData.h>
#include <NiShaderFactory.h>
#include <NiShaderLibrary.h>
#include <NiTexturingProperty.h>

#include "core/MathUtil.h"
#include "core/String.h"
#include "render/Renderer.h"
#include "render/SceneGraph.h"
#include "terrain/Terrain.h"

LandscapeRenderMode* g_pFixedFunctionRenderMode;
LandscapeRenderMode* g_pShaderRenderMode;
TerrainShaderChoice* g_pTerrainShaderChoice;
TerrainShaderChoice* g_pCurrentTerrainShaderChoice;
NiTPointerList<NiShader*>* g_pTerrainShaders;
NiTPointerMap<const NiPoint3*, FLandscape*>* g_pLandscapeByVertices;

// ---- Render modes

FLandscapeCell* FadingShaderRenderMode::CreateCell(FLandscape* landscape, unsigned int width, unsigned int height,
                                                   unsigned int x, unsigned int y)
{
    FadingShaderCell* cell = new FadingShaderCell(landscape, width, height, x, y);
    Terrain* terrain = static_cast<Terrain*>(landscape);
    cell->m_fadeStart = terrain->m_fadeStart;
    cell->m_fadeEnd = terrain->m_fadeEnd;
    return cell;
}

FLandscapeCell* FadingFixedFunctionRenderMode::CreateCell(FLandscape* landscape, unsigned int width,
                                                          unsigned int height, unsigned int x, unsigned int y)
{
    FadingFixedFunctionCell* cell = new FadingFixedFunctionCell(landscape, width, height, x, y);
    Terrain* terrain = static_cast<Terrain*>(landscape);
    cell->m_fadeStart = terrain->m_fadeStart;
    cell->m_fadeEnd = terrain->m_fadeEnd;
    return cell;
}

// ---- The canopy pool

int CanopyPool::FillPool(unsigned int count)
{
    int start = m_pool.GetSize();
    int size = start;
    while (size < (int)(count > m_maxPoolSize ? m_maxPoolSize : count)) {
        NiAVObjectPtr spInstance = NiStaticCast(NiAVObject, m_spModel->Clone());
        m_pool.AddHead(spInstance);
        size++;
    }
    return size - start;
}

CanopyPool::CanopyPool(NiAVObjectPtr spModel, unsigned int maxPoolSize)
{
    m_spModel = spModel;
    m_maxPoolSize = maxPoolSize;
}

LandscapeRenderMode* GetShaderRenderMode()
{
    if (g_pShaderRenderMode == NULL) {
        g_pShaderRenderMode = new ShaderRenderMode;
    }
    return g_pShaderRenderMode;
}

FLandscapeCell* ShaderRenderMode::CreateCell(FLandscape* landscape, unsigned int width, unsigned int height,
                                             unsigned int x, unsigned int y)
{
    return new ShaderCell(landscape, width, height, x, y);
}

LandscapeRenderMode* GetFixedFunctionRenderMode()
{
    if (g_pFixedFunctionRenderMode == NULL) {
        g_pFixedFunctionRenderMode = new FixedFunctionRenderMode;
    }
    return g_pFixedFunctionRenderMode;
}

FLandscapeCell* FixedFunctionRenderMode::CreateCell(FLandscape* landscape, unsigned int width, unsigned int height,
                                                    unsigned int x, unsigned int y)
{
    return new FixedFunctionCell(landscape, width, height, x, y);
}

// ---- Fading cells

void FadingFixedFunctionCell::AddQuad(int x, int y, unsigned short index0, unsigned short index1,
                                      unsigned short index2, unsigned short index3, const unsigned int* blendMap)
{
    // By surface type and corner.
    float weights[LANDSCAPE_SAMPLE_TYPES][4] = {0};
    char cornerTypes[4][LANDSCAPE_SAMPLE_TYPES];
    float cornerWeights[4][LANDSCAPE_SAMPLE_TYPES];
    int cornerCounts[4];
    unsigned char heights[4];
    char types[LANDSCAPE_SAMPLE_TYPES];
    int typeCount = 0;
    unsigned int lowestType = 0xff;
    int lowestTypeIndex = 0;
    int typeIndex;
    int sample;
    for (unsigned int corner = 0; corner < 4; corner++) {
        int count = cornerCounts[corner] = GetSampleBlend(x + (corner >> 1), y + (corner & 1), cornerTypes[corner],
                                                          cornerWeights[corner], blendMap, true);
        heights[corner] = GetHeightClamped(m_x + (corner >> 1) + x, m_y + (corner & 1) + y);
        for (int j = 0; j < count; j++) {
            int k;
            for (k = 0; k < typeCount; k++) {
                if (cornerTypes[corner][j] == types[k]) {
                    break;
                }
            }
            if (k < typeCount) {
                typeIndex = k;
                sample = j;
            } else if (typeCount < sizeof(types)) {
                types[typeCount] = cornerTypes[corner][j];
                typeIndex = typeCount;
                sample = j;
                if ((unsigned char)cornerTypes[corner][j] < lowestType) {
                    lowestType = (unsigned char)cornerTypes[corner][j];
                    lowestTypeIndex = typeCount;
                }
                typeCount++;
            }
#ifdef PIRATES_BUGFIX
            // A sixth type has no slot: left out, instead of storing again with the last type and sample (at a new
            // corner, a weight of another type into that type's slot).
            else {
                continue;
            }
#endif
            weights[typeIndex][corner] = cornerWeights[corner][sample];
        }
    }
    unsigned short indices[4] = {index0, index1, index2, index3};
    for (unsigned int corner = 0; corner < 4; corner++) {
        if (heights[corner] > m_fadeStart) {
            weights[lowestTypeIndex][corner] = 1.0f;
            continue;
        }
        float height = heights[corner];
        float start = m_fadeStart;
        float end = m_fadeEnd;
        float fade;
        if (start <= end) {
            if (end != start) {
                fade = 1.0f - (height - start) / (end - start);
            } else {
                fade = 1.0f;
            }
        } else {
            fade = (height - end) / (start - end);
        }
        if (fade < 0.0f) {
            fade = 0.0f;
        } else if (fade > 1.0f) {
            fade = 1.0f;
        }
        for (int k = 0; k < typeCount; k++) {
            weights[k][corner] *= fade;
        }
    }
    for (unsigned int k = 0; k < (unsigned int)typeCount; k++) {
        AddTypeQuad(indices, weights[k], types[k], ((m_y + y) ^ (m_x + x)) & 1);
    }
}

void FadingShaderCell::BuildLayers(NiTArray<float*>& layers, SurfaceTypeChannels& channels)
{
    unsigned char channel = 0;
    unsigned char layer = 0;
    bool first = true;
    layers.RemoveAll();
    channels.RemoveAll();
    unsigned int sample = 0;
    for (unsigned int x = 0; x < m_width; x++) {
        for (unsigned int y = 0; y < m_height; y++, sample++) {
            char types[LANDSCAPE_SAMPLE_TYPES];
            float weights[LANDSCAPE_SAMPLE_TYPES];
            unsigned int count = GetSampleBlend(x, y, types, weights, m_blendMap, false);
            for (unsigned int i = 0; i < count; i++) {
                unsigned char slotChannel;
                unsigned char slotLayer;
                unsigned short slot;
                if (channels.GetAt(types[i], slot)) {
                    slotChannel = (unsigned char)slot;
                    slotLayer = (unsigned char)(slot >> 8);
                } else {
                    if (!first) {
                        channel++;
                    } else if (channel == 0) {
                        // Layer 0 holds the two base types; the first other type opens layer 1.
                        channels.SetAt('0', 0);
                        channels.SetAt('1', 1);
                        layers.SetAtGrow(0, new float[m_width * m_height * 4]);
                        memset(layers.GetAt(0), 0, m_width * m_height * 4 * sizeof(float));
                        layer = 0;
                        slotLayer = 0;
                        channel = 4;
                        slotChannel = 4;
                        if (channels.GetAt(types[i], slot)) {
                            slotChannel = (unsigned char)slot;
                            slotLayer = (unsigned char)(slot >> 8);
                        }
                    }
                    if (types[i] != '0' && types[i] != '1') {
                        if (first || channel >= 4) {
                            layer++;
                            channel = 0;
                            layers.SetAtGrow(layer, new float[m_width * m_height * 4]);
                            memset(layers.GetAt(layer), 0, m_width * m_height * 4 * sizeof(float));
                        }
                        first = false;
                        channels.SetAt(types[i], channel | layer << 8);
                        slotChannel = channel;
                        slotLayer = layer;
                    }
                }
                float* layerWeights = layers.GetAt(slotLayer);
                unsigned char height = GetHeightClamped(m_x + x, m_y + y);
                if (height > m_fadeStart) {
                    layerWeights[sample * 4 + slotChannel] = weights[i];
                } else if (height < m_fadeEnd) {
                    layerWeights[sample * 4 + slotChannel] = 0.0f;
                } else {
                    layerWeights[sample * 4 + slotChannel] =
                        (float)(height - m_fadeEnd) / ((float)m_fadeStart - m_fadeEnd) * weights[i];
                }
            }
        }
    }
}

NiGeometry* FadingShaderCell::CreateGeometry(NiTexturingPropertyPtr* textures)
{
    bool noUByte4 = static_cast<TerrainShaderChoiceUC*>(g_pTerrainShaderChoice)->m_bNoUByte4;
    NiPoint2* texCoords = NULL;
    BuildLayers(m_layers, m_channels);
    if (m_layers.GetSize() == 0 || m_layers.GetAt(0) == NULL) {
        return NULL;
    }
    m_vertexCount = m_height * m_width;
    NiPoint3* vertices = new NiPoint3[m_vertexCount];
    NiPoint3* normals = new NiPoint3[m_vertexCount];
    if (noUByte4) {
        texCoords = new NiPoint2[m_vertexCount];
    }
    FillVertices(vertices);
    FillNormals(normals);
    if (noUByte4) {
        FillTexCoords(texCoords);
    }
    if (g_pTerrainShaderChoice == NULL) {
        g_pTerrainShaderChoice = new TerrainShaderChoice(12);
    }
    g_pCurrentTerrainShaderChoice = g_pTerrainShaderChoice;
    NiGeometry* geometry = m_pGeometryMaker->Create(m_vertexCount, vertices, normals, noUByte4 ? texCoords : NULL,
                                                    noUByte4 ? 1 : 0, textures);
    for (unsigned int i = 0; i < m_layers.GetSize(); i++) {
#ifdef PIRATES_BUGFIX
        // BuildLayers makes the layers with new[].
        delete[] m_layers.GetAt(i);
#else
        operator delete(m_layers.GetAt(i));
#endif
    }
    m_layers.RemoveAll();
    if (vertices != NULL) {
        delete[] vertices;
    }
    if (normals != NULL) {
        delete[] normals;
    }
    if (texCoords != NULL) {
        delete[] texCoords;
    }
    if (geometry == NULL) {
        return NULL;
    }
    GetNode()->AttachChild(geometry, true);
    NiTexturingProperty* texturing =
        NiDynamicCast(NiTexturingProperty, geometry->GetProperty(NiProperty::TEXTURING));
    g_pTerrainShaderChoice->Attach(geometry, texturing->GetShaderMapCount());
    OnGeometryCreated(geometry);
    return geometry;
}

void FadingShaderCell::OnGeometryCreated(NiGeometry* geometry)
{
    g_pLandscapeByVertices->SetAt(geometry->GetModelData()->GetVertices(), m_pLandscape);
}

// ---- The terrain shaders

void CreateTerrainShaders()
{
    g_pLandscapeByVertices = new NiTPointerMap<const NiPoint3*, FLandscape*>;
    g_pTerrainShaders = new NiTPointerList<NiShader*>;
    RegisterPackingFunction(NiD3DShaderDeclaration::SPTYPE_UBYTE4, NiRendererExtraData::RED_NITYPE_FLOAT1,
                            PackFloat1ToUByte4);
    RegisterPackingFunction(NiD3DShaderDeclaration::SPTYPE_UBYTE4, NiRendererExtraData::RED_NITYPE_FLOAT2,
                            PackFloat2ToUByte4);
    RegisterPackingFunction(NiD3DShaderDeclaration::SPTYPE_UBYTE4, NiRendererExtraData::RED_NITYPE_FLOAT3,
                            PackFloat3ToUByte4);
    RegisterPackingFunction(NiD3DShaderDeclaration::SPTYPE_UBYTE4, NiRendererExtraData::RED_NITYPE_FLOAT4,
                            PackFloat4ToUByte4);
    TerrainShaderChoiceUC* choice = new TerrainShaderChoiceUC(12);
    if (g_pTerrainShaderChoice != NULL) {
        delete g_pTerrainShaderChoice;
    }
    g_pTerrainShaderChoice = choice;
    NiShaderLibrary* library = NiShaderFactory::GetInstance()->FindLibrary("NSBShaderLib");
    String name;
    for (int layers = 2; layers < 11; layers++) {
        name.Format(choice->m_bNoUByte4 ? "TTerrain_%dB_UC" : "TTerrain_%dB", layers);
        NiShader* shader = library->GetShader(g_spRenderer, name.m_chars, 0);
        g_pTerrainShaders->AddTail(shader);
    }
    UpdateSandColorConstants();
}

void DeleteTerrainShaders()
{
    if (g_pTerrainShaders != NULL) {
        while (g_pTerrainShaders->GetSize() != 0) {
            NiShader* shader = g_pTerrainShaders->RemoveHead();
            if (shader != NULL) {
                delete shader;
            }
        }
    }
    if (g_pLandscapeByVertices != NULL) {
        delete g_pLandscapeByVertices;
        g_pLandscapeByVertices = NULL;
    }
    if (g_pTerrainShaders != NULL) {
        delete g_pTerrainShaders;
        g_pTerrainShaders = NULL;
    }
}

void UpdateSandColorConstants()
{
    float color[4];
    color[0] = g_sandColor.r;
    color[1] = g_sandColor.g;
    color[2] = g_sandColor.b;
    color[3] = 1.0f;
    NiD3DShaderFactory::UpdateGlobalShaderConstant("f4SandColor", sizeof(color), color);
    color[0] = g_sandWetColor.r;
    color[1] = g_sandWetColor.g;
    color[2] = g_sandWetColor.b;
    color[3] = 1.0f;
    NiD3DShaderFactory::UpdateGlobalShaderConstant("f4SandWetColor", sizeof(color), color);
}

// ---- Packers

unsigned int PackFloat3ToUByte4(PackingParameters& params)
{
    const float* in = static_cast<const float*>(params.m_pvInData);
    if (params.m_eInput == NiD3DShaderDeclaration::SHADERPARAM_NI_POSITION) {
        unsigned char* out = static_cast<unsigned char*>(params.m_pvOutData);
        unsigned int total = 0;
        FLandscape* landscape;
        if (!g_pLandscapeByVertices->GetAt(static_cast<const NiPoint3*>(params.m_pvInData), landscape)) {
            return 0;
        }
        float invScaleX = 1.0f / landscape->m_scaleX;
        float invScaleY = 1.0f / landscape->m_scaleY;
        float invScaleZ = 1.0f / landscape->m_scaleZ;
        for (unsigned short i = 0; i < params.m_usCount; i++) {
            // x goes with the Y scale and y with the X scale.
            out[0] = (unsigned char)RoundHalfTowardZero(invScaleY * in[0]);
            out[1] = (unsigned char)RoundHalfTowardZero(-(invScaleX * in[1]));
            out[2] = (unsigned char)RoundHalfTowardZero(invScaleZ * in[2]);
            out[3] = 0;
            out += params.m_uiOutStride;
            total += params.m_uiOutSize;
            in += params.m_uiInStride / sizeof(float);
        }
        return total;
    }
    unsigned char* out = static_cast<unsigned char*>(params.m_pvOutData);
    unsigned int total = 0;
    if (params.m_eInput == NiD3DShaderDeclaration::SHADERPARAM_NI_NORMAL) {
        for (unsigned short i = 0; i < params.m_usCount; i++) {
            out[0] = (unsigned char)RoundHalfTowardZero((in[0] + 1.0f) * 0.5f * 255.0f);
            out[1] = (unsigned char)RoundHalfTowardZero((in[1] + 1.0f) * 0.5f * 255.0f);
            out[2] = (unsigned char)RoundHalfTowardZero((in[2] + 1.0f) * 0.5f * 255.0f);
            out[3] = 0;
            total += params.m_uiOutSize;
            in += params.m_uiInStride / sizeof(float);
            out += params.m_uiOutStride;
        }
    } else {
        for (unsigned short i = 0; i < params.m_usCount; i++) {
            out[0] = (unsigned char)RoundHalfTowardZero(in[0] * 255.0f);
            out[1] = (unsigned char)RoundHalfTowardZero(in[1] * 255.0f);
            out[2] = (unsigned char)RoundHalfTowardZero(in[2] * 255.0f);
            out[3] = 0;
            in += params.m_uiInStride / sizeof(float);
            out += params.m_uiOutStride;
            total += params.m_uiOutSize;
        }
    }
    return total;
}

unsigned int PackFloat1ToUByte4(PackingParameters& params)
{
    unsigned int total = 0;
    const float* in = static_cast<const float*>(params.m_pvInData);
    unsigned char* out = static_cast<unsigned char*>(params.m_pvOutData);
    for (unsigned short i = 0; i < params.m_usCount; i++) {
        out[0] = (unsigned char)RoundHalfTowardZero(in[0] * 255.0f);
        out[1] = 0;
        out[2] = 0;
        out[3] = 0;
        total += params.m_uiOutSize;
        in += params.m_uiInStride / sizeof(float);
        out += params.m_uiOutStride;
    }
    return total;
}

unsigned int PackFloat2ToUByte4(PackingParameters& params)
{
    unsigned int total = 0;
    const float* in = static_cast<const float*>(params.m_pvInData);
    unsigned char* out = static_cast<unsigned char*>(params.m_pvOutData);
    for (unsigned short i = 0; i < params.m_usCount; i++) {
        out[0] = (unsigned char)RoundHalfTowardZero(in[0] * 255.0f);
        out[1] = (unsigned char)RoundHalfTowardZero(in[1] * 255.0f);
        out[2] = 0;
        out[3] = 0;
        total += params.m_uiOutSize;
        in += params.m_uiInStride / sizeof(float);
        out += params.m_uiOutStride;
    }
    return total;
}

unsigned int PackFloat4ToUByte4(PackingParameters& params)
{
    unsigned int total = 0;
    const float* in = static_cast<const float*>(params.m_pvInData);
    unsigned char* out = static_cast<unsigned char*>(params.m_pvOutData);
    for (unsigned short i = 0; i < params.m_usCount; i++) {
        out[0] = (unsigned char)RoundHalfTowardZero(in[0] * 255.0f);
        out[1] = (unsigned char)RoundHalfTowardZero(in[1] * 255.0f);
        out[2] = (unsigned char)RoundHalfTowardZero(in[2] * 255.0f);
        out[3] = (unsigned char)RoundHalfTowardZero(in[3] * 255.0f);
        total += params.m_uiOutSize;
        in += params.m_uiInStride / sizeof(float);
        out += params.m_uiOutStride;
    }
    return total;
}

// ---- The terrain shader choice

const char* TerrainShaderChoiceUC::GetName(unsigned int layers)
{
    if (m_bNoUByte4) {
        sprintf(m_name, "TTerrain_%dB_UC", layers);
        return m_name;
    }
    sprintf(m_name, "TTerrain_%dB", layers);
    return m_name;
}

unsigned char TerrainShaderChoiceUC::GetIndex(unsigned char layers, unsigned char variant)
{
    if (variant == 0) {
        return layers;
    }
    return layers + variant * 4;
}

bool TerrainShaderChoice::Attach(NiGeometry* geometry, unsigned int layers)
{
    m_shaderName = GetName(layers);
    if (m_shaderName == NULL) {
        return false;
    }
    return NiShaderFactory::AttachShader(geometry, m_shaderName, 0);
}

bool TerrainShaderChoice::AttachAll(NiAVObject* object, unsigned int layers)
{
    m_shaderName = GetName(layers);
    if (m_shaderName == NULL) {
        return false;
    }
    return AttachShaderTree(m_shaderName, 0, object);
}

bool TerrainShaderChoice::Detach(NiGeometry* geometry, unsigned int layers)
{
    m_shaderName = GetName(layers);
    return ShaderChoice::Detach(geometry, 0);
}

bool TerrainShaderChoice::DetachAllLayers(NiAVObject* object, unsigned int layers)
{
    m_shaderName = GetName(layers);
    return DetachShaderTree(m_shaderName, 0, object);
}

unsigned char TerrainShaderChoice::GetIndex(unsigned char layers, unsigned char variant)
{
    return layers + variant * 4;
}

const char* TerrainShaderChoice::GetName(unsigned int layers)
{
    sprintf(m_name, "TTerrain_%dB", layers);
    return m_name;
}

TerrainShaderChoiceUC::TerrainShaderChoiceUC(int unused) : TerrainShaderChoice(unused)
{
    D3DCAPS9 caps;
    GetD3DDevice()->GetDeviceCaps(&caps);
    m_bNoUByte4 = (~caps.DeclTypes & D3DDTCAPS_UBYTE4) != 0;
}
