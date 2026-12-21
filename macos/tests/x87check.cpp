// Unit check for X87Single / X87Ftol (src/core/MathUtil.h) on arm64. Build and run:
//   clang++ -std=c++23 -O2 -ffp-contract=off -fno-math-errno -DPIRATES_MODERN -DPIRATES_MACOS -D__forceinline=inline \
//     -Imacos/tests/stub -Isrc macos/tests/x87check.cpp -o /tmp/x87check && /tmp/x87check
// Expected values come from the x86 semantics, not from the code under test: __ftol2 is fistp qword (truncate toward
// zero; NaN and anything outside [-2^63, 2^63) store the "integer indefinite" 0x8000000000000000), and the low 32 bits
// are kept. The table is written by hand; the random sweep uses a reference that decodes the double's bits with
// integer arithmetic only. X87Single's reference is cvtsd2ss: round to nearest even to a 24-bit mantissa, checked by
// building the float from bits.
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <limits>
#include <random>

#include "core/MathUtil.h"

static int failures;

static int ReferenceFtol(double d) {
    uint64_t bits;
    memcpy(&bits, &d, 8);
    int exponent = (int)((bits >> 52) & 0x7ff) - 1023;
    bool negative = bits >> 63;
    uint64_t mantissa = (bits & 0xfffffffffffffULL) | (1ULL << 52);
    uint64_t magnitude;
    if (((bits >> 52) & 0x7ff) == 0x7ff) {
        return 0;  // inf, NaN
    }
    if (exponent < 0) {
        return 0;  // |d| < 1 (and denormals)
    }
    if (exponent >= 63) {
        // only -2^63 is in range, and its low half is 0 as well
        return 0;
    }
    magnitude = exponent >= 52 ? mantissa << (exponent - 52) : mantissa >> (52 - exponent);
    uint64_t result = negative ? (uint64_t)0 - magnitude : magnitude;
    return (int)(uint32_t)result;
}

static void CheckFtol(double d, int expected, const char* what) {
    int got = X87Ftol(d);
    if (got != expected) {
        printf("FAIL X87Ftol(%s = %.17g) = %d, expected %d\n", what, d, got, expected);
        failures++;
    }
}

int main() {
    const double inf = std::numeric_limits<double>::infinity();
    const double nan = std::numeric_limits<double>::quiet_NaN();
    struct { double v; int expected; const char* name; } table[] = {
        {nan, 0, "NaN"},
        {-nan, 0, "-NaN"},
        {inf, 0, "+inf"},
        {-inf, 0, "-inf"},
        {0.0, 0, "0"},
        {-0.0, 0, "-0"},
        {0.5, 0, "0.5"},
        {-0.5, 0, "-0.5"},
        {1.5, 1, "1.5"},
        {-1.5, -1, "-1.5"},
        {2.5, 2, "2.5"},
        {0.999999999, 0, "0.999999999"},
        {-0.999999999, 0, "-0.999999999"},
        {4.9e-324, 0, "min denormal"},
        {2.2250738585072009e-308, 0, "max denormal"},
        {2147483647.0, 2147483647, "2^31-1"},
        {2147483647.9, 2147483647, "2^31-1+.9"},
        {2147483648.0, (int)0x80000000u, "2^31"},       // fistp qword holds it; low half 0x80000000
        {-2147483648.0, (int)0x80000000u, "-2^31"},
        {-2147483649.0, 2147483647, "-2^31-1"},         // 0xFFFFFFFF7FFFFFFF, low half 0x7FFFFFFF
        {4294967295.0, -1, "2^32-1"},
        {4294967296.0, 0, "2^32"},
        {4294967297.0, 1, "2^32+1"},
        {-4294967296.0, 0, "-2^32"},
        {-4294967297.0, -1, "-2^32-1"},
        {9007199254740992.0, 0, "2^53"},
        {9007199254740993.0, 0, "2^53+1 (rounds to 2^53)"},
        {9223372036854774784.0, (int)0xFFFFFC00u, "2^63-1024 (largest double below 2^63)"},
        {9223372036854775808.0, 0, "2^63 (out of range: indefinite)"},
        {-9223372036854775808.0, 0, "-2^63 (in range, == indefinite)"},
        {-9223372036854777856.0, 0, "-2^63-2048 (out of range)"},
        {1e300, 0, "1e300"},
        {-1e300, 0, "-1e300"},
        {-9223372036854774784.0, (int)0x00000400u, "-(2^63-1024)"},
    };
    for (auto& t : table) {
        CheckFtol(t.v, t.expected, t.name);
        if (!std::isnan(t.v)) {
            CheckFtol(t.v, ReferenceFtol(t.v), t.name);  // the two references agree
        }
    }

    std::mt19937_64 rng(12345);
    for (int i = 0; i < 20000000; i++) {
        uint64_t bits = rng();
        if (i & 1) {
            // concentrate on magnitudes that matter: exponents 0x3f0..0x43f
            bits = (bits & 0x800fffffffffffffULL) | ((uint64_t)(0x3f0 + rng() % 0x50) << 52);
        }
        double d;
        memcpy(&d, &bits, 8);
        CheckFtol(d, ReferenceFtol(d), "random");
        if (failures > 20) {
            return 1;
        }
    }

    // X87Single: round to float and back
    double singles[] = {0.0, -0.0, 1.0, 0.1, 1.0 / 3.0, 16777217.0, 16777219.0, 1e-46,
                        3.4028235677973362e38, 1.00000005960464477539, 1.00000005960464477540};
    for (double d : singles) {
        double got = X87Single(d);
        // reference: nearest float by neighbours
        float f = (float)d;
        float lo = std::nextafterf(f, -INFINITY), hi = std::nextafterf(f, INFINITY);
        double best = f;
        for (float c : {lo, hi}) {
            double dc = std::fabs((double)c - d), db = std::fabs(best - d);
            if (std::isfinite(c) && (dc < db)) {
                best = c;
            }
        }
        if (!(got == best) || std::signbit(got) != std::signbit(best)) {
            printf("FAIL X87Single(%.17g) = %.17g, expected %.17g\n", d, got, best);
            failures++;
        }
    }
    // ties go to even: 16777217 = 2^24+1 -> 16777216; 16777219 -> 16777220
    if (X87Single(16777217.0) != 16777216.0 || X87Single(16777219.0) != 16777220.0) {
        printf("FAIL ties-to-even\n");
        failures++;
    }
    if (!std::isnan(X87Single(nan)) || X87Single(inf) != inf || X87Single(1e39) != inf || X87Single(-1e39) != -inf ||
        X87Single(3.4028235677973366e38) != inf /* FLT_MAX + half ulp: tie to even overflows */) {
        printf("FAIL X87Single nan/inf/overflow\n");
        failures++;
    }
    // the point of the function: must not be folded to the identity
    volatile double v = 0.1;
    if (X87Single(v) == 0.1) {
        printf("FAIL X87Single(0.1) kept double precision\n");
        failures++;
    }
    printf(failures ? "x87check: %d FAILURES\n" : "x87check: all passed\n", failures);
    return failures != 0;
}
