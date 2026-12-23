// Scenario 5 of the logic oracle: sailing. From the career's start state the original had, runs the sailing loop's
// logic (MoveShip(0), UpdateWorldShips) frame after frame; everything else each frame did in the original (the HUD,
// drawing, sea life, the clock's update) is replayed from its record, and so are the drawing and the terrain queries
// the logic itself makes (DrawMapShip, GetGroundHeight, IsSurfaceTypeAt). After each frame's logic the plain-data
// globals are written out as differences from the start image, to be compared with the original's
// (tools/oracle/compare_images.py).
//
//     sailing.exe <game dir> <start dir> <out dir> [calm|left|right|sails]

#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game/GameGlobals.h"
#include "input/Input.h"
#include "render/HudDraw.h"
#include "sailing/LandingParty.h"
#include "sailing/FleetAndLandmarks.h"
#include "sailing/MoveShip.h"
#include "sailing/WorldClock.h"
#include "terrain/LandscapeConfig.h"

#include "oracle_game.h"
#include "oracle_rt.h"

static const OracleRegion s_regions[] = {
#include "regions_sailing.inc"
};
static const size_t s_regionCount = sizeof(s_regions) / sizeof(s_regions[0]);

// tools/oracle/dump.py's record kinds and addresses.
enum {
    REC_SEGMENT_A = -1,
    REC_SEGMENT_B = -2,
    REC_POST_LOGIC = -3,
    RVA_DRAW_MAP_SHIP = 0x67430,
    RVA_GET_GROUND_HEIGHT = 0xe7510,
    RVA_IS_SURFACE_TYPE_AT = 0xe7760,
    RVA_IS_INPUT_ACTIVE = 0x2d460,
    RVA_GET_INPUT_AXIS = 0x2d500,
    RVA_DRAW_WORLD_TEXT = 0xaec30,
    RVA_PLACE_LANDING_PARTY = 0x75850,
    RVA_ENTER_PORT = 0x66f00,
};

namespace {
struct Write {
    unsigned int rva;
    int length;
    const unsigned char* bytes;
};
struct Record {
    int kind;
    int frame;
    unsigned int eax;
    double st0;
    unsigned int rng;
    int first;
    int count;
};
Record* s_records = NULL;
Write* s_writes = NULL;
int s_recordCount = 0;
int s_next = 0;  // the next record to replay
int s_mismatches = 0;
int s_frame = 0;
unsigned char* s_image0 = NULL;  // the start .data image (its rva in s_image0Rva)
unsigned int s_image0Rva = 0;
long s_image0Size = 0;
int s_heldVk[2] = {0, 0};
long long s_logicTicks = 0;  // QueryPerformanceCounter ticks spent in the logic (MoveShip(0), UpdateWorldShips)
}  // namespace

static bool LoadRecords(const char* path)
{
    FILE* f = fopen(path, "rb");
    if (f == NULL) {
        return false;
    }
    fseek(f, 0, SEEK_END);
    long size = ftell(f);
    fseek(f, 0, SEEK_SET);
    unsigned char* data = (unsigned char*)malloc(size);
    fread(data, 1, size, f);
    fclose(f);
    int records = 0, writes = 0;
    for (long at = 0; at < size;) {
        int count;
        memcpy(&count, data + at + 24, 4);
        at += 28;
        for (int k = 0; k < count; k++) {
            int length;
            memcpy(&length, data + at + 4, 4);
            at += 8 + length;
        }
        records++;
        writes += count;
    }
    s_records = (Record*)malloc((records + 1) * sizeof(Record));
    s_writes = (Write*)malloc((writes + 1) * sizeof(Write));
    writes = 0;
    for (long at = 0; at < size;) {
        Record& r = s_records[s_recordCount++];
        memcpy(&r.kind, data + at, 4);
        memcpy(&r.frame, data + at + 4, 4);
        memcpy(&r.eax, data + at + 8, 4);
        memcpy(&r.st0, data + at + 12, 8);
        memcpy(&r.rng, data + at + 20, 4);
        memcpy(&r.count, data + at + 24, 4);
        r.first = writes;
        at += 28;
        for (int k = 0; k < r.count; k++) {
            Write& w = s_writes[writes++];
            memcpy(&w.rva, data + at, 4);
            memcpy(&w.length, data + at + 4, 4);
            w.bytes = data + at + 8;
            at += 8 + w.length;
        }
    }
    return true;
}

