#include "land/LandBattleGrid.h"

#include <new>
#include <stdio.h>
#include <string.h>

#include <NiMain.h>

#include "game/GameGlobals.h"
#include "render/FShadowManager.h"
#include "render/Renderer.h"
#include "render/SceneGraph.h"
#include "terrain/LandscapeConfig.h"

static const unsigned short s_landGroundSize = 100;       // percent
static const unsigned short s_landShadowSize = 150;       // the tree shadows reach past their cell
static const unsigned short s_landGroundResolution = 5;

LandGroundDecals::LandGroundDecals()
{
    m_bBuilt = false;
    m_pBuilder = NULL;
    memset(m_cellLayers, 0, sizeof(m_cellLayers));
    memset(m_cellOffset, 0, sizeof(m_cellOffset));
    memset(m_cellLocks, 0, sizeof(m_cellLocks));
    for (int layer = 0; layer < LGL_COUNT; layer++) {
        m_layers[layer] = NULL;
        m_layerSize[layer] = s_landGroundSize;
        m_textureSpan[layer] = s_landGroundSize;
        m_resolution[layer] = s_landGroundResolution;
        m_textureTiles[layer].u = 1;
        m_textureTiles[layer].v = 1;
        m_layerHidden[layer] = false;
        for (int x = 0; x < LAND_GRID_SIZE; x++) {
            for (int y = 0; y < LAND_GRID_SIZE; y++) {
                m_cellTile[layer][x][y].u = 0;
                m_cellTile[layer][x][y].v = 0;
            }
        }
    }
}

LandGroundDecals::~LandGroundDecals()
{
    for (int layer = 0; layer < LGL_COUNT; layer++) {
        if (m_layers[layer] != NULL && m_layers[layer]->GetParent() != NULL) {
            m_layers[layer]->GetParent()->DetachChild(m_layers[layer]);
        }
        m_layers[layer] = NULL;
    }
}

