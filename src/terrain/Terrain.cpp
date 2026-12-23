#include "terrain/Terrain.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <NiD3DShaderFactory.h>
#include <NiIntegersExtraData.h>
#include <NiShaderFactory.h>
#include <NiSystem.h>
#include <NiTexturingProperty.h>

#include "core/MathUtil.h"
#include "core/TextFile.h"
#include "game/GameGlobals.h"
#include "render/Renderer.h"
#include "render/SceneGraph.h"
#include "render/SceneLighting.h"
#include "terrain/FLandscape.h"
#include "terrain/LandscapeConfig.h"
#include "terrain/TerrainShader.h"

NiTexturePtr* g_causticTextures;
unsigned int g_causticTextureCount;
float g_canopyDimX;
float g_canopyDimY;
float g_canopyScale;
bool g_bCanopyShaders;
CanopyPool* g_pCanopy;

static const unsigned int s_canopyMinShaderVersion = 11;  // vertex and pixel shaders 1.1
// Canopy map samples per CanopyDim * CanopyScale.
#define CANOPY_MAP_SAMPLES 8.0f
// m_spAnimatedModel's loop: TERRAIN_ANIMATED_MODEL_FRAMES frames (of TERRAIN_FRAME_TIME) every
// TERRAIN_ANIMATED_MODEL_PERIOD seconds.
#define TERRAIN_ANIMATED_MODEL_PERIOD 1.75
#define TERRAIN_ANIMATED_MODEL_FRAMES 6.0f
#define TERRAIN_FRAME_TIME (1.0f / 60.0f)
#ifdef PIRATES_MODERN
// The frame the caustics were made for: the sailing screen's (~31 ms), two to a texture.
static const double TERRAIN_CAUSTIC_FRAME_MS = 31.0;
#endif
// Just under 1 / TERRAIN_CANOPY_CELL: a landscape cell that ends on a canopy cell's edge does not reach into the
// next canopy cell.
#define CANOPY_CELL_INSIDE (1.0f / 8.01f)
#define CANOPY_BASE_HEIGHT 127.9f  // the canopy cells' origin, in heightmap steps
// A flat spot levels the square of half side FLAT_SPOT_REACH radii around it.
#define FLAT_SPOT_REACH 1.41f
// LM_SHADER's fourth value is the manager's world units per height step times this (1 without a manager).
#define LANDSCAPE_SHADER_HEIGHT_SCALE 0.4f
// The entries of g_causticTextures emptied before the array is deleted, whatever its size.
static const int s_causticTextureSlots = 32;

Terrain::Terrain()
{
    m_canopyCells = NULL;
    m_canopyCellUses = NULL;
    m_canopyWidth = 0;
    m_canopyHeight = 0;
    m_bCanopyDirty = false;
    m_canopyMaps[1] = NULL;
    m_canopyMaps[0] = NULL;
    m_canopyMaps[2] = NULL;
    m_loadedCells = 0;
    m_surfModel = NULL;
    m_treeModel = NULL;
    m_animatedModel = NULL;
    m_causticModel = NULL;
    m_spSurfModel = 0;
    m_spTreeModel = 0;
    m_spAnimatedModel = 0;
    m_spCausticGeometry = 0;
    m_causticFrame = 0;
    m_bCanopyHidden = false;
    m_bCloneCellTextures = false;
}

Terrain::~Terrain()
{
    if (m_surfModel != NULL) {
        free(m_surfModel);
        m_surfModel = NULL;
    }
    if (m_treeModel != NULL) {
        free(m_treeModel);
        m_treeModel = NULL;
    }
    if (m_animatedModel != NULL) {
        free(m_animatedModel);
        m_animatedModel = NULL;
    }
    if (m_causticModel != NULL) {
        free(m_causticModel);
        m_causticModel = NULL;
    }
    m_surfLines.RemoveAll();
    if (g_pBackgroundLoader->IsContextLoaded(this)) {
        void* buffer;
        g_pBackgroundLoader->CopyBuffer(this, TF_SurfModel, &buffer);
        g_pBackgroundLoader->DestroyBuffer(buffer);
        g_pBackgroundLoader->CopyBuffer(this, TF_TreeModel, &buffer);
        g_pBackgroundLoader->DestroyBuffer(buffer);
        g_pBackgroundLoader->CopyBuffer(this, TF_CausticModel, &buffer);
        g_pBackgroundLoader->DestroyBuffer(buffer);
#ifdef PIRATES_BUGFIX
        // The original passes the buffers where their addresses belong: CopyBuffer writes into the buffer
        // (through NULL, once DetachModels has run).
        g_pBackgroundLoader->CopyBuffer(this, TF_CanopyMap, &m_canopyMaps[1]);
        g_pBackgroundLoader->CopyBuffer(this, TF_CanopyMap + 1, &m_canopyMaps[0]);
        g_pBackgroundLoader->CopyBuffer(this, TF_CanopyMap + 2, &m_canopyMaps[2]);
#else
        g_pBackgroundLoader->CopyBuffer(this, TF_CanopyMap, reinterpret_cast<void**>(m_canopyMaps[1]));
        g_pBackgroundLoader->CopyBuffer(this, TF_CanopyMap + 1, reinterpret_cast<void**>(m_canopyMaps[0]));
        g_pBackgroundLoader->CopyBuffer(this, TF_CanopyMap + 2, reinterpret_cast<void**>(m_canopyMaps[2]));
#endif
    }
    m_textures.RemoveAll();
    DetachModels();
}

void InitCanopy(CanopyPool* canopy, float dimX, float dimY, float scale)
{
    NiAVObjectPtr spModel;
    g_canopyScale = scale;
    g_canopyDimX = dimX;
    g_canopyDimY = dimY;
    g_pCanopy = canopy;
    g_bCanopyShaders = true;
    unsigned int vertexShaderVersion;
    unsigned int pixelShaderVersion;
    GetSupportedShaderVersions(&vertexShaderVersion, &pixelShaderVersion);
    if (vertexShaderVersion < s_canopyMinShaderVersion || pixelShaderVersion < s_canopyMinShaderVersion) {
        g_bCanopyShaders = false;
    } else if (g_bCanopyShaders) {
        spModel = canopy->GetModel();
        NiGeometry* geometry = NiDynamicCast(NiGeometry, NiDynamicCast(NiAVObject, spModel));
    }
}

