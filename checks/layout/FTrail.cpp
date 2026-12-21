// Layout of render/FTrail's types as the original's instructions address them (the constructor, the destructor,
// SetLifetime, Update, CreateGeometry's allocations). Compiles to nothing; a wrong offset is a compile error.
#include <stddef.h>

#include "render/FTrail.h"

#define LAYOUT_CHECK(name, cond) typedef char name[(cond) ? 1 : -1]

LAYOUT_CHECK(TrailVertexSegmentSize, sizeof(TrailSegment<NiPoint3>) == 0x90);
LAYOUT_CHECK(TrailColorSegmentSize, sizeof(TrailSegment<NiColorA>) == 0xc0);
LAYOUT_CHECK(TrailUVSegmentSize, sizeof(TrailSegment<NiPoint2>) == 0x60);

LAYOUT_CHECK(FTrailSize, sizeof(FTrail) == 0x60);
LAYOUT_CHECK(FTrailGeometry, offsetof(FTrail, m_spGeometry) == 0x00);
LAYOUT_CHECK(FTrailStencil, offsetof(FTrail, m_spStencil) == 0x04);
LAYOUT_CHECK(FTrailAlpha, offsetof(FTrail, m_spAlpha) == 0x08);
LAYOUT_CHECK(FTrailZBuffer, offsetof(FTrail, m_spZBuffer) == 0x0c);
LAYOUT_CHECK(FTrailVertexColor, offsetof(FTrail, m_spVertexColor) == 0x10);
LAYOUT_CHECK(FTrailTexturing, offsetof(FTrail, m_spTexturing) == 0x14);
LAYOUT_CHECK(FTrailOn, offsetof(FTrail, m_bOn) == 0x18);
LAYOUT_CHECK(FTrailTop, offsetof(FTrail, m_pTop) == 0x1c);
LAYOUT_CHECK(FTrailBottom, offsetof(FTrail, m_pBottom) == 0x20);
LAYOUT_CHECK(FTrailAges, offsetof(FTrail, m_pAges) == 0x24);
LAYOUT_CHECK(FTrailTexture, offsetof(FTrail, m_spTexture) == 0x28);
LAYOUT_CHECK(FTrailTexturePath, offsetof(FTrail, m_pTexturePath) == 0x2c);
LAYOUT_CHECK(FTrailStartColor, offsetof(FTrail, m_startColor) == 0x30);
LAYOUT_CHECK(FTrailEndColor, offsetof(FTrail, m_endColor) == 0x40);
LAYOUT_CHECK(FTrailLastTime, offsetof(FTrail, m_lastTime) == 0x50);
LAYOUT_CHECK(FTrailLifetime, offsetof(FTrail, m_lifetime) == 0x54);
LAYOUT_CHECK(FTrailMaxVertices, offsetof(FTrail, m_maxVertices) == 0x58);
LAYOUT_CHECK(FTrailMaxTriangles, offsetof(FTrail, m_maxTriangles) == 0x5c);

// TrailList: InitEngine's new of 8 bytes, the constructor 513f40 (array of 0x18 bytes: base +4, sizes +8 / +c /
// +10, growth +14), Add c2f00, Remove c3000.
LAYOUT_CHECK(TrailListSize, sizeof(TrailList) == 0x08);
LAYOUT_CHECK(TrailListTrails, offsetof(TrailList, m_pTrails) == 0x00);
LAYOUT_CHECK(TrailListNode, offsetof(TrailList, m_spNode) == 0x04);
LAYOUT_CHECK(TrailArraySize, sizeof(NiTArray<FTrail*>) == 0x18);
