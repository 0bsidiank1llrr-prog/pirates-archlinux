#include "platform/CrashHandler.h"

// Modern build only (pirates.vcxproj), outside the unity files: it installs itself with init_seg, which is per
// translation unit. The tools that compile every file with the original's compiler see nothing.
#ifdef PIRATES_MODERN

#include <windows.h>

#include <dbghelp.h>
#include <intrin.h>
#include <psapi.h>
#include <signal.h>
#include <tlhelp32.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#if __has_include("build_version.h")
#include "build_version.h"
#endif
#ifndef PIRATES_BUILD_ID
#define PIRATES_BUILD_ID "unknown"
#define PIRATES_PRODUCT_NAME "Sid Meier's Pirates! (rebuild)"
#endif

const char* GetBuildId() {
    return PIRATES_BUILD_ID;
}

// The exception codes the CRT's fatal paths are reported under (customer bit set, facility 0).
enum : DWORD {
    CRASH_CODE_ABORT = 0xE0A50001,              // abort() / SIGABRT
    CRASH_CODE_INVALID_PARAMETER = 0xE0A50002,  // a CRT function's parameter check
    CRASH_CODE_PURE_CALL = 0xE0A50003,          // a pure virtual function called
};

// The main thread's stack kept back for the handler after a stack overflow.
static const ULONG s_crashStackGuarantee = 64 * 1024;
// The reporter thread's stack: dbghelp's symbol and stack walking need far more than a guarantee.
static const SIZE_T s_crashReporterStack = 1024 * 1024;
// How long a crashing thread waits for the files before it ends the process anyway (a reporter stuck on the loader
// lock that the crash left held, say).
static const DWORD s_crashWriteTimeoutMs = 60 * 1000;
static const int s_crashMaxFrames = 96;
static const int s_crashMaxModules = 1024;

// Everything below is static: the heap may be what broke.
static wchar_t s_crashDirectory[MAX_PATH];  // the exe's folder, with the separator
static wchar_t s_crashExePath[MAX_PATH];
static bool s_bCrashHeadless;  // /headlesstest: no message box
static volatile LONG s_crashState;  // 0 until the first crash claims the report
static HANDLE s_crashRequest;  // set by the crashing thread
static HANDLE s_crashWritten;  // set by the reporter when the files are written
static HANDLE s_crashFinished;  // set by the reporter when the message box is closed
static HANDLE s_crashReporter;
static DWORD s_crashReporterId;
static EXCEPTION_POINTERS* s_crashPointers;
static DWORD s_crashThreadId;
static char s_crashText[256 * 1024];
static size_t s_crashTextLength;
static wchar_t s_crashDumpPath[MAX_PATH];
static wchar_t s_crashTextPath[MAX_PATH];
static unsigned char s_crashVersionBuffer[64 * 1024];
static HMODULE s_crashModules[s_crashMaxModules];
static CRITICAL_SECTION s_reportLock;  // one report (crash or hang) at a time

// ---- The report text

static void CrashPrint(const char* format, ...) {
    if (s_crashTextLength >= sizeof(s_crashText) - 1) {
        return;
    }
    va_list args;
    va_start(args, format);
    int written = _vsnprintf_s(s_crashText + s_crashTextLength, sizeof(s_crashText) - s_crashTextLength, _TRUNCATE,
                               format, args);
    va_end(args);
    s_crashTextLength = written < 0 ? sizeof(s_crashText) - 1 : s_crashTextLength + written;
}

// A wide string as UTF-8, into a static buffer (one at a time).
static const char* CrashUtf8(const wchar_t* text) {
    static char s_utf8[MAX_PATH * 3];
    if (WideCharToMultiByte(CP_UTF8, 0, text, -1, s_utf8, sizeof(s_utf8), NULL, NULL) == 0) {
        s_utf8[0] = '\0';
    }
    return s_utf8;
}

static const wchar_t* CrashFileName(const wchar_t* path) {
    const wchar_t* name = wcsrchr(path, L'\\');
    return name != NULL ? name + 1 : path;
}

static const char* DescribeExceptionCode(DWORD code) {
    switch (code) {
    case EXCEPTION_ACCESS_VIOLATION:
        return "access violation";
    case EXCEPTION_STACK_OVERFLOW:
        return "stack overflow";
    case EXCEPTION_ILLEGAL_INSTRUCTION:
        return "illegal instruction";
    case EXCEPTION_PRIV_INSTRUCTION:
        return "privileged instruction";
    case EXCEPTION_INT_DIVIDE_BY_ZERO:
        return "integer division by zero";
    case EXCEPTION_INT_OVERFLOW:
        return "integer overflow";
    case EXCEPTION_FLT_DIVIDE_BY_ZERO:
        return "floating-point division by zero";
    case EXCEPTION_FLT_INVALID_OPERATION:
        return "floating-point invalid operation";
    case EXCEPTION_FLT_OVERFLOW:
        return "floating-point overflow";
    case EXCEPTION_FLT_UNDERFLOW:
        return "floating-point underflow";
    case EXCEPTION_FLT_DENORMAL_OPERAND:
        return "floating-point denormal operand";
    case EXCEPTION_FLT_INEXACT_RESULT:
        return "floating-point inexact result";
    case EXCEPTION_FLT_STACK_CHECK:
        return "floating-point stack check";
    case EXCEPTION_DATATYPE_MISALIGNMENT:
        return "datatype misalignment";
    case EXCEPTION_ARRAY_BOUNDS_EXCEEDED:
        return "array bounds exceeded";
    case EXCEPTION_IN_PAGE_ERROR:
        return "in-page error (a file the program runs from could not be read)";
    case EXCEPTION_INVALID_HANDLE:
        return "invalid handle";
    case EXCEPTION_NONCONTINUABLE_EXCEPTION:
        return "non-continuable exception";
    case EXCEPTION_INVALID_DISPOSITION:
        return "invalid disposition";
    case EXCEPTION_GUARD_PAGE:
        return "guard page";
    case EXCEPTION_BREAKPOINT:
        return "breakpoint";
    case 0xC0000409:
        return "fail-fast (stack buffer overrun or __fastfail)";
    case 0xC0000374:
        return "heap corruption";
    case CRASH_CODE_ABORT:
        return "abort() called";
    case CRASH_CODE_INVALID_PARAMETER:
        return "invalid parameter passed to a C runtime function";
    case CRASH_CODE_PURE_CALL:
        return "pure virtual function call";
    }
    return "unknown exception";
}

