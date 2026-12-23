// Scenario 3 of the logic oracle: a land battle, stepped. From the state the original had after SetUpLandBattle
// (the "start" dump), runs RunLandBattle's frame without its drawing and input, frame after frame, with the same
// scripted orders, scripted clock and pins as tools/oracle/dump.py's run_landbattle; the engine's answers (ground
// heights, animation lengths) are replayed from the original's record (engine_calls.txt), and what the original's
// DrawLandBattle wrote into its globals each frame (the fire-target list among it) from draw_writes.bin.
//
//     landbattle.exe <land seed> <frames> <dump every> <game dir> <start dir> <out dir> [advance|attack|concede]

#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game/GameGlobals.h"
#include "game/GameTypes.h"
#include "land/LandBattle.h"
#include "land/LandBattleCombat.h"
#include "land/LandBattleScene.h"
#include "land/LandBattleSetup.h"

#include "oracle_game.h"

bool OracleLoadEngineCalls(const char* path);
int OracleEngineCallsLeft();
int OracleEngineMismatches();
void OracleSetUpLandStubs();
extern unsigned int g_oracleClock;

static const OracleRegion s_regions[] = {
#include "regions_landbattle.inc"
};
static const size_t s_regionCount = sizeof(s_regions) / sizeof(s_regions[0]);

// RunLandBattle's constants (land/LandBattleLoop.cpp's file statics), and dump.py's.
enum {
    LAND_FRAME_MS = 30,
    LAND_OUTCOME_FRAMES = 1000,
    LAND_CLOCK_START = 1000,
    LAND_CONCEDE_FRAME = 30,
    MAX_FRAMES = 100000,
};

// dump.py's land_order: mostly ahead, now and then a step to either side.
static int ScriptedDirection(int frame, int facing)
{
    return (facing + (frame / 11) % 3 - 1 + 8) % 8;
}

// ---- what DrawLandBattle wrote, frame by frame: runs of bytes at the original's addresses

namespace {
struct DrawWrite {
    unsigned int rva;
    int length;
    const unsigned char* bytes;
};
struct DrawFrame {
    int frame;
    int first;
    int count;
    unsigned int holdrand;  // the random state after the drawing
};
unsigned char* s_drawData = NULL;
DrawWrite* s_drawWrites = NULL;
DrawFrame* s_drawFrames = NULL;
int s_drawFrameCount = 0;
int s_drawBytesApplied = 0;
int s_drawBytesUnknown = 0;
}  // namespace

static bool LoadDrawWrites(const char* path)
{
    FILE* f = fopen(path, "rb");
    if (f == NULL) {
        return false;
    }
    fseek(f, 0, SEEK_END);
    long size = ftell(f);
    fseek(f, 0, SEEK_SET);
    s_drawData = (unsigned char*)malloc(size + 1);
    fread(s_drawData, 1, size, f);
    fclose(f);
    // Two passes: count, then fill.
    int frames = 0, writes = 0;
    for (long at = 0; at < size;) {
        int count;
        memcpy(&count, s_drawData + at + 4, 4);
        at += 12;
        for (int k = 0; k < count; k++) {
            int length;
            memcpy(&length, s_drawData + at + 4, 4);
            at += 8 + length;
        }
        frames++;
        writes += count;
    }
    s_drawFrames = (DrawFrame*)malloc((frames + 1) * sizeof(DrawFrame));
    s_drawWrites = (DrawWrite*)malloc((writes + 1) * sizeof(DrawWrite));
    writes = 0;
    for (long at = 0; at < size;) {
        DrawFrame& df = s_drawFrames[s_drawFrameCount++];
        memcpy(&df.frame, s_drawData + at, 4);
        memcpy(&df.count, s_drawData + at + 4, 4);
        memcpy(&df.holdrand, s_drawData + at + 8, 4);
        df.first = writes;
        at += 12;
        for (int k = 0; k < df.count; k++) {
            DrawWrite& w = s_drawWrites[writes++];
            memcpy(&w.rva, s_drawData + at, 4);
            memcpy(&w.length, s_drawData + at + 4, 4);
            w.bytes = s_drawData + at + 8;
            at += 8 + w.length;
        }
    }
    return true;
}

