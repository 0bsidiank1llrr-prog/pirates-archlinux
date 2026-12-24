#pragma once

#include "core/Cp1251.h"
#include "core/Utf8.h"

#include <cstddef>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace NameTableText {

// The reconstructed game's NameRecord/String fields remain byte-oriented. Modern name tables
// arrive as UTF-8, so project each line into CP1251 only when the mapping is exact and reversible.
// This is not a replacement or transliteration path: an unsupported scalar rejects the document.
inline bool Utf8ToLegacyCp1251(std::string_view input, std::string& output) {
    std::string converted;
    converted.reserve(input.size());

    std::size_t offset = 0;
    while (offset < input.size()) {
        char32_t codePoint = 0;
        std::size_t nextOffset = 0;
        if (Utf8::DecodeNext(input, offset, codePoint, nextOffset) != Utf8::DecodeStatus::Success ||
            Utf8::IsTextControl(codePoint)) {
            return false;
        }

        unsigned char byte = 0;
        char32_t roundTrip = 0;
        if (!Cp1251::EncodeCodePoint(codePoint, &byte) ||
            !Cp1251::DecodeByte(byte, &roundTrip) || roundTrip != codePoint) {
            return false;
        }
        converted.push_back(static_cast<char>(byte));
        offset = nextOffset;
    }

    output.swap(converted);
    return true;
}

// Split a BOM-free UTF-8 asset on CR/LF boundaries and preserve every non-terminator line,
// including blank lines and the original order. Output is unchanged if any line cannot be mapped.
inline bool DecodeUtf8Lines(std::string_view document, std::vector<std::string>& output) {
    std::vector<std::string> lines;
    std::size_t lineStart = 0;

    while (lineStart < document.size()) {
        std::size_t lineEnd = lineStart;
        while (lineEnd < document.size() && document[lineEnd] != '\r' && document[lineEnd] != '\n') {
            ++lineEnd;
        }

        std::string line;
        if (!Utf8ToLegacyCp1251(document.substr(lineStart, lineEnd - lineStart), line)) {
            return false;
        }
        lines.push_back(std::move(line));

        if (lineEnd == document.size()) {
            lineStart = lineEnd;
        } else {
            if (document[lineEnd] == '\r' && lineEnd + 1 < document.size() &&
                document[lineEnd + 1] == '\n') {
                ++lineEnd;
            }
            lineStart = lineEnd + 1;
        }
    }

    output.swap(lines);
    return true;
}

} // namespace NameTableText
