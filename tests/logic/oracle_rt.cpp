#include "oracle_rt.h"

#include <windows.h>
#include <dbghelp.h>
#include <direct.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// ---- the hang watchdog (PIRATES_MODERN's WaitCursor reports to it): there is none here

void NoteBusyForHangWatchdog(int) {}

// ---- msvcr71's rand / srand

static unsigned int s_holdrand = 1;
static bool s_pinned = false;
static unsigned int s_seed = 0;
static int s_srandCount = 0;
static unsigned int s_srandOriginal[64];
static unsigned long long s_randCalls = 0;

extern "C" void __cdecl srand(unsigned int seed)
{
    if (s_pinned) {
        if (s_srandCount < 64) {
            s_srandOriginal[s_srandCount] = seed;
        }
        seed = s_seed + s_srandCount + 1;
        s_srandCount++;
    }
    s_holdrand = seed;
}

extern "C" int __cdecl rand(void)
{
    s_randCalls++;
    s_holdrand = s_holdrand * 214013u + 2531011u;
    return (int)((s_holdrand >> 16) & 0x7fff);
}

void OracleSeed(unsigned int seed)
{
    s_pinned = true;
    s_seed = seed;
    s_srandCount = 0;
    s_holdrand = seed;
    s_randCalls = 0;
}

unsigned int OracleHoldrand() { return s_holdrand; }
void OracleSetHoldrand(unsigned int state) { s_holdrand = state; }
int OracleSrandCount() { return s_srandCount; }
unsigned int OracleSrandOriginal(int k) { return k < 64 ? s_srandOriginal[k] : 0; }
unsigned long long OracleRandCalls() { return s_randCalls; }

// ---- the heap
//
// operator new fills what it hands out with 0xCD, so that a member the transcription leaves uninitialised where the
// original's (often inlined) constructor sets it shows up as a wrong value or a crash instead of a lucky zero (that
// is how TextVariable::values was found). ORACLE_ZERO_NEW=1 hands out zeroed memory instead.

static int s_newFill = -1;

static void* OracleAlloc(size_t size)
{
    if (s_newFill < 0) {
        s_newFill = getenv("ORACLE_ZERO_NEW") != NULL ? 0 : 0xcd;
    }
    void* p = malloc(size ? size : 1);
    if (p != NULL) {
        memset(p, s_newFill, size);
    }
    return p;
}

void* operator new(size_t size) { return OracleAlloc(size); }
void* operator new[](size_t size) { return OracleAlloc(size); }
void operator delete(void* p) noexcept { free(p); }
void operator delete[](void* p) noexcept { free(p); }
void operator delete(void* p, size_t) noexcept { free(p); }
void operator delete[](void* p, size_t) noexcept { free(p); }

// ---- region files

void OracleMakeDirs(const char* dir)
{
    char path[MAX_PATH];
    strncpy(path, dir, MAX_PATH - 1);
    path[MAX_PATH - 1] = 0;
    for (char* p = path + 1; *p; p++) {
        if (*p == '\\' || *p == '/') {
            char c = *p;
            *p = 0;
            _mkdir(path);
            *p = c;
        }
    }
    _mkdir(path);
}

static FILE* OpenIn(const char* dir, const char* name, const char* ext)
{
    char path[MAX_PATH];
    _snprintf(path, MAX_PATH, "%s\\%s%s", dir, name, ext);
    return fopen(path, "rb");
}

static bool HasText(const OracleRegion& r) { return r.getText != NULL; }

bool OracleLoad(const char* dir, const OracleRegion& r)
{
    FILE* f = OpenIn(dir, r.name, ".bin");
    if (f == NULL) {
        return false;
    }
    size_t size = r.elemSize * r.count;
    // The original's elements: a type with text is 4 bytes shorter in the file than here on x64 (its String).
    size_t fileElemSize = HasText(r) && sizeof(void*) == 8 ? r.elemSize - 4 : r.elemSize;
    size_t fileSize = fileElemSize * r.count;
    char* buffer = (char*)malloc(fileSize + 1);
    size_t got = fread(buffer, 1, fileSize + 1, f);
    fclose(f);
    if (got != fileSize) {
        free(buffer);
        return false;
    }
    if (!HasText(r)) {
        memcpy(r.data, buffer, size);
        free(buffer);
        return true;
    }
    // stringp: gender, plural; the String stays ours.
    for (size_t i = 0; i < r.count; i++) {
        memcpy((char*)r.data + i * r.elemSize, buffer + i * fileElemSize, 8);
    }
    free(buffer);
    f = OpenIn(dir, r.name, ".strings");
    if (f == NULL) {
        return false;
    }
    for (size_t i = 0; i < r.count; i++) {
        int length;
        if (fread(&length, 4, 1, f) != 1) {
            fclose(f);
            return false;
        }
        if (length < 0) {
            r.setText((char*)r.data + i * r.elemSize, NULL, -1);
            continue;
        }
        char* text = (char*)malloc(length + 1);
        fread(text, 1, length, f);
        text[length] = 0;
        r.setText((char*)r.data + i * r.elemSize, text, length);
        free(text);
    }
    fclose(f);
    return true;
}

