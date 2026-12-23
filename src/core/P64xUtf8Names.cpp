#include "core/P64xUtf8Names.h"

#include "core/Utf8.h"

#include <algorithm>
#include <array>
#include <limits>
#include <string_view>
#include <utility>

namespace P64xUtf8Names {
namespace {

constexpr std::size_t PayloadHeaderBytes = 8;
constexpr std::size_t EntryHeaderBytes = 12;
constexpr std::size_t CrcBytes = 4;
constexpr std::uint32_t CrcPolynomial = 0xEDB88320u;

void AppendU16(std::vector<std::uint8_t>& out, std::uint16_t value) {
    out.push_back(static_cast<std::uint8_t>(value & 0xFFu));
    out.push_back(static_cast<std::uint8_t>((value >> 8) & 0xFFu));
}

void AppendU32(std::vector<std::uint8_t>& out, std::uint32_t value) {
    for (unsigned shift = 0; shift < 32; shift += 8) {
        out.push_back(static_cast<std::uint8_t>((value >> shift) & 0xFFu));
    }
}

bool ReadU16(std::span<const std::uint8_t> bytes, std::size_t& offset,
             std::uint16_t& value) noexcept {
    if (offset > bytes.size() || bytes.size() - offset < 2) return false;
    value = static_cast<std::uint16_t>(bytes[offset]) |
            static_cast<std::uint16_t>(static_cast<std::uint16_t>(bytes[offset + 1]) << 8);
    offset += 2;
    return true;
}

bool ReadU32(std::span<const std::uint8_t> bytes, std::size_t& offset,
             std::uint32_t& value) noexcept {
    if (offset > bytes.size() || bytes.size() - offset < 4) return false;
    value = static_cast<std::uint32_t>(bytes[offset]) |
            (static_cast<std::uint32_t>(bytes[offset + 1]) << 8) |
            (static_cast<std::uint32_t>(bytes[offset + 2]) << 16) |
            (static_cast<std::uint32_t>(bytes[offset + 3]) << 24);
    offset += 4;
    return true;
}

bool ValidName(std::string_view value) noexcept {
    if (value.size() > MaxNameBytes || value.find('\0') != std::string_view::npos ||
        value.starts_with("\xEF\xBB\xBF")) {
        return false;
    }
    return Utf8::IsValid(value);
}

} // namespace

std::uint32_t Crc32IsoHdlc(std::span<const std::uint8_t> bytes) noexcept {
    std::uint32_t crc = 0xFFFFFFFFu;
    for (const std::uint8_t byte : bytes) {
        crc ^= byte;
        for (unsigned bit = 0; bit < 8; ++bit) {
            crc = (crc >> 1) ^ ((crc & 1u) ? CrcPolynomial : 0u);
        }
    }
    return crc ^ 0xFFFFFFFFu;
}

bool Encode(const NameSet& names, std::vector<std::uint8_t>& output) {
    std::array<std::string_view, RecordCount> values{};
    values[0] = names.player_name;
    for (std::size_t i = 0; i < CityNameCount; ++i) values[1 + i] = names.city_names[i];
    for (std::size_t i = 0; i < PlayerShipNameCount; ++i)
        values[1 + CityNameCount + i] = names.player_ship_names[i];

    std::size_t payload_size = PayloadHeaderBytes + CrcBytes;
    for (const std::string_view value : values) {
        if (!ValidName(value)) return false;
        if (payload_size > MaxPayloadBytes - EntryHeaderBytes) return false;
        payload_size += EntryHeaderBytes;
        if (value.size() > MaxPayloadBytes - payload_size) return false;
        payload_size += value.size();
    }
    if (payload_size > MaxPayloadBytes || payload_size > std::numeric_limits<std::uint32_t>::max())
        return false;

    std::vector<std::uint8_t> encoded;
    encoded.reserve(payload_size);
    AppendU16(encoded, SchemaVersion);
    AppendU16(encoded, EncodingUtf8);
    AppendU32(encoded, static_cast<std::uint32_t>(RecordCount));

    const auto append_entry = [&encoded](FieldId field, std::uint32_t index,
                                         std::string_view value) {
        AppendU16(encoded, static_cast<std::uint16_t>(field));
        AppendU16(encoded, 0);
        AppendU32(encoded, index);
        AppendU32(encoded, static_cast<std::uint32_t>(value.size()));
        for (const unsigned char byte : value) encoded.push_back(byte);
    };

    append_entry(FieldId::PlayerName, 0, values[0]);
    for (std::size_t i = 0; i < CityNameCount; ++i)
        append_entry(FieldId::CityName, static_cast<std::uint32_t>(i), values[1 + i]);
    for (std::size_t i = 0; i < PlayerShipNameCount; ++i)
        append_entry(FieldId::PlayerShipName, static_cast<std::uint32_t>(i),
                     values[1 + CityNameCount + i]);

    const std::uint32_t crc = Crc32IsoHdlc(encoded);
    AppendU32(encoded, crc);
    if (encoded.size() != payload_size) return false;
    output.swap(encoded);
    return true;
}

bool Decode(std::span<const std::uint8_t> payload, NameSet& output) {
    if (payload.size() > MaxPayloadBytes || payload.size() < PayloadHeaderBytes + CrcBytes)
        return false;

    std::size_t offset = 0;
    std::uint16_t version = 0;
    std::uint16_t encoding = 0;
    std::uint32_t count = 0;
    if (!ReadU16(payload, offset, version) || !ReadU16(payload, offset, encoding) ||
        !ReadU32(payload, offset, count) || version != SchemaVersion ||
        encoding != EncodingUtf8 || count != RecordCount) {
        return false;
    }

    std::array<std::string_view, RecordCount> values{};
    std::array<bool, RecordCount> seen{};
    const std::size_t crc_offset = payload.size() - CrcBytes;

    for (std::size_t record = 0; record < RecordCount; ++record) {
        std::uint16_t field = 0;
        std::uint16_t flags = 0;
        std::uint32_t index = 0;
        std::uint32_t length = 0;
        if (offset > crc_offset || crc_offset - offset < EntryHeaderBytes ||
            !ReadU16(payload.first(crc_offset), offset, field) ||
            !ReadU16(payload.first(crc_offset), offset, flags) ||
            !ReadU32(payload.first(crc_offset), offset, index) ||
            !ReadU32(payload.first(crc_offset), offset, length) || flags != 0 ||
            length > MaxNameBytes || offset > crc_offset || length > crc_offset - offset) {
            return false;
        }

        std::size_t slot = 0;
        if (field == static_cast<std::uint16_t>(FieldId::PlayerName)) {
            if (index != 0) return false;
            slot = 0;
        } else if (field == static_cast<std::uint16_t>(FieldId::CityName)) {
            if (index >= CityNameCount) return false;
            slot = 1 + index;
        } else if (field == static_cast<std::uint16_t>(FieldId::PlayerShipName)) {
            if (index >= PlayerShipNameCount) return false;
            slot = 1 + CityNameCount + index;
        } else {
            return false;
        }
        if (seen[slot]) return false;

        const auto* data = payload.data() + offset;
        const std::string_view text(reinterpret_cast<const char*>(data), length);
        if (!ValidName(text)) return false;
        values[slot] = text;
        seen[slot] = true;
        offset += length;
    }

    if (offset != crc_offset) return false;
    if (!std::all_of(seen.begin(), seen.end(), [](bool value) { return value; })) return false;

    std::size_t crc_read_offset = crc_offset;
    std::uint32_t stored_crc = 0;
    if (!ReadU32(payload, crc_read_offset, stored_crc) || crc_read_offset != payload.size() ||
        Crc32IsoHdlc(payload.first(crc_offset)) != stored_crc) {
        return false;
    }

    // Allocate/copy only after the entire wire representation has validated.
    NameSet decoded;
    decoded.player_name.assign(values[0]);
    for (std::size_t i = 0; i < CityNameCount; ++i) decoded.city_names[i].assign(values[1 + i]);
    for (std::size_t i = 0; i < PlayerShipNameCount; ++i)
        decoded.player_ship_names[i].assign(values[1 + CityNameCount + i]);
    output = std::move(decoded);
    return true;
}

} // namespace P64xUtf8Names