void Terrain::DrawCanopy(NiCamera* camera)
{
    if (m_spCanopyNode == NULL || m_bCanopyHidden || !g_pLandscapeManager->m_bHighDetail) {
        return;
    }
    if (m_bCanopyDirty) {
        m_spCanopyNode->Update(0.0f);
        m_bCanopyDirty = false;
    }
    NiBound bound = m_spCanopyNode->GetWorldBound();
    NiPlane* planes = camera->GetCullingPlanes();
    for (unsigned int i = 0; i < NiCamera::MAX_PLANES; i++) {
        if (bound.WhichSide(planes[i]) == NiPlane::NEGATIVE_SIDE) {
            return;
        }
    }
    if (m_canopyCells == NULL) {
        return;
    }
    for (unsigned int i = 0; i < m_canopyWidth / (float)TERRAIN_CANOPY_CELL; i++) {
        for (unsigned int j = 0; j < m_canopyHeight / (float)TERRAIN_CANOPY_CELL; j++) {
            NiAVObject* cell = m_canopyCells[i][j];
            if (cell == NULL) {
                continue;
            }
            bound = cell->GetWorldBound();
            float radius = -bound.GetRadius();
            bool visible = true;
            NiPlane* cellPlanes = camera->GetCullingPlanes();
            for (unsigned int k = 0; k < NiCamera::MAX_PLANES; k++) {
                if (cellPlanes[k].Distance(bound.GetCenter()) <= radius) {
                    visible = false;
                    break;
                }
            }
            if (!visible) {
                continue;
            }
            if (g_bCanopyLightingPending) {
                SetTimeOfDay(g_worldTimeOfDay);
                UpdateFogShaderConstants();
                g_bCanopyLightingPending = false;
            }
            SetCanopyShaderConstants(
                NiStaticCast(CanopyCellData, NiDynamicCast(NiExtraData, m_canopyCells[i][j]->GetExtraData("CXD"))));
            m_canopyCells[i][j]->SetAppCulled(false);
            m_canopyCells[i][j]->Display(camera);
            m_canopyCells[i][j]->SetAppCulled(true);
        }
    }
}

void Terrain::SetCanopyHidden(bool hidden)
{
    m_bCanopyHidden = hidden;
    m_bCanopyDirty = true;
    if (m_canopyCells == NULL) {
        return;
    }
    for (unsigned int i = 0; i < m_canopyWidth / (float)TERRAIN_CANOPY_CELL; i++) {
        for (unsigned int j = 0; j < m_canopyHeight / (float)TERRAIN_CANOPY_CELL; j++) {
            if (m_canopyCells[i][j] != NULL) {
                m_canopyCells[i][j]->SetAppCulled(true);
            }
        }
    }
}

float Terrain::GetCanopyDensity(float x, float y)
{
    if (!m_bLoaded) {
        return 0.0f;
    }
    const NiPoint3& origin = m_spNode->GetWorldTranslate();
    int row = (int)((origin.y - y) * -CANOPY_MAP_SAMPLES / (g_canopyDimY * g_canopyScale));
    int column = (int)((x - origin.x) * CANOPY_MAP_SAMPLES / (g_canopyScale * g_canopyDimX));
    const unsigned char* density = static_cast<const unsigned char*>(m_canopyMaps[1]);
    return density[column - row * m_canopyWidth] * (1.0f / 255.0f);
}

void Terrain::LoadCanopyMap(const char* path)
{
    char indexedPath[256];
    for (unsigned int i = 0; i < TERRAIN_CANOPY_MAPS; i++) {
        MakeIndexedFilePath(path, indexedPath, i);
        g_pBackgroundLoader->AddFile(this, TF_CanopyMap + i, indexedPath);
    }
}

void Terrain::UpdateModels(float time)
{
    if (m_spSurfModel != NULL) {
        m_spSurfModel->Update(time);
    }
    if (m_spAnimatedModel != NULL) {
        double phase = fmod((double)time, TERRAIN_ANIMATED_MODEL_PERIOD);
        unsigned int frame = (unsigned int)(phase * TERRAIN_ANIMATED_MODEL_FRAMES * (float)(1.0 / TERRAIN_ANIMATED_MODEL_PERIOD));
        m_spAnimatedModel->Update(frame * TERRAIN_FRAME_TIME);
    }
    if (m_spCausticGeometry != NULL) {
#ifdef PIRATES_MODERN
        // A texture every two of the original's ~31 ms frames, by the clock: counted a drawn frame, the caustics
        // flickered faster the higher the frame rate.
        unsigned int frame =
            (unsigned int)(long long)(g_currentScaledInputLogTimeSecs * 1000.0 / TERRAIN_CAUSTIC_FRAME_MS)
            % (g_causticTextureCount * 2);
        if (frame / 2 != m_causticFrame / 2) {
            NiTexturingProperty* texturing =
                NiStaticCast(NiTexturingProperty, m_spCausticGeometry->GetProperty(NiProperty::TEXTURING));
            texturing->SetBaseTexture(g_causticTextures[frame / 2]);
        }
        m_causticFrame = frame;
        return;
#else
        m_causticFrame = (m_causticFrame + 1) % (g_causticTextureCount * 2);
#endif
        NiTexturingProperty* texturing =
            NiStaticCast(NiTexturingProperty, m_spCausticGeometry->GetProperty(NiProperty::TEXTURING));
        if (m_causticFrame % 2 == 0) {
            texturing->SetBaseTexture(g_causticTextures[m_causticFrame / 2]);
        }
    }
}

void Terrain::SetSurfModel(const char* path)
{
    if (m_surfModel != NULL) {
        free(m_surfModel);
        m_surfModel = NULL;
    }
    m_surfModel = _strdup(path);
    g_pBackgroundLoader->AddFile(this, TF_SurfModel, m_surfModel);
}

