#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <span>
#include <string>
#include <vector>

namespace P64xUtf8Names {

inline constexpr std::uint16_t SchemaVersion = 1;
inline constexpr std::uint16_t EncodingUtf8 = 1;
inline constexpr std::size_t PlayerNameCount = 1;
inline constexpr std::size_t CityNameCount = 128;
inline constexpr std::size_t PlayerShipNameCount = 8;
inline constexpr std::size_t RecordCount = PlayerNameCount + CityNameCount + PlayerShipNameCount;
inline constexpr std::size_t MaxNameBytes = 1024;
inline constexpr std::size_t MaxPayloadBytes = 256 * 1024;

enum class FieldId : std::uint16_t {
    PlayerName = 1,
    CityName = 2,
    PlayerShipName = 3,
};

// Standalone UTF-8 data model. Strings contain exact UTF-8 bytes; no game
// String/NameRecord types, locale conversion, or Unicode normalization apply.
struct NameSet {
    std::string player_name;
    std::array<std::string, CityNameCount> city_names{};
    std::array<std::string, PlayerShipNameCount> player_ship_names{};
};

// CRC-32/ISO-HDLC (reflected polynomial 0xEDB88320, init/xorout FFFFFFFF).
[[nodiscard]] std::uint32_t Crc32IsoHdlc(std::span<const std::uint8_t> bytes) noexcept;

// Encode schema-v1 payload bytes, including the trailing CRC. Names must be
// strict UTF-8 without embedded NUL or a leading UTF-8 BOM; bytes are preserved
// exactly (no Unicode normalization). On validation failure, output is
// unchanged. Allocation failures may propagate normally.
[[nodiscard]] bool Encode(const NameSet& names, std::vector<std::uint8_t>& output);

// Decode a complete schema-v1 payload. Names must be strict UTF-8 without
// embedded NUL or a leading UTF-8 BOM. The result is replaced only after all
// records, bounds, UTF-8 bytes, and CRC validate; on failure it is unchanged.
[[nodiscard]] bool Decode(std::span<const std::uint8_t> payload, NameSet& output);

} // namespace P64xUtf8Names
