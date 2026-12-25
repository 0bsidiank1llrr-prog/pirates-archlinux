#ifndef MENU_INTROSCENETEXT_H
#define MENU_INTROSCENETEXT_H

#if defined(PIRATES_MODERN)

#include <cstddef>
#include <string_view>
#include <vector>

#include "core/String.h"
#include "core/TextFormat.h"
#include "core/Utf8FormatBuffer.h"
#include "core/Utf8FormatName.h"

namespace IntroSceneText {

enum eCaptionPublishResult {
    CPR_SUCCESS,
    CPR_INVALID_TEXT,
    CPR_INSUFFICIENT_CAPACITY,
};

template <typename Formatter>
inline bool CanUseUtf8Formatter(
    const Formatter& formatter,
    const StringTable* activeTable,
    bool activeIsUtf8Catalogue,
    const char* destination,
    std::size_t capacity)
{
    if (destination == nullptr || capacity == 0 ||
        formatter.m_output != destination ||
        formatter.m_outputSize != static_cast<int>(capacity)) {
        return false;
    }
    if (formatter.m_language == LANGUAGE_ENGLISH_US) {
        return true;
    }
    if (formatter.m_stringTable == nullptr && activeTable == nullptr) {
        return true;
    }
    return formatter.m_stringTable != nullptr &&
           formatter.m_stringTable == activeTable &&
           activeIsUtf8Catalogue;
}

template <typename Formatter>
inline eCaptionPublishResult PublishFormattedCaption(
    Formatter& formatter,
    const Utf8Text& formatted,
    char* destination,
    std::size_t capacity)
{
    // Do not publish a prefix if the complete formatted result does not fit.
    if (!CopyUtf8TextToBuffer(formatted, destination, capacity)) {
        return CPR_INSUFFICIENT_CAPACITY;
    }

    String decorated(destination);
    formatter.OnTextFormatted(&decorated);
    if (decorated.m_chars == nullptr) {
        return CPR_INVALID_TEXT;
    }

    Utf8Text validated;
    if (!Utf8Text::TryCreate(std::string_view(decorated.m_chars), validated)) {
        return CPR_INVALID_TEXT;
    }
    if (!CopyUtf8TextToBuffer(validated, destination, capacity)) {
        return CPR_INSUFFICIENT_CAPACITY;
    }
    return CPR_SUCCESS;
}

template <typename Formatter>
inline void SetLiteralCaption(
    Formatter& formatter,
    const StringTable* activeTable,
    bool activeIsUtf8Catalogue,
    const char* source,
    char* destination,
    std::size_t capacity)
{
    if (!CanUseUtf8Formatter(formatter, activeTable, activeIsUtf8Catalogue,
                             destination, capacity)) {
        destination[0] = '\\0';
        formatter.SetText(source);
        return;
    }

    destination[0] = '\0';
    Utf8Text formatted;
    if (!formatter.FormatUtf8Literal(source, &formatted)) {
        formatter.SetText(source);
        return;
    }

    const eCaptionPublishResult result =
        PublishFormattedCaption(formatter, formatted, destination, capacity);
    if (result != CPR_SUCCESS) {
        destination[0] = '\0';
        if (result == CPR_INVALID_TEXT) {
            formatter.SetText(source);
        }
    }
}

template <typename Formatter>
inline void SetNationalityCaption(
    Formatter& formatter,
    const StringTable* activeTable,
    bool activeIsUtf8Catalogue,
    int listIndex,
    char* destination,
    std::size_t capacity)
{
    static constexpr const char* source = "Sign aboard with the @NATIONALITY.";
    if (!CanUseUtf8Formatter(formatter, activeTable, activeIsUtf8Catalogue,
                             destination, capacity)) {
        destination[0] = '\\0';
        formatter.SetText(source, listIndex);
        return;
    }

    destination[0] = '\0';
    const std::vector<Utf8FormatArgument> arguments = {
        Utf8FormatArgument::ListIndex(static_cast<std::size_t>(listIndex)),
    };
    Utf8Text formatted;
    if (!formatter.FormatUtf8(source, arguments, &formatted)) {
        formatter.SetText(source, listIndex);
        return;
    }

    const eCaptionPublishResult result =
        PublishFormattedCaption(formatter, formatted, destination, capacity);
    if (result != CPR_SUCCESS) {
        destination[0] = '\0';
        if (result == CPR_INVALID_TEXT) {
            formatter.SetText(source, listIndex);
        }
    }
}

template <typename Formatter>
inline void SetWelcomeCaption(
    Formatter& formatter,
    const StringTable* activeTable,
    bool activeIsUtf8Catalogue,
    const NameRecord& playerName,
    char* destination,
    std::size_t capacity)
{
    static constexpr const char* source =
        "Welcome aboard Mr. @PCNAME.  We sail with the tide.";
    if (!CanUseUtf8Formatter(formatter, activeTable, activeIsUtf8Catalogue,
                             destination, capacity)) {
        destination[0] = '\\0';
        formatter.SetText(source, playerName);
        return;
    }

    destination[0] = '\0';
    const auto nameArgument = Utf8FormatName::TryCreate(playerName);
    if (!nameArgument) {
        formatter.SetText(source, playerName);
        return;
    }

    const std::vector<Utf8FormatArgument> arguments = {*nameArgument};
    Utf8Text formatted;
    if (!formatter.FormatUtf8(source, arguments, &formatted)) {
        formatter.SetText(source, playerName);
        return;
    }

    const eCaptionPublishResult result =
        PublishFormattedCaption(formatter, formatted, destination, capacity);
    if (result != CPR_SUCCESS) {
        destination[0] = '\0';
        if (result == CPR_INVALID_TEXT) {
            formatter.SetText(source, playerName);
        }
    }
}

} // namespace IntroSceneText

#endif // defined(PIRATES_MODERN)

#endif // MENU_INTROSCENETEXT_H
