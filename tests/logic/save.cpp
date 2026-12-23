// Scenario 4 of the logic oracle: the save round trip. From the career's start state the original had (the "start"
// dump), our SaveGame writes a save file, to be byte-compared with the original's own save of the same state; then
// every saved region is cleared and our LoadSavedGame reads the ORIGINAL's file, and the regions are written to be
// compared with the original's start state.
//
//     save.exe <game dir> <start dir> <out dir> <the original's save file>

#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game/GameGlobals.h"
#include "game/SaveGame.h"

#include "oracle_game.h"

static const OracleRegion s_regions[] = {
#include "regions_save.inc"
};
static const size_t s_regionCount = sizeof(s_regions) / sizeof(s_regions[0]);

int main(int argc, char** argv)
{
    OracleInstallCrashHandler();
    if (argc != 5) {
        fprintf(stderr, "usage: save <game dir> <start dir> <out dir> <the original's save file>\n");
        return 2;
    }
    char fullStart[MAX_PATH], fullOut[MAX_PATH], originalSave[MAX_PATH], path[MAX_PATH];
    _fullpath(fullStart, argv[2], MAX_PATH);
    _fullpath(fullOut, argv[3], MAX_PATH);
    _fullpath(originalSave, argv[4], MAX_PATH);
    if (!OracleGameSetUp(argv[1])) {
        return 6;
    }
    _snprintf(path, MAX_PATH, "%s\\_data.bin", fullStart);
    int state = OracleLoadState(path);
    int loaded = OracleLoadAll(fullStart, s_regions, s_regionCount, NULL);
    if (state < 0) {
        fprintf(stderr, "no .data image in %s\n", fullStart);
        return 2;
    }
    OracleMakeDirs(fullOut);

    // Our save of the same state.
    char ourSave[MAX_PATH];
    _snprintf(ourSave, MAX_PATH, "%s\\ours.pirates_savegame", fullOut);
    bool saved = SaveGame(ourSave, NULL, false);

    // Every saved region cleared (numbers to zero, texts to empty), then the original's file read by our loader.
    for (size_t i = 0; i < s_regionCount; i++) {
        const OracleRegion& r = s_regions[i];
        if (strcmp(r.role, "out") != 0) {
            continue;
        }
        if (r.setText != NULL) {
            for (size_t k = 0; k < r.count; k++) {
                char* element = (char*)r.data + k * r.elemSize;
                memset(element, 0, 8);  // gender, plural
                r.setText(element, "", 0);
            }
        } else {
            memset(r.data, 0, r.elemSize * r.count);
        }
    }
    bool read = LoadSavedGame(NULL, originalSave, 0, false, NULL);
    _snprintf(path, MAX_PATH, "%s\\loaded", fullOut);
    OracleWriteRole(path, s_regions, s_regionCount, "out");

    _snprintf(path, MAX_PATH, "%s\\run.json", fullOut);
    FILE* f = fopen(path, "w");
    fprintf(f, "{\"scenario\": \"save\", \"side\": \"ours\", \"result\": \"ok\", \"regions_loaded\": %d, ", loaded);
    fprintf(f, "\"state_globals_loaded\": %d, \"save_result\": %d, \"load_result\": %d}\n", state, saved, read);
    fclose(f);
    printf("save: saved %d, loaded %d\n", saved, read);
    fflush(stdout);
    _exit(0);
}
