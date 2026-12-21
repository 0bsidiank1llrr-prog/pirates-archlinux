// Pilot for the transcription pipeline (tools/gate/tucheck.py), not part of the reconstruction: a few small
// functions written from the decompiler's output and checked against the original through the gate.
// tests/pilot/claims.tsv says which original function each one is.
#include "idb_globals.h"

int GetCrewHappiness() {
    int n = g_player.weariness - 4 + g_difficulty;
    n = n * n / 4 - g_player.specialItems[7] * 4;
    if (n < 1) {
        n = 1;
    } else if (n > 999) {
        n = 999;
    }
    int crew = g_player.crew + ((g_player.specialists & 0x80) ? 1 : 20);
    int level = (g_player.stock[0] + 500) / crew / n;
    if (level < 0) {
        return 0;
    }
    if (level > 4) {
        level = 4;
    }
    return level;
}