// ---- dbghelp, loaded at the crash

typedef BOOL(WINAPI* MiniDumpWriteDumpFn)(HANDLE, DWORD, HANDLE, MINIDUMP_TYPE, PMINIDUMP_EXCEPTION_INFORMATION,
                                          PMINIDUMP_USER_STREAM_INFORMATION, PMINIDUMP_CALLBACK_INFORMATION);
typedef DWORD(WINAPI* SymSetOptionsFn)(DWORD);
typedef BOOL(WINAPI* SymInitializeWFn)(HANDLE, PCWSTR, BOOL);
typedef BOOL(WINAPI* SymFromAddrFn)(HANDLE, DWORD64, PDWORD64, PSYMBOL_INFO);
typedef BOOL(WINAPI* SymGetLineFromAddr64Fn)(HANDLE, DWORD64, PDWORD, PIMAGEHLP_LINE64);
typedef BOOL(WINAPI* StackWalk64Fn)(DWORD, HANDLE, HANDLE, LPSTACKFRAME64, PVOID, PREAD_PROCESS_MEMORY_ROUTINE64,
                                    PFUNCTION_TABLE_ACCESS_ROUTINE64, PGET_MODULE_BASE_ROUTINE64,
                                    PTRANSLATE_ADDRESS_ROUTINE64);

struct CrashDbgHelp {
    MiniDumpWriteDumpFn writeDump;
    SymFromAddrFn fromAddr;
    SymGetLineFromAddr64Fn lineFromAddr;
    StackWalk64Fn stackWalk;
    PFUNCTION_TABLE_ACCESS_ROUTINE64 functionTable;
    PGET_MODULE_BASE_ROUTINE64 moduleBase;
    bool symbols;  // SymInitialize succeeded
};
static CrashDbgHelp s_dbgHelp;

static void LoadDbgHelp() {
    HMODULE dbghelp = LoadLibraryExW(L"dbghelp.dll", NULL, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (dbghelp == NULL) {
        return;
    }
    s_dbgHelp.writeDump = (MiniDumpWriteDumpFn)GetProcAddress(dbghelp, "MiniDumpWriteDump");
    s_dbgHelp.fromAddr = (SymFromAddrFn)GetProcAddress(dbghelp, "SymFromAddr");
    s_dbgHelp.lineFromAddr = (SymGetLineFromAddr64Fn)GetProcAddress(dbghelp, "SymGetLineFromAddr64");
    s_dbgHelp.stackWalk = (StackWalk64Fn)GetProcAddress(dbghelp, "StackWalk64");
    s_dbgHelp.functionTable = (PFUNCTION_TABLE_ACCESS_ROUTINE64)GetProcAddress(dbghelp, "SymFunctionTableAccess64");
    s_dbgHelp.moduleBase = (PGET_MODULE_BASE_ROUTINE64)GetProcAddress(dbghelp, "SymGetModuleBase64");
}

// Symbols from the exe's folder first (pirates64.pdb ships beside it), then the current directory. Once: the hang
// watchdog may have initialised them before a crash.
static void InitSymbols() {
    HMODULE dbghelp = GetModuleHandleW(L"dbghelp.dll");
    if (dbghelp == NULL || s_dbgHelp.symbols) {
        return;
    }
    SymSetOptionsFn setOptions = (SymSetOptionsFn)GetProcAddress(dbghelp, "SymSetOptions");
    SymInitializeWFn initialize = (SymInitializeWFn)GetProcAddress(dbghelp, "SymInitializeW");
    if (setOptions == NULL || initialize == NULL) {
        return;
    }
    setOptions(SYMOPT_UNDNAME | SYMOPT_LOAD_LINES | SYMOPT_DEFERRED_LOADS | SYMOPT_FAIL_CRITICAL_ERRORS |
               SYMOPT_NO_PROMPTS);
    static wchar_t s_searchPath[MAX_PATH + 4];
    wcscpy_s(s_searchPath, s_crashDirectory);
    wcscat_s(s_searchPath, L";.");
    s_dbgHelp.symbols = initialize(GetCurrentProcess(), s_searchPath, TRUE) != FALSE;
}

// "pirates64.exe+0x1a2b3c (Function+0x12, File.cpp:345)": the module and offset always, the function and line when
// the module's symbols are found.
static void PrintCodeAddress(DWORD64 address) {
    HMODULE module = NULL;
    static wchar_t s_modulePath[MAX_PATH];
    wcscpy_s(s_modulePath, L"?");
    if (GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                           (LPCWSTR)(ULONG_PTR)address, &module)) {
        GetModuleFileNameW(module, s_modulePath, MAX_PATH);
    }
    CrashPrint("%s+0x%llx", CrashUtf8(CrashFileName(s_modulePath)),
               (unsigned long long)(address - (DWORD64)(ULONG_PTR)module));
    if (!s_dbgHelp.symbols || s_dbgHelp.fromAddr == NULL) {
        return;
    }
    alignas(SYMBOL_INFO) static char s_symbolBuffer[sizeof(SYMBOL_INFO) + 512];
    memset(s_symbolBuffer, 0, sizeof(s_symbolBuffer));
    SYMBOL_INFO* symbol = (SYMBOL_INFO*)s_symbolBuffer;
    symbol->SizeOfStruct = sizeof(SYMBOL_INFO);
    symbol->MaxNameLen = 511;
    DWORD64 displacement = 0;
    if (!s_dbgHelp.fromAddr(GetCurrentProcess(), address, &displacement, symbol)) {
        return;
    }
    CrashPrint(" (%s+0x%llx", symbol->Name, (unsigned long long)displacement);
    IMAGEHLP_LINE64 line;
    memset(&line, 0, sizeof(line));
    line.SizeOfStruct = sizeof(line);
    DWORD column = 0;
    if (s_dbgHelp.lineFromAddr != NULL && s_dbgHelp.lineFromAddr(GetCurrentProcess(), address, &column, &line)) {
        const char* file = strrchr(line.FileName, '\\');
        CrashPrint(", %s:%lu", file != NULL ? file + 1 : line.FileName, line.LineNumber);
    }
    CrashPrint(")");
}

