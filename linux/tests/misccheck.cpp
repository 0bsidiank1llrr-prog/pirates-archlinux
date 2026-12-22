// Characterize the winshim shell/COM/version/RIFF contracts without starting the game or SDL video.
#include <windows.h>
#include <mmsystem.h>
#include <shlobj.h>
#include <objbase.h>
#include <oleauto.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#include <string>

#include "../winshim/winshim.h"

// Use libc fopen for fixtures; game calls in the shim go through the compatibility layer.
#undef fopen

static int s_failures;
static void Check(bool ok, const char* what) {
    printf("%s: %s\n", ok ? "ok  " : "FAIL", what);
    s_failures += !ok;
}

static void AppendU32(std::string& out, unsigned value) {
    out += (char)(value & 0xff);
    out += (char)((value >> 8) & 0xff);
    out += (char)((value >> 16) & 0xff);
    out += (char)((value >> 24) & 0xff);
}

static bool DirExists(const std::string& path) {
    struct stat info;
    return stat(path.c_str(), &info) == 0 && S_ISDIR(info.st_mode);
}

int main() {
    char templ[] = "/tmp/pirates_misccheck_XXXXXX";
    char* temp = mkdtemp(templ);
    if (temp == NULL) { perror("mkdtemp"); return 1; }
    std::string root = temp;

    // ---- Save folder: SHGetSpecialFolderPathA honours the override and creates the directory.
    std::string docsOverride = root + "/saves";
    setenv("PIRATES64_DOCUMENTS", docsOverride.c_str(), 1);
    char folder[MAX_PATH] = {};
    Check(SHGetSpecialFolderPathA(NULL, folder, 0, FALSE) &&
          strcmp(folder, WindowsPath(docsOverride).c_str()) == 0 && DirExists(docsOverride),
          "PIRATES64_DOCUMENTS names the created save folder in Windows form");
    unsetenv("PIRATES64_DOCUMENTS");

    std::string xdg = root + "/xdg";
    setenv("XDG_DATA_HOME", xdg.c_str(), 1);
    Check(SHGetSpecialFolderPathA(NULL, folder, 0, FALSE) &&
          strcmp(folder, WindowsPath(xdg + "/pirates64/Documents").c_str()) == 0 &&
          DirExists(xdg + "/pirates64/Documents"),
          "without the override the save folder is $XDG_DATA_HOME/pirates64/Documents");
    unsetenv("XDG_DATA_HOME");

    // ---- The registry is a deliberate no-op: the game reads it for the browser and save-file type.
    HKEY key = NULL;
    Check(RegOpenKeyExA(HKEY_LOCAL_MACHINE, "Software", 0, KEY_READ, &key) == ERROR_FILE_NOT_FOUND,
          "RegOpenKeyExA reports the key is not there");
    Check(RegCreateKeyExA(HKEY_CURRENT_USER, "Software", 0, NULL, 0, KEY_WRITE, NULL, &key, NULL) ==
          ERROR_ACCESS_DENIED, "RegCreateKeyExA refuses to create");
    Check(RegQueryValueExA(NULL, "value", NULL, NULL, NULL, NULL) == ERROR_FILE_NOT_FOUND,
          "RegQueryValueExA reports the value is not there");
    Check(RegSetValueExA(NULL, "value", 0, REG_SZ, NULL, 0) == ERROR_ACCESS_DENIED,
          "RegSetValueExA refuses to write");
    Check(RegCloseKey(NULL) == ERROR_SUCCESS, "RegCloseKey succeeds");

    // ---- COM: no classes are registered.
    Check(CoInitialize(NULL) == S_OK, "CoInitialize succeeds");
    LPVOID object = (LPVOID)1;
    const GUID anyClsid = {0x12345678, 0x1234, 0x1234, {0, 0, 0, 0, 0, 0, 0, 0}};
    const GUID anyIid = {0x87654321, 0x4321, 0x4321, {0, 0, 0, 0, 0, 0, 0, 0}};
    Check(CoCreateInstance(anyClsid, NULL, 1 /* CLSCTX_INPROC_SERVER */, anyIid, &object) ==
          REGDB_E_CLASSNOTREG && object == NULL, "CoCreateInstance yields no class and a NULL object");
    GUID a = {}, b = {};
    Check(CoCreateGuid(&a) == S_OK && CoCreateGuid(&b) == S_OK && memcmp(&a, &b, sizeof(a)) != 0,
          "CoCreateGuid produces distinct ids");
    VARIANT variant;
    VariantInit(&variant);
    Check(variant.vt == VT_EMPTY, "VariantInit empties the variant");
    struct { UINT byteLength; WCHAR chars[4]; } bstr = {3 * sizeof(WCHAR), {L'a', L'b', L'c', 0}};
    Check(SysStringLen(bstr.chars) == 3 && SysStringLen(NULL) == 0, "SysStringLen reads the length prefix");
    CoUninitialize();

    // ---- The shell opens only web pages.
    Check((INT_PTR)ShellExecuteA(NULL, "open", "notepad.exe", NULL, NULL, 0) == ERROR_FILE_NOT_FOUND,
          "ShellExecuteA refuses a non-web target");

    // ---- The build's version resource.
    DWORD handle = 99;
    DWORD size = GetFileVersionInfoSizeA("pirates64.exe", &handle);
    Check(size >= sizeof(VS_FIXEDFILEINFO) && handle == 0, "GetFileVersionInfoSizeA sizes the block");
    std::string version(size, '\0');
    Check(GetFileVersionInfoA("pirates64.exe", 0, size, &version[0]), "GetFileVersionInfoA fills the block");
    Check(!GetFileVersionInfoA("pirates64.exe", 0, 1, &version[0]), "a short buffer is refused");
    LPVOID value = NULL;
    UINT length = 0;
    Check(VerQueryValueA(version.data(), "\\", &value, &length) && length == sizeof(VS_FIXEDFILEINFO) &&
          ((VS_FIXEDFILEINFO*)value)->dwSignature == 0xfeef04bd, "the fixed block carries the version signature");
    Check(VerQueryValueA(version.data(), "\\VarFileInfo\\Translation", &value, &length) && length == 4 &&
          ((WORD*)value)[0] == 0x0409 && ((WORD*)value)[1] == 1252, "the translation is US English, CP1252");
    Check(VerQueryValueA(version.data(), "\\StringFileInfo\\040904b0\\FileVersion", &value, &length) &&
          length > 1, "the FileVersion string is present");

    // ---- RIFF reader: a WAVE with an odd-sized chunk before the data.
    std::string riff;
    riff += "RIFF";
    AppendU32(riff, 52);                         // bytes after this field
    riff += "WAVE";                              // form type, RIFF data starts at 8
    riff += "fmt "; AppendU32(riff, 16); riff += std::string(16, 'F');  // 12..35
    riff += "odd "; AppendU32(riff, 3); riff += "abc"; riff += '\0';   // 36..47, word-padded
    riff += "data"; AppendU32(riff, 4); riff += "WXYZ";                // 48..59
    std::string riffPath = root + "/music.wav";
    FILE* f = fopen(riffPath.c_str(), "wb");
    if (f == NULL) { perror("fopen"); return 1; }
    fwrite(riff.data(), 1, riff.size(), f);
    fclose(f);

    Check(mmioStringToFOURCCA("wave", MMIO_TOUPPER) == mmioStringToFOURCCA("WAVE", 0),
          "mmioStringToFOURCCA upper-cases on request");
    Check(mmioStringToFOURCCA("ab", 0) == mmioFOURCC('a', 'b', ' ', ' '), "a short fourcc is space-padded");

    HMMIO mmio = mmioOpenA((LPSTR)riffPath.c_str(), NULL, MMIO_READ);
    Check(mmio != NULL, "mmioOpenA opens the RIFF file");
    if (mmio != NULL) {
        MMCKINFO form = {};
        form.fccType = mmioStringToFOURCCA("WAVE", 0);
        Check(mmioDescend(mmio, &form, NULL, MMIO_FINDRIFF) == 0 && form.ckid == FOURCC_RIFF &&
              form.cksize == 52 && form.dwDataOffset == 8, "mmioDescend finds the RIFF form");
        MMCKINFO fmt = {};
        fmt.ckid = mmioStringToFOURCCA("fmt ", 0);
        Check(mmioDescend(mmio, &fmt, &form, MMIO_FINDCHUNK) == 0 && fmt.cksize == 16 && fmt.dwDataOffset == 20,
              "mmioDescend finds the first chunk within the form");
        char data[16] = {};
        Check(mmioSeek(mmio, fmt.dwDataOffset, SEEK_SET) == 20 && mmioRead(mmio, data, 16) == 16 &&
              memcmp(data, std::string(16, 'F').data(), 16) == 0, "mmioSeek/mmioRead read the chunk data");

        // From the start of the form's data, finding "data" must skip "fmt " and the odd-sized, word-padded chunk.
        mmioSeek(mmio, 12, SEEK_SET);
        MMCKINFO wave = {};
        wave.ckid = mmioStringToFOURCCA("data", 0);
        Check(mmioDescend(mmio, &wave, &form, MMIO_FINDCHUNK) == 0 && wave.cksize == 4 && wave.dwDataOffset == 56,
              "mmioDescend skips chunks, honouring the odd-size word pad");
        Check(mmioSeek(mmio, wave.dwDataOffset, SEEK_SET) == 56 && mmioRead(mmio, data, 4) == 4 &&
              memcmp(data, "WXYZ", 4) == 0, "the skipped-to chunk's data reads");

        mmioSeek(mmio, 12, SEEK_SET);
        MMCKINFO missing = {};
        missing.ckid = mmioStringToFOURCCA("nope", 0);
        Check(mmioDescend(mmio, &missing, &form, MMIO_FINDCHUNK) == MMIOERR_CHUNKNOTFOUND,
              "a chunk that is not in the form is not found");
        Check(mmioClose(mmio, 0) == 0, "mmioClose closes");
    }

    unlink(riffPath.c_str());
    rmdir((xdg + "/pirates64/Documents").c_str());
    rmdir((xdg + "/pirates64").c_str());
    rmdir(xdg.c_str());
    rmdir(docsOverride.c_str());
    rmdir(root.c_str());
    return s_failures != 0;
}
