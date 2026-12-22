"""Behavioural tests for the game's String class (src/core/String.cpp).

String is the text foundation under the Russian localization: wrapping, searching
and the FPK/INI name scramble run through it. The class is CRT-only, so the test
compiles the real String.cpp with a small stdin/stdout driver, the production flags
PIRATES_BUGFIX/PIRATES_MODERN, and the real _strnset/_wtoi from linux/winshim/crt.cpp.
Only narrow (char) paths are exercised; wide paths route to winshim's 16-bit-wchar
implementations in production and are out of scope. Skipped without a C++ compiler.
"""

import random
import re
import shutil
import subprocess
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]

SHIM = r'''
#pragma once
#define __forceinline inline __attribute__((always_inline))
#define __declspec(x)
#define _alloca __builtin_alloca
typedef long long __int64;
#include <cstddef>
#include <cstdlib>
#include <cstring>
#include <cstdio>
#include <cstdarg>
#include <cwctype>
#include <cwchar>
static inline int HarnessVswprintf(wchar_t* b, const wchar_t* f, va_list a){ return vswprintf(b,4096,f,a); }
static inline int HarnessSwprintf(wchar_t* b, const wchar_t* f, ...){ va_list a; va_start(a,f); int n=HarnessVswprintf(b,f,a); va_end(a); return n; }
#define vswprintf HarnessVswprintf
#define swprintf HarnessSwprintf
extern "C" char* _strnset(char* text, int c, size_t count);
extern "C" int _wtoi(const wchar_t* text);
'''

DRIVER = r'''
#include "core/String.h"
#include <cstdio>
#include <string>
#include <vector>
static int HD(int c){ if(c>='0'&&c<='9')return c-'0'; if(c>='a'&&c<='f')return c-'a'+10; if(c>='A'&&c<='F')return c-'A'+10; return -1; }
static bool HX(const std::string& l, std::string* o){ if(l.size()%2)return false; o->clear();
    for(size_t i=0;i<l.size();i+=2){int h=HD(l[i]),k=HD(l[i+1]); if(h<0||k<0)return false; o->push_back((char)(h*16+k));} return true; }
static void PH(const String& s){ for(int i=0;i<s.Length();i++) std::printf("%02x",(unsigned char)s.m_chars[i]); }
static std::vector<std::string> SP(const std::string& l){ std::vector<std::string> p; std::string c;
    for(char ch:l){ if(ch=='\t'){p.push_back(c);c.clear();} else c.push_back(ch);} p.push_back(c); return p; }
int main(){ std::string line; int ch;
    while(true){ line.clear(); while((ch=std::fgetc(stdin))!=EOF && ch!='\n'){ if(ch!='\r')line.push_back((char)ch);}
        if(line.empty()){ if(std::feof(stdin))break; continue; }
        std::vector<std::string> p=SP(line); const std::string& op=p[0]; std::string a,b,c;
        if(p.size()>1)HX(p[1],&a); if(p.size()>2)HX(p[2],&b); if(p.size()>3)HX(p[3],&c);
        if(op=="wrap"){ String s(a.c_str()); int n=s.WordWrap(std::stoi(p[2])); std::printf("%d\t",n); PH(s); std::printf("\n"); }
        else if(op=="find"){ String s(a.c_str()); std::printf("%d\n", s.Find(b.c_str(), p.size()>3?std::stoi(p[3]):0)); }
        else if(op=="findc"){ String s(a.c_str()); std::printf("%d\n", s.Find(b[0], p.size()>3?std::stoi(p[3]):0)); }
        else if(op=="oneof"){ String s(a.c_str()); std::printf("%d\n", s.FindOneOf(b.c_str(), p.size()>3?std::stoi(p[3]):0)); }
        else if(op=="rfind"){ String s(a.c_str()); std::printf("%d\n", s.ReverseFind(b[0], p.size()>3?std::stoi(p[3]):-1)); }
        else if(op=="count"){ String s(a.c_str()); std::printf("%d\n", s.Count(b[0], p.size()>3?std::stoi(p[3]):0)); }
        else if(op=="mid"){ String s(a.c_str()); String r=s.Mid(std::stoi(p[2]),std::stoi(p[3])); PH(r); std::printf("\n"); }
        else if(op=="left"){ String s(a.c_str()); String r=s.Left(std::stoi(p[2])); PH(r); std::printf("\n"); }
        else if(op=="right"){ String s(a.c_str()); String r=s.Right(std::stoi(p[2])); PH(r); std::printf("\n"); }
        else if(op=="crypt"){ String s(a.c_str()); s.Encrypt(); PH(s); std::printf("\t"); s.Decrypt(); PH(s); std::printf("\n"); }
        else if(op=="parseint"){ String s(a.c_str()); std::printf("%d\n", s.ParseInt(std::stoi(p[2]))); }
        else if(op=="ext"){ String s(a.c_str()); String r=s.Extension(); PH(r); std::printf("\n"); }
        else if(op=="unescape"){ String s(a.c_str()); s.Unescape(); PH(s); std::printf("\n"); }
        else if(op=="cap"){ std::printf("%d\n", String::CapacityFor(std::stoi(p[1]))); }
        else std::printf("ERR\n");
        std::fflush(stdout);
    } return 0; }
'''


class StringClassTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        compiler = next((shutil.which(n) for n in ("c++", "g++", "clang++") if shutil.which(n)), None)
        if compiler is None:
            raise unittest.SkipTest("no C++ compiler available")
        crt = (ROOT / "linux/winshim/crt.cpp").read_text(encoding="utf-8")
        strnset = re.search(r'extern "C" char\* _strnset\(.*?\n\}', crt, re.S)
        wtoi = re.search(r'extern "C" int PiratesWtoi\(.*?\n\}', crt, re.S)
        if not strnset or not wtoi:
            raise AssertionError("_strnset/PiratesWtoi not found in crt.cpp; update the extraction")
        cls.temp = tempfile.TemporaryDirectory()
        cls.addClassCleanup(cls.temp.cleanup)
        d = Path(cls.temp.name)
        (d / "shim.h").write_text(SHIM, encoding="utf-8")
        (d / "crt_excerpt.cpp").write_text(
            strnset.group(0) + "\n\n" + wtoi.group(0).replace("PiratesWtoi", "_wtoi") + "\n", encoding="utf-8")
        (d / "driver.cpp").write_text(DRIVER, encoding="utf-8")
        cls.exe = d / "string_harness"
        build = subprocess.run(
            [compiler, "-std=gnu++17", "-fno-rtti", "-fno-exceptions", "-w", "-O0",
             "-DPIRATES_BUGFIX", "-DPIRATES_MODERN", "-I", str(ROOT / "src"),
             "-include", str(d / "shim.h"), str(d / "driver.cpp"),
             str(ROOT / "src/core/String.cpp"), str(d / "crt_excerpt.cpp"), "-o", str(cls.exe)],
            capture_output=True, text=True, timeout=180)
        if build.returncode != 0:
            raise AssertionError("failed to compile the String harness:\n" + build.stderr)

    def run_ops(self, lines):
        data = ("\n".join(lines) + "\n").encode("utf-8")
        r = subprocess.run([str(self.exe)], input=data, capture_output=True, timeout=60)
        self.assertEqual(r.returncode, 0, r.stderr.decode("utf-8", "replace"))
        return r.stdout.decode("ascii").split("\n")[:-1]

    def op(self, line):
        return self.run_ops([line])[0]

    @staticmethod
    def hx(b):
        return b.hex()

    def test_encrypt_matches_fpk_scramble_and_round_trips(self):
        # The FPK/INI name scramble: each byte +1, 0xFF wraps to 1 (skips the terminator).
        corpus = [bytes([b]) for b in range(1, 256)]
        corpus += ["Привет", "яЯ", "CityNames_ENU.txt", "a" * 300]
        corpus = [s.encode("cp1251") if isinstance(s, str) else s for s in corpus]
        lines = ["crypt\t" + self.hx(s) for s in corpus]
        for raw, out in zip(corpus, self.run_ops(lines)):
            enc, dec = out.split("\t")
            expected = bytes(1 if b == 0xFF else b + 1 for b in raw)
            self.assertEqual(bytes.fromhex(enc), expected, raw)
            self.assertEqual(bytes.fromhex(dec), raw, raw)

    def test_word_wrap_invariant_and_basics(self):
        self.assertEqual(self.op("wrap\t\t0"), "0\t")            # empty -> 0 lines
        rng = random.Random(56)
        words = ["aa", "bbbb", "c", "dddddd", "ee", "fff", "ggggg"]
        for _ in range(60):
            text = " ".join(rng.choice(words) for _ in range(rng.randint(1, 12)))
            text = text.replace(" ", rng.choice([" ", "  ", "\t"]))
            width = rng.randint(1, 12)
            out = self.op("wrap\t" + self.hx(text.encode("cp1251")) + "\t" + str(width))
            n, hexed = out.split("\t")
            result = bytes.fromhex(hexed)
            norm = re.sub(" +", " ", text.replace("\t", " ").strip(" "))
            # Breaks only replace spaces; the non-space content is preserved in order.
            self.assertEqual(result.replace(b"\n", b" "), norm.replace("\n", " ").encode("cp1251"))
            self.assertEqual(int(n), result.count(b"\n") + 1 if result else 0)

    def test_word_wrap_russian(self):
        out = self.op("wrap\t" + self.hx("Привет мир".encode("cp1251")) + "\t8")
        n, hexed = out.split("\t")
        self.assertEqual(int(n), 2)
        self.assertEqual(bytes.fromhex(hexed), "Привет\nмир".encode("cp1251"))

    def test_mid_left_right_clamp(self):
        s = self.hx(b"abcdef")
        self.assertEqual(self.op(f"mid\t{s}\t2\t3"), b"cde".hex())
        self.assertEqual(self.op(f"mid\t{s}\t-5\t3"), b"abc".hex())
        self.assertEqual(self.op(f"mid\t{s}\t4\t99"), b"ef".hex())
        self.assertEqual(self.op(f"mid\t{s}\t99\t3"), b"".hex())
        self.assertEqual(self.op(f"left\t{s}\t3"), b"abc".hex())
        self.assertEqual(self.op(f"right\t{s}\t3"), b"def".hex())

    def test_find_family_and_reverse_find_bound(self):
        s = self.hx(b"abcabc")
        self.assertEqual(self.op(f"find\t{s}\t{self.hx(b'bc')}\t0"), "1")
        self.assertEqual(self.op(f"find\t{s}\t{self.hx(b'bc')}\t2"), "4")
        self.assertEqual(self.op(f"find\t{s}\t{self.hx(b'zz')}\t0"), "-1")
        self.assertEqual(self.op(f"oneof\t{s}\t{self.hx(b'cb')}\t0"), "1")
        self.assertEqual(self.op(f"count\t{s}\t{self.hx(b'a')}\t0"), "2")
        # ReverseFind's default bound is exclusive: the last character is not searched.
        self.assertEqual(self.op(f"rfind\t{self.hx(b'cat')}\t{self.hx(b't')}"), "-1")
        self.assertEqual(self.op(f"rfind\t{self.hx(b'abcabc')}\t{self.hx(b'a')}\t5"), "3")

    def test_parse_int(self):
        self.assertEqual(self.op(f"parseint\t{self.hx(b'42')}\t10"), "42")
        self.assertEqual(self.op(f"parseint\t{self.hx(b'-10')}\t10"), "-10")
        self.assertEqual(self.op(f"parseint\t{self.hx(b'+42')}\t10"), "42")
        self.assertEqual(self.op(f"parseint\t{self.hx(b'ff')}\t16"), "255")
        self.assertEqual(self.op(f"parseint\t{self.hx(b'')}\t10"), "0")
        self.assertEqual(self.op(f"parseint\t{self.hx(b'10')}\t1"), "0")
        self.assertEqual(self.op(f"parseint\t{self.hx(b'10')}\t37"), "0")

    def test_extension(self):
        self.assertEqual(self.op(f"ext\t{self.hx(b'dir/file.txt')}"), b".txt".hex())
        self.assertEqual(self.op(f"ext\t{self.hx(b'dir\\file.txt')}"), b".txt".hex())
        self.assertEqual(self.op(f"ext\t{self.hx(b'dir.txt\\file')}"), b"".hex())
        self.assertEqual(self.op(f"ext\t{self.hx(b'file')}"), b"".hex())

    def test_unescape(self):
        self.assertEqual(self.op(f"unescape\t{self.hx(b'a\\nb')}"), b"a\nb".hex())
        self.assertEqual(self.op(f"unescape\t{self.hx(b'\\x41')}"), b"A".hex())
        self.assertEqual(self.op(f"unescape\t{self.hx(b'\\101')}"), b"A".hex())
        self.assertEqual(self.op(f"unescape\t{self.hx(b'\\q')}"), b"\\q".hex())

    def test_capacity_for_blocks(self):
        # Whole 32-byte blocks, less the terminator.
        for length in (0, 1, 30, 31, 32, 100):
            expected = ((((length + 1) + 31) & ~31)) - 1
            self.assertEqual(self.op(f"cap\t{length}"), str(expected))


if __name__ == "__main__":
    unittest.main()
