#include "oracle_game.h"

#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "core/Angles.h"
#include "core/AssetIndex.h"
#include "core/Remarks.h"
#include "core/String.h"
#include "core/TextFormat.h"
#include "game/GameGlobals.h"

// The FPKs hold about 15,000 files and Assets\ about 1,300 loose ones. Far more means the index scanned something
// else (once the whole drive); far fewer, that the archives were not mounted.
enum : unsigned int {
    MIN_ASSET_ENTRIES = 10000,
    MAX_ASSET_ENTRIES = 40000,
};

// The game's remarks (its debug log) go to the debugger in the original; here to stderr when ORACLE_REMARKS is set.
static void WriteRemark(const char* text, int)
{
    if (getenv("ORACLE_REMARKS") != NULL) {
        fputs(text, stderr);
    }
}

bool OracleGameSetUp(const char* gameDir)
{
    g_remarkWriter = WriteRemark;
    if (!SetCurrentDirectoryA(gameDir)) {
        fprintf(stderr, "no game directory %s\n", gameDir);
        return false;
    }
    DWORD start = GetTickCount();
    g_pBaseAssetIndex = new AssetIndex("Assets", NULL, NULL, NULL, NULL);
    unsigned int assetCount = g_pBaseAssetIndex->m_entries.GetCount();
    if (getenv("ORACLE_VERBOSE") != NULL) {
        fprintf(stderr, "asset index: %u entries in %lu ms\n", assetCount, GetTickCount() - start);
    }
    if (assetCount < MIN_ASSET_ENTRIES || assetCount > MAX_ASSET_ENTRIES) {
        fprintf(stderr, "the asset index has %u entries, expected %u..%u\n", assetCount, MIN_ASSET_ENTRIES,
                MAX_ASSET_ENTRIES);
        return false;
    }
    if (!g_textFormatter.LoadTokens("Text.INI")) {
        fprintf(stderr, "Text.INI not loaded\n");
        return false;
    }
    g_textFormatter.m_output = g_strBuffer;
    g_textFormatter.m_outputSize = sizeof(g_strBuffer);
    g_textFormatter.m_tokenPrefix = '@';
    g_textFormatter.SelectDefaultLanguage(true);
    return true;
}

const char* OracleNameRecordText(const void* elem)
{
    return ((const NameRecord*)elem)->text.m_chars;
}

void OracleNameRecordSetText(void* elem, const char* text, int length)
{
    String& s = ((NameRecord*)elem)->text;
    if (text == NULL) {
        s = "";
    } else {
        s.Assign(text, length);
    }
}

int OracleLoadAll(const char* dir, const OracleRegion* regions, size_t count, const char* role)
{
    int loaded = 0;
    for (size_t i = 0; i < count; i++) {
        if (role != NULL && strcmp(regions[i].role, role) != 0) {
            continue;
        }
        if (OracleLoad(dir, regions[i])) {
            loaded++;
        } else {
            fprintf(stderr, "warning: %s not loaded from %s\n", regions[i].name, dir);
        }
    }
    return loaded;
}

void OracleWriteRole(const char* dir, const OracleRegion* regions, size_t count, const char* role)
{
    OracleRegion selected[256];
    size_t n = 0;
    for (size_t i = 0; i < count && n < 256; i++) {
        if (role == NULL || strcmp(regions[i].role, role) == 0) {
            selected[n++] = regions[i];
        }
    }
    OracleWrite(dir, selected, n);
}

int OracleLoadState(const char* imagePath)
{
    FILE* f = fopen(imagePath, "rb");
    if (f == NULL) {
        return -1;
    }
    unsigned int base = 0;
    fread(&base, 4, 1, f);
    fseek(f, 0, SEEK_END);
    long size = ftell(f) - 4;
    fseek(f, 4, SEEK_SET);
    unsigned char* image = (unsigned char*)malloc(size);
    fread(image, 1, size, f);
    fclose(f);
    int loaded = 0;
    for (size_t i = 0; i < g_oracleStateCount; i++) {
        const OracleStateGlobal& g = g_oracleState[i];
        if (g.rva < base || g.rva + g.size > base + (unsigned int)size) {
            // Constants in .rdata (the text literals): nothing to load, they cannot change.
            if (getenv("ORACLE_VERBOSE") != NULL) {
                fprintf(stderr, "%s (%x, %u bytes) is outside .data\n", g.name, g.rva, (unsigned)g.size);
            }
            continue;
        }
        memcpy(g.data, image + (g.rva - base), g.size);
        loaded++;
    }
    free(image);
    // The tables the game computes at start-up, as this build computes them (the image holds the original's): a
    // float model that changes an entry then shows as a difference.
    CreateSinTable();
#ifdef PIRATES_MODERN
    // The gameplay fixes: off (vanilla) unless ORACLE_FIXES is "all" (every fix on, the shipped default) or a
    // comma-separated list of fix indices (eGameplayFix).
    const char* fixes = getenv("ORACLE_FIXES");
    for (int i = 0; i < FIX_COUNT; i++) {
        g_fixEnabled[i] = false;
    }
    if (fixes != NULL && strcmp(fixes, "all") == 0) {
        for (int i = 0; i < FIX_COUNT; i++) {
            g_fixEnabled[i] = true;
        }
    } else if (fixes != NULL) {
        for (const char* p = fixes; *p != 0;) {
            int i = atoi(p);
            if (i >= 0 && i < FIX_COUNT) {
                g_fixEnabled[i] = true;
            }
            while (*p != 0 && *p != ',') {
                p++;
            }
            if (*p == ',') {
                p++;
            }
        }
    }
#endif
    return loaded;
}