void LandGroundDecals::Build()
{
    m_bBuilt = true;
    NiAlphaProperty* alpha = new NiAlphaProperty;
    NiZBufferProperty* zbuffer = new NiZBufferProperty;
    NiVertexColorProperty* vertexColor = new NiVertexColorProperty;
    alpha->SetAlphaBlending(true);
    alpha->SetSrcBlendMode(NiAlphaProperty::ALPHA_SRCALPHA);
    alpha->SetDestBlendMode(NiAlphaProperty::ALPHA_INVSRCALPHA);
    alpha->SetAlphaTesting(true);
    alpha->SetTestMode(NiAlphaProperty::TEST_GREATER);
    alpha->SetTestRef(0);
    alpha->SetNoSorter(true);
    zbuffer->SetZBufferTest(false);
    zbuffer->SetZBufferWrite(false);
    vertexColor->SetLightingMode(NiVertexColorProperty::LIGHTING_E_A_D);
    vertexColor->SetSourceMode(NiVertexColorProperty::SOURCE_AMB_DIFF);

    for (int layer = 0; layer < LGL_COUNT; layer++) {
        int vertexCount = m_resolution[layer] * m_resolution[layer];
        m_pBuilder = new QuadMeshBuilder(vertexCount, (m_resolution[layer] - 1) * (m_resolution[layer] - 1) * 2,
                                         QMB_Strips);
        for (int row = 0; row < m_resolution[layer] - 1; row++) {
            for (int column = 0; column < m_resolution[layer] - 1; column++) {
                unsigned short quad[4];
                quad[0] = m_resolution[layer] * row + column;
                quad[1] = quad[0] + 1;
                quad[2] = quad[0] + m_resolution[layer];
                quad[3] = quad[2] + 1;
                m_pBuilder->AddQuad(quad, false);
            }
        }

        // Every cell's square is made and joined to one strip.
        unsigned int bit = 1 << layer;
        NiTriStrips* merged = NULL;
        NiTriStrips* pieces[LAND_GRID_SIZE][LAND_GRID_SIZE];
        for (int x = 0, cornerX = 0; cornerX < LAND_GRID_SIZE * LAND_CELL_SIZE; x++, cornerX += LAND_CELL_SIZE) {
            for (int y = 0, cornerY = 0; cornerY < LAND_GRID_SIZE * LAND_CELL_SIZE; y++, cornerY += LAND_CELL_SIZE) {
#ifdef PIRATES_BUGFIX
                // The original clears the bit of cell [x][x], the diagonal, for every y. SetUpLandGround turns the
                // squares on and off afterwards, which puts the bits right where they matter.
                m_cellLayers[x][y] &= ~bit;
#else
                m_cellLayers[x][x] &= ~bit;
#endif
                pieces[x][y] = NULL;
                if (m_cellLocks[x][y] & bit) {
                    continue;
                }
                m_cellLayers[x][y] |= bit;
                NiPoint3* positions;
                NiPoint3* normals;
                NiPoint2* uvs;
                MakeCellPositions(layer, x, y, &positions, &normals);
                MakeCellUVs(layer, x, y, &uvs);
                NiTriStrips* piece = static_cast<NiTriStrips*>(
                    m_pBuilder->Create((unsigned short)vertexCount, positions, normals, uvs, 1, 0));
                pieces[x][y] = piece;
#ifdef PIRATES_BUGFIX
                // The arrays are made with new[]; the original frees them with the scalar delete.
                delete[] positions;
                delete[] normals;
                delete[] uvs;
#else
                if (positions != NULL) {
                    delete positions;
                    positions = NULL;
                }
                if (normals != NULL) {
                    delete normals;
                    normals = NULL;
                }
                if (uvs != NULL) {
                    delete uvs;
                    uvs = NULL;
                }
#endif
                piece->GetModelData()->CreateColors(false);
                NiColorA* colors = piece->GetModelData()->GetColors();
                for (int i = 0; i < pieces[x][y]->GetVertexCount(); i++) {
                    colors[i] = NiColorA::WHITE;
                }
                piece->SetTranslate(NiPoint3((float)cornerX, (float)cornerY, 0.0f));
                LandGroundRange& range = m_cellRange[layer][x][y];
                if (merged == NULL) {
                    NiTriStripsData* data = static_cast<NiTriStripsData*>(piece->GetModelData());
                    range.first = 0;
                    range.end = data->GetStripCount() * 2 + data->GetTriangleCount();
                    merged = piece;
                } else {
                    merged->Update(0.0f);
                    piece->Update(0.0f);
                    NiTriStripsData* mergedData = static_cast<NiTriStripsData*>(merged->GetModelData());
                    range.first = (mergedData->GetStripCount() + 1) * 2 + mergedData->GetTriangleCount();
                    NiTriStrips* joined = MergeTriStrips(merged, piece);
                    NiTriStripsData* data = static_cast<NiTriStripsData*>(piece->GetModelData());
                    range.end = data->GetStripCount() * 2 + data->GetTriangleCount() + range.first;
                    delete merged;
                    if (piece != NULL) {
                        delete piece;
                        pieces[x][y] = NULL;
                    }
                    merged = joined;
                }
            }
        }
        if (m_pBuilder != NULL) {
            delete m_pBuilder;
            m_pBuilder = NULL;
        }

        m_layers[layer] = merged;
        if (merged == NULL) {
            continue;
        }
        if (m_textures[layer] != NULL) {
            NiTexturingProperty* texturing = new NiTexturingProperty;
            texturing->SetBaseTexture(m_textures[layer]);
            texturing->SetBaseFilterMode(NiTexturingProperty::FILTER_TRILERP);
            texturing->SetBaseClampMode(NiTexturingProperty::CLAMP_S_CLAMP_T);
            merged->AttachProperty(texturing);
        }
        NiMaterialProperty* material = new NiMaterialProperty;
        material->SetAlpha(1.0f);
        material->SetAmbientColor(NiColor::WHITE);
        material->SetDiffuseColor(NiColor::WHITE);
        material->SetEmittance(g_tavernBackgroundColor);
        merged->AttachProperty(material);
        char name[64];
        sprintf(name, "LBGridL%d", layer);
        g_spCutsceneRoot->AttachChild(merged, true);
        merged->AttachProperty(alpha);
        merged->AttachProperty(zbuffer);
        merged->AttachProperty(vertexColor);
        merged->SetTranslate(NiPoint3(m_originX, m_originY, 0.0f));
        merged->SetName(name);
        merged->Update(0.0f);
        merged->UpdateProperties();
        merged->UpdateEffects();
    }
}