void OracleWrite(const char* dir, const OracleRegion* regions, size_t count)
{
    OracleMakeDirs(dir);
    char path[MAX_PATH];
    _snprintf(path, MAX_PATH, "%s\\manifest.json", dir);
    FILE* manifest = fopen(path, "w");
    fprintf(manifest, "{\"regions\": [\n");
    for (size_t k = 0; k < count; k++) {
        const OracleRegion& r = regions[k];
        // In the original's element size: a type with text is 4 bytes longer here on x64 (its String), written as
        // its 8 leading bytes and the 4-byte pointer's low half.
        size_t fileElemSize = HasText(r) && sizeof(void*) == 8 ? r.elemSize - 4 : r.elemSize;
        size_t size = fileElemSize * r.count;
        _snprintf(path, MAX_PATH, "%s\\%s.bin", dir, r.name);
        FILE* f = fopen(path, "wb");
        if (fileElemSize == r.elemSize) {
            fwrite(r.data, 1, size, f);
        } else {
            for (size_t i = 0; i < r.count; i++) {
                fwrite((const char*)r.data + i * r.elemSize, 1, fileElemSize, f);
            }
        }
        fclose(f);
        fprintf(manifest, " {\"name\": \"%s\", \"rva\": \"%s\", \"type\": \"%s\", \"count\": %u, \"size\": %u, \"role\": \"%s\"",
                r.name, r.rva, r.type, (unsigned)r.count, (unsigned)size, r.role);
        if (HasText(r)) {
            _snprintf(path, MAX_PATH, "%s\\%s.strings", dir, r.name);
            f = fopen(path, "wb");
            for (size_t i = 0; i < r.count; i++) {
                const char* text = r.getText((const char*)r.data + i * r.elemSize);
                int length = text == NULL ? -1 : (int)strlen(text);
                fwrite(&length, 4, 1, f);
                if (length > 0) {
                    fwrite(text, 1, length, f);
                }
            }
            fclose(f);
            fprintf(manifest, ", \"strings\": \"%s.strings\"", r.name);
        }
        fprintf(manifest, "}%s\n", k + 1 < count ? "," : "");
    }
    fprintf(manifest, "]}\n");
    fclose(manifest);
}

// ---- crash reports

// The context's instruction, stack and frame pointers, x86 or x64.
#ifdef _M_X64
typedef DWORD64 Address;
#define CTX_IP Rip
#define CTX_SP Rsp
#define CTX_FP Rbp
#else
typedef DWORD Address;
#define CTX_IP Eip
#define CTX_SP Esp
#define CTX_FP Ebp
#endif

static void PrintSymbol(const char* what, Address address)
{
    char buffer[sizeof(SYMBOL_INFO) + 256];
    SYMBOL_INFO* symbol = (SYMBOL_INFO*)buffer;
    symbol->SizeOfStruct = sizeof(SYMBOL_INFO);
    symbol->MaxNameLen = 255;
    DWORD64 displacement = 0;
    if (SymFromAddr(GetCurrentProcess(), address, &displacement, symbol)) {
        fprintf(stderr, "  %s %08llx = %s+0x%llx\n", what, (unsigned long long)address, symbol->Name, displacement);
    } else {
        fprintf(stderr, "  %s %08llx\n", what, (unsigned long long)address);
    }
}

