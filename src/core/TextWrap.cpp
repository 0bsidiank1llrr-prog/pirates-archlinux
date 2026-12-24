#include "core/TextWrap.h"

#include <string.h>

#ifdef PIRATES_MODERN
#include <cctype>
#include <string>
#include <string_view>
#include <vector>
#include "core/Utf8.h"
#endif

#include "core/String.h"
#include "game/GameGlobals.h"
#include "render/HudDraw.h"

static const char s_ellipsis = '\x85';

#ifdef PIRATES_MODERN
static bool IsUtf8MultibyteText(const char* text) {
    if (text == NULL) {
        return false;
    }
    const std::string_view view(text);
    bool hasMultibyte = false;
    for (unsigned char byte : view) {
        hasMultibyte = hasMultibyte || byte >= 0x80;
    }
    return hasMultibyte && Utf8::IsValid(view);
}

static size_t Utf8PrefixByteLength(std::string_view text, size_t maximumBytes) {
    size_t offset = 0;
    while (offset < text.size()) {
        char32_t codePoint = 0;
        size_t nextOffset = 0;
        if (Utf8::DecodeNext(text, offset, codePoint, nextOffset) != Utf8::DecodeStatus::Success ||
            nextOffset > maximumBytes) {
            break;
        }
        offset = nextOffset;
    }
    return offset;
}

static bool Utf8IsSpace(char32_t codePoint) {
    return codePoint <= 0xff && std::isspace(static_cast<unsigned char>(codePoint)) != 0;
}

static bool Utf8IsPunctuation(char32_t codePoint) {
    return codePoint <= 0xff && std::ispunct(static_cast<unsigned char>(codePoint)) != 0;
}

// Mirrors String::WordWrap's whitespace normalization and break preference,
// with all positions measured in Unicode code points rather than UTF-8 bytes.
static std::string Utf8WordWrap(std::string_view input, int width) {
    std::vector<char32_t> text;
    text.reserve(input.size());
    for (size_t offset = 0; offset < input.size();) {
        char32_t codePoint = 0;
        size_t nextOffset = 0;
        if (Utf8::DecodeNext(input, offset, codePoint, nextOffset) != Utf8::DecodeStatus::Success) {
            return std::string(input);
        }
        text.push_back(codePoint == '\t' ? ' ' : codePoint);
        offset = nextOffset;
    }

    while (!text.empty() && text.front() == ' ') {
        text.erase(text.begin());
    }
    while (!text.empty() && text.back() == ' ') {
        text.pop_back();
    }
    std::vector<char32_t> collapsed;
    collapsed.reserve(text.size());
    for (char32_t codePoint : text) {
        if (codePoint != ' ' || collapsed.empty() || collapsed.back() != ' ') {
            collapsed.push_back(codePoint);
        }
    }
    text.swap(collapsed);

    if (width > 0) {
        int lineStart = 0;
        const int length = static_cast<int>(text.size());
        while (lineStart < length) {
            int newline = -1;
            for (int i = lineStart; i < length; ++i) {
                if (text[static_cast<size_t>(i)] == '\n') {
                    newline = i;
                    break;
                }
            }
            if (newline >= 0 && newline < lineStart + width) {
                lineStart = newline + 1;
                continue;
            }

            const int limit = lineStart + width;
            int pos = limit;
            if (pos >= length) {
                pos = length - 1;
            }
            if (pos < limit) {
                lineStart = pos + 1;
                continue;
            }

            bool firstTry = true;
            int brk = -1;
            do {
                brk = -1;
                for (int i = 0; i < pos && i < length; ++i) {
                    if (text[static_cast<size_t>(i)] == ' ') {
                        brk = i;
                    }
                }
                if (brk >= 0) {
                    if (brk > lineStart) {
                        const char32_t next = brk + 1 < length ? text[static_cast<size_t>(brk + 1)] : 0;
                        const char32_t afterNext = brk + 2 < length ? text[static_cast<size_t>(brk + 2)] : 0;
                        if (!Utf8IsPunctuation(next) || (afterNext != 0 && !Utf8IsSpace(afterNext))) {
                            text[static_cast<size_t>(brk)] = '\n';
                            continue;
                        }
                        if (firstTry) {
                            firstTry = false;
                            --pos;
                            continue;
                        }
                        firstTry = true;
                        ++pos;
                    } else if (!firstTry) {
                        firstTry = true;
                        ++pos;
                    }
                }

                int found = pos + 1;
                while (found < length && text[static_cast<size_t>(found)] != ' ' &&
                       text[static_cast<size_t>(found)] != '\n') {
                    ++found;
                }
                brk = found < length ? found : -1;
                pos = brk;
                if (brk < 0) {
                    break;
                }
            } while (text[static_cast<size_t>(brk)] != '\n');

            if (brk < 0) {
                lineStart = length;
            } else {
                lineStart = brk + 1;
            }
        }
    }

    std::string result;
    result.reserve(input.size() + text.size() / 8);
    for (char32_t codePoint : text) {
        Utf8::Encode(codePoint, result);
    }
    return result;
}
#endif