void Terrain::LoadSurfLines(const char* path)
{
    TextFileStream file;
    String line;
    if (file.OpenText(path, FM_Read, FF_None, 0) == FR_Ok) {
        while (!file.AtEnd()) {
            if (file.m_bWide == 1) {
                WideString wideLine;
                file.ReadLineWide(&wideLine);
                if (wideLine.m_chars != NULL) {
                    int length = wcslen(wideLine.m_chars);
                    if (length >= 0) {
                        WideString wideCopy(wideLine.m_chars, length);
                        String converted;
                        converted.Format("%S", wideCopy.m_chars);
                        line.Assign(converted.m_chars, converted.Length());
                    }
                }
            } else {
                file.ReadLine(&line);
            }
            float startX;
            float startY;
            float endX;
            float endY;
            if (sscanf(line.m_chars, "line = %f , %f , %f , %f", &startX, &startY, &endX, &endY) == 4) {
                m_surfLines.Add(m_width * m_scaleX * startX);
                m_surfLines.Add(-(m_height * m_scaleY * startY));
                m_surfLines.Add(m_width * m_scaleX * endX);
                m_surfLines.Add(-(m_height * m_scaleY * endY));
            }
        }
        file.Close();
    }
}

void Terrain::SetTreeModel(const char* path)
{
    if (m_treeModel != NULL) {
        free(m_treeModel);
        m_treeModel = NULL;
    }
    m_treeModel = _strdup(path);
    g_pBackgroundLoader->AddFile(this, TF_TreeModel, m_treeModel);
}

void Terrain::SetCausticModel(const char* path)
{
    if (m_causticModel != NULL) {
        free(m_causticModel);
        m_causticModel = NULL;
    }
    m_causticModel = _strdup(path);
    g_pBackgroundLoader->AddFile(this, TF_CausticModel, m_causticModel);
}

int Terrain::OnContextLoaded()
{
    if (m_bLoaded) {
        return 0;
    }
    int canopyWidth = (int)(m_width * (m_scaleX * CANOPY_MAP_SAMPLES / (g_canopyScale * g_canopyDimX)));
    int canopyHeight = (int)(m_height * (m_scaleY * CANOPY_MAP_SAMPLES / (g_canopyDimY * g_canopyScale)));
    g_pBackgroundLoader->CopyBuffer(this, TF_CanopyMap, &m_canopyMaps[0]);
    g_pBackgroundLoader->CopyBuffer(this, TF_CanopyMap + 1, &m_canopyMaps[1]);
    g_pBackgroundLoader->CopyBuffer(this, TF_CanopyMap + 2, &m_canopyMaps[2]);
    for (unsigned int i = 0; i < TERRAIN_CANOPY_MAPS; i++) {
        FBMPLoader* file = static_cast<FBMPLoader*>(g_pBackgroundLoader->GetLoader(this, TF_CanopyMap + i));
        if (file->m_pInfo->biWidth != canopyWidth || file->m_pInfo->biHeight != canopyHeight) {
            char path[256];
            char text[512];
            strcpy(path, file->m_path);
            sprintf(text,
                    "Loading canopy file [%s]. Dimensions are not correct: (expected [%d, %d], actual [%d, %d]). "
                    "This may cause a crash or canopy artifacts",
                    path, canopyWidth, canopyHeight, file->m_pInfo->biWidth, file->m_pInfo->biHeight);
            NiMessageBox(text, "Canopy Error", NULL);
        }
    }
    void* buffer;
    g_pBackgroundLoader->CopyBuffer(this, TF_SurfModel, &buffer);
    m_spSurfModel = static_cast<NiAVObject*>(buffer);
    g_pBackgroundLoader->CopyBuffer(this, TF_TreeModel, &buffer);
    m_spTreeModel = static_cast<NiAVObject*>(buffer);
    g_pBackgroundLoader->CopyBuffer(this, TF_CausticModel, &buffer);
    if (buffer != NULL) {
        NiObject* caustics = static_cast<NiObject*>(buffer);
        m_spCausticGeometry = NiStaticCast(NiGeometry, FindObjectOfType(caustics, &NiGeometry::m_RTTI));
        delete caustics;
    }
    return FLandscape::OnContextLoaded();
}

void Terrain::AttachModels()
{
    SetTimeOfDay(g_timeOfDay);
    if (g_pLandscapeManager->m_bTerrainShader) {
        if (m_spNode->GetExtraData("LM_SHADER") == NULL) {
            int values[4];
            m_spNode->AddExtraData("LM_SHADER", new NiIntegersExtraData(4, values));
        }
    }
    FlattenSpots();
    if (!g_pLandscapeManager->m_bSurfEnabled) {
        return;
    }
    char text[256];
    if (m_spSurfModel == NULL) {
        sprintf(text, "Error loading surf file: %s", m_surfModel);
        NiMessageBox(text, "Error", NULL);
    } else {
        m_spNode->AttachChild(m_spSurfModel, true);
        m_spSurfModel->SetTranslate(0.0f, 0.0f, g_pLandscapeManager->m_waterLevel * m_scaleZ);
        m_spSurfModel->UpdateProperties();
        m_spSurfModel->UpdateEffects();
        m_spSurfModel->UpdateDownwardPass(0.0f, false);
        m_spSurfModel->SetAppCulled(true);
    }
    if (m_spTreeModel == NULL) {
        sprintf(text, "Error loading tree model: %s", m_treeModel);
        NiMessageBox(text, "Error", NULL);
    } else {
        g_spWaterRoot->AttachChild(m_spTreeModel, true);
        m_spTreeModel->SetTranslate(m_spNode->GetWorldTranslate());
        m_spTreeModel->UpdateProperties();
        m_spTreeModel->UpdateEffects();
        m_spTreeModel->UpdateDownwardPass(0.0f, false);
        m_spTreeModel->SetAppCulled(true);
    }
    if (m_spCausticGeometry == NULL) {
        sprintf(text, "Error loading caustics file: %s", m_causticModel);
        return;
    }
    if (m_spCausticGeometry->GetProperty(NiProperty::TEXTURING) == NULL) {
        m_spCausticGeometry->AttachProperty(new NiTexturingProperty);
    }
    m_spNode->AttachChild(m_spCausticGeometry, true);
    m_spCausticGeometry->SetTranslate(0.0f, 0.0f, g_pLandscapeManager->m_waterLevel * m_scaleZ);
    m_spCausticGeometry->UpdateProperties();
    m_spCausticGeometry->UpdateEffects();
    m_spCausticGeometry->UpdateDownwardPass(0.0f, false);
    m_spCausticGeometry->SetAppCulled(true);
}

