// Layout of FFont, its glyph and FFontText as the original's instructions address them (ui/FFont: the constructor
// 108120 and destructor 108190, Load 108670, BuildFontText 108fa0, ReadGlyphs 109970, FFontText's constructor
// 10a2d0, Reserve 10a7c0, UpdateGeometry 10ac30, AddQuad 10ade0). Compiles to nothing; a wrong offset is a compile
// error.
#include <stddef.h>

#include "ui/FFont.h"

#define LAYOUT_CHECK(name, cond) typedef char name[(cond) ? 1 : -1]

LAYOUT_CHECK(FontGlyphSize, sizeof(FontGlyph) == 0x18);
LAYOUT_CHECK(FontGlyphU, offsetof(FontGlyph, u) == 0x00);
LAYOUT_CHECK(FontGlyphV, offsetof(FontGlyph, v) == 0x04);
LAYOUT_CHECK(FontGlyphWidth, offsetof(FontGlyph, width) == 0x08);
LAYOUT_CHECK(FontGlyphUWidth, offsetof(FontGlyph, uWidth) == 0x0c);
LAYOUT_CHECK(FontGlyphBaseline, offsetof(FontGlyph, baseline) == 0x10);
LAYOUT_CHECK(FontGlyphOverhang, offsetof(FontGlyph, overhang) == 0x14);

LAYOUT_CHECK(FFontSize, sizeof(FFont) == 0x68);
LAYOUT_CHECK(FFontPath, offsetof(FFont, m_path) == 0x00);
LAYOUT_CHECK(FFontLineHeight, offsetof(FFont, m_lineHeight) == 0x04);
LAYOUT_CHECK(FFontTextureWidth, offsetof(FFont, m_textureWidth) == 0x08);
LAYOUT_CHECK(FFontTextureHeight, offsetof(FFont, m_textureHeight) == 0x0c);
LAYOUT_CHECK(FFontSpacing, offsetof(FFont, m_spacing) == 0x10);
LAYOUT_CHECK(FFontDefaultColor, offsetof(FFont, m_defaultColor) == 0x14);
LAYOUT_CHECK(FFontTextColor, offsetof(FFont, m_textColor) == 0x24);
LAYOUT_CHECK(FFontMarkupColor, offsetof(FFont, m_markupColor) == 0x34);
LAYOUT_CHECK(FFontGlyphMap, offsetof(FFont, m_glyphMap) == 0x44);
LAYOUT_CHECK(FFontGlyphs, offsetof(FFont, m_glyphs) == 0x48);
LAYOUT_CHECK(FFontTexture, offsetof(FFont, m_spTexture) == 0x4c);
LAYOUT_CHECK(FFontTexturing, offsetof(FFont, m_spTexturing) == 0x50);
LAYOUT_CHECK(FFontVertexColor, offsetof(FFont, m_spVertexColor) == 0x54);
LAYOUT_CHECK(FFontAlpha, offsetof(FFont, m_spAlpha) == 0x58);
LAYOUT_CHECK(FFontNext, offsetof(FFont, m_pNext) == 0x60);
LAYOUT_CHECK(FFontGeometryGroup, offsetof(FFont, m_pkGeometryGroup) == 0x64);

LAYOUT_CHECK(FFontTextSize, sizeof(FFontText) == 0x44);
LAYOUT_CHECK(FFontTextFont, offsetof(FFontText, m_font) == 0x00);
LAYOUT_CHECK(FFontTextFlags, offsetof(FFontText, m_flags) == 0x04);
LAYOUT_CHECK(FFontTextColor, offsetof(FFontText, m_color) == 0x08);
LAYOUT_CHECK(FFontTextQuadCount, offsetof(FFontText, m_quadCount) == 0x18);
LAYOUT_CHECK(FFontTextQuadsUsed, offsetof(FFontText, m_quadsUsed) == 0x1c);
LAYOUT_CHECK(FFontTextQuadCapacity, offsetof(FFontText, m_quadCapacity) == 0x20);
LAYOUT_CHECK(FFontTextPositions, offsetof(FFontText, m_positions) == 0x24);
LAYOUT_CHECK(FFontTextTexCoords, offsetof(FFontText, m_texCoords) == 0x28);
LAYOUT_CHECK(FFontTextColors, offsetof(FFontText, m_colors) == 0x2c);
LAYOUT_CHECK(FFontTextTriangles, offsetof(FFontText, m_triangles) == 0x30);
LAYOUT_CHECK(FFontTextRoot, offsetof(FFontText, m_spRoot) == 0x34);
LAYOUT_CHECK(FFontTextData, offsetof(FFontText, m_spData) == 0x38);
LAYOUT_CHECK(FFontTextLineTop, offsetof(FFontText, m_lineTop) == 0x3c);
LAYOUT_CHECK(FFontTextTrailingSpaces, offsetof(FFontText, m_trailingSpaces) == 0x40);
