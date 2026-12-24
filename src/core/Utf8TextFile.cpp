#include "core/Utf8TextFile.h"

#include "core/AssetIndex.h"

#include <string>
#include <string_view>
#include <utility>

bool ReadUtf8TextAsset(const char* path, Utf8Text& output) {
    if (path == NULL) {
        return false;
    }

    // AssetStream::Open is deliberate: it applies the same disk/archive resolution and
    // localization overlay precedence as the game's other asset readers.
    AssetStream stream;
    if (stream.Open(path, FM_Read, FF_None, 0) != FR_Ok || !stream.IsOpen()) {
        return false;
    }

    const DWORD byteCount = stream.GetLength();
    std::string bytes(static_cast<std::size_t>(byteCount), '\0');
    DWORD offset = 0;
    while (offset < byteCount) {
        const DWORD remaining = byteCount - offset;
        const DWORD read = stream.Read(&bytes[static_cast<std::size_t>(offset)], remaining);
        if (read == 0 || read > remaining) {
            return false;
        }
        offset += read;
    }

    std::string_view text(bytes.data(), bytes.size());
    if (text.size() >= 3 &&
        static_cast<unsigned char>(text[0]) == 0xEF &&
        static_cast<unsigned char>(text[1]) == 0xBB &&
        static_cast<unsigned char>(text[2]) == 0xBF) {
        text.remove_prefix(3);
    }

    Utf8Text replacement;
    if (!Utf8Text::TryCreate(text, replacement)) {
        return false;
    }

    output = std::move(replacement);
    return true;
}