void Terrain::DetachModels()
{
    if (m_spSurfModel != NULL && m_spSurfModel->GetParent() != NULL) {
#ifdef PIRATES_BUGFIX
        // The original asks the tree model's parent, which is not the surf's (and crashes without a tree model).
        m_spSurfModel->GetParent()->DetachChild(m_spSurfModel);
#else
        m_spTreeModel->GetParent()->DetachChild(m_spSurfModel);
#endif
    }
    if (m_spTreeModel != NULL && m_spTreeModel->GetParent() != NULL) {
        m_spTreeModel->GetParent()->DetachChild(m_spTreeModel);
    }
    if (m_spAnimatedModel != NULL && m_spAnimatedModel->GetParent() != NULL) {
        m_spAnimatedModel->GetParent()->DetachChild(m_spAnimatedModel);
    }
    if (m_spCausticGeometry != NULL && m_spCausticGeometry->GetParent() != NULL) {
        m_spCausticGeometry->GetParent()->DetachChild(m_spCausticGeometry);
    }
    if (m_canopyMaps[1] != NULL) {
        g_pBackgroundLoader->DestroyBuffer(m_canopyMaps[1]);
    }
    if (m_canopyMaps[0] != NULL) {
        g_pBackgroundLoader->DestroyBuffer(m_canopyMaps[0]);
    }
    if (m_canopyMaps[2] != NULL) {
        g_pBackgroundLoader->DestroyBuffer(m_canopyMaps[2]);
    }
    m_spSurfModel = 0;
    m_spTreeModel = 0;
    m_spAnimatedModel = 0;
    m_spCausticGeometry = 0;
    m_canopyMaps[1] = NULL;
    m_canopyMaps[0] = NULL;
    m_canopyMaps[2] = NULL;
    m_loadedCells = 0;
    if (m_spCanopyNode == NULL) {
        return;
    }
    for (unsigned int i = 0;
         i < m_canopyWidth / (float)TERRAIN_CANOPY_CELL + (m_canopyWidth % TERRAIN_CANOPY_CELL != 0); i++) {
        for (unsigned int j = 0;
             j < m_canopyHeight / (float)TERRAIN_CANOPY_CELL + (m_canopyHeight % TERRAIN_CANOPY_CELL != 0); j++) {
            if (m_canopyCells != NULL) {
                NiAVObject* cell = m_canopyCells[i][j];
                if (cell != NULL) {
                    g_pCanopy->ReturnInstance(cell);
                    m_spCanopyNode->DetachChild(m_canopyCells[i][j]);
                }
                m_canopyCells[i][j] = 0;
                m_canopyCellUses[i][j] = 0;
            }
        }
        if (m_canopyCells != NULL) {
            if (m_canopyCells[i] != NULL) {
                delete[] m_canopyCells[i];
                m_canopyCells[i] = NULL;
            }
            if (m_canopyCellUses[i] != NULL) {
                delete[] m_canopyCellUses[i];
                m_canopyCellUses[i] = NULL;
            }
        }
    }
    if (m_canopyCellUses != NULL) {
        delete[] m_canopyCellUses;
        m_canopyCellUses = NULL;
    }
    if (m_canopyCells != NULL) {
        delete[] m_canopyCells;
        m_canopyCells = NULL;
    }
    if (m_spNode != NULL) {
        m_spNode->DetachChild(m_spCanopyNode);
        m_spCanopyNode = 0;
    }
}

void Terrain::OnCellLoaded(FLandscapeCell* cell)
{
    AddCanopyCells(cell->m_x / (m_cellWidth - 1), cell->m_y / (m_cellHeight - 1));
    m_loadedCells++;
}

void Terrain::OnCellUnloading(FLandscapeCell* cell)
{
    NiGeometry* geometry =
        NiStaticCast(NiGeometry, FindObjectOfType(NiDynamicCast(NiNode, cell->m_spNode), &NiGeometry::m_RTTI));
    if (geometry != NULL && g_pLandscapeByVertices != NULL) {
        g_pLandscapeByVertices->RemoveAt(geometry->GetVertices());
    }
    ReleaseCanopyCells(cell->m_x / (m_cellWidth - 1), cell->m_y / (m_cellHeight - 1));
    if (m_loadedCells != 0) {
        m_loadedCells--;
    }
}

void Terrain::UpdateShaderConstants()
{
    if (m_spNode == NULL) {
        return;
    }
    float params[4];
    params[0] = m_textureOffsetX;
    params[1] = m_textureOffsetY;
    params[2] = m_textureScaleX;
    if (g_pLandscapeManager != NULL) {
        params[3] = g_pLandscapeManager->m_unitsZ * LANDSCAPE_SHADER_HEIGHT_SCALE;
    } else {
        params[3] = 1.0f;
    }
    // The floats are kept in integer extra data, bit for bit.
    NiIntegersExtraData* data = NiStaticCast(NiIntegersExtraData, m_spNode->GetExtraData("LM_SHADER"));
    if (data == NULL) {
        data = new NiIntegersExtraData(4, reinterpret_cast<const int*>(params));
        m_spNode->AddExtraData("LM_SHADER", data);
    }
    data->SetArray(4, reinterpret_cast<const int*>(params));
    NiD3DShaderFactory::UpdateGlobalShaderConstant("f4LandscapeParams", sizeof(params), params);
    float values[4];
    values[0] = 4.0f;
    values[1] = 255.0f;
    values[2] = m_scaleX;
    values[3] = m_scaleZ;
    data = NiStaticCast(NiIntegersExtraData, m_spNode->GetExtraData("LM_SHADER2"));
    if (data == NULL) {
        data = new NiIntegersExtraData(4, reinterpret_cast<const int*>(values));
        m_spNode->AddExtraData("LM_SHADER2", data);
    }
    data->SetArray(4, reinterpret_cast<const int*>(values));
    NiD3DShaderFactory::UpdateGlobalShaderConstant("f4LandscapeValues", sizeof(values), values);
}