// The crashing thread's frames from the exception's context. The thread is stopped (it waits for this report), so
// its stack is read in place (readMemory NULL); the hang watchdog passes a reader of the stack's copy.
static void PrintCallStack(HANDLE thread, const CONTEXT* source, PREAD_PROCESS_MEMORY_ROUTINE64 readMemory = NULL) {
    if (s_dbgHelp.stackWalk == NULL || s_dbgHelp.functionTable == NULL || s_dbgHelp.moduleBase == NULL) {
        CrashPrint("  (no dbghelp: no call stack)\n");
        return;
    }
    static CONTEXT s_context;
    s_context = *source;
    STACKFRAME64 frame;
    memset(&frame, 0, sizeof(frame));
#if defined(_M_X64)
    const DWORD machine = IMAGE_FILE_MACHINE_AMD64;
    frame.AddrPC.Offset = s_context.Rip;
    frame.AddrFrame.Offset = s_context.Rbp;
    frame.AddrStack.Offset = s_context.Rsp;
#else
    const DWORD machine = IMAGE_FILE_MACHINE_I386;
    frame.AddrPC.Offset = s_context.Eip;
    frame.AddrFrame.Offset = s_context.Ebp;
    frame.AddrStack.Offset = s_context.Esp;
#endif
    frame.AddrPC.Mode = AddrModeFlat;
    frame.AddrFrame.Mode = AddrModeFlat;
    frame.AddrStack.Mode = AddrModeFlat;
    for (int n = 0; n < s_crashMaxFrames; n++) {
        if (!s_dbgHelp.stackWalk(machine, GetCurrentProcess(), thread, &frame, &s_context, readMemory,
                                 s_dbgHelp.functionTable, s_dbgHelp.moduleBase, NULL) ||
            frame.AddrPC.Offset == 0) {
            break;
        }
        CrashPrint("  #%02d ", n);
        // A return address is the instruction after the call: name the call itself, past the first frame.
        PrintCodeAddress(frame.AddrPC.Offset - (n != 0 ? 1 : 0));
        CrashPrint("\n");
    }
}

static void PrintRegisters(const CONTEXT* c) {
#if defined(_M_X64)
    CrashPrint("RAX=%016llx RBX=%016llx RCX=%016llx RDX=%016llx\n", c->Rax, c->Rbx, c->Rcx, c->Rdx);
    CrashPrint("RSI=%016llx RDI=%016llx RSP=%016llx RBP=%016llx\n", c->Rsi, c->Rdi, c->Rsp, c->Rbp);
    CrashPrint("R8 =%016llx R9 =%016llx R10=%016llx R11=%016llx\n", c->R8, c->R9, c->R10, c->R11);
    CrashPrint("R12=%016llx R13=%016llx R14=%016llx R15=%016llx\n", c->R12, c->R13, c->R14, c->R15);
    CrashPrint("RIP=%016llx EFLAGS=%08lx MXCSR=%08lx\n", c->Rip, c->EFlags, c->MxCsr);
#else
    CrashPrint("EAX=%08lx EBX=%08lx ECX=%08lx EDX=%08lx\n", c->Eax, c->Ebx, c->Ecx, c->Edx);
    CrashPrint("ESI=%08lx EDI=%08lx ESP=%08lx EBP=%08lx\n", c->Esi, c->Edi, c->Esp, c->Ebp);
    CrashPrint("EIP=%08lx EFLAGS=%08lx\n", c->Eip, c->EFlags);
#endif
}

// "1.2.3.4" from the module's version resource, or nothing.
static void PrintModuleVersion(const wchar_t* path) {
    DWORD handle = 0;
    DWORD size = GetFileVersionInfoSizeW(path, &handle);
    if (size == 0 || size > sizeof(s_crashVersionBuffer) ||
        !GetFileVersionInfoW(path, 0, sizeof(s_crashVersionBuffer), s_crashVersionBuffer)) {
        return;
    }
    VS_FIXEDFILEINFO* fixed = NULL;
    UINT length = 0;
    if (VerQueryValueW(s_crashVersionBuffer, L"\\", (void**)&fixed, &length) && fixed != NULL) {
        CrashPrint(" %u.%u.%u.%u", HIWORD(fixed->dwFileVersionMS), LOWORD(fixed->dwFileVersionMS),
                   HIWORD(fixed->dwFileVersionLS), LOWORD(fixed->dwFileVersionLS));
    }
}

static void PrintModules() {
    DWORD needed = 0;
    if (!K32EnumProcessModules(GetCurrentProcess(), s_crashModules, sizeof(s_crashModules), &needed)) {
        return;
    }
    DWORD count = needed / sizeof(HMODULE);
    if (count > (DWORD)s_crashMaxModules) {
        count = s_crashMaxModules;
    }
    static wchar_t s_path[MAX_PATH];
    for (DWORD i = 0; i < count; i++) {
        MODULEINFO info;
        memset(&info, 0, sizeof(info));
        K32GetModuleInformation(GetCurrentProcess(), s_crashModules[i], &info, sizeof(info));
        if (GetModuleFileNameW(s_crashModules[i], s_path, MAX_PATH) == 0) {
            wcscpy_s(s_path, L"?");
        }
        CrashPrint("  %p-%p %s", info.lpBaseOfDll, (char*)info.lpBaseOfDll + info.SizeOfImage, CrashUtf8(s_path));
        PrintModuleVersion(s_path);
        CrashPrint("\n");
    }
}

