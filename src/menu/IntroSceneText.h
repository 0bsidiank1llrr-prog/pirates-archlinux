#ifndef MENU_INTROSCENETEXT_H
#define MENU_INTROSCENETEXT_H

#if defined(PIRATES_MODERN)

#include <cstddef>
#include <initializer_list>
#include <string_view>

#include "core/String.h"
#include "core/TextFormat.h"
#include "core/Utf8FormatBuffer.h"
#include "core/Utf8FormatName.h"

namespace IntroSceneText {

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
inline bool ApplyLegacyFormattingHook(
    Formatter& formatter,
    char* destination,
    std::size_t capacity)
{
    String decorated(destination);
    formatter.OnTextFormatted(&decorated);
    if (decorated.m_chars == nullptr) {
        return false;
    }

    Utf8Text validated;
    if (!Utf8Text::TryCreate(std::string_view(decorated.m_chars), validated)) {
        return false;
    }
    return CopyUtf8TextToBuffer(validated, destination, capacity);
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
        formatter.SetText(source);
        return;
    }

    destination[0] = '\0';
    if (!TryFormatUtf8LiteralToBuffer(
            formatter, formatter.m_language, source, destination, capacity) ||
        !ApplyLegacyFormattingHook(formatter, destination, capacity)) {
        destination[0] = '\0';
        formatter.SetText(source);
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
        formatter.SetText(source, listIndex);
        return;
    }

    destination[0] = '\0';
    const bool formatted = TryFormatUtf8TokensToBuffer(
        formatter, formatter.m_language, source,
        {Utf8FormatArgument::ListIndex(static_cast<std::size_t>(listIndex))},
        destination, capacity);
    if (!formatted || !ApplyLegacyFormattingHook(formatter, destination, capacity)) {
        destination[0] = '\0';
        formatter.SetText(source, listIndex);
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
        formatter.SetText(source, playerName);
        return;
    }

    destination[0] = '\0';
    const auto nameArgument = Utf8FormatName::TryCreate(playerName);
    if (!nameArgument ||
        !TryFormatUtf8TokensToBuffer(
            formatter, formatter.m_language, source, {*nameArgument},
            destination, capacity) ||
        !ApplyLegacyFormattingHook(formatter, destination, capacity)) {
        destination[0] = '\0';
        formatter.SetText(source, playerName);
    }
}

} // namespace IntroSceneText

#endif // defined(PIRATES_MODERN)

#endif // MENU_INTROSCENETEXT_H
