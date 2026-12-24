"""Production-linked RU/EN parity tests for OptionsMenu formatter consumers.

The test compiles the exact production TextFormatter::FormatV, Translate and
FormatUtf8Literal bodies, StringTable::LookupUtf8, and the actual OptionsMenu
adapter functions. Only the token-expansion step is specialized for token-free
literal inputs; @PAUSEMENU has a separate production-linked typed-token test.
"""

import ast
import json
import re
import shutil
import subprocess
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]


def extract_cpp_definition(source: str, marker: str) -> str:
    start = source.find(marker)
    if start < 0:
        raise AssertionError(f"production definition not found: {marker}")
    opening = source.find("{", start)
    if opening < 0:
        raise AssertionError(f"opening brace not found: {marker}")

    depth = 0
    state = "code"
    escaped = False
    index = opening
    while index < len(source):
        char = source[index]
        following = source[index + 1] if index + 1 < len(source) else ""
        if state == "line_comment":
            if char == "\n":
                state = "code"
        elif state == "block_comment":
            if char == "*" and following == "/":
                state = "code"
                index += 1
        elif state in ("string", "character"):
            if escaped:
                escaped = False
            elif char == "\\":
                escaped = True
            elif (state == "string" and char == '"') or (
                state == "character" and char == "'"
            ):
                state = "code"
        else:
            if char == "/" and following == "/":
                state = "line_comment"
                index += 1
            elif char == "/" and following == "*":
                state = "block_comment"
                index += 1
            elif char == '"':
                state = "string"
            elif char == "'":
                state = "character"
            elif char == "{":
                depth += 1
            elif char == "}":
                depth -= 1
                if depth == 0:
                    return source[start:index + 1]
        index += 1
    raise AssertionError(f"closing brace not found: {marker}")


def mask_cpp_non_code(source: str) -> str:
    """Replace comments and quoted literals with spaces while preserving offsets."""
    masked = list(source)
    state = "code"
    escaped = False
    index = 0

    def blank(position: int) -> None:
        if source[position] not in "\r\n":
            masked[position] = " "

    while index < len(source):
        char = source[index]
        following = source[index + 1] if index + 1 < len(source) else ""

        if state == "line_comment":
            blank(index)
            if char == "\n":
                state = "code"
            index += 1
            continue
        if state == "block_comment":
            blank(index)
            if char == "*" and following == "/":
                blank(index + 1)
                state = "code"
                index += 2
            else:
                index += 1
            continue
        if state in ("string", "character"):
            blank(index)
            if escaped:
                escaped = False
            elif char == "\\":
                escaped = True
            elif (state == "string" and char == '"') or (
                state == "character" and char == "'"
            ):
                state = "code"
            index += 1
            continue

        if char == "/" and following == "/":
            blank(index)
            blank(index + 1)
            state = "line_comment"
            index += 2
        elif char == "/" and following == "*":
            blank(index)
            blank(index + 1)
            state = "block_comment"
            index += 2
        elif char == '"':
            blank(index)
            state = "string"
            index += 1
        elif char == "'":
            blank(index)
            state = "character"
            index += 1
        else:
            index += 1

    return "".join(masked)


def option_call_arguments(source: str) -> list[str]:
    """Extract SetOptionText call arguments, ignoring comments and string literals."""
    code = mask_cpp_non_code(source)
    pattern = re.compile(r"\bSetOptionText\s*\(")
    results = []
    for match in pattern.finditer(code):
        opening = source.find("(", match.start(), match.end())
        depth = 1
        index = opening + 1
        state = "code"
        escaped = False
        while index < len(source) and depth:
            char = source[index]
            following = source[index + 1] if index + 1 < len(source) else ""
            if state == "line_comment":
                if char == "\n":
                    state = "code"
            elif state == "block_comment":
                if char == "*" and following == "/":
                    state = "code"
                    index += 1
            elif state in ("string", "character"):
                if escaped:
                    escaped = False
                elif char == "\\":
                    escaped = True
                elif (state == "string" and char == '"') or (
                    state == "character" and char == "'"
                ):
                    state = "code"
            else:
                if char == "/" and following == "/":
                    state = "line_comment"
                    index += 1
                elif char == "/" and following == "*":
                    state = "block_comment"
                    index += 1
                elif char == '"':
                    state = "string"
                elif char == "'":
                    state = "character"
                elif char == "(":
                    depth += 1
                elif char == ")":
                    depth -= 1
            index += 1
        if depth:
            raise AssertionError("unclosed SetOptionText call")

        prefix = source[max(0, match.start() - 64):match.start()]
        if re.search(r"\b(?:static\s+)?void\s+$", prefix):
            continue
        results.append(source[opening + 1:index - 1].strip())
    return results