// The record's writes into the globals the state table knows, and its random state.
static void Replay(const Record& r)
{
    for (int k = 0; k < r.count; k++) {
        const Write& w = s_writes[r.first + k];
        for (size_t g = 0; g < g_oracleStateCount; g++) {
            const OracleStateGlobal& s = g_oracleState[g];
            unsigned int lo = w.rva > s.rva ? w.rva : s.rva;
            unsigned int hi = w.rva + w.length < s.rva + s.size ? w.rva + w.length : s.rva + (unsigned int)s.size;
            if (lo < hi) {
                memcpy((unsigned char*)s.data + (lo - s.rva), w.bytes + (lo - w.rva), hi - lo);
            }
        }
    }
    OracleSetHoldrand(r.rng);
}

// The next record must be of this kind: replays it and returns it (NULL, counted, when the order differs).
static const Record* Next(int kind)
{
    while (s_next < s_recordCount && s_records[s_next].kind == REC_POST_LOGIC) {
        s_next++;
    }
    if (s_next >= s_recordCount || s_records[s_next].kind != kind || s_records[s_next].frame != s_frame) {
        if (s_mismatches++ < 10) {
            fprintf(stderr, "frame %d: ours makes call %x, the original's record has %x (frame %d)\n", s_frame, kind,
                    s_next < s_recordCount ? s_records[s_next].kind : 0,
                    s_next < s_recordCount ? s_records[s_next].frame : -1);
        }
        return NULL;
    }
    const Record* r = &s_records[s_next++];
    Replay(*r);
    return r;
}

// ---- the calls into drawing and the terrain, replayed

void DrawMapShip(int)
{
    Next(RVA_DRAW_MAP_SHIP);
}

// A port entered: the original skips the town visit and backs the flagship out to sea; replayed whole.
void EnterPort(int)
{
    Next(RVA_ENTER_PORT);
}

float LandscapeManager::GetGroundHeight(bool, float, float, bool)
{
    const Record* r = Next(RVA_GET_GROUND_HEIGHT);
    return r != NULL ? (float)r->st0 : 0.0f;
}

bool LandscapeManager::IsSurfaceTypeAt(float, float, const char*, bool)
{
    const Record* r = Next(RVA_IS_SURFACE_TYPE_AT);
    return r != NULL && (r->eax & 0xff) != 0;
}

void DrawWorldText(const char*, unsigned int, int, int, int, int, int, int, int, int, FFont*)
{
    Next(RVA_DRAW_WORLD_TEXT);
}

// A shore the flagship runs onto: whether a landing party can go ashore (sailing/LandingParty.cpp is not linked).
bool PlaceLandingParty()
{
    const Record* r = Next(RVA_PLACE_LANDING_PARTY);
    return r != NULL && (r->eax & 0xff) != 0;
}

// The question it asks is answered 0 at once on both sides (dump.py's forced return, stubs_monthly.cpp).

// The input mapping (input/Input.cpp is not linked): the original's answers to the scripted keyboard.
bool IsInputActive(int, const char*)
{
    const Record* r = Next(RVA_IS_INPUT_ACTIVE);
    return r != NULL && (r->eax & 0xff) != 0;
}

float GetInputAxis(int, const char*)
{
    const Record* r = Next(RVA_GET_INPUT_AXIS);
    return r != NULL ? (float)r->st0 : 0.0f;
}

// The keyboard: the script's keys held, nothing else.
static SHORT WINAPI ScriptedKeyState(int vk)
{
    return (vk & 0xff) == s_heldVk[0] || (vk & 0xff) == s_heldVk[1] ? (SHORT)0x8000 : 0;
}

// The plain-data globals as differences from the start image: runs of (rva, length, bytes) in one file per frame.
static void WritePostLogic(FILE* f)
{
    int runs = 0;
    long countAt = ftell(f);
    fwrite(&s_frame, 4, 1, f);
    fwrite(&runs, 4, 1, f);
    unsigned int rng = OracleHoldrand();
    fwrite(&rng, 4, 1, f);
    for (size_t g = 0; g < g_oracleStateCount; g++) {
        const OracleStateGlobal& s = g_oracleState[g];
        if (s.rva < s_image0Rva || s.rva + s.size > s_image0Rva + (unsigned int)s_image0Size) {
            continue;
        }
        const unsigned char* now = (const unsigned char*)s.data;
        const unsigned char* then = s_image0 + (s.rva - s_image0Rva);
        size_t i = 0;
        while (i < s.size) {
            if (now[i] == then[i]) {
                i++;
                continue;
            }
            size_t j = i;
            while (j < s.size && now[j] != then[j]) {
                j++;
            }
            unsigned int rva = s.rva + (unsigned int)i;
            int length = (int)(j - i);
            fwrite(&rva, 4, 1, f);
            fwrite(&length, 4, 1, f);
            fwrite(now + i, 1, length, f);
            runs++;
            i = j;
        }
    }
    long end = ftell(f);
    fseek(f, countAt + 4, SEEK_SET);
    fwrite(&runs, 4, 1, f);
    fseek(f, end, SEEK_SET);
}

