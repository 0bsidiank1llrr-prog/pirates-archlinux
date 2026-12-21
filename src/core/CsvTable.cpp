#include "core/CsvTable.h"

#include <windows.h>
#include <mmsystem.h>
#include <stdlib.h>
#include <string.h>

#include "core/AssetIndex.h"
#include "core/FileStream.h"
#include "core/String.h"
#include "core/TextFile.h"

// ---- Comma-separated tables

CsvTable::CsvTable(int rowCount, int columnCount, bool missingIsZero) {
    m_rowCount = rowCount;
    m_bMissingIsZero = missingIsZero;
    m_columnCount = columnCount;
    m_rows = new String*[rowCount];
    for (int row = 0; row < m_rowCount; row++) {
        m_rows[row] = new String[m_columnCount];
    }
}

CsvTable::~CsvTable() {
    for (int row = 0; row < m_rowCount; row++) {
        delete[] m_rows[row];
    }
    delete[] m_rows;
}

bool CsvTable::Load(const char* path) {
    TextFileStream file;
    if (file.OpenText(path, FM_Read, FF_None, 0) != 0) {
        return false;
    }

    FileStream& in = file;
    int row = 0;
    int column = 0;
    String cell("");
    while (in.Seek(0, FILE_CURRENT) < in.GetLength()) {
        char c;
        if (!file.ReadCharNarrow(&c)) {
            continue;
        }
        if (c == ',') {
            if (strcmp(cell.m_chars, "") != 0) {
                Set(row, column, cell.m_chars);
                cell = "";
            }
            column++;
        } else if (c == '\n' || c == '\r') {
            char next;
            if (file.ReadCharNarrow(&next)) {
#ifdef PIRATES_BUGFIX
                // The test is meant for the character after the line break: as written it tests the break itself,
                // so the first character of every row after a lone CR or LF is dropped.
                if (next != '\n' && next != '\r') {
#else
                if (c != '\n' && c != '\r') {
#endif
                    file.UnreadChar(next);
                }
                if (strcmp(cell.m_chars, "") != 0) {
                    Set(row, column, cell.m_chars);
                    cell = "";
                }
                row++;
                column = 0;
            }
        } else if (c == '"') {
            do {
                if (!file.ReadCharNarrow(&c)) {
                    break;
                }
                if (c == '"') {
                    char next;
                    if (!file.ReadCharNarrow(&next)) {
                        break;
                    }
                    if (next == '"') {
                        cell.AppendChar('"');
                        c = '\0';
                    } else {
                        file.UnreadChar(next);
                    }
                } else {
                    cell.AppendChar(c);
                }
            } while (c != '"');
        } else {
            cell.AppendChar(c);
        }
    }
    file.Close();
    return true;
}

bool CsvTable::Set(int row, int column, const char* text) {
    if (row >= 0 && row < m_rowCount && column >= 0 && column < m_columnCount) {
        String value(text);
        m_rows[row][column] = value;
        return true;
    }
    return false;
}

// ---- Cue points

int CueList::LoadCueFile(const char* path) {
    AssetStream file;
    int result = CLR_NotCueFile;
    Free();
    if (file.Open(path, FM_Read, FF_None, CUE_FILE_BUFFER_SIZE) != 0) {
        result = CLR_OpenFailed;
    } else {
        DWORD magic;
        if (file.AssetStream::Read(&magic, 4) == 4 && magic == CUE_FILE_MAGIC) {
            DWORD version;
            bool ok = file.AssetStream::Read(&version, 4) == 4;
            if (ok && version == CUE_FILE_VERSION) {
                ok = file.AssetStream::Read(&count, 4) == 4;
                if (ok && count != 0) {
                    points = new CuePoint[count];
                    unsigned int n = count;
                    ok = file.AssetStream::Read(points, n * sizeof(CuePoint)) == n * sizeof(CuePoint);
                }
            }
            file.Close();
            if (ok) {
                result = CLR_Ok;
                qsort(points, count, sizeof(CuePoint), CompareCuePositions);
                return result;
            }
            result = CLR_BadFile;
        }
    }
    Free();
    return result;
}

int CueList::LoadWaveCues(char* path) {
    int result;
    Free();
    HMMIO file = mmioOpenA(path, NULL, 0);
    if (file == NULL) {
        result = CLR_OpenFailed;
    } else {
        MMCKINFO riff;
        riff.cksize = 0;
        riff.fccType = 0;
        riff.dwDataOffset = 0;
        riff.dwFlags = 0;
        riff.ckid = FOURCC_RIFF;
        riff.fccType = mmioStringToFOURCCA("WAVE", 0);
        MMCKINFO chunk;
        PCMWAVEFORMAT format;
        if (mmioDescend(file, &riff, NULL, MMIO_FINDRIFF) != 0) {
            goto badFile;
        }
        chunk.ckid = 0;
        chunk.cksize = 0;
        chunk.fccType = 0;
        chunk.dwDataOffset = 0;
        chunk.dwFlags = 0;
        chunk.ckid = mmioStringToFOURCCA("fmt ", 0);
        if (mmioDescend(file, &chunk, &riff, MMIO_FINDCHUNK) != 0) {
            goto badFile;
        }
        memset(&format, 0, sizeof(format));
        if (mmioRead(file, (HPSTR)&format, sizeof(format)) == -1 || format.wf.nSamplesPerSec == 0) {
            goto badFile;
        }
        mmioSeek(file, 0, SEEK_SET);
        mmioDescend(file, &riff, NULL, MMIO_FINDRIFF);
        chunk.ckid = 0;
        chunk.cksize = 0;
        chunk.fccType = 0;
        chunk.dwDataOffset = 0;
        chunk.dwFlags = 0;
        chunk.ckid = mmioStringToFOURCCA("cue ", 0);
        if (mmioDescend(file, &chunk, &riff, MMIO_FINDCHUNK) != 0
            || mmioRead(file, (HPSTR)&count, sizeof(count)) == -1) {
            goto badFile;
        }
        points = new CuePoint[count];
        result = CLR_Ok;
        for (unsigned int i = 0; i < count; i++) {
            if (mmioRead(file, (HPSTR)&points[i], sizeof(CuePoint)) == -1) {
                result = CLR_BadFile;
                break;
            }
            points[i].position = points[i].sampleOffset * 1000 / format.wf.nSamplesPerSec;
        }
        goto close;
    badFile:
        result = CLR_BadFile;
    close:
        mmioClose(file, 0);
        if (result == CLR_Ok) {
            qsort(points, count, sizeof(CuePoint), CompareCuePositions);
            return CLR_Ok;
        }
    }
    Free();
    return result;
}

int __cdecl CompareCuePositions(const void* a, const void* b) {
    DWORD first = static_cast<const CuePoint*>(a)->position;
    DWORD second = static_cast<const CuePoint*>(b)->position;
    if (first > second) {
        return 1;
    }
    return -(first < second);
}