def option_source_fixtures(arguments: list[str]) -> list[str]:
    string_pattern = re.compile(r'"(?:\\.|[^"\\])*"', re.DOTALL)
    fixtures = []
    for index, argument in enumerate(arguments):
        tokens = string_pattern.findall(argument)
        values = [ast.literal_eval(token) for token in tokens]
        remainder = string_pattern.sub("", argument).strip()
        if values and not remainder:
            fixtures.append("".join(values))
        elif values:
            fixtures.extend(values)
        else:
            # Getter-returned values (window mode, filtering, AA, frame rate,
            # headphone mode) and the resolved value ternary are runtime ASCII.
            fixtures.append(f"Dynamic option value {index + 1}")
    return list(dict.fromkeys(fixtures))


HARNESS = r"""
#include <cstdarg>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <initializer_list>
#include <string>
#include <string_view>
#include <unordered_map>

#include "core/Cp1251.h"
#include "core/Utf8.h"
#include "core/Utf8FormatBuffer.h"

static constexpr int LANGUAGE_ENGLISH_US = 6;
static constexpr int LANGUAGE_ENGLISH_CANADA = 11;
static constexpr int LANGUAGE_RUSSIAN = 25;

class String {
public:
    String() : m_storage(), m_chars(m_storage.data()) {}
    explicit String(const char* value)
        : m_storage(value ? value : ""), m_chars(m_storage.data()) {}
    explicit String(const std::string& value)
        : m_storage(value), m_chars(m_storage.data()) {}
    String(const String& other)
        : m_storage(other.m_storage), m_chars(m_storage.data()) {}

    String& operator=(const String& other) {
        if (this != &other) {
            m_storage = other.m_storage;
            Sync();
        }
        return *this;
    }
    String& operator=(const char* value) {
        m_storage = value ? value : "";
        Sync();
        return *this;
    }
    String& operator=(const std::string& value) {
        m_storage = value;
        Sync();
        return *this;
    }

    int Length() const { return static_cast<int>(m_storage.size()); }
    void Append(const char* value) {
        m_storage += value ? value : "";
        Sync();
    }

    std::string m_storage;
    char* m_chars;

private:
    void Sync() { m_chars = m_storage.data(); }
};

struct Utf8TranslationMap {
    std::unordered_map<unsigned int, std::string> values;

    auto find(unsigned int key) const { return values.find(key); }
    auto end() const { return values.end(); }
};

class StringTable {
public:
    bool m_isUtf8Catalogue = true;
    std::unordered_map<unsigned int, std::string> m_translations;
    Utf8TranslationMap m_utf8Translations;

    bool IsUtf8Catalogue() const { return m_isUtf8Catalogue; }

    bool Lookup(unsigned int hash, String* output) const {
        const auto found = m_translations.find(hash);
        if (found == m_translations.end() || output == nullptr) {
            return false;
        }
        *output = found->second;
        return true;
    }

    bool LookupUtf8(unsigned int keyHash, Utf8Text* out);
    void Clear() {
        m_translations.clear();
        m_utf8Translations.values.clear();
    }
};

class TextFormatter;
static bool TextTranslates(const TextFormatter* formatter);
static void SwapTexts(String** in, String** out);

class TextFormatter {
public:
    int m_language = LANGUAGE_ENGLISH_US;
    StringTable* m_stringTable = nullptr;
    int m_outputSize = 0;
    char* m_output = nullptr;
    char m_tokenPrefix = '@';
    String m_format;
    String m_text;
    bool m_decorate = false;
    unsigned int m_hookCalls = 0;

    bool FormatUtf8Literal(std::string_view source, Utf8Text* output) const;
    bool FormatUtf8(std::string_view source, std::initializer_list<int>, Utf8Text* output) const {
        return output != nullptr && Utf8Text::TryCreate(source, *output);
    }

    char* SetText(const char* format, ...);
    char* AppendText(const char* format, ...);
    char* FormatV(const char* format, va_list args, bool append);
    void ExpandTokens(String** in, String** out, va_list args);
    void Translate(String** in, String** out);
    void ResolvePlaceholders(String** in, String** out);
    virtual void OnTextFormatted(String* text) {
        ++m_hookCalls;
        if (m_decorate && m_language != LANGUAGE_RUSSIAN) {
            text->Append("[hook]");
        }
    }
};

TextFormatter g_textFormatter;
StringTable* g_pStringTable = nullptr;
char g_strBuffer[4096] = {};

static bool TextTranslates(const TextFormatter* formatter) {
    return g_pStringTable != nullptr && formatter->m_language != LANGUAGE_ENGLISH_US;
}

static void SwapTexts(String** in, String** out) {
    String* temporary = *in;
    *in = *out;
    *out = temporary;
}

void TextFormatter::ExpandTokens(String** in, String** out, va_list) {
    // All ordinary OptionsMenu inputs are token-free. This is exactly the
    // production ExpandTokens no-token branch (SwapTexts).
    SwapTexts(in, out);
}

void TextFormatter::ResolvePlaceholders(String** in, String** out) {
    // All test catalogue outputs are token-free; this is the production
    // ResolvePlaceholders no-placeholder branch (SwapTexts).
    SwapTexts(in, out);
}

char* TextFormatter::SetText(const char* format, ...) {
    va_list args;
    va_start(args, format);
    return FormatV(format, args, false);
}

char* TextFormatter::AppendText(const char* format, ...) {
    va_list args;
    va_start(args, format);
    return FormatV(format, args, true);
}


static void ResetBuffer() {
    std::memset(g_strBuffer, 0, sizeof(g_strBuffer));
    g_textFormatter.m_output = g_strBuffer;
    g_textFormatter.m_outputSize = static_cast<int>(sizeof(g_strBuffer));
}

static unsigned int Hash(std::string_view bytes) {
    unsigned int hash = 0;
    for (char byte : bytes) {
        hash = hash * 33 + byte;
    }
    return hash;
}

static std::string ToCp1251(std::string_view input) {
    Utf8Text validated;
    if (!Utf8Text::TryCreate(input, validated)) {
        return std::string();
    }
    std::string output;
    for (char32_t point : validated) {
        unsigned char encoded = 0;
        if (!Cp1251::EncodeByte(point, &encoded)) {
            return std::string();
        }
        output.push_back(static_cast<char>(encoded));
    }
    return output;
}

static std::string FromCp1251(std::string_view input) {
    std::string output;
    for (unsigned char byte : input) {
        char32_t point = 0;
        if (!Cp1251::DecodeByte(byte, &point) || !Utf8::Encode(point, output)) {
            return std::string();
        }
    }
    return output;
}

static void PutTranslation(
    StringTable& table,
    std::string_view source,
    std::string_view translated)
{
    const unsigned int key = Hash(source);
    table.m_translations[key] = ToCp1251(translated);
    table.m_utf8Translations.values[key] = std::string(translated);
}

static int failures = 0;
static void Check(bool condition, const char* message) {
    std::printf("%s: %s\n", condition ? "ok" : "FAIL", message);
    failures += !condition;
}

const char* ChoosePrompt(const char*, const char* padPrompt) {
    return padPrompt;
}

__LOOKUP_UTF8__

__FORMAT_UTF8_LITERAL__

__TRANSLATE__

__FORMAT_V__

__CAN_USE_OPTION_UTF8__

__PREPARE_OPTION__

__FORMAT_OPTION__

__SET_OPTION__

__RESOLUTION_PROMPT__

static void TestEveryOptionInput(const StringTable& tableTemplate) {
    static const char* const inputs[] = {
__OPTION_INPUTS__
    };

    StringTable table;
    g_pStringTable = &table;
    g_textFormatter.m_stringTable = &table;
    g_textFormatter.m_output = g_strBuffer;
    g_textFormatter.m_outputSize = static_cast<int>(sizeof(g_strBuffer));

    for (const char* input : inputs) {
        table.Clear();
        g_textFormatter.m_language = LANGUAGE_ENGLISH_US;
        g_textFormatter.m_tokenPrefix = '@';
        g_textFormatter.m_decorate = false;
        ResetBuffer();
        g_textFormatter.SetText(input);
        const std::string legacyEnglish(g_strBuffer);

        ResetBuffer();
        SetOptionText(input);
        Check(std::string(g_strBuffer) == legacyEnglish,
              "each migrated OptionsMenu source matches legacy English output");

        table.Clear();
        const std::string russian = std::string("Настройки: ") + input;
        PutTranslation(table, input, russian);
        g_textFormatter.m_language = LANGUAGE_RUSSIAN;
        g_textFormatter.m_decorate = true; // production Russian hook is a no-op
        ResetBuffer();
        g_textFormatter.SetText(input);
        const std::string legacyRussian = FromCp1251(g_strBuffer);

        ResetBuffer();
        SetOptionText(input);
        Check(std::string(g_strBuffer) == legacyRussian,
              "each migrated OptionsMenu source matches decoded legacy Russian output");
    }
}

static void TestLegacyOutputBufferContract() {
    g_textFormatter.m_language = LANGUAGE_ENGLISH_US;
    g_textFormatter.m_stringTable = nullptr;
    g_textFormatter.m_decorate = false;
    g_pStringTable = nullptr;

    ResetBuffer();
    char alternate[128] = {};
    std::memcpy(g_strBuffer, "sentinel", sizeof("sentinel"));
    g_textFormatter.m_output = alternate;
    g_textFormatter.m_outputSize = static_cast<int>(sizeof(alternate));
    Check(!CanUseOptionUtf8Formatter(),
          "a non-game output destination selects the legacy formatter");
    SetOptionText("Alternate output destination");
    Check(std::string(alternate) == "Alternate output destination",
          "fallback writes through TextFormatter::m_output");
    Check(std::string(g_strBuffer) == "sentinel",
          "UTF-8 adapter does not publish to g_strBuffer when legacy output differs");

    ResetBuffer();
    g_textFormatter.m_outputSize = 8;
    Check(!CanUseOptionUtf8Formatter(),
          "a smaller legacy output capacity selects the legacy formatter");
    SetOptionText("123456789");
    Check(std::string(g_strBuffer) == "1234567",
          "fallback preserves TextFormatter's configured legacy truncation");

    ResetBuffer();
}

static void TestFormatterAndGlobalCatalogueCoherence() {
    StringTable active;
    StringTable other;
    g_textFormatter.m_language = LANGUAGE_RUSSIAN;
    g_textFormatter.m_output = g_strBuffer;
    g_textFormatter.m_outputSize = static_cast<int>(sizeof(g_strBuffer));

    g_textFormatter.m_stringTable = nullptr;
    g_pStringTable = nullptr;
    Check(CanUseOptionUtf8Formatter(),
          "no-table UTF-8 formatting matches the legacy no-translation state");

    g_textFormatter.m_stringTable = &active;
    g_pStringTable = nullptr;
    Check(!CanUseOptionUtf8Formatter(),
          "a formatter-only catalogue cannot bypass the legacy global lookup state");

    g_textFormatter.m_stringTable = nullptr;
    g_pStringTable = &active;
    Check(!CanUseOptionUtf8Formatter(),
          "a global-only catalogue selects the legacy lookup path");

    g_textFormatter.m_stringTable = &other;
    g_pStringTable = &active;
    Check(!CanUseOptionUtf8Formatter(),
          "different formatter and global catalogue pointers select the legacy path");

    g_textFormatter.m_stringTable = &active;
    g_pStringTable = &active;
    active.m_isUtf8Catalogue = false;
    Check(!CanUseOptionUtf8Formatter(),
          "matching legacy STBL pointers still select the legacy formatter");
    active.m_isUtf8Catalogue = true;
    Check(CanUseOptionUtf8Formatter(),
          "matching UTF-8 catalogue pointers select the UTF-8 formatter");

    g_textFormatter.m_stringTable = nullptr;
    g_pStringTable = nullptr;
    g_textFormatter.m_language = LANGUAGE_ENGLISH_US;
}

static void TestLegacyCatalogueFallback() {
    StringTable table;
    table.m_isUtf8Catalogue = false;
    const char* source = "Picture Gamma";
    table.m_translations[Hash(source)] = ToCp1251("Гамма");

    g_pStringTable = &table;
    g_textFormatter.m_stringTable = &table;
    g_textFormatter.m_language = LANGUAGE_RUSSIAN;
    g_textFormatter.m_tokenPrefix = '@';
    g_textFormatter.m_decorate = false;

    Check(!CanUseOptionUtf8Formatter(),
          "a non-English legacy STBL/.STR catalogue selects the legacy formatter");

    ResetBuffer();
    g_textFormatter.SetText(source);
    const std::string legacyBytes(g_strBuffer);
    ResetBuffer();
    SetOptionText(source);
    Check(std::string(g_strBuffer) == legacyBytes,
          "OptionsMenu preserves translations available only through legacy Lookup()");
    Check(std::string(g_strBuffer) == ToCp1251("Гамма"),
          "legacy .STR output stays in the original CP1251 byte encoding");

    g_textFormatter.m_language = LANGUAGE_ENGLISH_US;
    Check(CanUseOptionUtf8Formatter(),
          "US English can use the UTF-8 literal formatter regardless of catalogue format");
}

static void TestHookAndFallbackParity() {
    StringTable table;
    g_pStringTable = &table;
    g_textFormatter.m_stringTable = &table;
    g_textFormatter.m_language = LANGUAGE_ENGLISH_US;
    g_textFormatter.m_tokenPrefix = '@';
    g_textFormatter.m_decorate = true;

    const char* hookInput = "A long enough English option message for the formatting hook.";
    ResetBuffer();
    g_textFormatter.SetText(hookInput);
    const std::string legacyHook(g_strBuffer);
    ResetBuffer();
    SetOptionText(hookInput);
    Check(std::string(g_strBuffer) == legacyHook &&
          std::string(g_strBuffer).find("[hook]") != std::string::npos,
          "new adapter preserves the legacy post-format hook for ASCII English");

    g_textFormatter.m_language = LANGUAGE_ENGLISH_CANADA;
    ResetBuffer();
    g_textFormatter.SetText(hookInput);
    const std::string legacyCanadian(g_strBuffer);
    ResetBuffer();
    SetOptionText(hookInput);
    Check(std::string(g_strBuffer) == legacyCanadian,
          "new adapter preserves English-variant post-format behavior");

    g_textFormatter.m_language = LANGUAGE_ENGLISH_US;
    g_textFormatter.m_decorate = false;
    g_textFormatter.m_tokenPrefix = 'T'; // force FormatUtf8Literal to reject the source
    const char* failureInput = "The fallback path remains legacy-compatible.";
    ResetBuffer();
    g_textFormatter.SetText(failureInput);
    const std::string legacyFallback(g_strBuffer);
    ResetBuffer();
    SetOptionText(failureInput);
    Check(std::string(g_strBuffer) == legacyFallback,
          "formatting failure explicitly falls back to the full legacy SetText path");
    g_textFormatter.m_tokenPrefix = '@';

    const std::string longInput(5000, 'x');
    ResetBuffer();
    g_textFormatter.SetText(longInput.c_str());
    const std::string legacyTruncated(g_strBuffer);
    ResetBuffer();
    SetOptionText(longInput.c_str());
    Check(std::string(g_strBuffer) == legacyTruncated,
          "undersized g_strBuffer falls back to legacy truncation without partial UTF-8 publication");

    const char* nonAscii = "Настройка";
    g_textFormatter.m_language = LANGUAGE_RUSSIAN;
    g_textFormatter.m_decorate = true;
    ResetBuffer();
    g_textFormatter.SetText(nonAscii);
    const std::string legacyNonAscii(g_strBuffer);
    ResetBuffer();
    g_textFormatter.m_hookCalls = 0;
    SetOptionText(nonAscii);
    Check(std::string(g_strBuffer) == legacyNonAscii,
          "non-ASCII source dispatch keeps the validated UTF-8 bytes intact");
    Check(g_textFormatter.m_hookCalls == 0,
          "Russian UTF-8 output deliberately bypasses the ASCII-only legacy hook");
}

static void TestResolutionPromptAppendAndPadMarkup() {
    const char* heading =
        "The game will now attempt to switch resolution. You will have 10 seconds to "
        "confirm the new setting.";
    const char* padPrompt = "\n\nPress <B> to reject the change.\n";

    StringTable table;
    g_pStringTable = &table;
    g_textFormatter.m_stringTable = &table;
    g_textFormatter.m_language = LANGUAGE_ENGLISH_US;
    g_textFormatter.m_decorate = false;

    g_textFormatter.m_tokenPrefix = 'T'; // force the adapter's whole-chain fallback
    ResetBuffer();
    SetResolutionSwitchPrompt();
    const std::string legacyEnglish(g_strBuffer);
    g_textFormatter.m_tokenPrefix = '@';
    ResetBuffer();
    SetResolutionSwitchPrompt();
    Check(std::string(g_strBuffer) == legacyEnglish,
          "UTF-8 SetText+Append chain matches its complete legacy fallback");
    Check(std::string(g_strBuffer).find("<B>") != std::string::npos,
          "ChoosePrompt <B> markup survives the UTF-8 append path");

    table.Clear();
    const std::string russianHeading = "Настройка разрешения";
    const std::string russianPrompt = "\n\nНажмите <B>, чтобы отклонить изменение.\n";
    PutTranslation(table, heading, russianHeading);
    PutTranslation(table, padPrompt, russianPrompt);
    g_textFormatter.m_language = LANGUAGE_RUSSIAN;
    g_textFormatter.m_tokenPrefix = 'T';
    ResetBuffer();
    SetResolutionSwitchPrompt();
    const std::string legacyRussian = FromCp1251(g_strBuffer);

    g_textFormatter.m_tokenPrefix = '@';
    ResetBuffer();
    SetResolutionSwitchPrompt();
    Check(std::string(g_strBuffer) == legacyRussian,
          "Russian UTF-8 copy+append matches the CP1251 legacy sequence after decoding");
    Check(std::string(g_strBuffer).find("<B>") != std::string::npos,
          "Russian pad markup remains byte-identical through translated append");
}

int main() {
    StringTable tableTemplate;
    TestEveryOptionInput(tableTemplate);
    TestLegacyOutputBufferContract();
    TestFormatterAndGlobalCatalogueCoherence();
    TestLegacyCatalogueFallback();
    TestHookAndFallbackParity();
    TestResolutionPromptAppendAndPadMarkup();
    return failures == 0 ? 0 : 1;
}
"""