int main(int argc, char** argv)
{
    OracleInstallCrashHandler();
    if (argc != 4 && argc != 5) {
        fprintf(stderr, "usage: sailing <game dir> <start dir> <out dir> [calm|left|right|sails]\n");
        return 2;
    }
    const char* script = argc == 5 ? argv[4] : "calm";
    char fullStart[MAX_PATH], fullOut[MAX_PATH], path[MAX_PATH];
    _fullpath(fullStart, argv[2], MAX_PATH);
    _fullpath(fullOut, argv[3], MAX_PATH);
    if (!OracleGameSetUp(argv[1])) {
        return 6;
    }
    _snprintf(path, MAX_PATH, "%s\\_data.bin", fullStart);
    int state = OracleLoadState(path);
    FILE* image = fopen(path, "rb");
    if (state < 0 || image == NULL) {
        fprintf(stderr, "no .data image in %s\n", fullStart);
        return 2;
    }
    fseek(image, 0, SEEK_END);
    s_image0Size = ftell(image) - 4;
    fseek(image, 0, SEEK_SET);
    fread(&s_image0Rva, 4, 1, image);
    s_image0 = (unsigned char*)malloc(s_image0Size);
    fread(s_image0, 1, s_image0Size, image);
    fclose(image);
    int loaded = OracleLoadAll(fullStart, s_regions, s_regionCount, NULL);
    _snprintf(path, MAX_PATH, "%s\\..\\sailing_calls.bin", fullStart);
    if (!LoadRecords(path)) {
        fprintf(stderr, "no record %s\n", path);
        return 2;
    }
    if (strcmp(script, "left") == 0) {
        s_heldVk[0] = VK_LEFT;
        s_heldVk[1] = VK_NUMPAD4;
    } else if (strcmp(script, "right") == 0) {
        s_heldVk[0] = VK_RIGHT;
        s_heldVk[1] = VK_NUMPAD6;
    }
    OracleReplaceImport("USER32.dll", "GetAsyncKeyState", (void*)ScriptedKeyState);

    OracleMakeDirs(fullOut);
    _snprintf(path, MAX_PATH, "%s\\post_logic.bin", fullOut);
    FILE* post = fopen(path, "wb");
    int lastFrame = 0;
    for (int i = 0; i < s_recordCount; i++) {
        lastFrame = s_records[i].frame > lastFrame ? s_records[i].frame : lastFrame;
    }
    int logicFrames = 0;
    for (s_frame = 1; s_frame <= lastFrame; s_frame++) {
        bool logic = false;
        for (int i = s_next; i < s_recordCount && s_records[i].frame <= s_frame; i++) {
            if (s_records[i].frame == s_frame && s_records[i].kind == REC_POST_LOGIC) {
                logic = true;
            }
        }
        Next(REC_SEGMENT_A);
        if (logic) {
            LARGE_INTEGER t0, t1;
            QueryPerformanceCounter(&t0);
            MoveShip(0);
            if (!g_bQuitting) {
                UpdateWorldShips();
            }
            QueryPerformanceCounter(&t1);
            s_logicTicks += t1.QuadPart - t0.QuadPart;
            WritePostLogic(post);
            logicFrames++;
            Next(REC_SEGMENT_B);
        }
    }
    fclose(post);

    // The globals compared: what the state table holds.
    _snprintf(path, MAX_PATH, "%s\\globals.tsv", fullOut);
    FILE* g = fopen(path, "w");
    for (size_t i = 0; i < g_oracleStateCount; i++) {
        fprintf(g, "%s\t%x\t%u\n", g_oracleState[i].name, g_oracleState[i].rva, (unsigned)g_oracleState[i].size);
    }
    fclose(g);

    _snprintf(path, MAX_PATH, "%s\\run.json", fullOut);
    FILE* f = fopen(path, "w");
    fprintf(f, "{\"scenario\": \"sailing\", \"side\": \"ours\", \"script\": \"%s\", \"result\": \"ok\", ", script);
    fprintf(f, "\"frames\": %d, \"logic_frames\": %d, \"regions_loaded\": %d, \"state_globals_loaded\": %d, ",
            lastFrame, logicFrames, loaded, state);
    LARGE_INTEGER frequency;
    QueryPerformanceFrequency(&frequency);
    fprintf(f, "\"record_mismatches\": %d, \"records_left\": %d, \"logic_ms\": %.3f}\n", s_mismatches,
            s_recordCount - s_next, s_logicTicks * 1000.0 / frequency.QuadPart);
    fclose(f);
    printf("sailing %s: %d frames (%d with logic), %d record mismatches\n", script, lastFrame, logicFrames,
           s_mismatches);
    fflush(stdout);
    _exit(0);
}