void Terrain::AddCanopyCells(unsigned int column, unsigned int row)
{
    if (m_spCanopyNode == NULL) {
        m_canopyWidth = (unsigned int)(m_width * m_scaleX * CANOPY_MAP_SAMPLES / (g_canopyScale * g_canopyDimX));
        m_canopyHeight = (unsigned int)(m_height * m_scaleY * CANOPY_MAP_SAMPLES / (g_canopyDimY * g_canopyScale));
        if (!g_bCanopyShaders) {
            return;
        }
        m_spCanopyNode = new NiNode(0);
        m_spCanopyNode->SetTranslate(0.0f, 0.0f, 0.0f);
        m_spCanopyNode->SetScale(1.0f);
        m_spNode->AttachChild(m_spCanopyNode, true);
        m_canopyCellUses = new signed char*[m_canopyWidth];
        m_canopyCells = new NiGeometryPtr*[m_canopyWidth];
        for (unsigned int i = 0;
             i < m_canopyWidth / (float)TERRAIN_CANOPY_CELL + (m_canopyWidth % TERRAIN_CANOPY_CELL != 0); i++) {
            m_canopyCellUses[i] = new signed char[m_canopyHeight];
            m_canopyCells[i] = new NiGeometryPtr[m_canopyHeight];
            for (unsigned int j = 0;
                 j < m_canopyHeight / (float)TERRAIN_CANOPY_CELL + (m_canopyHeight % TERRAIN_CANOPY_CELL != 0);
                 j++) {
                m_canopyCellUses[i][j] = 0;
                m_canopyCells[i][j] = 0;
            }
        }
    }
    if (!g_bCanopyShaders) {
        return;
    }
    FLandscapeCell* cell = m_cells != NULL ? m_cells[column][row] : NULL;
    unsigned int firstColumn =
        (unsigned int)((float)cell->m_x / m_width * (m_canopyWidth * (1.0f / TERRAIN_CANOPY_CELL)));
    unsigned int lastColumn =
        (unsigned int)((float)(cell->m_x + cell->m_width) / m_width * (m_canopyWidth * CANOPY_CELL_INSIDE));
    unsigned int firstRow =
        (unsigned int)((float)cell->m_y / m_height * (m_canopyHeight * (1.0f / TERRAIN_CANOPY_CELL)));
    unsigned int lastRow =
        (unsigned int)((float)(cell->m_y + cell->m_height) / m_height * (m_canopyHeight * CANOPY_CELL_INSIDE));
    for (unsigned int i = firstColumn; i <= lastColumn; i++) {
        for (unsigned int j = firstRow; j <= lastRow; j++) {
            if (m_canopyCellUses[i][j] < 0) {
                continue;
            }
            if (m_canopyCellUses[i][j] == 0 && !CreateCanopyCell(i, j)) {
                continue;
            }
            m_canopyCellUses[i][j]++;
        }
    }
}

void Terrain::ReleaseCanopyCells(unsigned int column, unsigned int row)
{
    if (!g_bCanopyShaders) {
        return;
    }
    FLandscapeCell* cell = m_cells != NULL ? m_cells[column][row] : NULL;
    unsigned int firstColumn =
        (unsigned int)((float)cell->m_x / m_width * (m_canopyWidth * (1.0f / TERRAIN_CANOPY_CELL)));
    unsigned int lastColumn =
        (unsigned int)((float)(cell->m_x + cell->m_width) / m_width * (m_canopyWidth * CANOPY_CELL_INSIDE));
    unsigned int firstRow =
        (unsigned int)((float)cell->m_y / m_height * (m_canopyHeight * (1.0f / TERRAIN_CANOPY_CELL)));
#ifdef PIRATES_BUGFIX
    // The original releases only the first row of the canopy cells AddCanopyCells counted: the others are never
    // given back and their counts only grow.
    unsigned int lastRow =
        (unsigned int)((float)(cell->m_y + cell->m_height) / m_height * (m_canopyHeight * CANOPY_CELL_INSIDE));
#else
    unsigned int lastRow = firstRow;
#endif
    for (unsigned int i = firstColumn; i <= lastColumn; i++) {
        for (unsigned int j = firstRow; j <= lastRow; j++) {
            if (m_canopyCellUses == NULL || m_canopyCellUses[i][j] < 0) {
                continue;
            }
            if (m_canopyCellUses[i][j] > 0) {
                m_canopyCellUses[i][j]--;
            }
            if (m_canopyCellUses[i][j] != 0 || m_canopyCells[i][j] == NULL) {
                continue;
            }
            m_canopyCells[i][j]->GetParent()->DetachChild(m_canopyCells[i][j]);
            NiAVObject* instance = m_canopyCells[i][j];
            g_pCanopy->ReturnInstance(instance);
            m_canopyCells[i][j] = 0;
        }
    }
}

