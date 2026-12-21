// Scenario 1 of the logic oracle: world generation. Runs the transcribed InitializeWorld(false) headless from the
// state the original had at its entry (tools/oracle/dump.py's "before" dump), with the oracle's random pins, and
// writes the regions it dumps after it (tools/oracle/regions.py, WORLDGEN; the same names, order and format).
//
//     worldgen.exe <seed> <game dir> <before dir> <out dir>
//
// <game dir> holds Assets\ (the FPKs and Text.INI are read through the transcribed asset index, as the game does).
// What is stubbed is in stubs_worldgen.cpp and tests/logic/README.md.

#include <windows.h>
#include <stdio.h>
#include <stdlib.h>

#include "game/GameGlobals.h"
#include "sailing/WorldLocations.h"

#include "oracle_game.h"

void SetUpWorldgenStubs();
extern int g_stubAddFeatureCalls;

static const OracleRegion s_regions[] = {
#include "regions_worldgen.inc"
};
static const size_t s_regionCount = sizeof(s_regions) / sizeof(s_regions[0]);

int main(int argc, char** argv)
{
    OracleInstallCrashHandler();
    if (argc != 5) {
        fprintf(stderr, "usage: worldgen <seed> <game dir> <before dir> <out dir>\n");
        return 2;
    }
    unsigned int seed = (unsigned int)strtoul(argv[1], NULL, 0);
    char fullBefore[MAX_PATH], fullOut[MAX_PATH];
    _fullpath(fullBefore, argv[3], MAX_PATH);
    _fullpath(fullOut, argv[4], MAX_PATH);
    if (!OracleGameSetUp(argv[2])) {
        return 6;
    }
    SetUpWorldgenStubs();

    // Our globals as defined (game/GameGlobals.cpp's initial values), before the original's state is loaded: the
    // "in" regions here should equal the original's at InitializeWorld's entry.
    char initialDir[MAX_PATH];
    _snprintf(initialDir, MAX_PATH, "%s\\..\\initial", fullOut);
    OracleWrite(initialDir, s_regions, s_regionCount);

    int loaded = OracleLoadAll(fullBefore, s_regions, s_regionCount, NULL);

    OracleSeed(seed);
    InitializeWorld(false);

    OracleWrite(fullOut, s_regions, s_regionCount);
    char path[MAX_PATH];
    _snprintf(path, MAX_PATH, "%s\\..\\run.json", fullOut);
    FILE* f = fopen(path, "w");
    fprintf(f, "{\"scenario\": \"worldgen\", \"side\": \"ours\", \"seed\": %u, \"result\": \"ok\", ", seed);
    fprintf(f, "\"regions_loaded\": %d, \"holdrand_after\": %u, \"rand_calls\": %llu, \"add_feature_calls\": %d, ",
            loaded, OracleHoldrand(), OracleRandCalls(), g_stubAddFeatureCalls);
    fprintf(f, "\"srand_calls\": [");
    for (int k = 0; k < OracleSrandCount(); k++) {
        fprintf(f, "%s[%u, %u]", k ? ", " : "", OracleSrandOriginal(k), seed + k + 1);
    }
    fprintf(f, "]}\n");
    fclose(f);
    printf("worldgen seed %u: ok, holdrand %u, %llu rand calls, %d srand calls\n", seed, OracleHoldrand(),
           OracleRandCalls(), OracleSrandCount());
    fflush(stdout);
    OracleProfileReport();
    // The engine-side globals (models, nodes) were never built: skip their destructors.
    _exit(0);
}
