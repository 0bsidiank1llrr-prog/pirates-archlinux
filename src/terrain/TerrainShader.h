#ifndef TERRAIN_TERRAINSHADER_H
#define TERRAIN_TERRAINSHADER_H

// How the terrain is drawn: the render modes' cells with fading, the terrain shaders and how a cell's geometry
// picks one, the vertex packers the shaders' declarations use, and the canopy's instance pool.

#include <NiAVObject.h>
#include <NiShader.h>
#include <NiTPointerList.h>
#include <NiTPointerMap.h>

#include "render/EngineExtras.h"
#include "render/ShaderChoice.h"
#include "terrain/FLandscapeCells.h"
#include "terrain/LandscapeTypes.h"

// ---- The canopy model (Landscape.ini [Canopy]) and its pool of instances (clones of the model) not in use

class CanopyPool {
public:
    CanopyPool(NiAVObjectPtr spModel, unsigned int maxPoolSize);

    // Clones the model into the pool until it holds count instances (at most m_maxPoolSize); returns how many
    // were added.
    int FillPool(unsigned int count);
    NiAVObjectPtr GetModel() const {
        return m_spModel;
    }
    // An instance from the pool, or a new clone of the model when the pool is empty.
    NiAVObjectPtr TakeInstance() {
        if (m_pool.GetSize() == 0) {
            return NiStaticCast(NiAVObject, m_spModel->Clone());
        }
        return m_pool.RemoveHead();
    }
    // Keeps an instance that is no longer drawn, while the pool has room (0: no limit).
    void ReturnInstance(NiAVObjectPtr spInstance) {
        if (m_pool.GetSize() < m_maxPoolSize || m_maxPoolSize == 0) {
            m_pool.AddHead(spInstance);
        }
    }

    NiAVObjectPtr m_spModel;
    unsigned int m_maxPoolSize;  // Landscape.ini CanopyPoolSize
    NiTPointerList<NiAVObjectPtr> m_pool;
};

// ---- Fading cells: the surface types fade out towards the water, by height

// Fully drawn above m_fadeStart, faded out linearly to m_fadeEnd (both heightmap values, the terrain's).
class FadingFixedFunctionCell : public FixedFunctionCell {
public:
    __forceinline FadingFixedFunctionCell(FLandscape* landscape, unsigned int width, unsigned int height,
                                          unsigned int x, unsigned int y)
        : FixedFunctionCell(landscape, width, height, x, y) {}

    virtual void AddQuad(int x, int y, unsigned short index0, unsigned short index1, unsigned short index2,
                         unsigned short index3, const unsigned int* blendMap);

    unsigned char m_fadeStart;
    unsigned char m_fadeEnd;
};

class FadingShaderCell : public ShaderCell {
public:
    FadingShaderCell(FLandscape* landscape, unsigned int width, unsigned int height, unsigned int x,
                     unsigned int y)
        : ShaderCell(landscape, width, height, x, y) {}

    virtual NiGeometry* CreateGeometry(NiTexturingPropertyPtr* textures);
    virtual void BuildLayers(NiTArray<float*>& layers, SurfaceTypeChannels& channels);
    // Registers the geometry's vertices with g_pLandscapeByVertices, for the position packer.
    virtual void OnGeometryCreated(NiGeometry* geometry);

    unsigned char m_fadeStart;
    unsigned char m_fadeEnd;
};

// ---- The terrain shaders: TTerrain_<n>B for n = 2..10 blend layers, _UC where the card lacks UBYTE4 vertex data

// The shader choice for terrain geometry: the "implementation" its functions take is the number of blend layers,
// which picks the shader by name (GetName, written into m_name); the shader's own implementation is 0. Deleted
// without a destructor.
class TerrainShaderChoice : public ShaderChoice {
public:
    explicit TerrainShaderChoice(int unused) : m_unused8(unused) {}

    virtual bool Attach(NiGeometry* geometry, unsigned int layers);
    virtual bool AttachAll(NiAVObject* object, unsigned int layers);
    virtual bool Detach(NiGeometry* geometry, unsigned int layers);
    // To the geometry under object.
    virtual bool DetachAllLayers(NiAVObject* object, unsigned int layers);
    // variant * 4 + layers.
    virtual unsigned char GetIndex(unsigned char layers, unsigned char variant);
    virtual const char* GetName(unsigned int layers);

    int m_unused8;  // 12 or 16 from the makers; none of the choice's functions reads it
    char m_name[0x100];
};

// The choice CreateTerrainShaders makes: the _UC shaders where the card lacks UBYTE4 vertex data.
class TerrainShaderChoiceUC : public TerrainShaderChoice {
public:
    explicit TerrainShaderChoiceUC(int unused);

    virtual unsigned char GetIndex(unsigned char layers, unsigned char variant);
    virtual const char* GetName(unsigned int layers);

    bool m_bNoUByte4;
};

extern TerrainShaderChoice* g_pTerrainShaderChoice;
extern TerrainShaderChoice* g_pCurrentTerrainShaderChoice;  // set by the last CreateGeometry
// The terrain shaders CreateTerrainShaders loaded (TTerrain_2B .. 10B), deleted by DeleteTerrainShaders.
extern NiTPointerList<NiShader*>* g_pTerrainShaders;
// The landscape whose cell geometry owns a vertex array, for the position packer.
extern NiTPointerMap<const NiPoint3*, FLandscape*>* g_pLandscapeByVertices;

// For the fading shader render mode: makes g_pLandscapeByVertices, registers the vertex packers, makes the shader
// choice, loads the terrain shaders and sends them the sand colours.
void CreateTerrainShaders();
void DeleteTerrainShaders();

// ---- The packers CreateTerrainShaders registers for UBYTE4 output from one to four floats (RED_NITYPE_FLOAT1..4)

// Each float * 255, rounded (halves toward zero), into a byte; missing bytes 0.
unsigned int PackFloat1ToUByte4(PackingParameters& params);
unsigned int PackFloat2ToUByte4(PackingParameters& params);
unsigned int PackFloat4ToUByte4(PackingParameters& params);
// Positions (of a geometry in g_pLandscapeByVertices) become heightmap coordinates (x / scale, -y / scale,
// z / scale); normals (n + 1) / 2 * 255; anything else * 255. 0 for positions of an unregistered geometry.
unsigned int PackFloat3ToUByte4(PackingParameters& params);

#endif
