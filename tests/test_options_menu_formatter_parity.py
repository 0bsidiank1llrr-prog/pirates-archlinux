"""Production-linked RU/EN parity tests for OptionsMenu formatter consumers.

The test compiles the exact production TextFormatter::FormatV, Translate and
FormatUtf8Literal bodies, StringTable::LookupUtf8, the actual OptionsMenu literal,
PAUSEMENU and resolution adapters, and PiratesTextFormatter::OnTextFormatted.
The small harness models the PAUSEMENU token-expansion seam for the adapter test;
the complete FormatUtf8 token implementation is independently compiled
and tested in test_textformatter_utf8_tokens.py.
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
            # Runtime getter values are supplied from the concrete Linux option
            # value sets below; do not inject synthetic strings for dynamic sites.
            pass

    fixtures.extend([
        # OptionsMenu.cpp: s_windowModeNames.
        "Window", "Full Screen", "Borderless Full Screen",
        # Renderer.cpp: GetTextureFilteringName.
        "Bilinear", "Trilinear", "Anisotropic 2x", "Anisotropic 4x",
        "Anisotropic 8x", "Anisotropic 16x",
        # Renderer.cpp: g_antialiasingChoices / GetAntialiasingName.
        "Off", "MSAA 2x", "MSAA 4x", "MSAA 8x",
        "Supersampling 2x", "Supersampling 4x", "Supersampling 8x",
        # FramePacing.cpp: g_frameRateLimitChoices / GetFrameRateLimitName.
        "Unlimited", "30", "60", "90", "120", "144", "165", "240",
        # AudioDriver.cpp's Linux GetHeadphoneAudioName.
        "On",
        # AudioDriver.cpp: known Miles provider names used by DrawOptionValue.
        "Miles Fast 2D Positional Audio", "Creative Labs EAX 3 (TM)",
        "Creative Labs EAX 2 (TM)", "Creative Labs EAX (TM)", "Dolby Surround",
        "DirectSound3D Hardware Support", "Aureal A3D Interactive (TM)",
        "Aureal A3D 2.0 (TM)",
        # DrawOptionValue's concrete aging/speed/attack/promotion branches.
        "Normal", "Slower (3/4)", "Slow (1/2)", "Slowest (1/4)", "None",
        "10 Times", "5 Times", "3 Times", "Every Attack", "Sacking Towns",
        "Never", "8 Times", "4 Times", "Twice",
    ])
    return list(dict.fromkeys(fixtures))


HARNESS = r"""
#include <cctype>
#include <cstdarg>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

#include "core/Cp1251.h"
#include "core/TextInput.h"
#include "core/Utf8.h"
#include "core/Utf8FormatBuffer.h"

static int _strnicmp(const char* left, const char* right, std::size_t count) {
    for (std::size_t i = 0; i < count; ++i) {
        const unsigned char a = static_cast<unsigned char>(left[i]);
        const unsigned char b = static_cast<unsigned char>(right[i]);
        const int foldedA = std::tolower(a);
        const int foldedB = std::tolower(b);
        if (foldedA != foldedB || a == 0 || b == 0) {
            return foldedA - foldedB;
        }
    }
    return 0;
}

static constexpr int INPUT_KEY_VIRTUAL = 0x100;
__MESSAGE_BOX_FOLD_HELPER__
__MESSAGE_BOX_KEY_HELPER__
__UTF8_IS_SPACE_HELPER__
__UTF8_IS_PUNCTUATION_HELPER__
__UTF8_WORD_WRAP_HELPER__
static const char* const kGameplayFixLabels[] = { __GAMEPLAY_FIX_LABELS__ };

static constexpr int LANGUAGE_ENGLISH_US = 6;
static constexpr int LANGUAGE_ENGLISH_CANADA = 9;
static constexpr int LANGUAGE_RUSSIAN = 25;
static bool g_bTalkLikeAPirateDay = false;
static bool IsAlnumChar(int value) {
    return value >= -128 && value < 256 &&
           std::isalnum(static_cast<unsigned char>(value)) != 0;
}

