#include "core/Utf8FormatBuffer.h"

#include <array>
#include <cstring>
#include <iostream>
#include <string>
#include <string_view>

static int failures = 0;

static void Check(bool condition, const char* message)
{
    std::cout << (condition ? "ok: " : "FAIL: ") << message << '\n';
    failures += !condition;
}

static Utf8Text MakeText(std::string_view bytes)
{
    Utf8Text text;
    if (!Utf8Text::TryCreate(bytes, text)) {
        std::cerr << "invalid UTF-8 test fixture\n";
        ++failures;
    }
    return text;
}

int main()
{
    const Utf8Text shipName = MakeText("Привет, капитан! <B>");
    const std::string expected(shipName.Bytes());

    std::array<char, 128> copied{};
    std::memcpy(copied.data(), "old", 4);
    Check(CopyUtf8TextToBuffer(shipName, copied.data(), copied.size()),
          "copy succeeds when the complete UTF-8 value and NUL fit");
    Check(std::string(copied.data()) == expected,
          "copy preserves every UTF-8 byte and pad markup");

    std::array<char, 128> tooSmall{};
    tooSmall.fill('X');
    const auto tooSmallBefore = tooSmall;
    Check(!CopyUtf8TextToBuffer(shipName, tooSmall.data(), expected.size()),
          "copy rejects a buffer without room for the terminator");
    Check(tooSmall == tooSmallBefore,
          "failed copy leaves every destination byte unchanged");

    std::array<char, 128> appended{};
    std::memcpy(appended.data(), "Options: ", 10);
    Check(AppendUtf8TextToBuffer(shipName, appended.data(), appended.size()),
          "append succeeds when the complete suffix and NUL fit");
    Check(std::string(appended.data()) == "Options: " + expected,
          "append preserves the existing prefix and complete UTF-8 suffix");

    std::array<char, 128> appendTooSmall{};
    std::memcpy(appendTooSmall.data(), "old", 4);
    const auto appendTooSmallBefore = appendTooSmall;
    Check(!AppendUtf8TextToBuffer(
              shipName, appendTooSmall.data(), 3 + expected.size()),
          "append rejects insufficient remaining capacity");
    Check(appendTooSmall == appendTooSmallBefore,
          "failed append leaves the entire destination unchanged");

    std::array<char, 4> unterminated = {'A', 'B', 'C', 'D'};
    const auto unterminatedBefore = unterminated;
    Check(!AppendUtf8TextToBuffer(MakeText("x"), unterminated.data(), unterminated.size()),
          "append rejects a destination without a NUL in its bounded capacity");
    Check(unterminated == unterminatedBefore,
          "unterminated-buffer failure is atomic");

    std::array<char, 8> invalidPrefix = {
        'A', static_cast<char>(0xC3), 'X', '\0', 'z', 'z', 'z', 'z'
    };
    const auto invalidPrefixBefore = invalidPrefix;
    Check(!AppendUtf8TextToBuffer(MakeText("tail"), invalidPrefix.data(), invalidPrefix.size()),
          "append rejects an invalid UTF-8 prefix");
    Check(invalidPrefix == invalidPrefixBefore,
          "invalid-prefix failure leaves destination unchanged");

    std::array<char, 1> emptyDestination = {'x'};
    Check(CopyUtf8TextToBuffer(Utf8Text{}, emptyDestination.data(), emptyDestination.size()),
          "copy supports an empty value in a one-byte buffer");
    Check(emptyDestination[0] == '\0', "empty copy writes the NUL terminator");

    std::array<char, 4> nullArguments = {'a', 'b', 'c', 'd'};
    const auto nullArgumentsBefore = nullArguments;
    Check(!CopyUtf8TextToBuffer(shipName, nullptr, nullArguments.size()),
          "copy rejects a null destination");
    Check(!AppendUtf8TextToBuffer(shipName, nullArguments.data(), 0),
          "append rejects zero capacity");
    Check(nullArguments == nullArgumentsBefore,
          "null and zero-capacity failures do not mutate a valid destination");

    return failures == 0 ? 0 : 1;
}