static void CopyToGameTextBuffer(const char* text) {
    if (text == NULL) text = "";
    size_t length = strlen(text);
    if (length >= sizeof(g_strBuffer)) {
#ifdef PIRATES_MODERN
        const std::string_view view(text, length);
        length = IsUtf8MultibyteText(text) ? Utf8PrefixByteLength(view, sizeof(g_strBuffer) - 1)
                                           : sizeof(g_strBuffer) - 1;
#else
        length = sizeof(g_strBuffer) - 1;
#endif
    }
    memmove(g_strBuffer, text, length);
    g_strBuffer[length] = '\0';
}

int WordWrap(int width, int indent) {
#ifdef PIRATES_MODERN
    if (IsUtf8MultibyteText(g_strBuffer)) {
        std::string text(g_strBuffer);
        std::string tail;
        const size_t tailStart = text.find("\n ");
        if (tailStart != std::string::npos) {
            tail.assign(text, tailStart, std::string::npos);
            text.resize(tailStart);
        }

        text = Utf8WordWrap(text, width);
        if (indent > 0) {
            const size_t newline = text.find('\n');
            if (newline != std::string::npos) {
                const size_t restStart = newline + 1;
                std::string rest = text.substr(restStart);
                if (!rest.empty()) {
                    for (char& byte : rest) {
                        if (byte == '\n') {
                            byte = ' ';
                        }
                    }
                    rest = Utf8WordWrap(rest, width - indent);
                    text.resize(restStart);
                    text += rest;

                    const std::string margin = "\n" + std::string(static_cast<size_t>(indent), ' ');
                    std::string indented;
                    indented.reserve(text.size() + static_cast<size_t>(indent) * 4);
                    for (char byte : text) {
                        if (byte == '\n') {
                            indented += margin;
                        } else {
                            indented.push_back(byte);
                        }
                    }
                    text.swap(indented);
                    while (!text.empty() && text.back() == ' ') {
                        text.pop_back();
                    }
                }
            }
        }

        text += tail;
        for (char& byte : text) {
            if (byte == '_') {
                byte = ' ';
            }
        }
        CopyToGameTextBuffer(text.c_str());
        int lines = 0;
        if (g_strBuffer[0] != '\0') {
            lines = 1;
            for (const char* p = g_strBuffer; *p != '\0'; ++p) {
                if (*p == '\n') ++lines;
            }
        }
        return lines;
    }
#endif

    String text;
    String tail;
    text = g_strBuffer;
    int tailStart = text.Find("\n ");
    if (tailStart >= 0) {
        tail = text.Mid(tailStart, text.Length() - tailStart);
        text = text.Left(tailStart);
    }
    text.WordWrap(width);
    if (indent > 0) {
        int newline = text.Find('\n');
        if (newline >= 0) {
            int restStart = newline + 1;
            String rest;
            rest = text.Mid(restStart, text.Length() - restStart);
            if (rest.Length() != 0) {
                for (char* p = rest.m_chars; p < rest.m_chars + rest.Length(); p++) {
                    if (*p == '\n') {
                        *p = ' ';
                    }
                }
                rest.WordWrap(width - indent);
                text = text.Left(restStart);
                text += rest;
                String margin(' ', indent);
                margin.Insert(0, '\n');
                text.Replace("\n", margin.m_chars);
                text.TrimEnd(' ');
            }
        }
    }
    text += tail;
    for (char* p = text.m_chars; p < text.m_chars + text.Length(); p++) {
        if (*p == '_') {
            *p = ' ';
        }
    }
    CopyToGameTextBuffer(text.m_chars);
    int lines = 0;
    if (g_strBuffer[0] != '\0') {
        lines = 1;
        for (const char* p = g_strBuffer; *p != '\0'; ++p) {
            if (*p == '\n') ++lines;
        }
    }
    return lines;
}