class String {
public:
    String() : m_storage(), m_chars(m_storage.data()) {}
    String(const char* value)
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
    int Find(const char* value, int start) const {
        if (value == nullptr || start < 0 ||
            static_cast<std::size_t>(start) > m_storage.size()) return -1;
        const std::size_t found = m_storage.find(value, static_cast<std::size_t>(start));
        return found == std::string::npos ? -1 : static_cast<int>(found);
    }
    int FindWord(const char* word, int start) const {
        const int wordLength = word != nullptr ? static_cast<int>(std::strlen(word)) : 0;
        for (;;) {
            const int position = Find(word, start);
            if (position < 0) return position;
            const char after = position + wordLength < Length() ? m_chars[position + wordLength] : '\0';
            const char before = position > 0 ? m_chars[position - 1] : '\0';
            if (!IsAlnumChar(before) && !IsAlnumChar(after)) return position;
            start = position + 1;
        }
    }
    void Delete(int position, int count) {
        if (position >= 0 && count > 0 &&
            static_cast<std::size_t>(position) <= m_storage.size()) {
            m_storage.erase(static_cast<std::size_t>(position), static_cast<std::size_t>(count));
            Sync();
        }
    }
    void Insert(int position, const char* value) {
        if (position >= 0 && value != nullptr &&
            static_cast<std::size_t>(position) <= m_storage.size()) {
            m_storage.insert(static_cast<std::size_t>(position), value);
            Sync();
        }
    }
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

struct Utf8FormatArgument {
    enum Kind { ListIndexKind };
    Kind kind = ListIndexKind;
    std::size_t listIndex = 0;
    static Utf8FormatArgument ListIndex(std::size_t value) {
        Utf8FormatArgument result;
        result.listIndex = value;
        return result;
    }
};

class TextFormatter;
static bool TextTranslates(const TextFormatter* formatter);
static void SwapTexts(String** in, String** out);
static unsigned int Hash(std::string_view bytes);

class TextFormatter {
public:
    int m_language = LANGUAGE_ENGLISH_US;
    StringTable* m_stringTable = nullptr;
    int m_outputSize = 0;
    char* m_output = nullptr;
    char m_tokenPrefix = '@';
    String m_format;
    String m_text;
    std::vector<std::string> m_pauseMenuValues;
    unsigned int m_hookCalls = 0;

    bool FormatUtf8Literal(std::string_view source, Utf8Text* output) const;
    bool FormatUtf8(std::string_view source,
                    const std::vector<Utf8FormatArgument>& arguments,
                    Utf8Text* output) const {
        if (output == nullptr || source != "@PAUSEMENU" || arguments.size() != 1 ||
            arguments[0].kind != Utf8FormatArgument::ListIndexKind ||
            arguments[0].listIndex >= m_pauseMenuValues.size()) return false;
        const std::string& value = m_pauseMenuValues[arguments[0].listIndex];
        if (m_language != LANGUAGE_ENGLISH_US && m_stringTable != nullptr) {
            Utf8Text translated;
            if (m_stringTable->LookupUtf8(Hash(value), &translated)) {
                *output = translated;
                return true;
            }
        }
        return Utf8Text::TryCreate(value, *output);
    }

