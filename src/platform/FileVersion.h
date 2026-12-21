#ifndef PLATFORM_FILEVERSION_H
#define PLATFORM_FILEVERSION_H

#include <windows.h>

#include "core/String.h"

// A module's file version: the four numbers, the FileVersion string and both as text.
struct FileVersion {
    FileVersion() : major(0), minor(0), build(0), revision(0) {
    }

    unsigned short major;
    unsigned short minor;
    unsigned short build;
    unsigned short revision;
    String versionString;
    String text;
};

void GetModuleVersion(HMODULE module, FileVersion* version);
void GetFileVersion(const char* path, FileVersion* version);

#endif