bool Terrain::CreateCanopyCell(unsigned int column, unsigned int row)
{
    bool bEmpty = true;
    CanopyCellData* data = new CanopyCellData;
    const unsigned char* heights = static_cast<const unsigned char*>(m_canopyMaps[0]);
    const unsigned char* densities = static_cast<const unsigned char*>(m_canopyMaps[1]);
    const unsigned char* shadows = static_cast<const unsigned char*>(m_canopyMaps[2]);
    CanopySample sample;
    sample.unused = 0.0f;
    for (unsigned int x = 0; x < TERRAIN_CANOPY_CELL; x++) {
        for (unsigned int y = 0; y < TERRAIN_CANOPY_CELL; y++) {
            if (column * TERRAIN_CANOPY_CELL + x < m_canopyWidth && y + row * TERRAIN_CANOPY_CELL < m_canopyHeight) {
                unsigned int index = (y + row * TERRAIN_CANOPY_CELL) * m_canopyWidth + column * TERRAIN_CANOPY_CELL + x;
                sample.height = (heights[index] - 128) / g_canopyScale * m_scaleZ;
                sample.density = densities[index] * (1.0f / 255.0f);
                sample.shadow = shadows[index] * (1.0f / 255.0f);
                if (sample.density > 0.5f) {
                    bEmpty = false;
                }
            } else {
                sample.height = 0.0f;
                sample.density = 0.0f;
                sample.shadow = 0.0f;
            }
            data->m_samples[x][TERRAIN_CANOPY_CELL - 1 - y] = sample;
        }
    }
    if (bEmpty) {
        delete data;
        m_canopyCellUses[column][row] = CANOPY_CELL_EMPTY;
        return false;
    }
    NiAVObjectPtr spInstance = g_pCanopy->TakeInstance();
    m_canopyCells[column][row] = NiDynamicCast(NiGeometry, spInstance);
    m_canopyCells[column][row]->RemoveExtraData("CXD");
    m_canopyCells[column][row]->AddExtraData("CXD", data);
    m_canopyCells[column][row]->SetScale(g_canopyScale);
    m_canopyCells[column][row]->SetTranslate(column * g_canopyDimX * g_canopyScale,
                                             -(row * g_canopyDimY * g_canopyScale), m_scaleZ * CANOPY_BASE_HEIGHT);
    NiShaderFactory::AttachShader(m_canopyCells[column][row], "TCanopy", 0);
    m_canopyCells[column][row]->SetName("Canopy");
    m_spCanopyNode->AttachChild(m_canopyCells[column][row], true);
    m_canopyCells[column][row]->UpdateProperties();
    m_canopyCells[column][row]->SetAppCulled(true);
    m_bCanopyDirty = true;
    return true;
}

