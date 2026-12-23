// The reconstruction side's half of tools/oracle: msvcr71's random generator with the oracle's pins, and the region
// files (the format tools/oracle/dump.py writes: <name>.bin, <name>.strings, manifest.json, run.json).
#pragma once

#include <stddef.h>

// rand / srand are defined in oracle_rt.cpp with msvcr71.dll's generator (holdrand * 214013 + 2531011, bits 16..30),
// one state for the process (the game's logic runs on one thread).
// From OracleSeed on: the state is the seed, and the k-th srand call's argument is replaced by seed + k + 1
// (dump.py's SRAND_ARG). Before it, srand behaves as the CRT's.
void OracleSeed(unsigned int seed);
unsigned int OracleHoldrand();
// Sets the state (a recorded engine part, such as drawing, drew random numbers in the original).
void OracleSetHoldrand(unsigned int state);
int OracleSrandCount();
unsigned int OracleSrandOriginal(int k);  // the argument the k-th pinned srand call was given
unsigned long long OracleRandCalls();

struct OracleRegion {
    const char* name;
    const char* rva;   // the original's, hex, as in tools/oracle/regions.py
    const char* type;  // a tools/oracle/regions.py layout name
    void* data;
    size_t elemSize;
    size_t count;
    const char* role;  // "out" / "in"
    // For types with a String text pointer: the element's text (NULL for none) and its setter.
    const char* (*getText)(const void* elem);
    void (*setText)(void* elem, const char* text, int length);
};

// Loads <dir>/<name>.bin into the region (a type with text: every field but the pointer, then the texts from
// <name>.strings). Returns false when the file is missing or has the wrong size.
bool OracleLoad(const char* dir, const OracleRegion& region);
// Writes every region and manifest.json into dir (made if missing).
void OracleWrite(const char* dir, const OracleRegion* regions, size_t count);
// Names the caller when the program calls an undefined function (address 0) or faults, then exits with 3.
void OracleInstallCrashHandler();
void OracleMakeDirs(const char* dir);
// With ORACLE_PROFILE set: the functions the main thread spent its time in (call before exiting).
void OracleProfileReport();

// Points this exe's import of dll!function at replacement (the original's live inputs, such as the keyboard's
// modifier state, pinned for a scenario). False when the import is not there.
bool OracleReplaceImport(const char* dll, const char* function, void* replacement);
