// Characterization tests for the Linux winshim path, file and text contracts.
// These exercise the production shim without starting the game or SDL video/audio subsystems.
#include <windows.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#include <algorithm>
#include <string>
#include <vector>

#include "../winshim/winshim.h"

// Use the C library's fopen for fixture access; game calls go through PiratesFopen.
#undef fopen
extern "C" FILE* PiratesFopen(const char* path, const char* mode);

static int s_failures;

static void Check(bool ok, const char* what) {
    std::printf("%s: %s\n", ok ? "ok  " : "FAIL", what);
    s_failures += !ok;
}

static void CheckStr(const std::string& got, const std::string& want, const char* what) {
    if (got != want) {
        std::printf("  got \"%s\", want \"%s\"\n", got.c_str(), want.c_str());
    }
    Check(got == want, what);
}

static bool PutFile(const std::string& path, const char* text) {
    FILE* file = fopen(path.c_str(), "wb");
    if (file == NULL) {
        return false;
    }
    size_t length = strlen(text);
    bool ok = fwrite(text, 1, length, file) == length;
    return fclose(file) == 0 && ok;
}

static std::vector<std::string> Names(const char* pattern) {
    std::string directory;
    std::vector<std::string> names;
    FindFiles(pattern, &directory, &names);
    std::sort(names.begin(), names.end());
    return names;
}

static WORD LangFor(const char* all, const char* messages, const char* lang) {
    if (all != NULL) setenv("LC_ALL", all, 1); else unsetenv("LC_ALL");
    if (messages != NULL) setenv("LC_MESSAGES", messages, 1); else unsetenv("LC_MESSAGES");
    if (lang != NULL) setenv("LANG", lang, 1); else unsetenv("LANG");
    return GetUserDefaultLangID();
}

