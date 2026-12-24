#include "platform/MovieAndGamepad.h"
#include "platform/MovieSubtitleText.h"

#include "core/Utf8.h"

#include <cctype>
#include <cstdlib>
#include <cstring>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace {

static const int s_subtitleWrapWidth = 64;
static const unsigned int s_subtitleDefaultFadeMs = 750;

int HexDigit(unsigned char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    return -1;
}

bool IsSubtitleSpace(char32_t codePoint) {
    return codePoint <= 0xFF &&
        std::isspace(static_cast<unsigned char>(codePoint)) != 0;
}

bool IsSubtitlePunctuation(char32_t codePoint) {
    return codePoint <= 0xFF &&
        std::ispunct(static_cast<unsigned char>(codePoint)) != 0;
}

std::string_view TrimSubtitleWhitespace(std::string_view text) {
    while (!text.empty() &&
           static_cast<unsigned char>(text.front()) < 0x80 &&
           std::isspace(static_cast<unsigned char>(text.front())) != 0) {
        text.remove_prefix(1);
    }
    while (!text.empty() &&
           static_cast<unsigned char>(text.back()) < 0x80 &&
           std::isspace(static_cast<unsigned char>(text.back())) != 0) {
        text.remove_suffix(1);
    }
    return text;
}

// The original String::WordWrap policy expressed in Unicode code points:
// tabs become spaces, runs of spaces collapse, and long words remain intact.
std::string WrapSubtitleUtf8(std::string_view input, int width) {
    std::vector<char32_t> text;
    text.reserve(input.size());
    for (std::size_t offset = 0; offset < input.size();) {
        char32_t codePoint = 0;
        std::size_t nextOffset = 0;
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
                if (text[static_cast<std::size_t>(i)] == '\n') {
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
                // ReverseFind(' ', pos) excludes pos itself.
                for (int i = 0; i < pos && i < length; ++i) {
                    if (text[static_cast<std::size_t>(i)] == ' ') {
                        brk = i;
                    }
                }
                if (brk >= 0) {
                    if (brk > lineStart) {
                        const char32_t next = brk + 1 < length ? text[static_cast<std::size_t>(brk + 1)] : 0;
                        const char32_t afterNext = brk + 2 < length ? text[static_cast<std::size_t>(brk + 2)] : 0;
                        if (!IsSubtitlePunctuation(next) ||
                            (afterNext != 0 && !IsSubtitleSpace(afterNext))) {
                            text[static_cast<std::size_t>(brk)] = '\n';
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
                while (found < length &&
                       text[static_cast<std::size_t>(found)] != ' ' &&
                       text[static_cast<std::size_t>(found)] != '\n') {
                    ++found;
                }
                brk = found < length ? found : -1;
                pos = brk;
                if (brk < 0) {
                    break;
                }
            } while (text[static_cast<std::size_t>(brk)] != '\n');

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
        if (!Utf8::Encode(codePoint, result)) {
            return std::string(input);
        }
    }
    return result;
}

unsigned int ParseSubtitleTime(std::string_view field) {
    const std::string value(TrimSubtitleWhitespace(field));
    const long parsed = std::strtol(value.c_str(), NULL, 10);
    return static_cast<unsigned int>(static_cast<int>(parsed));
}

} // namespace

bool IsOpeningMovieSubtitlePath(const char* moviePath) {
    if (moviePath == NULL) {
        return false;
    }
    const char* fileName = moviePath;
    const char* slash = strrchr(moviePath, '/');
    const char* backslash = strrchr(moviePath, '\\');
    if (slash != NULL && slash + 1 > fileName) {
        fileName = slash + 1;
    }
    if (backslash != NULL && backslash + 1 > fileName) {
        fileName = backslash + 1;
    }
    return std::strcmp(fileName, "PiratesOpening1.bik") == 0 ||
           std::strcmp(fileName, "PiratesOpening2.bik") == 0;
}

bool TryUnescapeMovieSubtitleLine(std::string_view escapedText, Utf8Text& output) {
    std::string unescaped;
    unescaped.reserve(escapedText.size());

    for (std::size_t i = 0; i < escapedText.size();) {
        if (escapedText[i] != '\\') {
            unescaped.push_back(escapedText[i++]);
            continue;
        }

        ++i;
        if (i >= escapedText.size()) {
            // String::Unescape drops a final, unmatched backslash.
            break;
        }

        const unsigned char escape = static_cast<unsigned char>(escapedText[i]);
        char decoded = 0;
        bool simpleEscape = true;
        switch (escape) {
        case '"': decoded = '"'; break;
        case '\'': decoded = '\''; break;
        case '?': decoded = '?'; break;
        case '\\': decoded = '\\'; break;
        case 'a': decoded = '\a'; break;
        case 'b': decoded = '\b'; break;
        case 'f': decoded = '\f'; break;
        case 'n': decoded = '\n'; break;
        case 'r': decoded = '\r'; break;
        case 't': decoded = '\t'; break;
        case 'v': decoded = '\v'; break;
        default: simpleEscape = false; break;
        }
        if (simpleEscape) {
            unescaped.push_back(decoded);
            ++i;
            continue;
        }

        if (escape >= '0' && escape <= '7') {
            unsigned int value = 0;
            while (i < escapedText.size() && escapedText[i] >= '0' && escapedText[i] <= '7') {
                value = value * 8 + static_cast<unsigned int>(escapedText[i] - '0');
                ++i;
            }
            unescaped.push_back(static_cast<char>(static_cast<unsigned char>(value)));
            continue;
        }

        if (escape == 'x') {
            ++i;
            unsigned int value = 0;
            std::size_t digits = 0;
            while (i < escapedText.size()) {
                const int digit = HexDigit(static_cast<unsigned char>(escapedText[i]));
                if (digit < 0) {
                    break;
                }
                value = value * 16 + static_cast<unsigned int>(digit);
                ++digits;
                ++i;
            }
            if (digits == 0) {
                // Match String::Unescape's handling of an empty \x escape.
                if (i < escapedText.size()) {
                    ++i;
                }
            } else {
                unescaped.push_back(static_cast<char>(static_cast<unsigned char>(value)));
            }
            continue;
        }

        // Unknown escapes stay verbatim, as they do in String::Unescape.
        unescaped.push_back('\\');
        unescaped.push_back(static_cast<char>(escape));
        ++i;
    }

    Utf8Text replacement;
    if (!Utf8Text::TryCreate(unescaped, replacement)) {
        return false;
    }
    output = std::move(replacement);
    return true;
}

Subtitle::Subtitle(const Utf8Text& line) {
    m_usesUtf8Text = true;
    m_startMs = 0;
    m_endMs = 0;
    m_fadeInMs = s_subtitleDefaultFadeMs;
    m_fadeOutMs = s_subtitleDefaultFadeMs;

    const std::string_view bytes = line.Bytes();
    std::size_t position = 0;
    const auto nextField = [&bytes, &position]() -> std::string_view {
        if (position >= bytes.size()) {
            return {};
        }
        const std::size_t comma = bytes.find(',', position);
        if (comma == std::string_view::npos) {
            const std::string_view field = bytes.substr(position);
            position = bytes.size();
            return field;
        }
        const std::string_view field = bytes.substr(position, comma - position);
        position = comma + 1;
        return field;
    };

    m_startMs = ParseSubtitleTime(nextField());
    m_endMs = ParseSubtitleTime(nextField());
    m_fadeInMs = ParseSubtitleTime(nextField());
    m_fadeOutMs = ParseSubtitleTime(nextField());

    const std::string_view body = TrimSubtitleWhitespace(bytes.substr(position));
    const std::string wrapped = WrapSubtitleUtf8(body, s_subtitleWrapWidth);
    Utf8Text::TryCreate(wrapped, m_utf8Text);
}