class OptionCallScannerTests(unittest.TestCase):
    def test_ignores_comments_and_string_literals(self):
        fixture = r'''
            // SetOptionText("line comment")
            /* SetOptionText("block comment") */
            const char* message = "SetOptionText(fake string)";
            SetOptionText("real call");
        '''
        self.assertEqual(option_call_arguments(fixture), ['"real call"'])


class OptionsMenuFormatterParityTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        compiler = next(
            (shutil.which(name) for name in ("c++", "g++", "clang++") if shutil.which(name)),
            None,
        )
        if compiler is None:
            raise unittest.SkipTest("no C++ compiler available")

        cls.options_source = (ROOT / "src/menu/OptionsMenu.cpp").read_text(encoding="utf-8")
        formatter_source = (ROOT / "src/core/TextFormat.cpp").read_text(encoding="utf-8")
        table_source = (ROOT / "src/core/StringTable.cpp").read_text(encoding="utf-8")

        arguments = option_call_arguments(cls.options_source)
        if len(arguments) != 110:
            raise AssertionError(f"expected 110 migrated call sites, got {len(arguments)}")
        fixtures = option_source_fixtures(arguments)
        if not fixtures:
            raise AssertionError("no OptionsMenu parity fixtures were found")

        replacements = {
            "__LOOKUP_UTF8__": extract_cpp_definition(
                table_source, "bool StringTable::LookupUtf8(unsigned int keyHash, Utf8Text* out)"
            ),
            "__FORMAT_UTF8_LITERAL__": extract_cpp_definition(
                formatter_source, "bool TextFormatter::FormatUtf8Literal("
            ),
            "__TRANSLATE__": extract_cpp_definition(
                formatter_source, "void TextFormatter::Translate("
            ),
            "__FORMAT_V__": extract_cpp_definition(
                formatter_source, "char* TextFormatter::FormatV("
            ),
            "__CAN_USE_OPTION_UTF8__": extract_cpp_definition(
                cls.options_source, "static bool CanUseOptionUtf8Formatter("
            ),
            "__PREPARE_OPTION__": extract_cpp_definition(
                cls.options_source, "static bool PrepareOptionUtf8Text("
            ),
            "__FORMAT_OPTION__": extract_cpp_definition(
                cls.options_source, "static bool FormatOptionUtf8Text("
            ),
            "__SET_OPTION__": extract_cpp_definition(
                cls.options_source, "static void SetOptionText("
            ),
            "__RESOLUTION_PROMPT__": extract_cpp_definition(
                cls.options_source, "static void SetResolutionSwitchPrompt("
            ),
            "__OPTION_INPUTS__": ",\n".join(
                "        " + json.dumps(value, ensure_ascii=False) for value in fixtures
            ),
        }
        driver = HARNESS
        for marker, replacement in replacements.items():
            driver = driver.replace(marker, replacement)

        cls.temp = tempfile.TemporaryDirectory()
        cls.addClassCleanup(cls.temp.cleanup)
        directory = Path(cls.temp.name)
        (directory / "harness.cpp").write_text(driver, encoding="utf-8")
        executable = directory / "options-menu-formatter-parity"
        build = subprocess.run(
            [
                compiler, "-std=c++17", "-DPIRATES_MODERN", "-O1", "-w",
                "-I", str(ROOT / "src"),
                str(directory / "harness.cpp"),
                str(ROOT / "src/core/Utf8.cpp"),
                str(ROOT / "src/core/Utf8Text.cpp"),
                "-o", str(executable),
            ],
            capture_output=True,
            text=True,
            timeout=180,
        )
        if build.returncode != 0:
            raise AssertionError(
                "failed to compile the production-linked OptionsMenu parity harness:\n"
                + build.stdout + build.stderr
            )
        cls.executable = executable

    def test_production_linked_options_menu_ru_en_and_fallback_parity(self):
        result = subprocess.run(
            [str(self.executable)], capture_output=True, text=True, timeout=60
        )
        self.assertEqual(result.returncode, 0, result.stdout + result.stderr)
        self.assertIn("matches legacy English output", result.stdout)
        self.assertIn("matches decoded legacy Russian output", result.stdout)
        self.assertIn("ChoosePrompt <B> markup survives", result.stdout)
        self.assertIn("full legacy SetText path", result.stdout)


if __name__ == "__main__":
    unittest.main()