int main() {
    char templ[] = "/tmp/pirates_pathcheck_XXXXXX";
    char* temp = mkdtemp(templ);
    if (temp == NULL) {
        perror("mkdtemp");
        return 1;
    }

    const std::string root = temp;
    bool setup = mkdir((root + "/Assets").c_str(), 0755) == 0 &&
                 mkdir((root + "/Assets/UI").c_str(), 0755) == 0 &&
                 mkdir((root + "/Saves").c_str(), 0755) == 0 &&
                 mkdir((root + "/Saves/Sub").c_str(), 0755) == 0 &&
                 PutFile(root + "/Assets/UI/menu.txt", "menu") &&
                 PutFile(root + "/Assets/empty", "x") &&
                 PutFile(root + "/Saves/Game1.sav", "save-one") &&
                 PutFile(root + "/Saves/Game2.sav", "save-two") &&
                 PutFile(root + "/Saves/Game12.sav", "save-twelve") &&
                 PutFile(root + "/Saves/notes.txt", "notes");
    if (!setup) {
        std::fprintf(stderr, "could not create pathcheck fixtures under %s\n", root.c_str());
        return 1;
    }

    char saved[4096];
    if (getcwd(saved, sizeof(saved)) == NULL || chdir(root.c_str()) != 0) {
        perror("chdir");
        return 1;
    }

    // ---- UnixPath / WindowsPath: the mapping every game file access goes through.
    CheckStr(UnixPath("Assets\\UI\\menu.txt"), "Assets/UI/menu.txt",
             "exact-case path changes backslashes only");
    CheckStr(UnixPath("assets\\ui\\MENU.TXT"), "Assets/UI/menu.txt",
             "each existing component is resolved without regard to case");
    CheckStr(UnixPath("assets\\New\\file.txt"), "Assets/New/file.txt",
             "missing tail is kept as written after the resolved head");
    CheckStr(UnixPath("nope\\file.txt"), "nope/file.txt", "wholly missing path is kept as written");
    CheckStr(UnixPath(NULL), "", "NULL path is empty");
    CheckStr(UnixPath(("Z:" + root + "\\SAVES\\game1.sav").c_str()), root + "/Saves/Game1.sav",
             "drive prefix is stripped and absolute path is case-resolved");
    CheckStr(WindowsPath("/a/b"), "Z:\\a\\b", "WindowsPath adds Z: and backslashes to absolute paths");
    CheckStr(WindowsPath("rel/x"), "rel\\x", "WindowsPath leaves relative paths without a drive");
    CheckStr(UnixPath(WindowsPath(root + "/Saves/Game1.sav").c_str()), root + "/Saves/Game1.sav",
             "WindowsPath / UnixPath round trip");

    // ---- FindFiles: the save listing's wildcard rules.
    Check(Names("Assets\\*.*") == std::vector<std::string>({"UI", "empty"}),
          "\"*.*\" matches names with and without a dot, including directories");
    Check(Names("Saves/Game?.sav") == std::vector<std::string>({"Game1.sav", "Game2.sav"}),
          "'?' matches exactly one character");
    Check(Names("saves\\GAME*.sav") == std::vector<std::string>({"Game1.sav", "Game12.sav", "Game2.sav"}),
          "directory and pattern matching are case-insensitive; returned names keep disk case");
    std::string directory = "unset";
    std::vector<std::string> names;
    Check(FindFiles("*.sav", &directory, &names) && directory == "." && names.empty(),
          "bare pattern searches the current directory");
    Check(!FindFiles("missing\\*", &directory, &names), "unreadable directory reports failure");

    // ---- FindFirstFile / FindNextFile.
    WIN32_FIND_DATAA found;
    HANDLE find = FindFirstFileA("saves\\*.SAV", &found);
    std::vector<std::string> listed;
    bool sizeOk = false;
    DWORD endError = 0;
    if (find != INVALID_HANDLE_VALUE) {
        do {
            listed.push_back(found.cFileName);
            if (strcmp(found.cFileName, "Game1.sav") == 0) {
                sizeOk = found.nFileSizeLow == 8 && found.nFileSizeHigh == 0;
            }
        } while (FindNextFileA(find, &found));
        endError = GetLastError();
        FindClose(find);
    }
    std::sort(listed.begin(), listed.end());
    Check(listed == std::vector<std::string>({"Game1.sav", "Game12.sav", "Game2.sav"}),
          "FindFirstFile / FindNextFile list every match");
    Check(sizeOk, "find data reports the file size");
    Check(endError == ERROR_NO_MORE_FILES, "end of listing sets ERROR_NO_MORE_FILES");
    SetLastError(ERROR_SUCCESS);
    HANDLE noMatch = FindFirstFileA("Saves\\*.zzz", &found);
    Check(noMatch == INVALID_HANDLE_VALUE && GetLastError() == ERROR_FILE_NOT_FOUND,
          "no match sets ERROR_FILE_NOT_FOUND");
    HANDLE sub = FindFirstFileA("Saves\\Sub", &found);
    Check(sub != INVALID_HANDLE_VALUE && (found.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0,
          "directories carry FILE_ATTRIBUTE_DIRECTORY");
    if (sub != INVALID_HANDLE_VALUE) {
        FindClose(sub);
    }

    // ---- File API error contracts.
    SetLastError(ERROR_SUCCESS);
    Check(!CreateDirectoryA("Saves", NULL) && GetLastError() == ERROR_ALREADY_EXISTS,
          "CreateDirectory on an existing name: ERROR_ALREADY_EXISTS");
    SetLastError(ERROR_SUCCESS);
    Check(!CreateDirectoryA("New\\Nested", NULL) && GetLastError() == ERROR_PATH_NOT_FOUND,
          "CreateDirectory does not create missing parents");
    Check(CreateDirectoryA("New", NULL), "CreateDirectory creates one directory");
    Check((GetFileAttributesA("new") & FILE_ATTRIBUTE_DIRECTORY) != 0,
          "GetFileAttributes resolves case-insensitive names");
    SetLastError(ERROR_SUCCESS);
    Check(GetFileAttributesA("missing") == INVALID_FILE_ATTRIBUTES && GetLastError() == ERROR_FILE_NOT_FOUND,
          "missing attributes: ERROR_FILE_NOT_FOUND");
    SetLastError(ERROR_SUCCESS);
    Check(!DeleteFileA("missing") && GetLastError() == ERROR_FILE_NOT_FOUND,
          "DeleteFile on a missing name: ERROR_FILE_NOT_FOUND");
    SetLastError(ERROR_SUCCESS);
    Check(!DeleteFileA("Saves") && GetLastError() == ERROR_ACCESS_DENIED, "DeleteFile refuses directories");
    Check(CopyFileA("Saves/Game1.sav", "copy.sav", TRUE), "CopyFile copies a file");
    SetLastError(ERROR_SUCCESS);
    Check(!CopyFileA("Saves/Game1.sav", "copy.sav", TRUE) && GetLastError() == ERROR_FILE_EXISTS,
          "CopyFile fail-if-exists: ERROR_FILE_EXISTS");
    Check(CopyFileA("Saves/Game2.sav", "copy.sav", FALSE), "CopyFile overwrites when allowed");
    SetLastError(ERROR_SUCCESS);
    Check(!CopyFileA("missing", "copy2.sav", FALSE) && GetLastError() == ERROR_FILE_NOT_FOUND,
          "CopyFile missing source: ERROR_FILE_NOT_FOUND");

    // ---- The game's CRT file entry: Microsoft text modes and mapped paths.
    char buffer[32] = {};
    FILE* file = PiratesFopen("SAVES\\game1.sav", "rt");
    bool readOk = file != NULL && fread(buffer, 1, sizeof(buffer) - 1, file) == 8 &&
                  strcmp(buffer, "save-one") == 0;
    if (file != NULL) fclose(file);
    Check(readOk, "PiratesFopen accepts 'rt' and resolves a case-folded backslash path");

    file = PiratesFopen("New\\made.txt", "wt");
    if (file != NULL) {
        bool wrote = fwrite("written", 1, 7, file) == 7;
        bool closed = fclose(file) == 0;
        file = fopen("New/made.txt", "rb");
        memset(buffer, 0, sizeof(buffer));
        bool readBack = file != NULL && fread(buffer, 1, sizeof(buffer) - 1, file) == 7 &&
                        strcmp(buffer, "written") == 0;
        if (file != NULL) fclose(file);
        Check(wrote && closed && readBack, "PiratesFopen 'wt' writes through the mapped path");
    } else {
        Check(false, "PiratesFopen 'wt' writes through the mapped path");
    }

    // ---- CP1251: the game's 8-bit text representation.
    bool ascii = true;
    bool cyrillic = true;
    bool roundTrip = true;
    for (unsigned value = 0; value < 0x80; ++value) {
        ascii &= Windows1251ToWide((unsigned char)value) == value &&
                 (unsigned char)WideToWindows1251(value) == value;
    }
    for (unsigned i = 0; i < 64; ++i) {
        cyrillic &= Windows1251ToWide((unsigned char)(0xC0 + i)) == 0x0410 + i &&
                    (unsigned char)WideToWindows1251(0x0410 + i) == 0xC0 + i;
    }
    for (unsigned value = 0; value < 256; ++value) {
        if (value != 0x98) {  // Undefined in Windows-1251.
            roundTrip &= (unsigned char)WideToWindows1251(
                             Windows1251ToWide((unsigned char)value)) == value;
        }
    }
    Check(ascii, "CP1251 ASCII bytes are identity-mapped");
    Check(cyrillic, "CP1251 0xC0..0xFF maps to U+0410..U+044F");
    Check(roundTrip, "every defined CP1251 byte round-trips");
    Check(Windows1251ToWide(0xA8) == 0x0401 && Windows1251ToWide(0xB8) == 0x0451 &&
          (unsigned char)WideToWindows1251(0x0401) == 0xA8 &&
          (unsigned char)WideToWindows1251(0x0451) == 0xB8,
          "CP1251 Yo maps at 0xA8 / 0xB8");
    Check(Windows1251ToWide(0xB9) == 0x2116 && Windows1251ToWide(0x88) == 0x20AC &&
          Windows1251ToWide(0xB1) == 0x00B1 && Windows1251ToWide(0x80) == 0x0402 &&
          Windows1251ToWide(0x85) == 0x2026 && Windows1251ToWide(0x99) == 0x2122,
          "CP1251 numero, euro, plus-minus, Dj and punctuation mappings");

    const WCHAR wide[] = {0x0410, 0x0431, 0x0432, 0};
    WCHAR wideOut[8] = {};
    char narrowOut[8] = {};
    Check(MultiByteToWideChar(0, 0, "\xC0\xE1\xE2", -1, NULL, 0) == 4,
          "MultiByteToWideChar size query includes the NUL");
    Check(MultiByteToWideChar(0, 0, "\xC0\xE1\xE2", -1, wideOut, 8) == 4 &&
          wideOut[0] == 0x0410 && wideOut[3] == 0,
          "MultiByteToWideChar converts and terminates");
    Check(WideCharToMultiByte(0, 0, wide, -1, NULL, 0, NULL, NULL) == 4,
          "WideCharToMultiByte size query includes the NUL");
    Check(WideCharToMultiByte(0, 0, wide, -1, narrowOut, 8, NULL, NULL) == 4 &&
          (unsigned char)narrowOut[0] == 0xC0 && narrowOut[3] == 0,
          "WideCharToMultiByte converts and terminates");
    // Characterization only: current shim clamps to the output buffer; native Win32 reports failure.
    Check(WideCharToMultiByte(0, 0, wide, -1, narrowOut, 2, NULL, NULL) == 2 &&
          (unsigned char)narrowOut[0] == 0xC0 && (unsigned char)narrowOut[1] == 0xE1,
          "short-buffer conversion records the shim's current clamping behaviour");

    // ---- Environment locale -> LANGID selection.
    Check(LangFor("ru_RU.UTF-8", NULL, NULL) == MAKELANGID(LANG_RUSSIAN, SUBLANG_DEFAULT),
          "ru locale maps to LANG_RUSSIAN");
    Check(LangFor("en_GB.UTF-8", NULL, NULL) == MAKELANGID(LANG_ENGLISH, SUBLANG_ENGLISH_UK),
          "en_GB maps to the UK sublanguage");
    Check(LangFor(NULL, NULL, "de_DE.UTF-8") == MAKELANGID(LANG_GERMAN, SUBLANG_GERMAN),
          "LANG is used when LC_* are absent");
    Check(LangFor(NULL, "fr_FR", "de_DE") == MAKELANGID(LANG_FRENCH, SUBLANG_FRENCH),
          "LC_MESSAGES takes precedence over LANG");
    Check(LangFor("C", NULL, NULL) == MAKELANGID(LANG_ENGLISH, SUBLANG_ENGLISH_US),
          "unknown locale falls back to en_US");
    Check(LangFor(NULL, NULL, NULL) == MAKELANGID(LANG_ENGLISH, SUBLANG_ENGLISH_US),
          "no locale falls back to en_US");

    // ---- MulDiv: UI scaling arithmetic.
    Check(MulDiv(1, 1, 2) == 1 && MulDiv(-1, 1, 2) == -1 &&
          MulDiv(1, 1, 3) == 0 && MulDiv(2, 1, 3) == 1,
          "MulDiv rounds halves away from zero");
    Check(MulDiv(5, -1, 2) == -3, "MulDiv handles a negative product");
    Check(MulDiv(7, 3, 0) == -1, "MulDiv returns -1 for a zero divisor");
    Check(MulDiv(0x7FFFFFFF, 0x7FFFFFFF, 0x7FFFFFFF) == 0x7FFFFFFF,
          "MulDiv uses a 64-bit intermediate");

    chdir(saved);
    static const char* const files[] = {
        "Assets/UI/menu.txt", "Assets/empty", "Saves/Game1.sav", "Saves/Game2.sav",
        "Saves/Game12.sav", "Saves/notes.txt", "copy.sav", "New/made.txt"
    };
    for (const char* path : files) unlink((root + "/" + path).c_str());
    static const char* const dirs[] = {"Assets/UI", "Assets", "Saves/Sub", "Saves", "New"};
    for (const char* path : dirs) rmdir((root + "/" + path).c_str());
    rmdir(root.c_str());

    return s_failures != 0;
}
