#ifndef CORE_REMARKS_H
#define CORE_REMARKS_H

#include <stdarg.h>

#include "game/GameGlobals.h"

// Remarks: debug output by named group, each group with its own verbosity level.

// A remark prints when its level is at most its group's level; level 0 prints whenever remarks are on.
enum eRemarkLevel {
    RL_Always = 0,
    RL_Info = 1,
    RL_Warning = 2,
    RL_Detail = 3,
};

enum {
    REMARK_GROUP_CAPACITY = 32,
    REMARK_LEVEL_MAX = RL_Detail,
};

// Where remark text goes; the default is OutputRemarkToDebugger.
typedef void (*RemarkWriter)(const char* text, int level);

void OutputDebugStringF(const char* format, ...);
void OutputRemarkStringF(const char* format, ...);
void OutputRemarkToDebugger(const char* text, int level);
bool OutputMainRemarksF(int level, const char* format, ...);
void SetRemarkGroupLevel(unsigned int group, int level);
bool RemarkGroupNameMatches(const char* groupName, const char* option);
void ParseRemarkOptions(const char* commandLine);
const char* RegisterRemarkGroup(const char* name);
bool OutputRemarksVF(const char* group, int level, const char* format, va_list args);
bool OutputIniParserRemarksF(int level, const char* format, ...);

#endif
