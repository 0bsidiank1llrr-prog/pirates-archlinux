#include "core/P64xUtf8Names.h"

#include <cassert>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <span>
#include <string>
#include <vector>

namespace {
using namespace P64xUtf8Names;

std::uint16_t Get16(const std::vector<std::uint8_t>& b, std::size_t p) {
    return static_cast<std::uint16_t>(b[p]) |
           static_cast<std::uint16_t>(static_cast<std::uint16_t>(b[p + 1]) << 8);
}
std::uint32_t Get32(const std::vector<std::uint8_t>& b, std::size_t p) {
    return static_cast<std::uint32_t>(b[p]) |
           (static_cast<std::uint32_t>(b[p + 1]) << 8) |
           (static_cast<std::uint32_t>(b[p + 2]) << 16) |
           (static_cast<std::uint32_t>(b[p + 3]) << 24);
}
void Put16(std::vector<std::uint8_t>& b, std::size_t p, std::uint16_t v) {
    b[p] = static_cast<std::uint8_t>(v); b[p + 1] = static_cast<std::uint8_t>(v >> 8);
}
void Put32(std::vector<std::uint8_t>& b, std::size_t p, std::uint32_t v) {
    for (unsigned i = 0; i < 4; ++i) b[p + i] = static_cast<std::uint8_t>(v >> (8 * i));
}
void FixCrc(std::vector<std::uint8_t>& b) {
    Put32(b, b.size() - 4, Crc32IsoHdlc(std::span<const std::uint8_t>(b).first(b.size() - 4)));
}
std::vector<std::size_t> EntryOffsets(const std::vector<std::uint8_t>& b) {
    std::vector<std::size_t> result;
    std::size_t p = 8;
    for (std::size_t i = 0; i < RecordCount; ++i) {
        result.push_back(p);
        p += 12 + Get32(b, p + 8);
    }
    assert(p == b.size() - 4);
    return result;
}
NameSet Sample() {
    NameSet n;
    n.player_name = "Captain Жанна Ёжик 😀";
    n.city_names[0] = "Москва";
    n.city_names[1] = "Ёлкино";
    n.city_names[2] = "e\xCC\x88"; // combining diaeresis: exact bytes must survive
    n.city_names[3] = "A\xC2\xA2\xE2\x82\xAC\xF0\x9F\x8C\x8A";
    n.city_names[4] = "ёлочка";
    n.player_ship_names[0] = "Чёрная жемчужина";
    return n;
}
void ExpectRejectUnchanged(const std::vector<std::uint8_t>& bytes) {
    NameSet out;
    out.player_name = "sentinel-player";
    out.city_names[17] = "sentinel-city";
    out.player_ship_names[4] = "sentinel-ship";
    assert(!Decode(bytes, out));
    assert(out.player_name == "sentinel-player");
    assert(out.city_names[17] == "sentinel-city");
    assert(out.player_ship_names[4] == "sentinel-ship");
}
void ExpectRejectAfterMutation(const std::vector<std::uint8_t>& original,
                               const auto& mutation, bool repair_crc = true) {
    auto bad = original;
    mutation(bad);
    if (repair_crc) FixCrc(bad);
    ExpectRejectUnchanged(bad);
}

void TestCrcAndRoundTrip() {
    constexpr char vector[] = "123456789";
    const auto crc = Crc32IsoHdlc(std::span<const std::uint8_t>(
        reinterpret_cast<const std::uint8_t*>(vector), 9));
    assert(crc == 0xCBF43926u);

    const NameSet source = Sample();
    std::vector<std::uint8_t> encoded;
    assert(Encode(source, encoded));
    assert(encoded.size() == 8 + RecordCount * 12 +
           source.player_name.size() + source.city_names[0].size() +
           source.city_names[1].size() + source.city_names[2].size() +
           source.city_names[3].size() + source.city_names[4].size() +
           source.player_ship_names[0].size() + 4);
    assert(Get16(encoded, 0) == SchemaVersion);
    assert(Get16(encoded, 2) == EncodingUtf8);
    assert(Get32(encoded, 4) == RecordCount);

    const auto offsets = EntryOffsets(encoded);
    assert(Get16(encoded, offsets[0]) == static_cast<std::uint16_t>(FieldId::PlayerName));
    assert(Get32(encoded, offsets[0] + 4) == 0);
    for (std::size_t i = 0; i < CityNameCount; ++i) {
        assert(Get16(encoded, offsets[1 + i]) == static_cast<std::uint16_t>(FieldId::CityName));
        assert(Get32(encoded, offsets[1 + i] + 4) == i);
    }
    for (std::size_t i = 0; i < PlayerShipNameCount; ++i) {
        const auto entry = offsets[1 + CityNameCount + i];
        assert(Get16(encoded, entry) == static_cast<std::uint16_t>(FieldId::PlayerShipName));
        assert(Get32(encoded, entry + 4) == i);
    }

    std::vector<std::uint8_t> encoded_again;
    assert(Encode(source, encoded_again));
    assert(encoded == encoded_again);

    NameSet decoded;
    assert(Decode(encoded, decoded));
    assert(decoded.player_name == source.player_name);
    assert(decoded.city_names == source.city_names);
    assert(decoded.player_ship_names == source.player_ship_names);
    assert(decoded.city_names[2] == "e\xCC\x88");
}

void TestEmptyAndMaximumBoundary() {
    NameSet empty;
    std::vector<std::uint8_t> bytes;
    assert(Encode(empty, bytes));
    NameSet decoded;
    assert(Decode(bytes, decoded));
    assert(decoded.player_name.empty());

    NameSet maximum;
    maximum.player_name.assign(MaxNameBytes, 'a');
    for (auto& city : maximum.city_names) city.assign(MaxNameBytes, 'b');
    for (auto& ship : maximum.player_ship_names) ship.assign(MaxNameBytes, 'c');
    assert(Encode(maximum, bytes));
    assert(bytes.size() == 141944);
    assert(bytes.size() <= MaxPayloadBytes);
    assert(Decode(bytes, decoded));

    maximum.city_names[127].push_back('x');
    const auto previous = bytes;
    assert(!Encode(maximum, bytes));
    assert(bytes == previous);
}

void TestEncodeRejectsInvalidNames() {
    NameSet n;
    std::vector<std::uint8_t> out{1, 2, 3};
    n.player_name.assign(1025, 'x');
    assert(!Encode(n, out) && out == std::vector<std::uint8_t>({1, 2, 3}));
    n.player_name = std::string("a\0b", 3);
    assert(!Encode(n, out));
    n.player_name = "\xEF\xBB\xBFname"; // UTF-8 BOM is not part of schema text
    assert(!Encode(n, out));
    n.player_name = std::string("\xC0\xAF", 2); // overlong slash
    assert(!Encode(n, out));
    n.player_name = std::string("\x80", 1); // stray continuation
    assert(!Encode(n, out));
    n.player_name = std::string("\xE2\x28\xA1", 3); // invalid continuation
    assert(!Encode(n, out));
    n.player_name = std::string("\xED\xA0\x80", 3); // surrogate U+D800
    assert(!Encode(n, out));
    n.player_name = std::string("\xF4\x90\x80\x80", 4); // > U+10FFFF
    assert(!Encode(n, out));
}

void TestHeaderAndEntryValidation() {
    NameSet n = Sample();
    std::vector<std::uint8_t> good;
    assert(Encode(n, good));
    const auto offsets = EntryOffsets(good);

    ExpectRejectAfterMutation(good, [](auto& b) { Put16(b, 0, 2); });
    ExpectRejectAfterMutation(good, [](auto& b) { Put16(b, 2, 2); });
    ExpectRejectAfterMutation(good, [](auto& b) { Put32(b, 4, 136); });
    ExpectRejectAfterMutation(good, [&](auto& b) { Put16(b, offsets[0], 99); });
    ExpectRejectAfterMutation(good, [&](auto& b) { Put16(b, offsets[0] + 2, 1); });
    ExpectRejectAfterMutation(good, [&](auto& b) { Put32(b, offsets[0] + 4, 1); });
    ExpectRejectAfterMutation(good, [&](auto& b) { Put32(b, offsets[1] + 4, 128); });
    ExpectRejectAfterMutation(good, [&](auto& b) { Put32(b, offsets[129] + 4, 8); });
    ExpectRejectAfterMutation(good, [&](auto& b) { Put32(b, offsets[0] + 8, 1025); });

    // Duplicate the player entry by relabelling city 0 as player index 0.
    ExpectRejectAfterMutation(good, [&](auto& b) {
        Put16(b, offsets[1], static_cast<std::uint16_t>(FieldId::PlayerName));
        Put32(b, offsets[1] + 4, 0);
    });
    // Missing city 127 is represented by a duplicate city 126 index.
    ExpectRejectAfterMutation(good, [&](auto& b) {
        Put32(b, offsets[128] + 4, 126);
    });
}

void TestTextValidationAndBounds() {
    NameSet n = Sample();
    n.player_name = "AB";
    std::vector<std::uint8_t> good;
    assert(Encode(n, good));
    const auto offsets = EntryOffsets(good);
    const std::size_t text = offsets[0] + 12;

    for (const std::vector<std::uint8_t>& invalid : {
             std::vector<std::uint8_t>{0},
             std::vector<std::uint8_t>{0xEF, 0xBB, 0xBF},
             std::vector<std::uint8_t>{0xC0, 0xAF},
             std::vector<std::uint8_t>{0xE2, 0x28, 0xA1},
             std::vector<std::uint8_t>{0xED, 0xA0, 0x80},
             std::vector<std::uint8_t>{0xF4, 0x90, 0x80, 0x80}}) {
        auto bad = good;
        bad.erase(bad.begin() + static_cast<std::ptrdiff_t>(text),
                  bad.begin() + static_cast<std::ptrdiff_t>(text + 2));
        bad.insert(bad.begin() + static_cast<std::ptrdiff_t>(text), invalid.begin(), invalid.end());
        Put32(bad, offsets[0] + 8, static_cast<std::uint32_t>(invalid.size()));
        FixCrc(bad);
        ExpectRejectUnchanged(bad);
    }

    ExpectRejectUnchanged(std::vector<std::uint8_t>(good.begin(), good.begin() + 7));
    auto truncated = good;
    truncated.pop_back();
    ExpectRejectUnchanged(truncated);
    ExpectRejectUnchanged(std::vector<std::uint8_t>(good.begin(), good.end() - 5));

    auto oversized = good;
    oversized.resize(MaxPayloadBytes + 1, 0);
    ExpectRejectUnchanged(oversized);

    auto bad_crc = good;
    bad_crc.back() ^= 0x80;
    ExpectRejectUnchanged(bad_crc);

    auto trailing = good;
    trailing.insert(trailing.end() - 4, 0xAA);
    FixCrc(trailing);
    ExpectRejectUnchanged(trailing);
}

} // namespace

int main() {
    TestCrcAndRoundTrip();
    TestEmptyAndMaximumBoundary();
    TestEncodeRejectsInvalidNames();
    TestHeaderAndEntryValidation();
    TestTextValidationAndBounds();
    std::cout << "P64X UTF-8 names codec tests passed\n";
    return 0;
}
