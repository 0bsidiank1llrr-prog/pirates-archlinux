// What every logic test needs from the game around the logic: InitEngine's asset index and text formatter, the
// remarks routed to stderr, and the region tables generated from tools/oracle/regions.py.
#pragma once

#include "game/GameTypes.h"
#include "oracle_rt.h"

// Sets the current directory to gameDir (it holds Assets\), mounts the asset index as InitEngine does and checks
// it holds a plausible number of entries, loads Text.INI and the default language. False (with a message) on
// failure.
bool OracleGameSetUp(const char* gameDir);

// The text of a NameRecord region's element, and its setter (OracleRegion's getText / setText).
const char* OracleNameRecordText(const void* elem);
void OracleNameRecordSetText(void* elem, const char* text, int length);

// The region table entries build.py generates (regions_<scenario>.inc) are made with these.
#define ORACLE_REGION(name, rva, type, role) \
    {#name, rva, type, (void*)&(name), sizeof(name) / OracleElementCount(name), OracleElementCount(name), role, NULL, \
     NULL}
#define ORACLE_TEXTS(name, rva, type, role)                                                                      \
    {#name, rva, type, (void*)&(name), sizeof(NameRecord), sizeof(name) / sizeof(NameRecord), role,               \
     OracleNameRecordText, OracleNameRecordSetText}

template <class T>
constexpr size_t OracleElementCount(const T&) { return 1; }
template <class T, size_t N>
constexpr size_t OracleElementCount(const T (&)[N]) { return N; }

// Loads every region from dir; returns how many were loaded (each one missing is reported).
int OracleLoadAll(const char* dir, const OracleRegion* regions, size_t count, const char* role);
// Writes the regions of the role (NULL: all) into dir.
void OracleWriteRole(const char* dir, const OracleRegion* regions, size_t count, const char* role);

// Every plain-data global with a known original address (tools/oracle/state_globals.py; build.py generates the
// table into oracle_state.cpp): loaded from the original's whole .data image (_data.bin: the section's rva, then
// its bytes), before the regions, so that what the logic reads besides the regions is the original's too.
struct OracleStateGlobal {
    const char* name;
    unsigned int rva;
    void* data;
    size_t size;
};
extern const OracleStateGlobal g_oracleState[];
extern const size_t g_oracleStateCount;
// Returns how many globals were loaded, -1 when the image is missing.
int OracleLoadState(const char* imagePath);