void Terrain::UpdateCanopyHeights()
{
    const unsigned char* heights = static_cast<const unsigned char*>(m_canopyMaps[0]);
    for (unsigned int i = 0;
         i < m_canopyWidth / (float)TERRAIN_CANOPY_CELL + (m_canopyWidth % TERRAIN_CANOPY_CELL != 0); i++) {
        for (unsigned int j = 0;
             j < m_canopyHeight / (float)TERRAIN_CANOPY_CELL + (m_canopyHeight % TERRAIN_CANOPY_CELL != 0); j++) {
            if (m_canopyCells == NULL || m_canopyCells[i][j] == NULL) {
                continue;
            }
            CanopyCellData* data = NiStaticCast(CanopyCellData, m_canopyCells[i][j]->GetExtraData("CXD"));
            if (data != NULL) {
                for (unsigned int x = 0; x < TERRAIN_CANOPY_CELL; x++) {
                    for (unsigned int y = 0; y < TERRAIN_CANOPY_CELL; y++) {
                        // Only the sample count bounds the index: past the map's right edge it reads the next row.
                        int index = m_canopyWidth * (j * TERRAIN_CANOPY_CELL + y) + i * TERRAIN_CANOPY_CELL + x;
                        CanopySample& sample = data->m_samples[x][TERRAIN_CANOPY_CELL - 1 - y];
#ifdef PIRATES_BUGFIX
                        // The original reads one sample past the map.
                        if (index < 0 || index >= (int)(m_canopyHeight * m_canopyWidth)) {
#else
                        if (index < 0 || index > (int)(m_canopyHeight * m_canopyWidth)) {
#endif
                            sample.height = 0.0f;
                            sample.density = 0.0f;
                            sample.shadow = 0.0f;
                            sample.unused = 0.0f;
                        } else {
                            sample.height = (heights[index] - 128) / g_canopyScale * m_scaleZ;
                        }
                    }
                }
            }
            m_canopyCells[i][j]->SetTranslate((float)i * g_canopyDimX * g_canopyScale,
                                              -((float)j * g_canopyDimY * g_canopyScale),
                                              m_scaleZ * CANOPY_BASE_HEIGHT);
            m_canopyCells[i][j]->Update(0.0f, true);
        }
    }
}

bool LoadCausticImages(const char* format, unsigned int count)
{
    char path[256];
    g_causticTextures = new NiTexturePtr[count];
    g_causticTextureCount = count;
    for (unsigned int i = 0; i < count; i++) {
        sprintf(path, format, i);
        g_causticTextures[i] = LoadTexture(path, 0);
        if (g_causticTextures[i] == NULL) {
            NiMessageBox(path, "File not found", NULL);
            return false;
        }
    }
    return true;
}

void DeleteCausticImages()
{
#ifdef PIRATES_BUGFIX
    // The original empties a fixed 32 entries, past the end of a shorter array, and through NULL without one.
    for (unsigned int i = 0; g_causticTextures != NULL && i < g_causticTextureCount; i++) {
#else
    for (int i = 0; i < s_causticTextureSlots; i++) {
#endif
        g_causticTextures[i] = 0;
    }
    if (g_causticTextures != NULL) {
        delete[] g_causticTextures;
        g_causticTextures = NULL;
    }
}

void Terrain::SaveTextures()
{
    m_textures.RemoveAll();
    for (unsigned int i = 0; i < LANDSCAPE_TEXTURE_COUNT; i++) {
        if (GetLandscapeTexture(i) != NULL) {
            m_textures.SetAt((unsigned char)i, GetLandscapeTexture(i));
        }
    }
}

void Terrain::RestoreTextures()
{
    NiTMapIterator pos = m_textures.GetFirstPos();
    while (pos != NULL) {
        unsigned char id;
        NiTexturePtr spTexture;
        m_textures.GetNext(pos, id, spTexture);
        SetLandscapeTexture(id, spTexture);
    }
    UpdateCellTextures();
}

void Terrain::SetTextureOffsetX(float offset)
{
    m_textureOffsetX = (float)fmod((double)(offset * m_textureScaleX), 1.0);
    UpdateShaderConstants();
}

void Terrain::SetTextureOffsetY(float offset)
{
    m_textureOffsetY = (float)fmod((double)(offset * m_textureScaleY), 1.0);
    UpdateShaderConstants();
}

void Terrain::SetScaleZ(float scale)
{
    m_scaleZ = scale;
    UpdateShaderConstants();
}

void Terrain::DrawModels(bool drawTrees, NiCamera* camera)
{
    if (m_spTreeModel != NULL && drawTrees && g_pLandscapeManager->m_worldDetail > 1 && m_loadedCells != 0) {
        m_spTreeModel->SetAppCulled(false);
        m_spTreeModel->CullShow(camera);
        m_spTreeModel->SetAppCulled(true);
    }
    if (m_spCausticGeometry != NULL && g_pLandscapeManager->m_worldDetail > 3) {
        m_spCausticGeometry->SetAppCulled(false);
        m_spCausticGeometry->CullShow(camera);
        m_spCausticGeometry->SetAppCulled(true);
    }
    if (m_spSurfModel != NULL && g_pLandscapeManager->m_worldDetail > 0) {
        m_spSurfModel->SetAppCulled(false);
        m_spSurfModel->CullShow(camera);
        m_spSurfModel->SetAppCulled(true);
    }
}

// Twice the larger plus the smaller of the two offsets: an octagonal approximation of twice the distance.
static inline int GetOctagonalDistance2(int dx, int dy)
{
    if (dx < 0) {
        dx = -dx;
    }
    if (dy < 0) {
        dy = -dy;
    }
    if (dx > dy) {
        return dy + dx * 2;
    }
    return dx + dy * 2;
}

void Terrain::FlattenSpots()
{
    if (m_heights == NULL || !m_bLoaded) {
        return;
    }
    NiTListIterator pos = g_pLandscapeManager->m_flatSpots.GetHeadPos();
    while (pos != NULL) {
        LandscapeFlatSpot* spot = g_pLandscapeManager->m_flatSpots.GetNext(pos);
        const NiPoint3& origin = m_spNode->GetWorldTranslate();
        float left = origin.x;
        float top = origin.y;
        float right = (m_width - 1.0f) * m_scaleX + left;
        float bottom = top - (m_height - 1.0f) * m_scaleY;
        float height;
        if (spot->height < 0.0f) {
            height = GetHeight(NiPoint3(spot->x, spot->y, spot->height), NULL);
        } else {
            height = spot->height;
        }
        if (spot->y < bottom || spot->y > top || spot->x < left || spot->x > right) {
            continue;
        }
        int column = RoundHalfTowardZero((spot->x - left - spot->radius * FLAT_SPOT_REACH) / m_scaleX);
        int row = RoundHalfTowardZero((top - spot->y - spot->radius * FLAT_SPOT_REACH) / m_scaleY);
        int columns = RoundHalfTowardZero(spot->radius * (2 * FLAT_SPOT_REACH) / m_scaleX);
        int rows = RoundHalfTowardZero(spot->radius * (2 * FLAT_SPOT_REACH) / m_scaleY);
        if (column < 0) {
            column = 0;
        } else if (column > (int)m_width) {
            column = m_width;
        }
        if (row < 0) {
            row = 0;
        } else if (row > (int)m_height) {
            row = m_height;
        }
        if (columns < 0) {
            columns = 0;
        } else if (columns > (int)m_width - column - 1) {
            columns = m_width - column - 1;
        }
        if (rows < 0) {
            rows = 0;
        } else if (rows > (int)m_height - row - 1) {
            rows = m_height - row - 1;
        }
        for (int i = column; i < column + columns; i++) {
            for (int j = row; j < row + rows; j++) {
                unsigned char* sample = &m_heights[m_width * j + i];
                if (*sample <= g_pLandscapeManager->m_waterLevel) {
                    continue;
                }
                float distance =
                    GetOctagonalDistance2(i - columns / 2 - column, j - rows / 2 - row) / 2 * m_scaleX;
                if (distance > spot->radius * 2) {
                    continue;
                }
                unsigned char flat = (unsigned char)(height / m_scaleZ + g_pLandscapeManager->m_waterLevel);
                if (distance < spot->radius) {
                    *sample = flat;
                } else {
                    *sample = (unsigned char)((distance - spot->radius) / spot->radius * (*sample - flat) + flat);
                }
            }
        }
    }
}

void Terrain::FlattenFeatures()
{
    if (m_heights == NULL || !m_bLoaded) {
        return;
    }
    NiTListIterator pos = g_pLandscapeManager->m_features.GetHeadPos();
    while (pos != NULL) {
        LandscapeFeature* feature = g_pLandscapeManager->m_features.GetNext(pos);
        const NiPoint3& origin = m_spNode->GetWorldTranslate();
        float left = origin.x;
        float top = origin.y;
        float right = (m_width - 1.0f) * m_scaleX + left;
        float bottom = top - (m_height - 1.0f) * m_scaleY;
        float height;
        if (feature->height < 0.0f) {
            height = GetHeight(NiPoint3(feature->x, feature->y, feature->height), NULL);
        } else {
            height = feature->height;
        }
        if (feature->y < bottom || feature->y > top || feature->x < left || feature->x > right ||
            feature->bApplied) {
            continue;
        }
        int column = RoundHalfTowardZero((feature->x - left - feature->radius * FLAT_SPOT_REACH) / m_scaleX);
        int row = RoundHalfTowardZero((top - feature->y - feature->radius * FLAT_SPOT_REACH) / m_scaleY);
        int columns = RoundHalfTowardZero(feature->radius * (2 * FLAT_SPOT_REACH) / m_scaleX);
        int rows = RoundHalfTowardZero(feature->radius * (2 * FLAT_SPOT_REACH) / m_scaleY);
        if (column < 1) {
            column = 1;
        } else if (column > (int)m_width) {
            column = m_width;
        }
        if (row < 1) {
            row = 1;
        } else if (row > (int)m_height) {
            row = m_height;
        }
        if (columns < 0) {
            columns = 0;
        } else if (columns > (int)m_width - column - 2) {
            columns = m_width - column - 2;
        }
        if (rows < 0) {
            rows = 0;
        } else if (rows > (int)m_height - row - 2) {
            rows = m_height - row - 2;
        }
        if (columns == 0 || rows == 0) {
            continue;
        }
        feature->columns = (unsigned short)columns;
        feature->bApplied = true;
        feature->column = (unsigned short)column;
        feature->row = (unsigned short)row;
        feature->rows = (unsigned short)rows;
        feature->savedHeights = new unsigned char[rows * columns];
        feature->savedNormals = new unsigned char[rows * columns * 3];
        for (int i = column; i < column + columns; i++) {
            for (int j = row; j < row + rows; j++) {
                int saved = (j - row) * columns + i - column;
                feature->savedHeights[saved] = m_heights[m_width * j + i];
                feature->savedNormals[saved * 3] = m_normals[(m_width * j + i) * 3];
                feature->savedNormals[saved * 3 + 1] = m_normals[(m_width * j + i) * 3 + 1];
                feature->savedNormals[saved * 3 + 2] = m_normals[(m_width * j + i) * 3 + 2];
                if (m_heights[m_width * j + i] <= g_pLandscapeManager->m_waterLevel) {
                    continue;
                }
                float distance =
                    GetOctagonalDistance2(i - columns / 2 - column, j - rows / 2 - row) / 2 * m_scaleX;
                if (distance > feature->radius * 2) {
                    continue;
                }
                unsigned char flat = (unsigned char)(height / m_scaleZ + g_pLandscapeManager->m_waterLevel);
                if (distance < feature->radius) {
                    m_heights[m_width * j + i] = flat;
                } else {
                    unsigned char* sample = &m_heights[m_width * j + i];
                    *sample = (unsigned char)((distance - feature->radius) / feature->radius * (*sample - flat) + flat);
                }
                m_normals[(m_width * j + i) * 3] = 0x80;
                m_normals[(m_width * j + i) * 3 + 1] = 0x80;
                m_normals[(m_width * j + i) * 3 + 2] = 0xff;
            }
        }
    }
}

void Terrain::RestoreFeatures()
{
    if (m_heights == NULL || !m_bLoaded) {
        return;
    }
    NiTListIterator pos = g_pLandscapeManager->m_features.GetTailPos();
    while (pos != NULL) {
        LandscapeFeature* feature = g_pLandscapeManager->m_features.GetPrev(pos);
        if (!feature->bApplied) {
            continue;
        }
        const NiPoint3& origin = m_spNode->GetWorldTranslate();
        float left = origin.x;
        float top = origin.y;
        if (feature->y < top - (m_height - 1.0f) * m_scaleY || feature->y > top || feature->x < left ||
            feature->x > (m_width - 1.0f) * m_scaleX + left) {
            continue;
        }
        int column = feature->column;
        int row = feature->row;
        int columns = feature->columns;
        int rows = feature->rows;
        if (column < 0) {
            column = 0;
        } else if (column > (int)m_width) {
            column = m_width;
        }
        if (row < 0) {
            row = 0;
        } else if (row > (int)m_height) {
            row = m_height;
        }
        if (columns < 0) {
            columns = 0;
        } else if (columns > (int)m_width - column - 1) {
            columns = m_width - column - 1;
        }
        if (rows < 0) {
            rows = 0;
        } else if (rows > (int)m_height - row - 1) {
            rows = m_height - row - 1;
        }
        if (columns == 0 || rows == 0) {
            continue;
        }
        feature->bApplied = false;
        for (int i = column; i < column + columns; i++) {
            for (int j = row; j < row + rows; j++) {
                int saved = (j - row) * columns + i - column;
                m_heights[m_width * j + i] = feature->savedHeights[saved];
                m_normals[(m_width * j + i) * 3] = feature->savedNormals[saved * 3];
                m_normals[(m_width * j + i) * 3 + 1] = feature->savedNormals[saved * 3 + 1];
                m_normals[(m_width * j + i) * 3 + 2] = feature->savedNormals[saved * 3 + 2];
            }
        }
        if (feature->savedHeights != NULL) {
            delete[] feature->savedHeights;
            feature->savedHeights = NULL;
        }
        if (feature->savedNormals != NULL) {
            delete[] feature->savedNormals;
            feature->savedNormals = NULL;
        }
    }
}

void SetCanopyShaderConstants(CanopyCellData* data)
{
    char name[256];
    for (unsigned int i = 0; i < TERRAIN_CANOPY_CELL; i++) {
        for (unsigned int j = 0; j < TERRAIN_CANOPY_CELL; j++) {
            sprintf(name, "f4Canopy%d%d", i, j);
            NiD3DShaderFactory::UpdateGlobalShaderConstant(name, sizeof(CanopySample), &data->m_samples[j][i]);
        }
    }
}

bool Terrain::IsSurfaceType(float x, float y, const char* types, bool matchUntyped)
{
    NiPoint3 position(x, y, 0.0f);
    unsigned int code;
    if (!GetTerrainCode(position, &code)) {
        return false;
    }
    LandscapeSurfaceTypes surfaces = {0};
    LandscapeSurfaceTypes* found = NULL;
    if (m_pSurfaceTypes->GetAt(code & 0xfff, found)) {
        surfaces = *found;
    }
    for (; *types != '\0'; types++) {
        for (int i = 0; surfaces.types[i] != '\0' && i < LANDSCAPE_SAMPLE_TYPES; i++) {
            if (surfaces.types[i] == *types) {
                return true;
            }
        }
    }
    if (matchUntyped && surfaces.types[0] == '\0') {
        return true;
    }
    return false;
}