void LandGroundDecals::ShowLayers(bool show)
{
    for (int layer = 0; layer < LGL_COUNT; layer++) {
        if (m_layers[layer] != NULL) {
            m_layers[layer]->SetAppCulled(!show || m_layerHidden[layer]);
        }
    }
}

void LandGroundDecals::SetCell(unsigned short layer, unsigned short gridX, unsigned short gridY, bool on, float alpha)
{
    unsigned short& shown = m_cellLayers[gridX][gridY];
    if (((shown & (1 << layer)) != 0) == on || (m_cellLocks[gridX][gridY] & (1 << layer))) {
        return;
    }
    if (on) {
        shown |= 1 << layer;
    } else {
        shown &= ~(1 << layer);
    }
    NiTriStripsData* data = static_cast<NiTriStripsData*>(m_layers[layer]->GetModelData());
    NiColorA* colors = data->GetColors();
    unsigned short* strips = data->GetStripLists();
    float layerAlpha = 1.0f;
    if (!on) {
        layerAlpha = 0.0f;
    }
    static_cast<NiMaterialProperty*>(m_layers[layer]->GetProperty(NiProperty::MATERIAL))->SetAlpha(layerAlpha);
    const LandGroundRange& range = m_cellRange[layer][gridX][gridY];
    for (int i = range.first; i < range.end; i++) {
        colors[strips[i]].a = on ? alpha : 0.0f;
    }
    m_layers[layer]->GetModelData()->MarkAsChanged(NiGeometryData::COLOR_MASK);
}

void LandGroundDecals::SetLayerTexture(unsigned short layer, const char* path)
{
    m_textures[layer] = NULL;
    m_textures[layer] = LoadTexture(path, NULL);
    if (m_layers[layer] == NULL) {
        return;
    }
    NiTexturingProperty* texturing =
        static_cast<NiTexturingProperty*>(m_layers[layer]->GetProperty(NiProperty::TEXTURING));
    if (texturing == NULL) {
        texturing = new NiTexturingProperty;
        texturing->SetBaseFilterMode(NiTexturingProperty::FILTER_TRILERP);
        texturing->SetBaseClampMode(NiTexturingProperty::CLAMP_S_CLAMP_T);
        m_layers[layer]->AttachProperty(texturing);
    }
    texturing->SetBaseTexture(m_textures[layer]);
}

void LandGroundDecals::MakeCellPositions(unsigned short layer, unsigned short gridX, unsigned short gridY,
                                         NiPoint3** positions, NiPoint3** normals)
{
    unsigned short n = m_resolution[layer];
    float step = m_layerSize[layer] * 0.01f * (1.0f / (n - 1)) * LAND_CELL_SIZE;
    *positions = new NiPoint3[(unsigned short)(n * n)];
    *normals = new NiPoint3[(unsigned short)(n * n)];
    for (int i = 0; i < m_resolution[layer]; i++) {
        for (int j = 0; j < m_resolution[layer]; j++) {
            const LandGroundOffset& offset = m_cellOffset[layer][gridX][gridY];
            float x = (float)(offset.dx + gridX * LAND_CELL_SIZE) + i * step;
            float y = j * step + (float)(offset.dy + gridY * LAND_CELL_SIZE);
            float z = g_pLandscapeManager->GetGroundHeight(true, x + m_originX, y + m_originY, true);
            NiPoint3& position = (*positions)[m_resolution[layer] * j + i];
            position.x = x - gridX * (float)LAND_CELL_SIZE;
            position.y = y - gridY * (float)LAND_CELL_SIZE;
            position.z = z;
            (*normals)[m_resolution[layer] * j + i] = g_pLandscapeManager->m_groundNormal;
        }
    }
}

