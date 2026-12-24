#ifndef CORE_UTF8FORMATBUFFER_H
#define CORE_UTF8FORMATBUFFER_H

#if defined(PIRATES_MODERN)
#include <cstddef>
#include <cstring>
#include <string_view>

#include "core/Utf8Text.h"

// Copy one validated UTF-8 value into a caller-owned C buffer. Failure is
// atomic: the destination is unchanged unless the complete value and NUL fit.
inline bool CopyUtf8TextToBuffer(
    const Utf8Text& text,
    char* destination,
    std::size_t capacity) noexcept
{
    if (destination == nullptr || capacity == 0) {
        return false;
    }

    // Utf8Text is valid by construction; only the destination capacity remains to check.
    const std::string_view bytes = text.Bytes();
    if (bytes.size() >= capacity) {
        return false;
    }

    if (!bytes.empty()) {
        std::memcpy(destination, bytes.data(), bytes.size());
    }
    destination[bytes.size()] = '\0';
    return true;
}

// Append one validated UTF-8 value. The current contents must already be a
// terminated valid UTF-8 string. Both the existing prefix and the full append
// are checked before the first write, so failure never leaves partial UTF-8.
inline bool AppendUtf8TextToBuffer(
    const Utf8Text& text,
    char* destination,
    std::size_t capacity) noexcept
{
    if (destination == nullptr || capacity == 0) {
        return false;
    }

    const void* terminator = std::memchr(destination, '\0', capacity);
    if (terminator == nullptr) {
        return false;
    }

    const std::size_t used =
        static_cast<const char*>(terminator) - destination;
    const std::string_view prefix(destination, used);
    const std::string_view suffix = text.Bytes();
    // The existing buffer is caller-owned legacy storage, not Utf8Text. Validate
    // it explicitly so an append cannot mix UTF-8 with CP1251 or malformed bytes.
    // Keep the suffix check as a defensive assertion of Utf8Text's invariant.
    if (!Utf8Text::IsValid(prefix) || !Utf8Text::IsValid(suffix) ||
        suffix.size() > capacity - used - 1) {
        return false;
    }

    if (!suffix.empty()) {
        std::memcpy(destination + used, suffix.data(), suffix.size());
    }
    destination[used + suffix.size()] = '\0';
    return true;
}

#endif  // defined(PIRATES_MODERN)

#endif  // CORE_UTF8FORMATBUFFER_H