static void PrintSystem() {
    typedef LONG(WINAPI * RtlGetVersionFn)(OSVERSIONINFOW*);
    RtlGetVersionFn getVersion = (RtlGetVersionFn)GetProcAddress(GetModuleHandleW(L"ntdll.dll"), "RtlGetVersion");
    OSVERSIONINFOW os;
    memset(&os, 0, sizeof(os));
    os.dwOSVersionInfoSize = sizeof(os);
    if (getVersion != NULL && getVersion(&os) == 0) {
        DWORD revision = 0;
        DWORD size = sizeof(revision);
        RegGetValueW(HKEY_LOCAL_MACHINE, L"SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion", L"UBR", RRF_RT_REG_DWORD,
                     NULL, &revision, &size);
        CrashPrint("Windows: %lu.%lu.%lu.%lu (%s)\n", os.dwMajorVersion, os.dwMinorVersion, os.dwBuildNumber,
                   revision, os.dwBuildNumber >= 22000 ? "Windows 11" : "Windows 10 or earlier");
    }
    int cpu[4];
    char brand[49];
    memset(brand, 0, sizeof(brand));
    __cpuid(cpu, 0x80000000);
    if ((unsigned)cpu[0] >= 0x80000004u) {
        for (int i = 0; i < 3; i++) {
            __cpuid(cpu, 0x80000002 + i);
            memcpy(brand + 16 * i, cpu, sizeof(cpu));
        }
    }
    SYSTEM_INFO system;
    GetNativeSystemInfo(&system);
    CrashPrint("CPU: %s (%lu logical processors)\n", brand, system.dwNumberOfProcessors);
    MEMORYSTATUSEX memory;
    memory.dwLength = sizeof(memory);
    if (GlobalMemoryStatusEx(&memory)) {
        CrashPrint("Memory: %llu MB physical, %llu MB free; %llu MB of the process's address space free\n",
                   memory.ullTotalPhys >> 20, memory.ullAvailPhys >> 20, memory.ullAvailVirtual >> 20);
    }
    // The display adapters Windows knows (no Direct3D: it may be what crashed).
    DISPLAY_DEVICEW device;
    for (DWORD i = 0;; i++) {
        memset(&device, 0, sizeof(device));
        device.cb = sizeof(device);
        if (!EnumDisplayDevicesW(NULL, i, &device, 0)) {
            break;
        }
        if ((device.StateFlags & DISPLAY_DEVICE_ATTACHED_TO_DESKTOP) == 0) {
            continue;
        }
        CrashPrint("Display: %s", CrashUtf8(device.DeviceString));
        CrashPrint(" on %s%s\n", CrashUtf8(device.DeviceName),
                   (device.StateFlags & DISPLAY_DEVICE_PRIMARY_DEVICE) != 0 ? " (primary)" : "");
    }
}

// ---- Writing the report

