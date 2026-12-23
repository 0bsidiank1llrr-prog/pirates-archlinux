#ifndef RENDER_WAKE_H
#define RENDER_WAKE_H

#include <NiMain.h>

#include "game/GameGlobals.h"
#include "game/GameTypes.h"

// Ship wakes: a triangle strip on the water behind each ship, one cross-section per point the ship has passed,
// a new point whenever the ship is more than WakeCreateDistance (times its scale) from the newest one. The
// settings are the WAKE group of an ini file (LoadWakeSettings).

enum {
    SHIP_WAKE_COUNT = SHIP_COUNT,                              // one per ship slot (g_ships)
    WAKE_POINT_COUNT = 30,                              // a ring buffer of cross-sections
    WAKE_VERTEX_COUNT = WAKE_POINT_COUNT * 2,           // two per cross-section, a triangle strip
    WAKE_TRIANGLE_COUNT = WAKE_VERTEX_COUNT - 2,
    WAKE_ALLOCATED_VERTICES = WAKE_VERTEX_COUNT + 2,    // the arrays the strip is built on are this long
    WAKE_FUNCTION_COUNT = 2,
};

// g_wakeFunctions
enum eWakeFunction {
    WF_Spread = 0,
    WF_Alpha = 1,
};

// A curve stored as the first row of an 8-bit image: Sample(t) for t in [0, 1] is the row's value there, scaled
// to [0, 1] and then by m_scale, plus m_offset. With no image it is m_offset everywhere. render/WaterSparkle keeps
// three of its own (SparkleAlphaFunction, SparkleRotationFunction, SparkleScaleFunction).
class WakeFunction {
public:
    bool Load(const char* path, float scale, float offset);
    float SampleNearest(float t) const;
    float Sample(float t) const;

    NiPixelDataPtr m_spImage;
    float m_scale;
    float m_offset;
};

struct WakePoint {
    NiPoint3 position;
    float time;         // when the point was laid down
    float length;       // from the point laid down before it
    float textureV;     // texture coordinate along the wake
    bool active;
};

class ShipWake {
public:
    ShipWake(NiAVObject* ship, float shipScale);
    ~ShipWake();

    void Update(NiAVObject* ship, float time, bool keep);
    // Drawn by DrawScene's wake pass.
    NiTriStrips* GetGeometry() const {
        return m_spGeometry;
    }

private:
    void ClearPoints();

    NiAVObject* m_pEmitter;                 // the ship's "Dummy_Wake" node, or the ship
    NiTriStripsPtr m_spGeometry;
    WakePoint m_points[WAKE_POINT_COUNT];
    unsigned int m_head;                    // the newest point
    float m_totalLength;                    // of the active points
    NiAVObjectPtr m_spUnused358;                  // only ever cleared
    float m_lastTime;
    float m_shipScale;
    bool m_unused364;
    int m_pointsAdded;
};

bool OutputPirateGraphicsRemarksF(int level, const char* format, ...);
bool LoadWakeSettings(const char* iniPath);
void DestroyShipWakes();
void ShutdownWakes();
// How a ship type's model is posed on the HUD: 0 / the size in percent / an angle (2^32 to a full turn) / a y
// offset. Also called by the shipwright. Defined with the trade screen (town/TradeScreen.cpp), its first caller.
void GetShipHudModelPose(int* xOffset, int* size, int* angle, int* yOffset, eShipType type);

extern const char* g_pirateGraphicsRemarkGroup;
extern float g_wakeCreateTime;
extern float g_wakeDestroyTime;
extern float g_wakeTextureScaling;
extern float g_wakeCreateDistance;
extern float g_wakeMaximumWidth;
extern char g_wakeTexture[512];
extern bool g_bRenderWaypointLines;
extern WakeFunction g_wakeFunctions[WAKE_FUNCTION_COUNT];
extern ShipWake* g_shipWakes[SHIP_WAKE_COUNT];

#endif
