#include "platform/FileVersion.h"

#include <string.h>

// The last count characters.
static String LastChars(const String& s, int count) {
    int length = s.Length();
    int start = length - count;
    if (start < 0) {
        start = 0;
    }
    if (start + count > length) {
        count = length - start;
    }
    if (start > length) {
        count = 0;
    }
    if (start == 0 && count == length) {
        return s;
    }
    String right;
    right.AssignSub(s.m_chars, start, count);
    return right;
}

void GetModuleVersion(HMODULE module, FileVersion* version) {
    char path[MAX_PATH];
    if (module != NULL && GetModuleFileNameA(module, path, MAX_PATH) != 0) {
        GetFileVersion(path, version);
    }
}

void GetFileVersion(const char* path, FileVersion* version) {
    if (path == NULL) {
        return;
    }
    String file;
    file = path;
    if (_stricmp(LastChars(file, 4).m_chars, ".exe") != 0) {
        file += ".exe";
    }
    DWORD handle;
    DWORD size = GetFileVersionInfoSizeA(file.m_chars, &handle);
    if (size == 0) {
        return;
    }
    unsigned char* data = new unsigned char[size];
    if (data == NULL) {
        return;
    }
    UINT valueLength;
    VS_FIXEDFILEINFO* fixed;
    if (GetFileVersionInfoA(file.m_chars, handle, size, data)
        && VerQueryValueA(data, "\\", (void**)&fixed, &valueLength)) {
        version->major = HIWORD(fixed->dwFileVersionMS);
        version->minor = LOWORD(fixed->dwFileVersionMS);
        version->build = HIWORD(fixed->dwFileVersionLS);
        version->revision = LOWORD(fixed->dwFileVersionLS);
        version->text.Format("%d.%d.%d.%d", version->major, version->minor, version->build,
                             version->revision);
        version->versionString.Clear();
        WORD* translation;
        if (VerQueryValueA(data, "\\VarFileInfo\\Translation", (void**)&translation, &valueLength)
            && valueLength >= 4) {
            String query;
            query.Format("\\StringFileInfo\\%04x%04x\\FileVersion", translation[0], translation[1]);
            char* value;
            if (VerQueryValueA(data, query.m_chars, (void**)&value, &valueLength)) {
                version->versionString = value;
                int pos = 0;
                version->versionString = version->versionString.Between(&pos, '(', ')');
                if (version->versionString.Length() != 0) {
                    version->text += " (" + version->versionString + ")";
                }
            }
        }
    }
    delete[] data;
}
