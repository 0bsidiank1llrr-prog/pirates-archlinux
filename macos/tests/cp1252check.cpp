// Check for the winshim's Windows-1252 text narrowing (linux/winshim): %S / %C in the printf family, and
// MultiByteToWideChar / WideCharToMultiByte over the bytes 0x80-0xFF. Built by CMake (target cp1252check, not part of
// "all"): cmake --build build/macos --target cp1252check && build/macos/cp1252check
// Expected values are written by hand from the Windows-1252 table, not taken from the code under test.
// The five bytes Windows-1252 leaves undefined (0x81 0x8D 0x8F 0x90 0x9D) map to U+0081 etc. (themselves), as Windows'
// own MultiByteToWideChar(1252) does, and a wide U+0081 etc. narrows back to the byte.
#include <windows.h>

#include <stdio.h>
#include <string.h>

#include "winshim.h"

extern "C" int PiratesSnprintf(char* buffer, size_t size, const char* format, ...);

static int failures;

static void Check(bool ok, const char* what) {
    if (!ok) {
        printf("FAIL: %s\n", what);
        failures++;
    }
}

static void CheckFormat(const char* what, const char* format, unsigned char expected, unsigned wide) {
    char text[64];
    wchar_t string[2] = {(wchar_t)wide, 0};
    bool isString = strstr(format, "s]") != NULL || strstr(format, "S]") != NULL;
    int length = isString ? PiratesSnprintf(text, sizeof(text), format, string)
                                              : PiratesSnprintf(text, sizeof(text), format, (int)wide);
    char label[128];
    snprintf(label, sizeof(label), "%s %s U+%04X -> 0x%02X (got length %d, 0x%02X)", format, what, wide, expected, length,
             (unsigned char)text[1]);
    Check(length == 3 && text[0] == '[' && (unsigned char)text[1] == expected && text[2] == ']', label);
}

int main() {
    static const struct {
        const char* name;
        unsigned wide;
        unsigned char byte;
    } s_cases[] = {
        {"right single quote", 0x2019, 0x92}, {"left double quote", 0x201C, 0x93}, {"right double quote", 0x201D, 0x94},
        {"en dash", 0x2013, 0x96},            {"em dash", 0x2014, 0x97},           {"euro", 0x20AC, 0x80},
        {"e acute", 0x00E9, 0xE9},            {"ascii A", 0x0041, 0x41},           {"cjk (unmappable)", 0x4E2D, '?'},
        {"U+0101 (unmappable)", 0x0101, '?'},
    };
    for (const auto& c : s_cases) {
        CheckFormat(c.name, "[%S]", c.byte, c.wide);
        CheckFormat(c.name, "[%C]", c.byte, c.wide);
        CheckFormat(c.name, "[%lc]", c.byte, c.wide);
        CheckFormat(c.name, "[%ls]", c.byte, c.wide);
    }
    // A narrow %c / %s with a byte >= 0x80 passes through unchanged.
    char text[16];
    PiratesSnprintf(text, sizeof(text), "[%c%s]", 0xE9, "\x92");
    Check((unsigned char)text[1] == 0xE9 && (unsigned char)text[2] == 0x92, "narrow %c / %s pass bytes through");

    // Round trip of every byte 0x80-0xFF through the Win32 calls.
    static const unsigned short high[32] = {
        0x20AC, 0x0081, 0x201A, 0x0192, 0x201E, 0x2026, 0x2020, 0x2021, 0x02C6, 0x2030, 0x0160, 0x2039, 0x0152, 0x008D, 0x017D, 0x008F,
        0x0090, 0x2018, 0x2019, 0x201C, 0x201D, 0x2022, 0x2013, 0x2014, 0x02DC, 0x2122, 0x0161, 0x203A, 0x0153, 0x009D, 0x017E, 0x0178,
    };
    for (int b = 0x80; b <= 0xFF; b++) {
        char in[2] = {(char)b, 0};
        WCHAR wide[2] = {};
        char back[2] = {};
        BOOL used = TRUE;
        int made = MultiByteToWideChar(1252, 0, in, -1, wide, 2);
        unsigned expected = b < 0xA0 ? high[b - 0x80] : (unsigned)b;
        char label[96];
        snprintf(label, sizeof(label), "MultiByteToWideChar 0x%02X -> U+%04X (got U+%04X, count %d)", b, expected, wide[0], made);
        Check(made == 2 && wide[0] == expected && wide[1] == 0, label);
        int narrowed = WideCharToMultiByte(1252, 0, wide, -1, back, 2, NULL, &used);
        snprintf(label, sizeof(label), "WideCharToMultiByte round trip 0x%02X (got 0x%02X, count %d)", b, (unsigned char)back[0], narrowed);
        Check(narrowed == 2 && (unsigned char)back[0] == b, label);
    }
    printf(failures == 0 ? "cp1252check: all passed\n" : "cp1252check: %d failures\n", failures);
    return failures != 0;
}