static LONG WINAPI CrashFilter(EXCEPTION_POINTERS* info)
{
    SymSetOptions(SYMOPT_UNDNAME | SYMOPT_DEFERRED_LOADS);
    SymInitialize(GetCurrentProcess(), NULL, TRUE);
    DWORD code = info->ExceptionRecord->ExceptionCode;
    Address address = (Address)(size_t)info->ExceptionRecord->ExceptionAddress;
    fprintf(stderr, "CRASH: exception %08lx at %08llx\n", code, (unsigned long long)address);
    CONTEXT* c = info->ContextRecord;
    // /FORCE:UNRESOLVED resolves an undefined function to rva 0: address 0, or the image base when relocated.
    Address imageBase = (Address)(size_t)GetModuleHandleA(NULL);
    // x64: a call through an unresolved __imp_ slot (resolved to the image base) jumps to the header's first bytes.
    if (address == 0 || c->CTX_IP == 0 || address == imageBase || address == *(Address*)(size_t)imageBase) {
        // A call to an undefined function: the return address is on top of the stack.
        Address ret = *(Address*)(size_t)c->CTX_SP;
        fprintf(stderr, "  call to an unresolved function (address 0)\n");
        PrintSymbol("caller", ret);
    } else {
        PrintSymbol("at", address);
    }
    if (code == EXCEPTION_ACCESS_VIOLATION) {
        fprintf(stderr, "  %s %08llx\n", info->ExceptionRecord->ExceptionInformation[0] ? "writing" : "reading",
                (unsigned long long)info->ExceptionRecord->ExceptionInformation[1]);
    }
    // A few frames by EBP (the test is built /Oy-; transcribed code may still omit frames).
    Address* frame = (Address*)(size_t)c->CTX_FP;
    for (int i = 0; i < 8 && frame != NULL && !IsBadReadPtr(frame, 2 * sizeof(Address)); i++) {
        PrintSymbol("frame", frame[1]);
        frame = (Address*)(size_t)frame[0];
    }
    fflush(stderr);
    ExitProcess(3);
}

// The watchdog: after ORACLE_TIMEOUT seconds (default 60) the main thread is stopped and its place printed.
static HANDLE s_mainThread;

static DWORD WINAPI Watchdog(void*)
{
    const char* env = getenv("ORACLE_TIMEOUT");
    DWORD seconds = env != NULL ? (DWORD)atoi(env) : 60;
    Sleep(seconds * 1000);
    SuspendThread(s_mainThread);
    CONTEXT c = {};
    c.ContextFlags = CONTEXT_FULL;
    GetThreadContext(s_mainThread, &c);
    SymSetOptions(SYMOPT_UNDNAME | SYMOPT_DEFERRED_LOADS);
    SymInitialize(GetCurrentProcess(), NULL, TRUE);
    fprintf(stderr, "TIMEOUT after %lu s: the main thread is\n", seconds);
    PrintSymbol("at", c.CTX_IP);
    // Every return address in the top of the stack that names a function (frames may be omitted).
    Address* sp = (Address*)(size_t)c.CTX_SP;
    int shown = 0;
    for (int i = 0; i < 4096 && shown < 16 && !IsBadReadPtr(sp + i, sizeof(Address)); i++) {
        char buffer[sizeof(SYMBOL_INFO) + 256];
        SYMBOL_INFO* symbol = (SYMBOL_INFO*)buffer;
        symbol->SizeOfStruct = sizeof(SYMBOL_INFO);
        symbol->MaxNameLen = 255;
        DWORD64 displacement = 0;
        HMODULE module = NULL;
        if (GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                               (LPCSTR)(size_t)sp[i], &module) &&
            module == GetModuleHandleA(NULL) && SymFromAddr(GetCurrentProcess(), sp[i], &displacement, symbol) &&
            displacement != 0 && displacement < 0x4000) {
            fprintf(stderr, "  stack %s+0x%llx\n", symbol->Name, displacement);
            shown++;
        }
    }
    fflush(stderr);
    ExitProcess(5);
}

// A sampling profiler (ORACLE_PROFILE set): the main thread's place every millisecond, attributed to the innermost
// function of this exe (a system DLL's sample goes to the exe function on the stack that called it).
static Address s_samples[1 << 20];
static volatile LONG s_sampleCount = 0;
static volatile bool s_profiling = false;

static bool InExe(Address address)
{
    HMODULE module = NULL;
    return GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                              (LPCSTR)(size_t)address, &module) &&
           module == GetModuleHandleA(NULL);
}

static DWORD WINAPI Profiler(void*)
{
    timeBeginPeriod(1);
    while (s_profiling && s_sampleCount < (LONG)(sizeof(s_samples) / sizeof(s_samples[0]))) {
        Sleep(1);
        if (SuspendThread(s_mainThread) == (DWORD)-1) {
            break;
        }
        CONTEXT c = {};
        c.ContextFlags = CONTEXT_FULL;
        GetThreadContext(s_mainThread, &c);
        Address where = c.CTX_IP;
        if (!InExe(where)) {
            Address* sp = (Address*)(size_t)c.CTX_SP;
            where = 0;
            for (int i = 0; i < 2048 && !IsBadReadPtr(sp + i, sizeof(Address)); i++) {
                if (InExe(sp[i])) {
                    where = sp[i];
                    break;
                }
            }
        }
        ResumeThread(s_mainThread);
        s_samples[s_sampleCount++] = where;
    }
    return 0;
}

