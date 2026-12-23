// Scenario 2 of the logic oracle: the monthly update. From the career's start state the original had (the "start"
// dump: after PlayCareer's warm-up, world and fleet in place), advances the game clock by a month and runs the
// transcribed OnNewMonth, month after month, writing the compared regions after each (tools/oracle/regions.py,
// monthly; tools/oracle/dump.py's run_monthly does the same in the original).
//
//     monthly.exe <month seed> <months> <game dir> <start dir> <out dir>
//
// What is stubbed is in stubs_monthly.cpp and tests/logic/README.md.

#include <windows.h>
#include <stdio.h>
#include <stdlib.h>

#include "game/GameGlobals.h"
#include "game/GameTypes.h"
#include "game/MonthlyUpdate.h"

#include "oracle_game.h"

extern int g_stubMessageBoxes;
extern int g_stubSounds;

static const OracleRegion s_regions[] = {
#include "regions_monthly.inc"
};
static const size_t s_regionCount = sizeof(s_regions) / sizeof(s_regions[0]);

enum { MAX_MONTHS = 1200 };

int main(int argc, char** argv)
{
    OracleInstallCrashHandler();
    if (argc != 6) {
        fprintf(stderr, "usage: monthly <month seed> <months> <game dir> <start dir> <out dir>\n");
        return 2;
    }
    unsigned int seed = (unsigned int)strtoul(argv[1], NULL, 0);
    int months = atoi(argv[2]);
    if (months < 1 || months > MAX_MONTHS) {
        fprintf(stderr, "months: 1..%d\n", MAX_MONTHS);
        return 2;
    }
    char fullStart[MAX_PATH], fullOut[MAX_PATH];
    _fullpath(fullStart, argv[4], MAX_PATH);
    _fullpath(fullOut, argv[5], MAX_PATH);
    if (!OracleGameSetUp(argv[3])) {
        return 6;
    }

    char image[MAX_PATH];
    _snprintf(image, MAX_PATH, "%s\\_data.bin", fullStart);
    int state = OracleLoadState(image);
    if (state < 0) {
        fprintf(stderr, "no .data image %s\n", image);
        return 2;
    }
    int loaded = OracleLoadAll(fullStart, s_regions, s_regionCount, NULL);
    OracleSeed(seed);

    static unsigned int holdrand[MAX_MONTHS + 1];
    for (int month = 1; month <= months; month++) {
        g_elapsedGameTicks += TICKS_PER_MONTH;
        OnNewMonth();
        char dir[MAX_PATH];
        _snprintf(dir, MAX_PATH, "%s\\month%02d", fullOut, month);
        OracleWriteRole(dir, s_regions, s_regionCount, "out");
        holdrand[month] = OracleHoldrand();
    }

    char path[MAX_PATH];
    _snprintf(path, MAX_PATH, "%s\\run.json", fullOut);
    FILE* f = fopen(path, "w");
    fprintf(f, "{\"scenario\": \"monthly\", \"side\": \"ours\", \"month_seed\": %u, \"months\": %d, ", seed, months);
    fprintf(f, "\"result\": \"ok\", \"regions_loaded\": %d, \"state_globals_loaded\": %d, \"rand_calls\": %llu, ",
            loaded, state, OracleRandCalls());
    fprintf(f, "\"forced_returns\": {\"ShowMessageBox\": %d}, \"sounds\": %d, \"holdrand\": {", g_stubMessageBoxes,
            g_stubSounds);
    for (int month = 1; month <= months; month++) {
        fprintf(f, "%s\"month%02d\": %u", month > 1 ? ", " : "", month, holdrand[month]);
    }
    fprintf(f, "}, \"srand_calls\": [");
    for (int k = 0; k < OracleSrandCount(); k++) {
        fprintf(f, "%s[%u, %u]", k ? ", " : "", OracleSrandOriginal(k), seed + k + 1);
    }
    fprintf(f, "]}\n");
    fclose(f);
    printf("monthly seed %u: %d months, %llu rand calls, %d message boxes\n", seed, months, OracleRandCalls(),
           g_stubMessageBoxes);
    fflush(stdout);
    OracleProfileReport();
    _exit(0);
}