bool TruncateTextToLine(int width) {
    bool truncated = false;
#ifdef PIRATES_MODERN
    const bool utf8Text = IsUtf8MultibyteText(g_strBuffer);
#endif
    if (WordWrap(width, 0) > 0) {
#ifdef PIRATES_MODERN
        if (utf8Text) {
            std::string text(g_strBuffer);
            const size_t newline = text.find('\n');
            if (newline != std::string::npos) {
                size_t firstLineCharacters = 0;
                Utf8::CountCodePoints(std::string_view(text).substr(0, newline), firstLineCharacters);
                if (width >= 0 && firstLineCharacters <= static_cast<size_t>(width)) {
                    text.resize(newline);
                    text += "\xe2\x80\xa6";
                    CopyToGameTextBuffer(text.c_str());
                    return true;
                }
            }

            size_t characters = 0;
            Utf8::CountCodePoints(text, characters);
            if (width < 0 || characters > static_cast<size_t>(width)) {
                const size_t keepCharacters = width > 0 ? static_cast<size_t>(width - 1) : 0;
                size_t byteOffset = 0;
                if (Utf8::ByteOffsetForCodePoint(text, keepCharacters, byteOffset)) {
                    text.resize(byteOffset);
                } else {
                    text.clear();
                }
                text += "\xe2\x80\xa6";
                CopyToGameTextBuffer(text.c_str());
                return true;
            }
            return false;
        }
#endif
        String text(g_strBuffer);
        int newline = text.Find('\n');
        if (newline >= 0 && newline <= width) {
            text = text.Left(newline);
            text.AppendChar(s_ellipsis);
            CopyToGameTextBuffer(text.m_chars);
            truncated = true;
        } else if (text.Length() > width) {
            text = text.Left(width - 1);
            text.AppendChar(s_ellipsis);
            CopyToGameTextBuffer(text.m_chars);
            truncated = true;
        }
    }
    return truncated;
}

int WordWrapToThreeLines(int width) {
    char saved[sizeof(g_strBuffer)];
    memmove(saved, g_strBuffer, sizeof(saved));
    int lines = WordWrap(width, 0);
    if (lines > 3) {
        int maxWidth = g_hudWidth * 7 / 8;
        while ((int)MeasureTextScaled(NULL, g_strBuffer) < maxWidth && lines > 3) {
            memmove(g_strBuffer, saved, sizeof(saved));
            width += 2;
            lines = WordWrap(width, 0);
        }
    }
    return lines;
}

bool TruncateTextToWidth(int maxWidth, FFont* font) {
#ifdef PIRATES_MODERN
    const bool utf8Text = IsUtf8MultibyteText(g_strBuffer);
#endif
    bool truncated = TruncateTextToLine(maxWidth);
    if ((int)MeasureTextScaled(font, g_strBuffer) <= maxWidth) {
        return truncated;
    }
#ifdef PIRATES_MODERN
    if (utf8Text) {
        static const char ellipsis[] = "\xe2\x80\xa6";
        std::string text(g_strBuffer);
        while (text.size() >= sizeof(ellipsis) - 1 &&
               text.compare(text.size() - (sizeof(ellipsis) - 1), sizeof(ellipsis) - 1, ellipsis) == 0) {
            text.resize(text.size() - (sizeof(ellipsis) - 1));
        }
        const int ellipsisWidth = (int)MeasureTextScaled(font, ellipsis);
        while (!text.empty()) {
            if (ellipsisWidth + (int)MeasureTextScaled(font, text.c_str()) <= maxWidth) {
                break;
            }
            size_t characters = 0;
            if (!Utf8::CountCodePoints(text, characters) || characters == 0) {
                text.clear();
                break;
            }
            size_t byteOffset = 0;
            if (!Utf8::ByteOffsetForCodePoint(text, characters - 1, byteOffset)) {
                text.clear();
                break;
            }
            text.resize(byteOffset);
        }
        text += ellipsis;
        CopyToGameTextBuffer(text.c_str());
        return true;
    }
#endif
    String text(g_strBuffer);
    text.TrimEnd(s_ellipsis);
    int ellipsisWidth = (int)MeasureTextScaled(font, "\x85");
    while (text.Length() != 0) {
        if (ellipsisWidth + (int)MeasureTextScaled(font, text.m_chars) <= maxWidth) {
            break;
        }
        text.Delete(text.Length() - 1, 1);
    }
    text.AppendChar(s_ellipsis);
    CopyToGameTextBuffer(text.m_chars);
    return true;
}