void OracleProfileReport()
{
    if (!s_profiling) {
        return;
    }
    s_profiling = false;
    Sleep(5);
    SymSetOptions(SYMOPT_UNDNAME | SYMOPT_DEFERRED_LOADS);
    SymInitialize(GetCurrentProcess(), NULL, TRUE);
    struct Bucket {
        DWORD64 start;
        char name[96];
        int count;
    };
    static Bucket buckets[4096];
    int used = 0;
    for (LONG i = 0; i < s_sampleCount; i++) {
        char buffer[sizeof(SYMBOL_INFO) + 256];
        SYMBOL_INFO* symbol = (SYMBOL_INFO*)buffer;
        symbol->SizeOfStruct = sizeof(SYMBOL_INFO);
        symbol->MaxNameLen = 255;
        DWORD64 displacement = 0;
        DWORD64 start = 0;
        const char* name = "?";
        if (s_samples[i] != 0 && SymFromAddr(GetCurrentProcess(), s_samples[i], &displacement, symbol)) {
            start = symbol->Address;
            name = symbol->Name;
        }
        int b = 0;
        while (b < used && buckets[b].start != start) {
            b++;
        }
        if (b == used && used < 4096) {
            buckets[used].start = start;
            strncpy(buckets[used].name, name, 95);
            buckets[used].count = 0;
            used++;
        }
        buckets[b].count++;
    }
    fprintf(stderr, "profile: %ld samples (~ms)\n", s_sampleCount);
    for (int shown = 0; shown < 15; shown++) {
        int best = -1;
        for (int b = 0; b < used; b++) {
            if (buckets[b].count > 0 && (best < 0 || buckets[b].count > buckets[best].count)) {
                best = b;
            }
        }
        if (best < 0) {
            break;
        }
        fprintf(stderr, "  %6d  %s\n", buckets[best].count, buckets[best].name);
        buckets[best].count = -buckets[best].count;
    }
}

void OracleInstallCrashHandler()
{
    SetUnhandledExceptionFilter(CrashFilter);
    SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);
    DuplicateHandle(GetCurrentProcess(), GetCurrentThread(), GetCurrentProcess(), &s_mainThread, 0, FALSE,
                    DUPLICATE_SAME_ACCESS);
    CreateThread(NULL, 0, Watchdog, NULL, 0, NULL);
    if (getenv("ORACLE_PROFILE") != NULL) {
        s_profiling = true;
        CreateThread(NULL, 0, Profiler, NULL, 0, NULL);
    }
}

// Installed before the other files' static initialisers run (init_seg(compiler)), so that a constructor nobody
// linked is named too.
#pragma warning(disable : 4073 4074)
#pragma init_seg(compiler)
static struct EarlyCrashHandler {
    EarlyCrashHandler() { SetUnhandledExceptionFilter(CrashFilter); }
} s_earlyCrashHandler;

bool OracleReplaceImport(const char* dll, const char* function, void* replacement)
{
    unsigned char* base = (unsigned char*)GetModuleHandleA(NULL);
    IMAGE_NT_HEADERS* nt = (IMAGE_NT_HEADERS*)(base + ((IMAGE_DOS_HEADER*)base)->e_lfanew);
    IMAGE_DATA_DIRECTORY& dir = nt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_IMPORT];
    for (IMAGE_IMPORT_DESCRIPTOR* d = (IMAGE_IMPORT_DESCRIPTOR*)(base + dir.VirtualAddress); d->Name != 0; d++) {
        if (_stricmp((const char*)(base + d->Name), dll) != 0) {
            continue;
        }
        IMAGE_THUNK_DATA* names = (IMAGE_THUNK_DATA*)(base + d->OriginalFirstThunk);
        IMAGE_THUNK_DATA* slots = (IMAGE_THUNK_DATA*)(base + d->FirstThunk);
        for (; names->u1.AddressOfData != 0; names++, slots++) {
            if (IMAGE_SNAP_BY_ORDINAL(names->u1.Ordinal)) {
                continue;
            }
            IMAGE_IMPORT_BY_NAME* name = (IMAGE_IMPORT_BY_NAME*)(base + names->u1.AddressOfData);
            if (strcmp((const char*)name->Name, function) == 0) {
                DWORD old;
                VirtualProtect(&slots->u1.Function, sizeof(slots->u1.Function), PAGE_READWRITE, &old);
                slots->u1.Function = (size_t)replacement;
                VirtualProtect(&slots->u1.Function, sizeof(slots->u1.Function), old, &old);
                return true;
            }
        }
    }
    return false;
}