    char* SetText(const char* format, ...);
    char* AppendText(const char* format, ...);
    char* FormatV(const char* format, va_list args, bool append);
    void ExpandTokens(String** in, String** out, va_list args);
    void Translate(String** in, String** out);
    void ResolvePlaceholders(String** in, String** out);
    virtual void OnTextFormatted(String*) {}
};

__PIRATE_ENUM__
__PIRATE_WORDS__
__PLAIN_WORDS__

class PiratesTextFormatter : public TextFormatter {
public:
    void OnTextFormatted(String* text) override {
        ++m_hookCalls;
        __PIRATE_HOOK_BODY__
    }
};

PiratesTextFormatter g_textFormatter;
StringTable* g_pStringTable = nullptr;
char g_strBuffer[__G_STR_BUFFER_CAPACITY__] = {};

static bool TextTranslates(const TextFormatter* formatter) {
    return g_pStringTable != nullptr && formatter->m_language != LANGUAGE_ENGLISH_US;
}

static void SwapTexts(String** in, String** out) {
    String* temporary = *in;
    *in = *out;
    *out = temporary;
}

void TextFormatter::ExpandTokens(String** in, String** out, va_list args) {
    // Ordinary literals use the production no-token branch. PAUSEMENU writes
    // its expanded value into the output buffer, as the production token path does.
    if ((*in)->m_storage == "@PAUSEMENU") {
        const int index = va_arg(args, int);
        if (index >= 0 && static_cast<std::size_t>(index) < m_pauseMenuValues.size()) {
            **out = m_pauseMenuValues[static_cast<std::size_t>(index)];
        } else {
            **out = "";
        }
        return;
    }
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

__SET_OPTION_PAUSEMENU__

__RESOLUTION_PROMPT__

static void TestEveryOptionInput(const StringTable& tableTemplate) {
    g_bTalkLikeAPirateDay = false;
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
            ResetBuffer();
        g_textFormatter.SetText(input);
        const std::string legacyRussian = FromCp1251(g_strBuffer);

        ResetBuffer();
        SetOptionText(input);
        const std::string utf8Russian(g_strBuffer);
        if (utf8Russian != legacyRussian) {
            std::printf("diagnostic RU parity input=[%s] expectedBytes=%zu actualBytes=%zu expected=[%s] actual=[%s]\\n",
                        input, legacyRussian.size(), utf8Russian.size(),
                        legacyRussian.c_str(), utf8Russian.c_str());
        }
        Check(utf8Russian == legacyRussian,
              "each migrated OptionsMenu source matches decoded legacy Russian output");
    }
}

static void TestLegacyOutputBufferContract() {
    g_textFormatter.m_language = LANGUAGE_ENGLISH_US;
    g_textFormatter.m_stringTable = nullptr;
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
    g_textFormatter.m_tokenPrefix = '@';

    const char* pirateInput = "Video settings control the display mode.";
    g_textFormatter.m_language = LANGUAGE_ENGLISH_US;
    g_bTalkLikeAPirateDay = true;
    g_textFormatter.m_hookCalls = 0;
    ResetBuffer();
    g_textFormatter.SetText(pirateInput);
    const std::string legacyPirate(g_strBuffer);
    Check(g_textFormatter.m_hookCalls == 1,
          "legacy FormatV invokes the production pirate-day hook once");
    ResetBuffer();
    g_textFormatter.m_hookCalls = 0;
    SetOptionText(pirateInput);
    Check(std::string(g_strBuffer) == legacyPirate &&
          std::string(g_strBuffer).find("Ahoy! ") == 0,
          "OptionsMenu adapter preserves the real pirate-day decoration");
    Check(g_textFormatter.m_hookCalls == 1,
          "UTF-8 adapter invokes the production pirate-day hook once");

    const char* canadianInput = "The screen size changes after a restart";
    g_bTalkLikeAPirateDay = false;
    g_textFormatter.m_language = LANGUAGE_ENGLISH_CANADA;
    ResetBuffer();
    g_textFormatter.SetText(canadianInput);
    const std::string legacyCanadian(g_strBuffer);
    ResetBuffer();
    SetOptionText(canadianInput);
    Check(std::string(g_strBuffer) == legacyCanadian &&
          std::string(g_strBuffer).size() >= 5 &&
          std::string(g_strBuffer).substr(std::string(g_strBuffer).size() - 5) == ", eh?",
          "OptionsMenu adapter preserves the real Canadian-English decoration at language ID 9");

    g_textFormatter.m_language = LANGUAGE_ENGLISH_US;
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
    g_bTalkLikeAPirateDay = false;
    ResetBuffer();
    g_textFormatter.SetText(longInput.c_str());
    const std::string legacyTruncated(g_strBuffer);
    ResetBuffer();
    SetOptionText(longInput.c_str());
    Check(std::string(g_strBuffer) == legacyTruncated,
          "undersized g_strBuffer falls back to legacy truncation without partial UTF-8 publication");

    const char* nonAscii = "Настройка";
    g_textFormatter.m_language = LANGUAGE_RUSSIAN;
    ResetBuffer();
    g_textFormatter.SetText(nonAscii);
    const std::string legacyNonAscii(g_strBuffer);
    ResetBuffer();
    g_textFormatter.m_hookCalls = 0;
    SetOptionText(nonAscii);
    Check(std::string(g_strBuffer) == legacyNonAscii,
          "non-ASCII source dispatch keeps the validated UTF-8 bytes intact");
    Check(g_textFormatter.m_hookCalls == 1,
          "Russian UTF-8 output still invokes the production hook exactly once");
}
static void TestPauseMenuAdapterParity() {
    static const char* const entries[] = {
        "Ignore", "Status", "Fleet Status", "Personal Status",
        "Captain's Log", "Treasure Map", "World Map", "Top 10 Pirates",
        "Pirate-O-Pedia", "System Options", "Load/Save", "Ignore",
        "Return To Game", "Ignore", "Ignore",
    };
    StringTable table;
    g_textFormatter.m_pauseMenuValues.assign(entries, entries + sizeof(entries) / sizeof(entries[0]));
    g_textFormatter.m_stringTable = &table;
    g_pStringTable = &table;
    g_textFormatter.m_tokenPrefix = '@';
    g_bTalkLikeAPirateDay = false;

    g_textFormatter.m_language = LANGUAGE_ENGLISH_US;
    ResetBuffer();
    g_textFormatter.SetText("@PAUSEMENU", 9);
    const std::string legacyEnglish(g_strBuffer);
    ResetBuffer();
    SetOptionPauseMenuText(9);
    Check(std::string(g_strBuffer) == legacyEnglish &&
          std::string(g_strBuffer) == "System Options",
          "OptionsMenu PAUSEMENU adapter matches legacy English expansion");

    table.Clear();
    PutTranslation(table, "System Options", "Системные настройки");
    g_textFormatter.m_language = LANGUAGE_RUSSIAN;
    ResetBuffer();
    g_textFormatter.SetText("@PAUSEMENU", 9);
    const std::string legacyRussian = FromCp1251(g_strBuffer);
    ResetBuffer();
    SetOptionPauseMenuText(9);
    Check(std::string(g_strBuffer) == legacyRussian &&
          std::string(g_strBuffer) == "Системные настройки",
          "OptionsMenu PAUSEMENU adapter matches decoded legacy Russian output");

    table.m_isUtf8Catalogue = false;
    ResetBuffer();
    g_textFormatter.SetText("@PAUSEMENU", 9);
    const std::string legacyCatalogueBytes(g_strBuffer);
    ResetBuffer();
    SetOptionPauseMenuText(9);
    Check(std::string(g_strBuffer) == legacyCatalogueBytes,
          "OptionsMenu PAUSEMENU adapter falls back for legacy STBL catalogues");
}


static void TestUnicodeMessageBoxHotkeys() {
    Check(IsMessageBoxOptionKey(TextInput::EncodeKey(U'в')),
          "tagged Cyrillic input is recognized as a message-box option key");
    Check(MessageBoxOptionStartsWithKey("Возврат", TextInput::EncodeKey(U'в')),
          "lowercase Cyrillic input selects an uppercase UTF-8 option");
    Check(MessageBoxOptionStartsWithKey("возврат", TextInput::EncodeKey(U'В')),
          "uppercase Cyrillic input selects a lowercase UTF-8 option");
    Check(MessageBoxOptionStartsWithKey("Video", 'v'),
          "ASCII option shortcuts remain case-insensitive");
    Check(!IsMessageBoxOptionKey(INPUT_KEY_VIRTUAL + 1),
          "virtual navigation keys are not treated as option-letter shortcuts");
}

static void TestRussianGameplayFixListUtf8Chain() {
    StringTable table;
    const char* source = "Gameplay Fixes (Off: as the original)\n";
    const std::string russianHeading = "Исправления игры (выключено: как в оригинале)\n";
    PutTranslation(table, source, russianHeading);
    g_textFormatter.m_language = LANGUAGE_RUSSIAN;
    g_textFormatter.m_stringTable = &table;
    g_pStringTable = &table;
    g_bTalkLikeAPirateDay = false;
    ResetBuffer();
    SetOptionText(source);
    for (const char* label : kGameplayFixLabels) {
        std::strcat(g_strBuffer, " ");
        std::strcat(g_strBuffer, label);
        std::strcat(g_strBuffer, ": On\n");
    }

    const std::string combined(g_strBuffer);
    Check(Utf8::IsValid(combined),
          "Russian heading plus real GetFixLabel values stays valid UTF-8 after strcat");
    const std::string wrapped = Utf8WordWrap(combined, 120);
    Check(Utf8::IsValid(wrapped),
          "WordWrap preserves the Russian gameplay-fix dialogue as valid UTF-8");

    std::size_t optionLines = 0;
    std::size_t start = 0;
    while (start < wrapped.size()) {
        const std::size_t end = wrapped.find('\n', start);
        const std::size_t length = (end == std::string::npos ? wrapped.size() : end) - start;
        if (length != 0 && wrapped[start] == ' ') {
            ++optionLines;
        }
        if (end == std::string::npos) {
            break;
        }
        start = end + 1;
    }
    Check(optionLines == sizeof(kGameplayFixLabels) / sizeof(kGameplayFixLabels[0]),
          "ShowMessageBox still receives every gameplay-fix label as its own option line");
    Check(wrapped.find(russianHeading) == 0,
          "the translated UTF-8 title survives the complete strcat and WordWrap chain");
    for (const char* label : kGameplayFixLabels) {
        Check(wrapped.find(label) != std::string::npos,
              "every production gameplay-fix label survives the UTF-8 dialogue chain");
    }
}

static void TestEmbeddedNulIsRejectedBeforeStringBridge() {
    const std::string bytes("left\0right", 10);
    Utf8Text text;
    Check(!Utf8Text::TryCreate(std::string_view(bytes.data(), bytes.size()), text),
          "Utf8Text rejects embedded U+0000 before it can reach the C-string bridge");
    Check(text.Bytes().empty(),
          "failed UTF-8 construction leaves its output unchanged");
}

static void TestOverCapacityRussianFallback() {
    StringTable table;
    const char* source = "Water Detail";
    std::string longRussian;
    for (int i = 0; i < 2200; ++i) {
        longRussian += "\xD0\x96";
    }
    Check(longRussian.size() > sizeof(g_strBuffer) - 1,
          "Russian UTF-8 fixture exceeds the real game output capacity");
    Check(ToCp1251(longRussian).size() < sizeof(g_strBuffer) - 1,
          "legacy CP1251 projection fits in the same game output buffer");
    PutTranslation(table, source, longRussian);
    g_textFormatter.m_language = LANGUAGE_RUSSIAN;
    g_textFormatter.m_stringTable = &table;
    g_pStringTable = &table;
    g_textFormatter.m_tokenPrefix = '@';
    g_bTalkLikeAPirateDay = false;

    ResetBuffer();
    g_textFormatter.SetText(source);
    const std::string legacyBytes(g_strBuffer);
    ResetBuffer();
    SetOptionText(source);
    Check(std::string(g_strBuffer) == legacyBytes,
          "over-capacity Russian UTF-8 output restarts through legacy CP1251 formatting");
    Check(legacyBytes.size() == 2200,
          "legacy fallback retains the complete CP1251 translation");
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
    TestPauseMenuAdapterParity();
    TestUnicodeMessageBoxHotkeys();
    TestRussianGameplayFixListUtf8Chain();
    TestEmbeddedNulIsRejectedBeforeStringBridge();
    TestOverCapacityRussianFallback();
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
        message_box_source = (ROOT / "src/ui/MessageBox.cpp").read_text(encoding="utf-8")
        text_wrap_source = (ROOT / "src/core/TextWrap.cpp").read_text(encoding="utf-8")
        winmain_source = (ROOT / "src/platform/WinMain.cpp").read_text(encoding="utf-8")
        gameplay_fix_labels = re.findall(
            r"""^\s*\{FIX_[A-Za-z0-9_]+,\s*"[^"]+",\s*"([^"]+)"\},\s*$""",
            winmain_source,
            re.MULTILINE,
        )
        if len(gameplay_fix_labels) != 27 or any(not label.isascii() for label in gameplay_fix_labels):
            raise AssertionError("GetFixLabel's current production table must have 27 ASCII labels")

        formatter_source = (ROOT / "src/core/TextFormat.cpp").read_text(encoding="utf-8")
        table_source = (ROOT / "src/core/StringTable.cpp").read_text(encoding="utf-8")
        globals_cpp = (ROOT / "src/game/GameGlobals.cpp").read_text(encoding="utf-8")
        globals_header = (ROOT / "src/game/GameGlobals.h").read_text(encoding="utf-8")

        cpp_buffer_size = re.search(r"\bchar\s+g_strBuffer\[(\d+)\]\s*;", globals_cpp)
        header_buffer_size = re.search(r"\bextern\s+char\s+g_strBuffer\[(\d+)\]\s*;", globals_header)
        if cpp_buffer_size is None or header_buffer_size is None:
            raise AssertionError("production g_strBuffer declaration was not found")
        if cpp_buffer_size.group(1) != header_buffer_size.group(1):
            raise AssertionError("GameGlobals.cpp and GameGlobals.h g_strBuffer sizes disagree")
        game_buffer_size = cpp_buffer_size.group(1)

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
            "__PIRATE_ENUM__": re.search(
                r"enum\s*\{\s*PIRATE_WORD_COUNT\s*=.*?\};",
                formatter_source, re.DOTALL
            ).group(0),
            "__PIRATE_WORDS__": extract_cpp_definition(
                formatter_source, "static String s_pirateWords[PIRATE_WORD_COUNT] ="
            ) + ";",
            "__PLAIN_WORDS__": extract_cpp_definition(
                formatter_source, "static String s_plainWords[PIRATE_WORD_COUNT] ="
            ) + ";",
            "__PIRATE_HOOK_BODY__": extract_cpp_definition(
                formatter_source, "void PiratesTextFormatter::OnTextFormatted(String* text)"
            ).split("{", 1)[1][:-1],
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
            "__SET_OPTION_PAUSEMENU__": extract_cpp_definition(
                cls.options_source, "static void SetOptionPauseMenuText("
            ),
            "__RESOLUTION_PROMPT__": extract_cpp_definition(
                cls.options_source, "static void SetResolutionSwitchPrompt("
            ),
            "__OPTION_INPUTS__": ",\n".join(
                "        " + json.dumps(value, ensure_ascii=False) for value in fixtures
            ),
            "__G_STR_BUFFER_CAPACITY__": game_buffer_size,
            "__MESSAGE_BOX_FOLD_HELPER__": extract_cpp_definition(
                message_box_source, "static char32_t FoldMessageBoxOptionCodePoint("
            ),
            "__MESSAGE_BOX_KEY_HELPER__": extract_cpp_definition(
                message_box_source, "static bool IsMessageBoxOptionKey("
            ) + "\n" + extract_cpp_definition(
                message_box_source, "static bool MessageBoxOptionStartsWithKey("
            ),
            "__UTF8_IS_SPACE_HELPER__": extract_cpp_definition(
                text_wrap_source, "static bool Utf8IsSpace("
            ),
            "__UTF8_IS_PUNCTUATION_HELPER__": extract_cpp_definition(
                text_wrap_source, "static bool Utf8IsPunctuation("
            ),
            "__UTF8_WORD_WRAP_HELPER__": extract_cpp_definition(
                text_wrap_source, "static std::string Utf8WordWrap("
            ),
            "__GAMEPLAY_FIX_LABELS__": ", ".join(json.dumps(label, ensure_ascii=False) for label in gameplay_fix_labels),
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
        cls.fixtures = fixtures
        cls.game_buffer_size = int(game_buffer_size)

    def test_production_linked_options_menu_ru_en_and_fallback_parity(self):
        result = subprocess.run(
            [str(self.executable)], capture_output=True, text=True, timeout=60
        )
        self.assertEqual(result.returncode, 0, result.stdout + result.stderr)
        self.assertIn("matches legacy English output", result.stdout)
        self.assertIn("matches decoded legacy Russian output", result.stdout)
        self.assertIn("ChoosePrompt <B> markup survives", result.stdout)
        self.assertIn("full legacy SetText path", result.stdout)
        self.assertIn("PAUSEMENU adapter matches legacy English expansion", result.stdout)
        self.assertIn("PAUSEMENU adapter matches decoded legacy Russian output", result.stdout)
        self.assertIn("over-capacity Russian UTF-8 output", result.stdout)
        self.assertIn("real pirate-day decoration", result.stdout)
        self.assertIn("real Canadian-English decoration", result.stdout)
        self.assertEqual(self.game_buffer_size, 4096)
        for fixture in (
            "Window", "Full Screen", "Borderless Full Screen",
            "Bilinear", "Anisotropic 16x", "MSAA 8x", "Supersampling 8x",
            "Unlimited", "240", "On", "Slower (3/4)", "Every Attack",
        ):
            self.assertIn(fixture, self.fixtures)


if __name__ == "__main__":
    unittest.main()
,
            winmain_source,
            re.MULTILINE,
        )
        if len(gameplay_fix_labels) != 27 or any(not label.isascii() for label in gameplay_fix_labels):
            raise AssertionError("GetFixLabel's current production table must have 27 ASCII labels")
        formatter_source = (ROOT / "src/core/TextFormat.cpp").read_text(encoding="utf-8")
        table_source = (ROOT / "src/core/StringTable.cpp").read_text(encoding="utf-8")
        globals_cpp = (ROOT / "src/game/GameGlobals.cpp").read_text(encoding="utf-8")
        globals_header = (ROOT / "src/game/GameGlobals.h").read_text(encoding="utf-8")

