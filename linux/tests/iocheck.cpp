// The winshim's file I/O contracts: CreateFile dispositions and error codes, the read/write turnabout on one
// handle, seeking, sizing, truncation, file times and their formatting, temporary names, the current directory,
// and the file mapping the game reads its archives through. Nothing here needs SDL_Init, as in randcheck.
#include <windows.h>

#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#include <string>

#include "../winshim/winshim.h"

// The C library's own fopen for fixture checks; the game's calls go through the shim.
#undef fopen

static int s_failures;
static void Check(bool ok, const char* what) {
    printf("%s: %s\n", ok ? "ok  " : "FAIL", what);
    s_failures += !ok;
}

static bool PutBytes(const char* path, const void* data, size_t size) {
    FILE* f = fopen(path, "wb");
    if (f == NULL) return false;
    bool ok = fwrite(data, 1, size, f) == size;
    fclose(f);
    return ok;
}

static bool FileIs(const char* path, const char* text) {
    FILE* f = fopen(path, "rb");
    if (f == NULL) return false;
    char buffer[256] = {};
    size_t got = fread(buffer, 1, sizeof(buffer) - 1, f);
    fclose(f);
    return got == strlen(text) && strcmp(buffer, text) == 0;
}

int main() {
    char templ[] = "/tmp/pirates_iocheck_XXXXXX";
    char* temp = mkdtemp(templ);
    if (temp == NULL) { perror("mkdtemp"); return 1; }
    std::string root = temp;
    char saved[4096];
    if (getcwd(saved, sizeof(saved)) == NULL || chdir(root.c_str()) != 0) { perror("chdir"); return 1; }
    mkdir("Dir", 0755);
    Check(PutBytes("existing.bin", "hello", 5), "create the file-I/O fixture");

    // ---- CreateFileA dispositions.
    SetLastError(ERROR_SUCCESS);
    HANDLE h = CreateFileA("existing.bin", GENERIC_READ, 0, NULL, OPEN_EXISTING, 0, NULL);
    Check(h != INVALID_HANDLE_VALUE, "OPEN_EXISTING opens an existing file");
    char buf[64] = {};
    DWORD got = 0;
    Check(h != INVALID_HANDLE_VALUE && ReadFile(h, buf, sizeof(buf), &got, NULL) && got == 5 &&
          memcmp(buf, "hello", 5) == 0, "ReadFile reads the contents");
    Check(h != INVALID_HANDLE_VALUE && ReadFile(h, buf, sizeof(buf), &got, NULL) && got == 0,
          "ReadFile at EOF succeeds with zero bytes");
    CloseHandle(h);

    SetLastError(ERROR_SUCCESS);
    Check(CreateFileA("existing.bin", GENERIC_READ, 0, NULL, CREATE_NEW, 0, NULL) == INVALID_HANDLE_VALUE &&
          GetLastError() == ERROR_FILE_EXISTS, "CREATE_NEW on an existing file: ERROR_FILE_EXISTS");
    Check(CreateFileA("missing.bin", GENERIC_READ, 0, NULL, OPEN_EXISTING, 0, NULL) == INVALID_HANDLE_VALUE &&
          GetLastError() == ERROR_FILE_NOT_FOUND, "OPEN_EXISTING on a missing file: ERROR_FILE_NOT_FOUND");
    Check(CreateFileA("no\\such\\file.bin", GENERIC_READ, 0, NULL, OPEN_EXISTING, 0, NULL) == INVALID_HANDLE_VALUE &&
          GetLastError() == ERROR_PATH_NOT_FOUND, "missing parent: ERROR_PATH_NOT_FOUND");
    Check(CreateFileA("no\\such\\new.bin", GENERIC_WRITE, 0, NULL, CREATE_NEW, 0, NULL) == INVALID_HANDLE_VALUE &&
          GetLastError() == ERROR_PATH_NOT_FOUND, "CREATE_NEW under a missing parent: ERROR_PATH_NOT_FOUND");
    Check(CreateFileA("Dir", GENERIC_READ, 0, NULL, OPEN_EXISTING, 0, NULL) == INVALID_HANDLE_VALUE &&
          GetLastError() == ERROR_ACCESS_DENIED, "opening a directory: ERROR_ACCESS_DENIED");
    Check(CreateFileA("missing.bin", GENERIC_READ, 0, NULL, TRUNCATE_EXISTING, 0, NULL) == INVALID_HANDLE_VALUE &&
          GetLastError() == ERROR_FILE_NOT_FOUND, "TRUNCATE_EXISTING on a missing file: ERROR_FILE_NOT_FOUND");

    h = CreateFileA("existing.bin", GENERIC_WRITE, 0, NULL, OPEN_ALWAYS, 0, NULL);
    // Characterization: native Win32 reports ERROR_ALREADY_EXISTS here; the shim clears the error on success.
    Check(h != INVALID_HANDLE_VALUE && GetLastError() == ERROR_SUCCESS && FileIs("existing.bin", "hello"),
          "OPEN_ALWAYS keeps an existing file's contents (error cleared: recorded behaviour)");
    CloseHandle(h);
    h = CreateFileA("existing.bin", GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, 0, NULL);
    Check(h != INVALID_HANDLE_VALUE && FileIs("existing.bin", ""), "CREATE_ALWAYS empties an existing file");

    // ---- The read/write turnabout on one handle (FileStream's pattern).
    DWORD put = 0;
    Check(h != INVALID_HANDLE_VALUE && WriteFile(h, "abcdef", 6, &put, NULL) && put == 6, "WriteFile writes");
    LARGE_INTEGER pos; pos.QuadPart = 0;
    Check(h != INVALID_HANDLE_VALUE && SetFilePointerEx(h, pos, NULL, FILE_BEGIN), "SetFilePointerEx seeks");
    memset(buf, 0, sizeof(buf));
    Check(h != INVALID_HANDLE_VALUE && ReadFile(h, buf, 6, &got, NULL) && got == 6 &&
          memcmp(buf, "abcdef", 6) == 0, "a read after a write sees the written bytes");
    pos.QuadPart = 0;
    if (h != INVALID_HANDLE_VALUE) SetFilePointerEx(h, pos, NULL, FILE_BEGIN);
    Check(h != INVALID_HANDLE_VALUE && WriteFile(h, "XYZ", 3, &put, NULL) && put == 3,
          "a write after a read lands at the cursor");
    CloseHandle(h);
    Check(FileIs("existing.bin", "XYZdef"), "the turnabout kept the rest of the file");

    // ---- Seeking, sizing, truncation.
    h = CreateFileA("existing.bin", GENERIC_READ | GENERIC_WRITE, 0, NULL, OPEN_EXISTING, 0, NULL);
    Check(h != INVALID_HANDLE_VALUE && GetFileSize(h, NULL) == 6, "GetFileSize reports the length");
    SetLastError(ERROR_SUCCESS);
    Check(h != INVALID_HANDLE_VALUE && SetFilePointer(h, -100, NULL, FILE_BEGIN) == INVALID_SET_FILE_POINTER &&
          GetLastError() == ERROR_NEGATIVE_SEEK, "a negative seek: ERROR_NEGATIVE_SEEK");
    pos.QuadPart = 3;
    Check(h != INVALID_HANDLE_VALUE && SetFilePointerEx(h, pos, NULL, FILE_BEGIN), "seek to the truncation point");
    Check(h != INVALID_HANDLE_VALUE && SetEndOfFile(h) && GetFileSize(h, NULL) == 3,
          "SetEndOfFile cuts at the cursor");
    Check(h != INVALID_HANDLE_VALUE && FlushFileBuffers(h), "FlushFileBuffers succeeds");
    CloseHandle(h);
    Check(FileIs("existing.bin", "XYZ"), "the cut length is on disk");
    Check(GetFileSize(NULL, NULL) == INVALID_FILE_SIZE && GetLastError() == ERROR_INVALID_HANDLE,
          "GetFileSize on a bad handle: ERROR_INVALID_HANDLE");
    Check(!ReadFile(NULL, buf, 1, &got, NULL) && GetLastError() == ERROR_INVALID_HANDLE,
          "ReadFile on a bad handle: ERROR_INVALID_HANDLE");

    // ---- File times.
    h = CreateFileA("existing.bin", GENERIC_READ, 0, NULL, OPEN_EXISTING, 0, NULL);
    FILETIME created = {}, accessed = {}, written = {};
    Check(h != INVALID_HANDLE_VALUE && GetFileTime(h, &created, &accessed, &written) &&
          (written.dwLowDateTime || written.dwHighDateTime), "GetFileTime reports a write time");
    CloseHandle(h);
    Check(!GetFileTime(NULL, &created, &accessed, &written) && GetLastError() == ERROR_INVALID_HANDLE &&
          created.dwLowDateTime == 0 && written.dwLowDateTime == 0,
          "GetFileTime on a bad handle zeroes the outputs");
    FILETIME earlier = {100, 0}, later = {200, 0};
    Check(CompareFileTime(&earlier, &later) == -1 && CompareFileTime(&later, &earlier) == 1 &&
          CompareFileTime(&earlier, &earlier) == 0, "CompareFileTime orders by the 64-bit tick count");
    // 116444736000000000 ticks is 1970-01-01 00:00:00 UTC, a Thursday.
    FILETIME epoch = {0xD53E8000u, 0x019DB1DEu};
    SYSTEMTIME st = {};
    Check(FileTimeToSystemTime(&epoch, &st) && st.wYear == 1970 && st.wMonth == 1 && st.wDay == 1 &&
          st.wHour == 0 && st.wMinute == 0 && st.wSecond == 0 && st.wMilliseconds == 0 && st.wDayOfWeek == 4,
          "FileTimeToSystemTime: the Unix epoch");

    // ---- The save list's date and time formatting (fixed formats, not the locale's).
    SYSTEMTIME when = {};
    when.wYear = 2007; when.wMonth = 3; when.wDay = 15;
    when.wHour = 13; when.wMinute = 5; when.wSecond = 9;
    char text[64] = {};
    Check(GetDateFormatA(0, 0, &when, NULL, text, 0) == 11, "GetDateFormatA size query counts the NUL");
    Check(GetDateFormatA(0, 0, &when, NULL, text, sizeof(text)) == 11 && strcmp(text, "2007-03-15") == 0,
          "GetDateFormatA is YYYY-MM-DD");
    Check(GetTimeFormatA(0, 0, &when, NULL, text, sizeof(text)) == 9 && strcmp(text, "13:05:09") == 0,
          "GetTimeFormatA is HH:MM:SS");
    Check(GetTimeFormatA(0, TIME_NOSECONDS, &when, NULL, text, sizeof(text)) == 6 && strcmp(text, "13:05") == 0,
          "TIME_NOSECONDS drops the seconds");

    // ---- Temporary names.
    char name1[MAX_PATH] = {}, name2[MAX_PATH] = {};
    UINT n1 = GetTempFileNameA(".", "pir", 0, name1);
    UINT n2 = GetTempFileNameA(".", "pir", 0, name2);
    Check(n1 >= 1 && n1 <= 0xffff && n2 >= 1 && n2 <= 0xffff && n1 != n2,
          "GetTempFileNameA hands out distinct numbers");
    Check(strncmp(name1, ".\\pir", 5) == 0 && strlen(name1) == 13 && strcmp(name1 + 9, ".tmp") == 0,
          "the name is dir\\preXXXX.tmp");
    Check(GetFileAttributesA(name1) != INVALID_FILE_ATTRIBUTES &&
          GetFileAttributesA(name2) != INVALID_FILE_ATTRIBUTES, "unique=0 creates the file");
    UINT n3 = GetTempFileNameA(".", "pir", 0xABC, name2);
    Check(n3 == 0xABC && strcmp(name2, ".\\pir0ABC.tmp") == 0 &&
          GetFileAttributesA(name2) == INVALID_FILE_ATTRIBUTES,
          "a given unique number is used as-is and creates nothing");
    DeleteFileA(name1);

    // ---- The current directory.
    char cwd[MAX_PATH] = {};
    DWORD need = GetCurrentDirectoryA(sizeof(cwd), cwd);
    std::string want = WindowsPath(root);
    Check(need == want.size() && strcmp(cwd, want.c_str()) == 0,
          "GetCurrentDirectoryA is the Windows form, without a trailing separator");
    Check(GetCurrentDirectoryA(2, cwd) == want.size() + 1, "a short buffer asks for the size with the NUL");
    Check(!SetCurrentDirectoryA("missing") && GetLastError() == ERROR_PATH_NOT_FOUND,
          "SetCurrentDirectoryA on a missing path: ERROR_PATH_NOT_FOUND");

    // ---- Delete-on-close.
    h = CreateFileA("gone.bin", GENERIC_WRITE, 0, NULL, CREATE_NEW, FILE_FLAG_DELETE_ON_CLOSE, NULL);
    Check(h != INVALID_HANDLE_VALUE && GetFileAttributesA("gone.bin") == INVALID_FILE_ATTRIBUTES,
          "FILE_FLAG_DELETE_ON_CLOSE removes the name at once");
    Check(h != INVALID_HANDLE_VALUE && WriteFile(h, "x", 1, &put, NULL) && put == 1,
          "the open handle still writes");
    CloseHandle(h);

    // ---- File mapping: the archive read path.
    std::string page(8192, 'A');
    for (size_t i = 0; i < page.size(); ++i) page[i] = (char)('a' + i % 26);
    Check(PutBytes("map.bin", page.data(), page.size()), "create the mapping fixture");
    h = CreateFileA("map.bin", GENERIC_READ | GENERIC_WRITE, 0, NULL, OPEN_EXISTING, 0, NULL);
    HANDLE mapping = CreateFileMappingA(h, NULL, PAGE_READWRITE, 0, 0, NULL);
    Check(mapping != NULL, "CreateFileMappingA maps a file handle");
    CloseHandle(h);  // the mapping holds its own descriptor and outlives the file handle
    char* view = (char*)MapViewOfFile(mapping, FILE_MAP_READ, 0, 0, 0);
    Check(view != NULL && memcmp(view, page.data(), page.size()) == 0,
          "a whole-file read view survives the file handle's close");
    if (view != NULL) {
        Check(UnmapViewOfFile(view), "UnmapViewOfFile unmaps a known view");
        Check(!UnmapViewOfFile(view), "UnmapViewOfFile refuses an unknown address");
    }
    view = (char*)MapViewOfFile(mapping, FILE_MAP_WRITE, 0, 4096, 0);
    Check(view != NULL && memcmp(view, page.data() + 4096, 4096) == 0,
          "an offset view with length 0 runs to the file's end");
    if (view != NULL) {
        view[0] = '!';
        UnmapViewOfFile(view);
        FILE* f = fopen("map.bin", "rb");
        int first = -1;
        if (f != NULL) { fseek(f, 4096, SEEK_SET); first = fgetc(f); fclose(f); }
        Check(first == '!', "a FILE_MAP_WRITE view writes through to the file");
    }
    view = (char*)MapViewOfFile(mapping, FILE_MAP_COPY, 0, 0, 4096);
    Check(view != NULL, "FILE_MAP_COPY maps");
    if (view != NULL) {
        view[0] = '?';
        UnmapViewOfFile(view);
        FILE* f = fopen("map.bin", "rb");
        int first = -1;
        if (f != NULL) { first = fgetc(f); fclose(f); }
        Check(first == page[0], "a copy-on-write view leaves the file alone");
    }
    view = (char*)MapViewOfFile(mapping, FILE_MAP_READ, 0, 8192, 0);
    Check(view == NULL && GetLastError() == ERROR_MAPPED_ALIGNMENT,
          "a view starting at the file's end: ERROR_MAPPED_ALIGNMENT");
    Check(MapViewOfFile(mapping, FILE_MAP_READ, 0, 4095, 16) == NULL,
          "an unaligned offset is refused");
    CloseHandle(mapping);
    Check(CreateFileMappingA(INVALID_HANDLE_VALUE, NULL, PAGE_READWRITE, 0, 0, NULL) == NULL &&
          GetLastError() == ERROR_INVALID_HANDLE, "CreateFileMappingA on a bad handle: ERROR_INVALID_HANDLE");
    Check(!CloseHandle(NULL), "CloseHandle(NULL) fails");

    chdir(saved);
    static const char* const files[] = {"existing.bin", "map.bin"};
    for (const char* p : files) unlink((root + "/" + p).c_str());
    rmdir((root + "/Dir").c_str());
    rmdir(root.c_str());
    return s_failures != 0;
}
