// The modern build's entry point (pirates.vcxproj: EntryPointSymbol CpuGate, modern configurations only). It runs before
// the CRT and every static constructor, checks the CPU features the AVX2 build uses, and then chains to the normal
// CRT entry. Without it a pre-Haswell CPU dies on the first AVX2 instruction before any window or log exists: the
// game "doesn't launch".
//
// It is compiled without /arch:AVX2 and outside the unity build, so nothing in it can use an instruction it is about
// to test for. Keep it free of engine headers and of the CRT. Copied from the as2 project.

#include <intrin.h>

extern "C" {
__declspec(dllimport) int __stdcall MessageBoxA(void* window, const char* text, const char* caption, unsigned int type);
__declspec(dllimport) __declspec(noreturn) void __stdcall ExitProcess(unsigned int code);

// The CRT's entry for a WinMain program.
void WinMainCRTStartup();
}

namespace {

bool Bit(int value, int bit) {
    return ((value >> bit) & 1) != 0;
}

// The first feature /arch:AVX2 needs that this CPU (or the OS, for the AVX register state) lacks; null if none.
// /arch:AVX2 lets the compiler emit AVX, AVX2, FMA3, BMI1 / BMI2, F16C and LZCNT.
const char* MissingFeature() {
    int info[4];
    __cpuid(info, 0);
    const int maxLeaf = info[0];
    __cpuid(info, 1);
    const int ecx1 = info[2];
    if (!Bit(ecx1, 28)) {
        return "AVX";
    }
    if (!Bit(ecx1, 27)) {
        return "AVX (the OS does not enable it: OSXSAVE)";
    }
    if ((_xgetbv(0) & 6) != 6) {
        return "AVX (the OS does not save the YMM registers)";
    }
    if (!Bit(ecx1, 12)) {
        return "FMA3";
    }
    if (!Bit(ecx1, 29)) {
        return "F16C";
    }
    if (maxLeaf < 7) {
        return "AVX2";
    }
    __cpuidex(info, 7, 0);
    const int ebx7 = info[1];
    if (!Bit(ebx7, 5)) {
        return "AVX2";
    }
    if (!Bit(ebx7, 3)) {
        return "BMI1";
    }
    if (!Bit(ebx7, 8)) {
        return "BMI2";
    }
    __cpuid(info, 0x80000000);
    if (static_cast<unsigned int>(info[0]) >= 0x80000001u) {
        __cpuid(info, 0x80000001);
        if (!Bit(info[2], 5)) {
            return "LZCNT";
        }
    }
    return nullptr;
}

// Appends `text` at out[n], up to the buffer's end, without the CRT; returns the new length.
int Append(char* out, int size, int n, const char* text) {
    for (; *text && n < size - 1; ++text) {
        out[n++] = *text;
    }
    out[n] = 0;
    return n;
}

// "<prefix><feature><suffix>" into a fixed buffer.
void Compose(char* out, int size, const char* prefix, const char* feature, const char* suffix) {
    out[0] = 0;
    Append(out, size, Append(out, size, Append(out, size, 0, prefix), feature), suffix);
}

}  // namespace

extern "C" void CpuGate() {
    if (const char* missing = MissingFeature()) {
        char text[512];
        Compose(text, sizeof(text), "This build of Sid Meier's Pirates! needs a CPU with AVX2 (Intel Haswell, 2013, "
                                    "or AMD Excavator, 2015, and later).\n\nMissing: ",
                missing, " ");
        MessageBoxA(nullptr, text, "Sid Meier's Pirates!", 0x10 /* MB_ICONERROR */);
        ExitProcess(1);
    }
    WinMainCRTStartup();
}