        cpp_buffer_size = re.search(r"\bchar\s+g_strBuffer\[(\d+)\]\s*;", globals_cpp)
        header_buffer_size = re.search(r"\bextern\s+char\s+g_strBuffer\[(\d+)\]\s*;", globals_header)
        if cpp_buffer_size is None or header_buffer_size is None:
            raise AssertionError("production g_strBuffer declaration was not found")
        if cpp_buffer_size.group(1) != header_buffer_size.group(1):
            raise AssertionError("GameGlobals.cpp and GameGlobals.h g_strBuffer sizes disagree")
        game_buffer_size = cpp_buffer_size.group(1)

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
            "__PIRATE_ENUM__": re.search(
                r"enum\s*\{\s*PIRATE_WORD_COUNT\s*=.*?\};",
                formatter_source, re.DOTALL
            ).group(0),
            "__PIRATE_WORDS__": extract_cpp_definition(
                formatter_source, "static String s_pirateWords[PIRATE_WORD_COUNT] ="
            ) + ";",
            "__PLAIN_WORDS__": extract_cpp_definition(
                formatter_source, "static String s_plainWords[PIRATE_WORD_COUNT] ="
            ) + ";",
            "__PIRATE_HOOK_BODY__": extract_cpp_definition(
                formatter_source, "void PiratesTextFormatter::OnTextFormatted(String* text)"
            ).split("{", 1)[1][:-1],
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
            "__SET_OPTION_PAUSEMENU__": extract_cpp_definition(
                cls.options_source, "static void SetOptionPauseMenuText("
            ),
            "__RESOLUTION_PROMPT__": extract_cpp_definition(
                cls.options_source, "static void SetResolutionSwitchPrompt("
            ),
            "__OPTION_INPUTS__": ",\n".join(
                "        " + json.dumps(value, ensure_ascii=False) for value in fixtures
            ),
            "__G_STR_BUFFER_CAPACITY__": game_buffer_size,
            "__MESSAGE_BOX_FOLD_HELPER__": extract_cpp_definition(
                message_box_source, "static char32_t FoldMessageBoxOptionCodePoint("
            ),
            "__MESSAGE_BOX_KEY_HELPER__": extract_cpp_definition(
                message_box_source, "static bool IsMessageBoxOptionKey("
            ) + "\n" + extract_cpp_definition(
                message_box_source, "static bool MessageBoxOptionStartsWithKey("
            ),
            "__UTF8_IS_SPACE_HELPER__": extract_cpp_definition(
                text_wrap_source, "static bool Utf8IsSpace("
            ),
            "__UTF8_IS_PUNCTUATION_HELPER__": extract_cpp_definition(
                text_wrap_source, "static bool Utf8IsPunctuation("
            ),
            "__UTF8_WORD_WRAP_HELPER__": extract_cpp_definition(
                text_wrap_source, "static std::string Utf8WordWrap("
            ),
            "__GAMEPLAY_FIX_LABELS__": "\"Land battle: sighting range\", \"Land battle: steps into rocks\", \"Land battle: defender paths\", \"Sea battle: merchant escorts\", \"Fleeing traders steer away\", \"Random ship upgrades\", \"Crew overflow between ships\", \"Fleet speed warning\", \"Closest villain quest\", \"Surf sound distance\", \"Landing party steps back\", \"Inland treasure temples\", \"Indian artifacts\", \"Movement near due N, E, S, W\", \"Town population past 51,000\", \"Garrison overflow\", \"Morale when offered a division\", \"Dutch rutter: some settlements\", \"Pledge allegiance at a tie\", \"Dance: judged on heard beat\", \"Dance: next step before beat\", \"Dance: even flourish window\", \"Attack towns you handed over\", \"Land battle: nation uniforms\", \"Gulls and dolphins at sea\", \"Landing on Barbados\", \"Landing on small islands\"",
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
        cls.fixtures = fixtures
        cls.game_buffer_size = int(game_buffer_size)
        if len(labels) != 27 or any(not label.isascii() for label in labels):
            raise AssertionError("GetFixLabel must keep its current labels ASCII until it has explicit UTF-8 data")