// Each byte of the frame's runs that falls in a global the state table knows is written there.
static void ApplyDrawWrites(int frame)
{
    for (int i = 0; i < s_drawFrameCount; i++) {
        if (s_drawFrames[i].frame != frame) {
            continue;
        }
        for (int k = 0; k < s_drawFrames[i].count; k++) {
            const DrawWrite& w = s_drawWrites[s_drawFrames[i].first + k];
            for (int b = 0; b < w.length; b++) {
                unsigned int rva = w.rva + b;
                bool known = false;
                for (size_t g = 0; g < g_oracleStateCount; g++) {
                    const OracleStateGlobal& s = g_oracleState[g];
                    if (rva >= s.rva && rva < s.rva + s.size) {
                        ((unsigned char*)s.data)[rva - s.rva] = w.bytes[b];
                        known = true;
                        break;
                    }
                }
                if (known) {
                    s_drawBytesApplied++;
                } else {
                    s_drawBytesUnknown++;
                }
            }
        }
        OracleSetHoldrand(s_drawFrames[i].holdrand);
        return;
    }
}

int main(int argc, char** argv)
{
    OracleInstallCrashHandler();
    if (argc != 7 && argc != 8) {
        fprintf(stderr, "usage: landbattle <land seed> <frames> <dump every> <game dir> <start dir> <out dir> "
                        "[advance|attack|concede]\n");
        return 2;
    }
    unsigned int seed = (unsigned int)strtoul(argv[1], NULL, 0);
    int frames = atoi(argv[2]);
    int dumpEvery = atoi(argv[3]);
    const char* script = argc == 8 ? argv[7] : "advance";
    bool attack = strcmp(script, "attack") == 0;
    bool concede = strcmp(script, "concede") == 0;
    bool rout = strcmp(script, "rout") == 0;
    if (frames < 1 || frames > MAX_FRAMES || dumpEvery < 1) {
        return 2;
    }
    char fullStart[MAX_PATH], fullOut[MAX_PATH], path[MAX_PATH];
    _fullpath(fullStart, argv[5], MAX_PATH);
    _fullpath(fullOut, argv[6], MAX_PATH);
    if (!OracleGameSetUp(argv[4])) {
        return 6;
    }
    _snprintf(path, MAX_PATH, "%s\\_data.bin", fullStart);
    int state = OracleLoadState(path);
    int loaded = OracleLoadAll(fullStart, s_regions, s_regionCount, NULL);
    _snprintf(path, MAX_PATH, "%s\\..\\engine_calls.txt", fullStart);
    if (state < 0 || !OracleLoadEngineCalls(path)) {
        fprintf(stderr, "missing %s or the .data image\n", path);
        return 2;
    }
    _snprintf(path, MAX_PATH, "%s\\..\\draw_writes.bin", fullStart);
    bool draws = LoadDrawWrites(path);
    OracleSetUpLandStubs();
    // GetElapsedTimeMs's start is its first reading: take it now, at clock 0, as the original's is set to 0.
    GetElapsedTimeMs();
    g_oracleClock = LAND_CLOCK_START;
    OracleSeed(seed);

    static unsigned int holdrand[MAX_FRAMES + 1];
    int framesRun = 0;
    for (int frame = 1; frame <= frames; frame++) {
        g_oracleClock += LAND_FRAME_MS;
        g_landCombatActive = 0;
        g_landTimeStep = LAND_FRAME_MS;
        bool paused = (g_gameFlags & GF_Paused) != 0;
        if (!paused) {
            UpdateLandBattleSide(LAND_SIDE_PARTY);
            UpdateLandBattleSide(LAND_SIDE_DEFENDERS);
            g_landNewTurn = 0;
        }
        if ((g_landSelectedUnit == LAND_NO_UNIT ||
             (g_landActiveSide == LAND_SIDE_DEFENDERS && g_landUnits[1][g_landSelectedUnit].movesLeft == 0) ||
             g_landUnits[g_landActiveSide][g_landSelectedUnit].stepCounter == LAND_STEPS_DONE ||
             g_landUnits[g_landActiveSide][g_landSelectedUnit].panic >= LAND_ROUTED) &&
            g_landCombatActive == 0) {
            g_landNewTurn = 1;
            SelectNextLandUnit(false);
        }
        if (draws) {
            ApplyDrawWrites(frame);  // DrawLandBattle's place in the frame
        }
        if (g_landBattleOutcome > LAND_OUTCOME_FRAMES || g_landBattleOutcome < -LAND_OUTCOME_FRAMES) {
            break;
        }
        if (concede && frame == LAND_CONCEDE_FRAME && g_landBattleOutcome == 0) {
            g_landBattleOutcome = -1;  // the Q key
        }
        if (rout && frame == LAND_CONCEDE_FRAME) {
            for (int j = 0; j < LAND_UNITS_PER_SIDE; j++) {
                g_landUnits[1][j].panic = LAND_ROUTED;  // the defenders break
            }
        }
        if (!paused && g_landActiveSide == LAND_SIDE_PARTY && g_landSelectedUnit != LAND_NO_UNIT &&
            !IsAnyLandUnitActing()) {
            int direction = attack && g_landFireTargetCount > 0
                                ? LAND_ORDER_FIRE
                                : ScriptedDirection(frame, g_landUnits[0][g_landSelectedUnit].facing);
            OrderLandUnit(g_landPlayerSide, g_landSelectedUnit, direction);
        }
        if (!paused) {
            g_landFrame++;
        }
        framesRun = frame;
        if (frame % dumpEvery == 0) {
            _snprintf(path, MAX_PATH, "%s\\frame%04d", fullOut, frame);
            OracleWriteRole(path, s_regions, s_regionCount, "out");
            holdrand[frame] = OracleHoldrand();
        }
    }
    _snprintf(path, MAX_PATH, "%s\\final", fullOut);
    OracleWriteRole(path, s_regions, s_regionCount, "out");

    _snprintf(path, MAX_PATH, "%s\\run.json", fullOut);
    FILE* f = fopen(path, "w");
    fprintf(f, "{\"scenario\": \"landbattle\", \"side\": \"ours\", \"script\": \"%s\", \"land_seed\": %u, ", script,
            seed);
    fprintf(f, "\"frames_run\": %d, \"outcome_final\": %d, \"result\": \"ok\", \"regions_loaded\": %d, ", framesRun,
            g_landBattleOutcome, loaded);
    fprintf(f, "\"state_globals_loaded\": %d, \"rand_calls\": %llu, \"draw_bytes_applied\": %d, ", state,
            OracleRandCalls(), s_drawBytesApplied);
    fprintf(f, "\"draw_bytes_unknown\": %d, \"engine_calls_left\": %d, \"engine_mismatches\": %d, \"holdrand\": {",
            s_drawBytesUnknown, OracleEngineCallsLeft(), OracleEngineMismatches());
    for (int frame = dumpEvery; frame <= framesRun; frame += dumpEvery) {
        fprintf(f, "\"frame%04d\": %u, ", frame, holdrand[frame]);
    }
    fprintf(f, "\"final\": %u}}\n", OracleHoldrand());
    fclose(f);
    printf("landbattle %s seed %u: %d frames, outcome %d, %d engine calls left, %d mismatches\n", script, seed,
           framesRun, g_landBattleOutcome, OracleEngineCallsLeft(), OracleEngineMismatches());
    fflush(stdout);
    _exit(0);
}
