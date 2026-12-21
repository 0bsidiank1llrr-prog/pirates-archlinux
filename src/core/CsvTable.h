#ifndef CORE_CSVTABLE_H
#define CORE_CSVTABLE_H

#include <stdlib.h>

#include "core/String.h"
#include "game/GameTypes.h"

// ---- Comma-separated tables

// A grid of strings loaded from a comma-separated file: a comma ends a cell, a line break ends a row, double
// quotes enclose a cell that holds commas or line breaks ("" for a quote character). Empty cells are not stored.
class CsvTable {
public:
    CsvTable(int rowCount, int columnCount, bool missingIsZero);
    virtual ~CsvTable();

    bool Load(const char* path);
    bool Set(int row, int column, const char* text);
    // NULL for a cell outside the table.
    const char* Get(int row, int column) const {
        if (row >= 0 && row < m_rowCount && column >= 0 && column < m_columnCount) {
            return m_rows[row][column].m_chars;
        }
        return NULL;
    }
    int GetInt(int row, int column) const {
        const char* text = Get(row, column);
        return !m_bMissingIsZero || text != NULL ? atoi(text) : 0;
    }

    bool m_bMissingIsZero;  // GetInt reads a cell outside the table as 0
    String** m_rows;
    int m_rowCount;
    int m_columnCount;
};

// ---- Cue points of a sound: from a .cue file, or from the cue chunk of a .wav file

// A cue point as a wave file's cue chunk stores it.
struct CuePoint {
    DWORD name;
    DWORD position;  // milliseconds once loaded
    FOURCC chunk;
    DWORD chunkStart;
    DWORD blockStart;
    DWORD sampleOffset;
};
typedef char _check_size_CuePoint[sizeof(CuePoint) == 24 ? 1 : -1];

enum eCueLoadResult {
    CLR_Ok = 0,
    CLR_OpenFailed = 1,
    CLR_BadFile = 2,
    CLR_NotCueFile = -1,
};

enum {
    CUE_FILE_MAGIC = 0x20455543,  // "CUE "
    CUE_FILE_VERSION = 1,
    CUE_FILE_BUFFER_SIZE = 0x8000,
};

// Cue points sorted by position.
struct CueList {
    unsigned int count;
    CuePoint* points;

    int LoadCueFile(const char* path);
    int LoadWaveCues(char* path);
#ifdef PIRATES_BUGFIX
    // count cues spaced intervalMs apart from 0, in place of any loaded.
    void MakeSteady(unsigned int cueCount, int intervalMs) {
        Free();
        points = new CuePoint[cueCount]();
        for (unsigned int i = 0; i < cueCount; i++) {
            points[i].position = i * intervalMs;
        }
        count = cueCount;
    }
#endif
    void Free() {
        if (points != NULL) {
            delete[] points;
            points = NULL;
        }
        count = 0;
    }
};

int __cdecl CompareCuePositions(const void* a, const void* b);

#endif
