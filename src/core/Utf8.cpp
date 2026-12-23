#include "core/Utf8.h"

#include <cstdint>

namespace Utf8 {

DecodeStatus DecodeNext(
    std::string_view input,
    std::size_t byte_offset,
    char32_t& code_point,
    std::size_t& next_byte_offset) noexcept {
    if (byte_offset == input.size()) {
        return DecodeStatus::End;
    }
    if (byte_offset > input.size()) {
        return DecodeStatus::Invalid;
    }

    const auto byte = [&input](std::size_t offset) noexcept {
        return static_cast<std::uint8_t>(
            static_cast<unsigned char>(input[offset]));
    };

    const std::uint8_t first = byte(byte_offset);
    char32_t decoded = 0;
    std::size_t length = 0;

    if (first <= 0x7F) {
        decoded = first;
        length = 1;
    } else if (first >= 0xC2 && first <= 0xDF) {
        length = 2;
    } else if (first >= 0xE0 && first <= 0xEF) {
        length = 3;
    } else if (first >= 0xF0 && first <= 0xF4) {
        length = 4;
    } else {
        return DecodeStatus::Invalid;
    }

    const std::size_t remaining = input.size() - byte_offset;
    if (remaining < length) {
        return DecodeStatus::Invalid;
    }

    if (length >= 2) {
        const std::uint8_t second = byte(byte_offset + 1);
        if ((second & 0xC0) != 0x80) {
            return DecodeStatus::Invalid;
        }

        // Exclude overlong forms, UTF-16 surrogates and values above U+10FFFF.
        if ((first == 0xE0 && second < 0xA0) ||
            (first == 0xED && second > 0x9F) ||
            (first == 0xF0 && second < 0x90) ||
            (first == 0xF4 && second > 0x8F)) {
            return DecodeStatus::Invalid;
        }

        decoded = static_cast<char32_t>(first & (length == 2 ? 0x1F : length == 3 ? 0x0F : 0x07));
        decoded = static_cast<char32_t>((decoded << 6) | (second & 0x3F));

        for (std::size_t i = 2; i < length; ++i) {
            const std::uint8_t continuation = byte(byte_offset + i);
            if ((continuation & 0xC0) != 0x80) {
                return DecodeStatus::Invalid;
            }
            decoded = static_cast<char32_t>((decoded << 6) | (continuation & 0x3F));
        }
    }

    code_point = decoded;
    next_byte_offset = byte_offset + length;
    return DecodeStatus::Success;
}

bool Encode(char32_t code_point, std::string& output) {
    if (code_point > 0x10FFFF ||
        (code_point >= 0xD800 && code_point <= 0xDFFF)) {
        return false;
    }

    char encoded[4];
    std::size_t length = 0;

    if (code_point <= 0x7F) {
        encoded[0] = static_cast<char>(code_point);
        length = 1;
    } else if (code_point <= 0x7FF) {
        encoded[0] = static_cast<char>(0xC0 | (code_point >> 6));
        encoded[1] = static_cast<char>(0x80 | (code_point & 0x3F));
        length = 2;
    } else if (code_point <= 0xFFFF) {
        encoded[0] = static_cast<char>(0xE0 | (code_point >> 12));
        encoded[1] = static_cast<char>(0x80 | ((code_point >> 6) & 0x3F));
        encoded[2] = static_cast<char>(0x80 | (code_point & 0x3F));
        length = 3;
    } else {
        encoded[0] = static_cast<char>(0xF0 | (code_point >> 18));
        encoded[1] = static_cast<char>(0x80 | ((code_point >> 12) & 0x3F));
        encoded[2] = static_cast<char>(0x80 | ((code_point >> 6) & 0x3F));
        encoded[3] = static_cast<char>(0x80 | (code_point & 0x3F));
        length = 4;
    }

    output.append(encoded, length);
    return true;
}

bool IsValid(std::string_view input) noexcept {
    std::size_t offset = 0;
    while (offset < input.size()) {
        char32_t code_point = 0;
        std::size_t next_offset = 0;
        if (DecodeNext(input, offset, code_point, next_offset) != DecodeStatus::Success) {
            return false;
        }
        offset = next_offset;
    }
    return true;
}

bool CountCodePoints(std::string_view input, std::size_t& count) noexcept {
    std::size_t offset = 0;
    std::size_t total = 0;
    while (offset < input.size()) {
        char32_t code_point = 0;
        std::size_t next_offset = 0;
        if (DecodeNext(input, offset, code_point, next_offset) != DecodeStatus::Success) {
            return false;
        }
        offset = next_offset;
        ++total;
    }
    count = total;
    return true;
}

bool ByteOffsetForCodePoint(
    std::string_view input,
    std::size_t code_point_index,
    std::size_t& byte_offset) noexcept {
    std::size_t offset = 0;
    std::size_t index = 0;

    while (index < code_point_index && offset < input.size()) {
        char32_t code_point = 0;
        std::size_t next_offset = 0;
        if (DecodeNext(input, offset, code_point, next_offset) != DecodeStatus::Success) {
            return false;
        }
        offset = next_offset;
        ++index;
    }

    if (index != code_point_index) {
        return false;
    }

    // Validate the remaining suffix too: a valid prefix does not make an
    // invalid string acceptable, even when the requested index is early.
    if (!IsValid(input.substr(offset))) {
        return false;
    }

    byte_offset = offset;
    return true;
}

} // namespace Utf8
