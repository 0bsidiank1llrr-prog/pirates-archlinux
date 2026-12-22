"""Behavioural tests for the asset-name hash and lookup.

AssetEntry::HashName and AssetMap::Find (src/core/AssetIndex.cpp) plus the real
Crc32Table (src/core/Crc32Table.cpp) are the mechanism the localization overlay
relies on: a resource is found by the CRC-32 of its lower-cased base name. The
test compiles the real table and the verbatim HashName/Find bodies against the
real String class and a minimal map fixture, and cross-checks the hash with
Python's zlib (the game keeps the running CRC, i.e. no final XOR). Skipped
without a C++ compiler.
"""

import re
import shutil
import subprocess
import tempfile
import unittest
import zlib
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]

# Reuse the String harness shim/driver scaffolding from the sibling test.
from test_string_class import SHIM

DRIVER = r'''
#include "core/String.h"
#include "core/Crc32Table.h"
#include <cstdio>
#include <string>
#include <unordered_map>
#include <vector>
static int HD(int c){ if(c>='0'&&c<='9')return c-'0'; if(c>='a'&&c<='f')return c-'a'+10; if(c>='A'&&c<='F')return c-'A'+10; return -1; }
static bool HX(const std::string& l, std::string* o){ if(l.size()%2)return false; o->clear();
    for(size_t i=0;i<l.size();i+=2){int h=HD(l[i]),k=HD(l[i+1]); if(h<0||k<0)return false; o->push_back((char)(h*16+k));} return true; }
static std::string RL(){ std::string s; int c; while((c=std::fgetc(stdin))!=EOF&&c!='\n'){if(c!='\r')s.push_back((char)c);} return s; }
static std::vector<std::string> SP(const std::string& l){ std::vector<std::string> p; std::string c;
    for(char ch:l){ if(ch=='\t'){p.push_back(c);c.clear();} else c.push_back(ch);} p.push_back(c); return p; }

Crc32Table g_assetNameCrc(0xedb88320u);
bool g_assetsByPath = false;
extern "C" char* _strlwr(char* text);

struct AssetEntry { String name; unsigned int nameCrc; void HashName(); };
struct FixtureMap { std::unordered_map<unsigned, AssetEntry*> m;
    bool GetAt(unsigned k, AssetEntry*& v){ auto it=m.find(k); if(it==m.end())return false; v=it->second; return true; } };
struct AssetMap { FixtureMap m_entries; AssetEntry* Find(const char* path); };

// __HASHNAME__
// __FIND__

int main(){ std::string line;
    while(!(line=RL()).empty() || !std::feof(stdin)){
        if(line.empty()) continue;
        std::vector<std::string> p=SP(line); const std::string& op=p[0];
        if(op=="table"){ for(int i=0;i<256;i++) std::printf("%08x\n", g_assetNameCrc.table[i]);
            std::printf("%08x\n", g_assetNameCrc.emptyCrc); }
        else if(op=="hash"){ std::string a; HX(p[1],&a); AssetEntry e; e.name=a.c_str(); e.HashName(); std::printf("%08x\n", e.nameCrc); }
        else if(op=="find"){ std::string path,reg; HX(p[1],&path); HX(p[3],&reg); g_assetsByPath=(p[2]=="1");
            AssetMap map; AssetEntry e; e.name=reg.c_str(); e.HashName(); map.m_entries.m[e.nameCrc]=&e;
            AssetEntry* r=map.Find(path.c_str()); std::printf("%d\n", r==&e?1:0); }
        else std::printf("ERR\n");
        std::fflush(stdout);
    } return 0; }
'''


def running_crc(data):
    return zlib.crc32(data) ^ 0xFFFFFFFF


class AssetNameHashTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        compiler = next((shutil.which(n) for n in ("c++", "g++", "clang++") if shutil.which(n)), None)
        if compiler is None:
            raise unittest.SkipTest("no C++ compiler available")
        src = (ROOT / "src/core/AssetIndex.cpp").read_text(encoding="utf-8")
        crt = (ROOT / "linux/winshim/crt.cpp").read_text(encoding="utf-8")

        def body(start_marker):
            start = src.find(start_marker)
            if start < 0:
                raise AssertionError(f"{start_marker} not found in AssetIndex.cpp; update the extraction")
            end = src.find("\n}", start)
            return src[start:end + 2]

        hashname = body("void AssetEntry::HashName() {")
        find = body("AssetEntry* AssetMap::Find(const char* path) {")
        strlwr = re.search(r'extern "C" char\* _strlwr\(.*?\n\}', crt, re.S)
        strnset = re.search(r'extern "C" char\* _strnset\(.*?\n\}', crt, re.S)
        wtoi = re.search(r'extern "C" int PiratesWtoi\(.*?\n\}', crt, re.S)
        if not (strlwr and strnset and wtoi):
            raise AssertionError("_strlwr/_strnset/PiratesWtoi not found in crt.cpp")
        driver = DRIVER.replace("// __HASHNAME__", hashname).replace("// __FIND__", find)
        cls.temp = tempfile.TemporaryDirectory()
        cls.addClassCleanup(cls.temp.cleanup)
        d = Path(cls.temp.name)
        (d / "shim.h").write_text(SHIM, encoding="utf-8")
        (d / "crt_excerpt.cpp").write_text(
            "#include <ctype.h>\n" + strlwr.group(0) + "\n\n"
            + strnset.group(0) + "\n\n"
            + wtoi.group(0).replace("PiratesWtoi", "_wtoi") + "\n", encoding="utf-8")
        (d / "driver.cpp").write_text(driver, encoding="utf-8")
        cls.exe = d / "asset_harness"
        build = subprocess.run(
            [compiler, "-std=gnu++17", "-fno-rtti", "-fno-exceptions", "-w", "-O0",
             "-DPIRATES_BUGFIX", "-DPIRATES_MODERN", "-I", str(ROOT / "src"),
             "-include", str(d / "shim.h"), str(d / "driver.cpp"),
             str(ROOT / "src/core/String.cpp"), str(ROOT / "src/core/Crc32Table.cpp"),
             str(d / "crt_excerpt.cpp"), "-o", str(cls.exe)],
            capture_output=True, text=True, timeout=180)
        if build.returncode != 0:
            raise AssertionError("failed to compile the asset harness:\n" + build.stderr)

    def run_ops(self, lines):
        r = subprocess.run([str(self.exe)], input=("\n".join(lines) + "\n").encode(), capture_output=True, timeout=60)
        self.assertEqual(r.returncode, 0, r.stderr.decode("utf-8", "replace"))
        return r.stdout.decode("ascii").split("\n")[:-1]

    def test_table_is_standard_crc32(self):
        out = self.run_ops(["table"])
        table = [int(x, 16) for x in out[:256]]
        expected = []
        for i in range(256):
            crc = i
            for _ in range(8):
                crc = (crc >> 1) ^ (0xEDB88320 if crc & 1 else 0)
            expected.append(crc)
        self.assertEqual(table, expected)
        self.assertEqual(int(out[256], 16), running_crc(b"\x00\x00\x00\x00"))

    def test_hash_matches_zlib_without_final_xor(self):
        names = [b"", b"123456789", b"CityNames_ENU.txt", b"a", b"assets.pak",
                 "имя.txt".encode("cp1251"), b"x" * 512]
        out = self.run_ops(["hash\t" + n.hex() for n in names])
        for name, got in zip(names, out):
            self.assertEqual(int(got, 16), running_crc(name), name)
        self.assertEqual(int(out[1], 16), 0x340BC6D9)

    def test_find_normalizes_and_folds_ascii_case(self):
        reg = self.hx(b"citynames_enu.txt")
        self.assertEqual(self.run_ops([f"find\t{self.hx(b'DIR/Sub/CityNames_ENU.txt')}\t0\t{reg}"]), ["1"])
        self.assertEqual(self.run_ops([f"find\t{self.hx(b'other.txt')}\t0\t{reg}"]), ["0"])

    def test_find_does_not_fold_russian_case(self):
        reg = self.hx("имя.txt".encode("cp1251"))
        self.assertEqual(self.run_ops([f"find\t{self.hx('ИМЯ.txt'.encode('cp1251'))}\t0\t{reg}"]), ["0"])
        self.assertEqual(self.run_ops([f"find\t{self.hx('имя.txt'.encode('cp1251'))}\t0\t{reg}"]), ["1"])

    def test_find_by_path_keeps_directory_and_strips_dot_prefix(self):
        reg = self.hx(b"dir\\file.txt")
        self.assertEqual(self.run_ops([f"find\t{self.hx(b'dir\\file.txt')}\t1\t{reg}"]), ["1"])
        self.assertEqual(self.run_ops([f"find\t{self.hx(b'.\\dir\\file.txt')}\t1\t{reg}"]), ["1"])

    @staticmethod
    def hx(b):
        return b.hex()


if __name__ == "__main__":
    unittest.main()