    def test_production_linked_options_menu_ru_en_and_fallback_parity(self):
        result = subprocess.run(
            [str(self.executable)], capture_output=True, text=True, timeout=60
        )
        self.assertEqual(result.returncode, 0, result.stdout + result.stderr)
        self.assertIn("matches legacy English output", result.stdout)
        self.assertIn("matches decoded legacy Russian output", result.stdout)
        self.assertIn("ChoosePrompt <B> markup survives", result.stdout)
        self.assertIn("full legacy SetText path", result.stdout)
        self.assertIn("PAUSEMENU adapter matches legacy English expansion", result.stdout)
        self.assertIn("PAUSEMENU adapter matches decoded legacy Russian output", result.stdout)
        self.assertIn("over-capacity Russian UTF-8 output", result.stdout)
        self.assertIn("real pirate-day decoration", result.stdout)
        self.assertIn("real Canadian-English decoration", result.stdout)
        self.assertEqual(self.game_buffer_size, 4096)
        for fixture in (
            "Window", "Full Screen", "Borderless Full Screen",
            "Bilinear", "Anisotropic 16x", "MSAA 8x", "Supersampling 8x",
            "Unlimited", "240", "On", "Slower (3/4)", "Every Attack",
        ):
            self.assertIn(fixture, self.fixtures)


if __name__ == "__main__":
    unittest.main()