void LandGroundDecals::MakeCellUVs(unsigned short layer, unsigned short gridX, unsigned short gridY, NiPoint2** uvs)
{
    float span = m_textureSpan[layer];
    unsigned short n = m_resolution[layer];
    float step = span / ((n - 1) * 100.0f);
    float tilesU = m_textureTiles[layer].u;
    float stepU = step / tilesU;
    const LandGroundTile& tile = m_cellTile[layer][gridX][gridY];
    float tilesV = m_textureTiles[layer].v;
    float stepV = step / tilesV;
    float border = (1.0f - span * 0.01f) * 0.5f;
    float startU = tile.u / tilesU + border;
    float startV = tile.v / tilesV + border;
    *uvs = new NiPoint2[(unsigned short)(n * n)];
    for (int i = 0; i < m_resolution[layer]; i++) {
        for (int j = 0; j < m_resolution[layer]; j++) {
            // The texture runs against the vertex order: the first vertex gets the last coordinates.
            NiPoint2& uv = (*uvs)[(m_resolution[layer] - i) * m_resolution[layer] - j - 1];
            uv.x = i * stepU + startU;
            uv.y = j * stepV + startV;
        }
    }
}

void SetUpLandGround()
{
    g_pLandGround->SetLayerTexture(LGL_TreeShadows, "lb_treeshadows.dds");
    g_pLandGround->SetLayerTexture(LGL_Rocks, "lb_rockground.dds");
    g_pLandGround->SetLayerTexture(LGL_Grid, "lb_grid.dds");
    g_pLandGround->SetLayerTexture(LGL_Target, "lb_target.dds");
    g_pLandGround->SetLayerTexture(LGL_Move, "lb_movesquare.dds");
    g_pLandGround->SetLayerTexture(LGL_Attack, "lb_attksquare.dds");
    g_pLandGround->m_layerSize[LGL_TreeShadows] = s_landShadowSize;
    // Tree shadows only under forest and rock ground only under rocks, where the ground is above the sea; no
    // squares or target on rocks.
    for (int x = 0, middleX = LAND_CELL_SIZE / 2; x < LAND_GRID_SIZE; x++, middleX += LAND_CELL_SIZE) {
        for (int y = 0, middleY = LAND_CELL_SIZE / 2; middleY < LAND_GRID_SIZE * LAND_CELL_SIZE + LAND_CELL_SIZE / 2;
             y++, middleY += LAND_CELL_SIZE) {
            unsigned short& locks = g_pLandGround->CellLocks(x, y);
            locks |= (1 << LGL_TreeShadows) | (1 << LGL_Rocks);
            switch (g_landTerrain[x][y]) {
                case LT_Forest:
                    if (g_pLandscapeManager->GetGroundHeight(true, middleX + g_pLandGround->m_originX,
                                                                middleY + g_pLandGround->m_originY, true) > 0.0f) {
                        g_pLandGround->CellLocks(x, y) &= ~(1 << LGL_TreeShadows);
                    }
                    break;
                case LT_Blocked:
                    if (g_pLandscapeManager->GetGroundHeight(true, middleX + g_pLandGround->m_originX,
                                                                middleY + g_pLandGround->m_originY, true) > 0.0f) {
                        g_pLandGround->CellLocks(x, y) &= ~(1 << LGL_Rocks);
                        g_pLandGround->CellLocks(x, y) |= (1 << LGL_Move) | (1 << LGL_Attack) | (1 << LGL_Target);
                    }
                    break;
            }
        }
    }
    g_pLandGround->Build();
    // Turned on and off once, every square ends hidden whatever its bit said.
    for (int x = 0; x < LAND_GRID_SIZE; x++) {
        for (int y = 0; y < LAND_GRID_SIZE; y++) {
            g_pLandGround->SetCell(LGL_Move, x, y, true, 1.0f);
            g_pLandGround->SetCell(LGL_Attack, x, y, true, 1.0f);
            g_pLandGround->SetCell(LGL_Move, x, y, false, 1.0f);
            g_pLandGround->SetCell(LGL_Attack, x, y, false, 1.0f);
        }
    }
    LandGroundDecals* ground = g_pLandGround;
    if (ground->m_layers[LGL_Target] != NULL) {
        ground->m_layers[LGL_Target]->SetAppCulled(true);
    }
    ground->m_layerHidden[LGL_Target] = true;
    if (ground->m_layers[LGL_Grid] != NULL) {
        ground->m_layers[LGL_Grid]->SetAppCulled(true);
    }
    ground->m_layerHidden[LGL_Grid] = true;
}
