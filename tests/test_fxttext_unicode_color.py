from __future__ import annotations

import shutil
import subprocess
import tempfile
import unittest
from pathlib import Path


ROOT = Path(__file__).resolve().parents[1]


def extract_cpp_definition(source: str, marker: str) -> str:
    start = source.find(marker)
    if start < 0:
        raise AssertionError(f"production definition not found: {marker}")
    opening = source.find("{", start)
    if opening < 0:
        raise AssertionError(f"opening brace not found: {marker}")
    depth = 0
    state = "code"
    escaped = False
    i = opening
    while i < len(source):
        char = source[i]
        following = source[i + 1] if i + 1 < len(source) else ""
        if state == "line":
            if char == "\n":
                state = "code"
        elif state == "block":
            if char == "*" and following == "/":
                state = "code"
                i += 1
        elif state in ("string", "char"):
            if escaped:
                escaped = False
            elif char == "\\":
                escaped = True
            elif (state == "string" and char == '"') or (state == "char" and char == "'"):
                state = "code"
        else:
            if char == "/" and following == "/":
                state = "line"
                i += 1
            elif char == "/" and following == "*":
                state = "block"
                i += 1
            elif char == '"':
                state = "string"
            elif char == "'":
                state = "char"
            elif char == "{":
                depth += 1
            elif char == "}":
                depth -= 1
                if depth == 0:
                    return source[start:i + 1]
        i += 1
    raise AssertionError(f"unterminated production definition: {marker}")

DRIVER = r"""
#define PIRATES_MODERN 1
#include <cctype>
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <string>
#include <vector>

#include "core/Utf8.h"

struct NiColorA {
    float r, g, b, a;
    NiColorA(float red = 1.0f, float green = 1.0f, float blue = 1.0f, float alpha = 1.0f)
        : r(red), g(green), b(blue), a(alpha) {}
};

class String {
public:
    String() = default;
    String(const char* text) : value(text != NULL ? text : "") { Refresh(); }
    int Length() const { return static_cast<int>(value.size()); }
    void Set(const char* text) { value.assign(text != NULL ? text : ""); Refresh(); }
    void Assign(const char* text, int length) { value.assign(text, static_cast<size_t>(length)); Refresh(); }
    void Unlock() {}
    char* m_chars = NULL;
private:
    void Refresh() { m_chars = value.empty() ? NULL : value.data(); }
    std::string value;
};

class FFont {
public:
    bool unicode = true;
    bool IsUnicodeFont() const { return unicode; }
    bool UsesUtf8Text(const char* text) const {
        if (unicode) return true;
        if (text == NULL) return false;
        const std::string_view view(text);
        bool hasMultibyte = false;
        for (unsigned char byte : view) hasMultibyte = hasMultibyte || byte >= 0x80;
        return hasMultibyte && Utf8::IsValid(view);
    }
    String VisibleCharacters(const char* text) const { return String(text); }
};

struct NiGeometryData { enum { COLOR_MASK = 1 }; };
struct MockModelData { void MarkAsChanged(int) {} };
struct MockRoot {
    MockModelData modelData;
    MockModelData* GetModelData() { return &modelData; }
};

class FFontText {
public:
    FFont* m_font = NULL;
    unsigned int m_quadCount = 0;
    NiColorA* m_colors = NULL;
    MockRoot* m_spRoot = NULL;
    void SetColor(NiColorA) {}
    void SetQuadColor(unsigned int quad, NiColorA colour);
};

__SET_QUAD_COLOR__

static bool IsPrintChar(char value) {
    return std::isprint(static_cast<unsigned char>(value)) != 0;
}

static float MeasureText(FFont*, const char* text, bool) {
    size_t count = 0;
    Utf8::CountCodePoints(std::string_view(text != NULL ? text : ""), count);
    return static_cast<float>(count);
}

class FxText {
public:
    enum { FXT_WHOLE_TEXT = -1 };
    FFontText* m_pText = NULL;
    String m_text;
    void SetColor(NiColorA color);
    float GetTextWidth(int count);
};

__SET_COLOR__

__GET_TEXT_WIDTH__

int main(int argc, char** argv) {
    if (argc < 3 || argc > 4) return 2;
    const int quadCount = argc == 4 ? std::atoi(argv[3]) : 5;
    if (quadCount < 0 || quadCount > 64) return 2;
    FFont font;
    font.unicode = false;
    FFontText drawn;
    drawn.m_font = &font;
    drawn.m_quadCount = static_cast<unsigned int>(quadCount);
    const NiColorA untouched(0.5f, 0.6f, 0.7f, 0.9f);
    std::vector<NiColorA> colours(static_cast<size_t>(quadCount + 1) * 4, untouched);
    drawn.m_colors = colours.data();
    MockRoot root;
    drawn.m_spRoot = &root;
    FxText text;
    text.m_pText = &drawn;
    text.m_text.Set(argv[1]);
    text.SetColor(NiColorA(0.5f, 0.6f, 0.7f, 1.0f));
    const NiColorA& sentinel = colours[static_cast<size_t>(quadCount) * 4];
    if (sentinel.r != untouched.r || sentinel.g != untouched.g ||
        sentinel.b != untouched.b || sentinel.a != untouched.a) return 3;
    bool first = true;
    for (int quad = 0; quad < quadCount; ++quad) {
        const NiColorA& color = colours[static_cast<size_t>(quad) * 4];
        if (color.r == 1.0f && color.g == 1.0f && color.b == 1.0f && color.a == 1.0f) {
            if (!first) std::putchar(',');
            std::printf("%d", quad);
            first = false;
        }
    }
    std::printf("|%.0f\n", text.GetTextWidth(std::atoi(argv[2])));
    return 0;
}
"""


class FxTextUnicodeColorTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        compiler = next(
            (shutil.which(name) for name in ("c++", "g++", "clang++") if shutil.which(name)),
            None,
        )
        if compiler is None:
            raise unittest.SkipTest("no C++ compiler available")

        source = (ROOT / "src/ui/FxText.cpp").read_text(encoding="utf-8")
        font_source = (ROOT / "src/ui/FFont.cpp").read_text(encoding="utf-8")
        production_quad_method = extract_cpp_definition(
            font_source, "void FFontText::SetQuadColor(unsigned int quad, NiColorA colour) {"
        )
        marker = "void FxText::SetColor(NiColorA color) {"
        start = source.find(marker)
        if start < 0:
            raise AssertionError("production FxText::SetColor was not found")
        opening = source.find("{", start)
        depth = 0
        state = "code"
        escaped = False
        for position in range(opening, len(source)):
            char = source[position]
            following = source[position + 1] if position + 1 < len(source) else ""
            if state == "line":
                if char == "\n":
                    state = "code"
            elif state == "block":
                if char == "*" and following == "/":
                    state = "code"
            elif state in ("string", "char"):
                if escaped:
                    escaped = False
                elif char == "\\":
                    escaped = True
                elif (state == "string" and char == '"') or (state == "char" and char == "'"):
                    state = "code"
            else:
                if char == "/" and following == "/":
                    state = "line"
                elif char == "/" and following == "*":
                    state = "block"
                elif char == '"':
                    state = "string"
                elif char == "'":
                    state = "char"
                elif char == "{":
                    depth += 1
                elif char == "}":
                    depth -= 1
                    if depth == 0:
                        production_method = source[start:position + 1]
                        break
        else:
            raise AssertionError("unterminated FxText::SetColor definition")

        width_marker = "float FxText::GetTextWidth(int count) {"
        width_start = source.find(width_marker)
        if width_start < 0:
            raise AssertionError("production FxText::GetTextWidth was not found")
        width_opening = source.find("{", width_start)
        width_depth = 0
        for width_position in range(width_opening, len(source)):
            if source[width_position] == "{":
                width_depth += 1
            elif source[width_position] == "}":
                width_depth -= 1
                if width_depth == 0:
                    production_width_method = source[width_start:width_position + 1]
                    break
        else:
            raise AssertionError("unterminated FxText::GetTextWidth definition")

        cls.temp = tempfile.TemporaryDirectory()
        cls.addClassCleanup(cls.temp.cleanup)
        directory = Path(cls.temp.name)
        driver = (DRIVER.replace("__SET_COLOR__", production_method)
                   .replace("__GET_TEXT_WIDTH__", production_width_method)
                   .replace("__SET_QUAD_COLOR__", production_quad_method))
        (directory / "driver.cpp").write_text(driver, encoding="utf-8")
        cls.executable = directory / "fxttext-color"
        build = subprocess.run(
            [
                compiler,
                "-std=c++17",
                "-w",
                "-I",
                str(ROOT / "src"),
                str(directory / "driver.cpp"),
                str(ROOT / "src/core/Utf8.cpp"),
                "-o",
                str(cls.executable),
            ],
            capture_output=True,
            text=True,
            timeout=120,
        )
        if build.returncode:
            raise AssertionError("failed to compile FxText color harness:\n" + build.stderr)

    def test_setcolor_cannot_write_past_the_drawn_quad_count(self):
        text = "ЖA\x01"
        result = subprocess.run(
            [str(self.executable), text, "2", "2"],
            capture_output=True,
            text=True,
            timeout=30,
        )
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertEqual(result.stdout.strip(), "|2")

    def test_nonprintable_quads_stay_white_with_multibyte_utf8_text(self):
        text = "\x01Ж\x7f🙂A"
        result = subprocess.run(
            [str(self.executable), text, "2"],
            capture_output=True,
            text=True,
            timeout=30,
        )
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertEqual(result.stdout.strip(), "0,2|2")


if __name__ == "__main__":
    unittest.main()