// The two file names, in the exe's folder when a file can be made there, otherwise in %TEMP%. The dump's file is
// returned open.
static HANDLE CreateCrashFiles() {
    SYSTEMTIME now;
    GetLocalTime(&now);
    wchar_t stem[64];
    swprintf_s(stem, L"pirates64_crash_%04u%02u%02u_%02u%02u%02u", now.wYear, now.wMonth, now.wDay, now.wHour,
               now.wMinute, now.wSecond);
    static wchar_t s_temp[MAX_PATH];
    const wchar_t* folders[2] = {s_crashDirectory, s_temp};
    if (GetTempPathW(MAX_PATH, s_temp) == 0) {
        s_temp[0] = L'\0';
    }
    for (int i = 0; i < 2; i++) {
        if (folders[i][0] == L'\0') {
            continue;
        }
        swprintf_s(s_crashDumpPath, L"%s%s.dmp", folders[i], stem);
        swprintf_s(s_crashTextPath, L"%s%s.txt", folders[i], stem);
        HANDLE file = CreateFileW(s_crashDumpPath, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
        if (file != INVALID_HANDLE_VALUE) {
            return file;
        }
    }
    s_crashDumpPath[0] = L'\0';
    s_crashTextPath[0] = L'\0';
    return INVALID_HANDLE_VALUE;
}

static bool WriteCrashDump(HANDLE file, EXCEPTION_POINTERS* pointers, DWORD threadId) {
    if (s_dbgHelp.writeDump == NULL) {
        return false;
    }
    MINIDUMP_EXCEPTION_INFORMATION exception;
    exception.ThreadId = threadId;
    exception.ExceptionPointers = pointers;
    exception.ClientPointers = FALSE;
    // The as2 project's set: the memory the stacks point at, the modules' data (the game's globals), handles, the
    // threads' and the process's details, the unloaded modules and the whole memory map.
    const int type = MiniDumpWithIndirectlyReferencedMemory | MiniDumpWithDataSegs | MiniDumpWithHandleData |
                     MiniDumpScanMemory | MiniDumpWithUnloadedModules | MiniDumpWithProcessThreadData |
                     MiniDumpWithFullMemoryInfo | MiniDumpWithThreadInfo;
    return s_dbgHelp.writeDump(GetCurrentProcess(), GetCurrentProcessId(), file, (MINIDUMP_TYPE)type, &exception, NULL,
                               NULL) != FALSE;
}

static void WriteCrashText(EXCEPTION_POINTERS* pointers, DWORD threadId, bool dumpWritten) {
    s_crashTextLength = 0;
    const EXCEPTION_RECORD* record = pointers->ExceptionRecord;
    SYSTEMTIME now;
    GetLocalTime(&now);
    CrashPrint("%s crashed.\n\n", PIRATES_PRODUCT_NAME);
    CrashPrint("Build: %s\n", GetBuildId());
    CrashPrint("Program: %s\n", CrashUtf8(s_crashExePath));
    CrashPrint("Time: %04u-%02u-%02u %02u:%02u:%02u\n", now.wYear, now.wMonth, now.wDay, now.wHour, now.wMinute,
               now.wSecond);
    CrashPrint("Minidump: %s\n\n", dumpWritten ? CrashUtf8(CrashFileName(s_crashDumpPath)) : "(not written)");
    CrashPrint("Exception: 0x%08lx, %s\n", record->ExceptionCode, DescribeExceptionCode(record->ExceptionCode));
    if ((record->ExceptionCode == EXCEPTION_ACCESS_VIOLATION || record->ExceptionCode == EXCEPTION_IN_PAGE_ERROR) &&
        record->NumberParameters >= 2) {
        const ULONG_PTR kind = record->ExceptionInformation[0];
        CrashPrint("  %s address 0x%p\n", kind == 0 ? "reading" : kind == 1 ? "writing" : "executing",
                   (void*)record->ExceptionInformation[1]);
    }
    CrashPrint("Address: 0x%p ", record->ExceptionAddress);
    PrintCodeAddress((DWORD64)(ULONG_PTR)record->ExceptionAddress);
    CrashPrint("\nThread: %lu%s\n\n", threadId, threadId == GetCurrentThreadId() ? " (written from that thread)" : "");
    CrashPrint("Registers:\n");
    PrintRegisters(pointers->ContextRecord);
    CrashPrint("\nCall stack:\n");
    HANDLE thread = OpenThread(THREAD_GET_CONTEXT | THREAD_QUERY_INFORMATION | THREAD_SUSPEND_RESUME, FALSE, threadId);
    PrintCallStack(thread != NULL ? thread : GetCurrentThread(), pointers->ContextRecord);
    if (thread != NULL) {
        CloseHandle(thread);
    }
    CrashPrint("\nSystem:\n");
    PrintSystem();
    CrashPrint("\nModules:\n");
    PrintModules();
    HANDLE file = CreateFileW(s_crashTextPath, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
    if (file != INVALID_HANDLE_VALUE) {
        DWORD written;
        WriteFile(file, s_crashText, (DWORD)s_crashTextLength, &written, NULL);
        CloseHandle(file);
    }
}

// Both files, the dump first (it needs nothing of the process but what dbghelp reads; the text needs symbols).
static void WriteCrashReport(EXCEPTION_POINTERS* pointers, DWORD threadId) {
    // A hang report being written finishes first (dbghelp is single-threaded; the text buffer is shared).
    EnterCriticalSection(&s_reportLock);
    LoadDbgHelp();
    HANDLE dump = CreateCrashFiles();
    bool dumpWritten = false;
    if (dump != INVALID_HANDLE_VALUE) {
        dumpWritten = WriteCrashDump(dump, pointers, threadId);
        CloseHandle(dump);
        if (!dumpWritten) {
            DeleteFileW(s_crashDumpPath);
        }
        InitSymbols();
        WriteCrashText(pointers, threadId, dumpWritten);
    }
}

static void ShowCrashMessage() {
    if (s_bCrashHeadless) {
        return;
    }
    ClipCursor(NULL);
    static wchar_t s_message[4 * MAX_PATH];
    if (s_crashTextPath[0] != L'\0') {
        swprintf_s(s_message,
                   L"Sid Meier's Pirates! has crashed.\n\nA crash report was written:\n%s\n%s\n\nPlease send both "
                   L"files when you report the crash.",
                   s_crashTextPath, s_crashDumpPath);
    } else {
        wcscpy_s(s_message, L"Sid Meier's Pirates! has crashed.\n\nNo crash report could be written (neither the game "
                            L"folder nor %TEMP% could be written to).");
    }
    MessageBoxW(NULL, s_message, L"Sid Meier's Pirates!", MB_OK | MB_ICONERROR | MB_SYSTEMMODAL | MB_SETFOREGROUND);
}

static DWORD WINAPI CrashReporterThread(LPVOID) {
    WaitForSingleObject(s_crashRequest, INFINITE);
    WriteCrashReport(s_crashPointers, s_crashThreadId);
    SetEvent(s_crashWritten);
    ShowCrashMessage();
    SetEvent(s_crashFinished);
    return 0;
}

// Every crash ends here, on the crashing thread. Never returns.
static void HandleCrash(EXCEPTION_POINTERS* pointers) {
    const DWORD code = pointers->ExceptionRecord->ExceptionCode;
    if (InterlockedCompareExchange(&s_crashState, 1, 0) != 0) {
        // A second crash: the reporter's own (dbghelp on a broken heap) ends the process with what was written;
        // another thread's waits for the first report to finish the process.
        if (GetCurrentThreadId() == s_crashReporterId) {
            TerminateProcess(GetCurrentProcess(), code);
        }
        for (;;) {
            Sleep(INFINITE);
        }
    }
    s_crashPointers = pointers;
    s_crashThreadId = GetCurrentThreadId();
    if (s_crashReporter != NULL && SetEvent(s_crashRequest)) {
        if (WaitForSingleObject(s_crashWritten, s_crashWriteTimeoutMs) == WAIT_OBJECT_0) {
            WaitForSingleObject(s_crashFinished, INFINITE);
        }
    } else {
        // No reporter thread: write from here, as far as this stack allows.
        WriteCrashReport(pointers, s_crashThreadId);
        ShowCrashMessage();
    }
    TerminateProcess(GetCurrentProcess(), code);
}

static LONG WINAPI CrashFilter(EXCEPTION_POINTERS* pointers) {
    HandleCrash(pointers);
    return EXCEPTION_EXECUTE_HANDLER;
}

// The CRT's fatal paths have no exception: one is raised here so that they are reported with this thread's context.
static void RaiseCrash(DWORD code) {
    __try {
        RaiseException(code, EXCEPTION_NONCONTINUABLE, 0, NULL);
    } __except (CrashFilter(GetExceptionInformation())) {
    }
    TerminateProcess(GetCurrentProcess(), code);
}

static void __cdecl OnInvalidParameter(const wchar_t*, const wchar_t*, const wchar_t*, unsigned int, uintptr_t) {
    RaiseCrash(CRASH_CODE_INVALID_PARAMETER);
}

static void __cdecl OnPureCall() {
    RaiseCrash(CRASH_CODE_PURE_CALL);
}

static void __cdecl OnAbortSignal(int) {
    RaiseCrash(CRASH_CODE_ABORT);
}

static void InstallCrashHandler() {
    if (GetModuleFileNameW(NULL, s_crashExePath, MAX_PATH) != 0) {
        wcscpy_s(s_crashDirectory, s_crashExePath);
        wchar_t* name = wcsrchr(s_crashDirectory, L'\\');
        if (name != NULL) {
            name[1] = L'\0';
        } else {
            s_crashDirectory[0] = L'\0';
        }
    }
    s_bCrashHeadless = strstr(GetCommandLineA(), "/headlesstest") != NULL;
    InitializeCriticalSection(&s_reportLock);
    // The handler runs on the overflowed stack of a thread that overflowed it: keep enough back for it.
    ULONG guarantee = s_crashStackGuarantee;
    SetThreadStackGuarantee(&guarantee);
    s_crashRequest = CreateEventW(NULL, TRUE, FALSE, NULL);
    s_crashWritten = CreateEventW(NULL, TRUE, FALSE, NULL);
    s_crashFinished = CreateEventW(NULL, TRUE, FALSE, NULL);
    if (s_crashRequest != NULL && s_crashWritten != NULL && s_crashFinished != NULL) {
        s_crashReporter = CreateThread(NULL, s_crashReporterStack, CrashReporterThread, NULL,
                                       STACK_SIZE_PARAM_IS_A_RESERVATION, &s_crashReporterId);
    }
    SetUnhandledExceptionFilter(CrashFilter);
    _set_invalid_parameter_handler(OnInvalidParameter);
    _set_purecall_handler(OnPureCall);
    // abort() reports through SIGABRT, not through its own message box or Windows' fail-fast.
    _set_abort_behavior(0, _WRITE_ABORT_MSG | _CALL_REPORTFAULT);
    signal(SIGABRT, OnAbortSignal);
}

// ---- The hang watchdog
//
// A hang leaves no trace otherwise: the picture stops and the player kills the game. The frame thread reports every
// frame (NoteFrameForHangWatchdog); a thread of low priority notices when no frame has come for s_hangThresholdMs
// while the game is in front (its window the foreground window and not minimised; always under /headlesstest) and
// writes pirates64_hang_<time>.txt (every thread's call stack) and .dmp beside the exe (or in %TEMP%), once per hang,
// at most s_hangMaxReports times a run, keeping s_hangKeptReports in the folder. The game is not stopped: if the frames
// come back, the next hang is reported again. Movie frames and WaitForKey's still picture count as frames; a WaitCursor
// shown (a load) lengthens the wait to s_hangBusyThresholdMs; nothing is reported before s_hangArmFrames frames.

static const DWORD s_hangThresholdMs = 10 * 1000;
// While the main thread says it is busy (NoteBusyForHangWatchdog: a WaitCursor is shown, a load), a slow disk or a
// cold cache may legitimately keep it from drawing for longer.
static const DWORD s_hangBusyThresholdMs = 60 * 1000;
// Not armed before this many frames: the start-up (the device, shader compilation on a cold DXVK cache, the first
// frames) is not a hang.
static const LONG64 s_hangArmFrames = 30;
static const DWORD s_hangPollMs = 1000;
static const int s_hangMaxReports = 3;
// Reports kept in the folder (each a .txt and a .dmp): older ones are deleted before a new one is written.
static const int s_hangKeptReports = 5;
static const int s_hangMaxListed = 256;
static const int s_hangMaxThreads = 256;
static const SIZE_T s_hangStackCopy = 1024 * 1024;

static volatile LONG64 s_hangLastFrameTick;  // GetTickCount64 at the last progress; 0 before the first
static volatile LONG64 s_hangFrameCount;     // frames drawn (movie frames and still pictures waiting included)
static volatile LONG64 s_hangProgressCount;  // the frames and the busy marks' changes
static volatile LONG s_hangBusy;             // NoteBusyForHangWatchdog's depth
static HWND s_hangWindow;
static DWORD s_hangFrameThreadId;
static volatile LONG s_hangWatchdogStarted;
static unsigned char s_hangStack[s_hangStackCopy];  // the thread being described: its stack from RSP up
static ULONG_PTR s_hangStackBase;                   // the address s_hangStack[0] was copied from
static SIZE_T s_hangStackSize;
static DWORD s_hangThreadIds[s_hangMaxThreads];

// StackWalk64's reads: the copied stack when the address is in it, the process's memory otherwise (code, unwind data).
static BOOL CALLBACK ReadHangMemory(HANDLE process, DWORD64 address, PVOID buffer, DWORD size, LPDWORD read) {
    if (address >= s_hangStackBase && address + size <= s_hangStackBase + s_hangStackSize) {
        memcpy(buffer, s_hangStack + (address - s_hangStackBase), size);
        *read = size;
        return TRUE;
    }
    SIZE_T got = 0;
    BOOL ok = ReadProcessMemory(process, (LPCVOID)(ULONG_PTR)address, buffer, size, &got);
    *read = (DWORD)got;
    return ok;
}

// The thread's context and its stack, copied while it is suspended (nothing that can take a lock in between), then
// walked after it runs again.
static void PrintHangThread(DWORD threadId) {
    HANDLE thread = OpenThread(THREAD_GET_CONTEXT | THREAD_QUERY_INFORMATION | THREAD_SUSPEND_RESUME, FALSE, threadId);
    if (thread == NULL) {
        CrashPrint("  (cannot open the thread)\n");
        return;
    }
    static CONTEXT s_threadContext;
    memset(&s_threadContext, 0, sizeof(s_threadContext));
    s_threadContext.ContextFlags = CONTEXT_FULL;
    s_hangStackBase = 0;
    s_hangStackSize = 0;
    bool haveContext = false;
    if (SuspendThread(thread) != (DWORD)-1) {
        if (GetThreadContext(thread, &s_threadContext)) {
            haveContext = true;
#if defined(_M_X64)
            ULONG_PTR sp = (ULONG_PTR)s_threadContext.Rsp;
#else
            ULONG_PTR sp = (ULONG_PTR)s_threadContext.Esp;
#endif
            MEMORY_BASIC_INFORMATION region;
            if (VirtualQuery((LPCVOID)sp, &region, sizeof(region)) != 0 && region.State == MEM_COMMIT) {
                ULONG_PTR top = (ULONG_PTR)region.BaseAddress + region.RegionSize;
                SIZE_T size = top - sp;
                if (size > s_hangStackCopy) {
                    size = s_hangStackCopy;
                }
                memcpy(s_hangStack, (const void*)sp, size);
                s_hangStackBase = sp;
                s_hangStackSize = size;
            }
        }
        ResumeThread(thread);
    }
    if (haveContext) {
        PrintCallStack(thread, &s_threadContext, ReadHangMemory);
    } else {
        CrashPrint("  (no context)\n");
    }
    CloseHandle(thread);
}

static void PrintThreadName(DWORD threadId) {
    typedef HRESULT(WINAPI * GetThreadDescriptionFn)(HANDLE, PWSTR*);
    static GetThreadDescriptionFn s_getDescription =
        (GetThreadDescriptionFn)GetProcAddress(GetModuleHandleW(L"kernel32.dll"), "GetThreadDescription");
    if (s_getDescription == NULL) {
        return;
    }
    HANDLE thread = OpenThread(THREAD_QUERY_LIMITED_INFORMATION, FALSE, threadId);
    if (thread == NULL) {
        return;
    }
    PWSTR name = NULL;
    if (SUCCEEDED(s_getDescription(thread, &name)) && name != NULL) {
        if (name[0] != L'\0') {
            CrashPrint(" \"%s\"", CrashUtf8(name));
        }
        LocalFree(name);
    }
    CloseHandle(thread);
}

static int CompareHangNames(const void* a, const void* b) {
    return wcscmp((const wchar_t*)a, (const wchar_t*)b);
}

// Deletes the oldest pirates64_hang_*.<extension> in the folder beyond keep (the names sort by their time).
static void PruneHangFiles(const wchar_t* folder, const wchar_t* extension, int keep) {
    static wchar_t s_names[s_hangMaxListed][64];
    wchar_t pattern[MAX_PATH];
    swprintf_s(pattern, L"%spirates64_hang_*.%s", folder, extension);
    WIN32_FIND_DATAW found;
    HANDLE search = FindFirstFileW(pattern, &found);
    if (search == INVALID_HANDLE_VALUE) {
        return;
    }
    int count = 0;
    do {
        if (!(found.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) && wcslen(found.cFileName) < 64) {
            wcscpy_s(s_names[count++], found.cFileName);
        }
    } while (count < s_hangMaxListed && FindNextFileW(search, &found));
    FindClose(search);
    qsort(s_names, count, sizeof(s_names[0]), CompareHangNames);
    for (int i = 0; i < count - keep; i++) {
        wchar_t path[MAX_PATH];
        swprintf_s(path, L"%s%s", folder, s_names[i]);
        DeleteFileW(path);
    }
}

static void WriteHangReport(ULONGLONG silentMs) {
    EnterCriticalSection(&s_reportLock);
    LoadDbgHelp();
    InitSymbols();
    SYSTEMTIME now;
    GetLocalTime(&now);
    wchar_t stem[64];
    swprintf_s(stem, L"pirates64_hang_%04u%02u%02u_%02u%02u%02u", now.wYear, now.wMonth, now.wDay, now.wHour,
               now.wMinute, now.wSecond);
    static wchar_t s_temp[MAX_PATH];
    static wchar_t s_hangTextPath[MAX_PATH];
    static wchar_t s_hangDumpPath[MAX_PATH];
    if (GetTempPathW(MAX_PATH, s_temp) == 0) {
        s_temp[0] = L'\0';
    }
    const wchar_t* folders[2] = {s_crashDirectory, s_temp};
    HANDLE text = INVALID_HANDLE_VALUE;
    for (int i = 0; i < 2 && text == INVALID_HANDLE_VALUE; i++) {
        if (folders[i][0] == L'\0') {
            continue;
        }
        PruneHangFiles(folders[i], L"txt", s_hangKeptReports - 1);
        PruneHangFiles(folders[i], L"dmp", s_hangKeptReports - 1);
        swprintf_s(s_hangTextPath, L"%s%s.txt", folders[i], stem);
        swprintf_s(s_hangDumpPath, L"%s%s.dmp", folders[i], stem);
        text = CreateFileW(s_hangTextPath, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
    }
    if (text == INVALID_HANDLE_VALUE) {
        LeaveCriticalSection(&s_reportLock);
        return;
    }

    // The threads first, before anything is suspended.
    int threadCount = 0;
    HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPTHREAD, 0);
    if (snapshot != INVALID_HANDLE_VALUE) {
        THREADENTRY32 entry;
        entry.dwSize = sizeof(entry);
        for (BOOL more = Thread32First(snapshot, &entry); more && threadCount < s_hangMaxThreads;
             more = Thread32Next(snapshot, &entry)) {
            if (entry.th32OwnerProcessID == GetCurrentProcessId() && entry.th32ThreadID != GetCurrentThreadId()) {
                s_hangThreadIds[threadCount++] = entry.th32ThreadID;
            }
            entry.dwSize = sizeof(entry);
        }
        CloseHandle(snapshot);
    }

    s_crashTextLength = 0;
    CrashPrint("%s stopped drawing frames (a hang). The game was not stopped.\n\n", PIRATES_PRODUCT_NAME);
    CrashPrint("Build: %s\n", GetBuildId());
    CrashPrint("Program: %s\n", CrashUtf8(s_crashExePath));
    CrashPrint("Time: %04u-%02u-%02u %02u:%02u:%02u\n", now.wYear, now.wMonth, now.wDay, now.wHour, now.wMinute,
               now.wSecond);
    CrashPrint("No frame for: %llu ms (after %lld frames)\n", silentMs, (long long)s_hangFrameCount);
    CrashPrint("Frame thread: %lu\n\n", s_hangFrameThreadId);
    // The frame thread first, then the others.
    for (int pass = 0; pass < 2; pass++) {
        for (int i = 0; i < threadCount; i++) {
            DWORD id = s_hangThreadIds[i];
            if ((id == s_hangFrameThreadId) != (pass == 0)) {
                continue;
            }
            CrashPrint("Thread %lu%s", id, id == s_hangFrameThreadId ? " (frame thread)" : "");
            PrintThreadName(id);
            CrashPrint(":\n");
            PrintHangThread(id);
            CrashPrint("\n");
        }
    }
    CrashPrint("System:\n");
    PrintSystem();
    CrashPrint("\nModules:\n");
    PrintModules();
    DWORD written;
    WriteFile(text, s_crashText, (DWORD)s_crashTextLength, &written, NULL);
    CloseHandle(text);

    // The dump last: MiniDumpWriteDump suspends every other thread itself. The stacks and the threads only (a few
    // hundred KB): the data segments alone (the world's maps are globals) made it 20 MB, and a hang needs the stacks.
    if (s_dbgHelp.writeDump != NULL) {
        HANDLE dump = CreateFileW(s_hangDumpPath, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
        if (dump != INVALID_HANDLE_VALUE) {
            const int type = MiniDumpNormal | MiniDumpWithUnloadedModules | MiniDumpWithThreadInfo;
            BOOL ok = s_dbgHelp.writeDump(GetCurrentProcess(), GetCurrentProcessId(), dump, (MINIDUMP_TYPE)type, NULL,
                                          NULL, NULL);
            CloseHandle(dump);
            if (!ok) {
                DeleteFileW(s_hangDumpPath);
            }
        }
    }
    LeaveCriticalSection(&s_reportLock);
    char message[MAX_PATH * 3 + 64];
    sprintf_s(message, "pirates64: no frame for %llu ms, hang report %s\n", silentMs, CrashUtf8(s_hangTextPath));
    OutputDebugStringA(message);
}

static bool IsGameInFront() {
    if (s_bCrashHeadless) {
        return true;
    }
    HWND window = s_hangWindow;
    return window != NULL && GetForegroundWindow() == window && !IsIconic(window);
}

static DWORD WINAPI HangWatchdogThread(LPVOID) {
    int reports = 0;
    bool reported = false;
    LONG64 lastSeenFrame = 0;
    ULONGLONG since = GetTickCount64();  // the later of the last frame and the game coming to the front
    for (;;) {
        Sleep(s_hangPollMs);
        ULONGLONG now = GetTickCount64();
        LONG64 frame = s_hangProgressCount;
        if (frame != lastSeenFrame) {
            lastSeenFrame = frame;
            since = (ULONGLONG)s_hangLastFrameTick;
            reported = false;
        }
        if (!IsGameInFront() || s_hangFrameCount < s_hangArmFrames) {
            since = now;
            continue;
        }
        DWORD threshold = s_hangBusy > 0 ? s_hangBusyThresholdMs : s_hangThresholdMs;
        if (!reported && reports < s_hangMaxReports && now - since >= threshold) {
            reported = true;
            reports++;
            WriteHangReport(now - since);
        }
    }
}

void NoteBusyForHangWatchdog(int delta) {
    InterlockedExchangeAdd(&s_hangBusy, delta);
    s_hangLastFrameTick = (LONG64)GetTickCount64();
    s_hangProgressCount = s_hangProgressCount + 1;
}

void NoteFrameForHangWatchdog(void* window) {
    s_hangLastFrameTick = (LONG64)GetTickCount64();
    s_hangFrameCount = s_hangFrameCount + 1;
    s_hangProgressCount = s_hangProgressCount + 1;
    s_hangWindow = (HWND)window;
    if (s_hangWatchdogStarted == 0 && InterlockedCompareExchange(&s_hangWatchdogStarted, 1, 0) == 0) {
        s_hangFrameThreadId = GetCurrentThreadId();
        HANDLE thread = CreateThread(NULL, s_crashReporterStack, HangWatchdogThread, NULL,
                                     STACK_SIZE_PARAM_IS_A_RESERVATION, NULL);
        if (thread != NULL) {
            SetThreadPriority(thread, THREAD_PRIORITY_BELOW_NORMAL);
            CloseHandle(thread);
        }
    }
}

// Before the game's static initialisers (they are in the compiler's "user" segment, this in "lib"), after the CRT's.
#pragma warning(disable : 4073)
#pragma init_seg(lib)
static struct CrashHandlerInstaller {
    CrashHandlerInstaller() {
        InstallCrashHandler();
    }
} s_crashHandlerInstaller;

#endif
