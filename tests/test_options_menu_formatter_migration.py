"""Source-contract checks for Formatter Package 1's OptionsMenu migration."""

from pathlib import Path
import re
import unittest

try:
    from test_options_menu_formatter_parity import option_call_arguments
except ModuleNotFoundError:
    from tests.test_options_menu_formatter_parity import option_call_arguments

ROOT = Path(__file__).resolve().parents[1]
OPTIONS = ROOT / "src/menu/OptionsMenu.cpp"
BUFFER = ROOT / "src/core/Utf8FormatBuffer.h"
CMAKE = ROOT / "linux/tests/CMakeLists.txt"


class OptionsMenuFormatterMigrationTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.source = OPTIONS.read_text(encoding="utf-8")
        cls.buffer = BUFFER.read_text(encoding="utf-8")
        cls.cmake = CMAKE.read_text(encoding="utf-8")
        cls.pause_menu_header = (ROOT / "src/menu/PauseMenu.h").read_text(encoding="utf-8")

    def test_all_non_save_option_sites_use_the_utf8_adapter(self):
        # 110 ordinary source/choice calls, one typed @PAUSEMENU call, and
        # three original SetText/AppendText operations represented by the
        # single resolution-prompt adapter (heading + either platform prompt).
        self.assertEqual(len(option_call_arguments(self.source)), 110)
        self.assertEqual(self.source.count("SetOptionPauseMenuText(PMP_Options);"), 1)
        self.assertEqual(self.source.count("SetResolutionSwitchPrompt();"), 1)

    def test_only_the_four_save_related_source_calls_remain_at_the_call_sites(self):
        run_options = self.source[
            self.source.index("void RunOptionsPage("):
            self.source.index("bool RunSailsAndFlagsPage(")
        ]
        self.assertRegex(
            run_options,
            r'g_textFormatter\.SetText\("quit"\);\s*SaveGame\(g_strBuffer, NULL, true\);',
        )
        for exact in (
            'quitSave = g_textFormatter.SetText("quit");',
            'CopySavedGame(g_textFormatter.SetText("arrival"), quitSave.m_chars, false);',
            'CopySavedGame(g_textFormatter.SetText("battle"), quitSave.m_chars, false);',
        ):
            self.assertIn(exact, run_options)
        self.assertEqual(run_options.count('g_textFormatter.SetText("quit")'), 2)
        self.assertEqual(run_options.count('g_textFormatter.SetText("arrival")'), 1)
        self.assertEqual(run_options.count('g_textFormatter.SetText("battle")'), 1)

    def test_matching_build_uses_the_original_settext_fallback(self):
        start = self.source.index("static void SetOptionText(")
        end = self.source.index("\n}", start) + 2
        adapter = self.source[start:end]
        modern_start = adapter.index("#ifdef PIRATES_MODERN")
        modern_end = adapter.index("#endif", modern_start)
        self.assertIn("FormatOptionUtf8Text(source, formatted)", adapter[modern_start:modern_end])
        self.assertIn("g_textFormatter.SetText(source);", adapter[modern_end:])
        self.assertLess(modern_end, adapter.index("g_textFormatter.SetText(source);"))

    def test_message_boxes_accept_tagged_unicode_shortcut_keys(self):
        message_box = (ROOT / "src/ui/MessageBox.cpp").read_text(encoding="utf-8")
        self.assertIn("TextInput::IsEncodedKey(key)", message_box)
        self.assertIn("MessageBoxOptionStartsWithKey(lines[candidate + firstOption] + 1, key)", message_box)

    def test_wordwrap_preserves_the_message_box_option_tail(self):
        text_wrap = (ROOT / "src/core/TextWrap.cpp").read_text(encoding="utf-8")
        self.assertIn('const size_t tailStart = text.find("\\n ");', text_wrap)
        self.assertIn("text = Utf8WordWrap(text, width);", text_wrap)
        self.assertIn("text += tail;", text_wrap)


    def test_utf8_literal_and_non_ascii_dispatch_are_explicit(self):
        self.assertIn("FormatUtf8Literal(view, &output)", self.source)
        self.assertIn("FormatUtf8(view, {}, &output)", self.source)
        self.assertIn("CopyUtf8TextToBuffer(formatted, g_strBuffer, sizeof(g_strBuffer))", self.source)
        self.assertIn("g_textFormatter.SetText(source);", self.source)

    def test_pause_menu_uses_a_typed_list_index_and_has_legacy_fallback(self):
        self.assertIn('FormatUtf8("@PAUSEMENU", arguments, &formatted)', self.source)
        self.assertIn("Utf8FormatArgument::ListIndex(static_cast<std::size_t>(page))", self.source)
        self.assertRegex(self.pause_menu_header, r"\bPMP_Options\s*=\s*9\s*,")
        self.assertIn('g_textFormatter.SetText("@PAUSEMENU", page);', self.source)
        pause_start = self.source.index("static void SetOptionPauseMenuText(")
        pause_end = self.source.index("static void SetResolutionSwitchPrompt(", pause_start)
        pause_adapter = self.source[pause_start:pause_end]
        self.assertIn("CanUseOptionUtf8Formatter()", pause_adapter)

    def test_legacy_catalogues_route_through_the_legacy_formatter(self):
        helper_start = self.source.index("static bool FormatOptionUtf8Text(")
        helper_end = self.source.index("\n#endif", helper_start)
        helper = self.source[helper_start:helper_end]
        self.assertIn("!CanUseOptionUtf8Formatter()", helper)
        self.assertIn("bool IsUtf8Catalogue() const", (ROOT / "src/core/StringTable.h").read_text(encoding="utf-8"))
        self.assertIn("g_textFormatter.m_output != g_strBuffer", self.source)
        self.assertIn("g_textFormatter.m_outputSize != static_cast<int>(sizeof(g_strBuffer))", self.source)
        self.assertIn("g_textFormatter.m_stringTable == g_pStringTable", self.source)
        self.assertIn("even a future literal '@'", self.source)

    def test_choose_prompt_pad_markup_and_complete_fallback_are_preserved(self):
        self.assertIn(r'"\n\nPress <B> to reject the change.\n"', self.source)
        self.assertIn("ChoosePrompt(keyboardPrompt, padPrompt)", self.source)
        self.assertIn("AppendUtf8TextToBuffer(formattedPrompt, g_strBuffer, sizeof(g_strBuffer))", self.source)
        self.assertIn("g_textFormatter.SetText(heading);", self.source)
        self.assertIn("g_textFormatter.AppendText(prompt);", self.source)
        self.assertIn("g_textFormatter.AppendText(keyboardPrompt);", self.source)

    def test_shared_buffer_helper_is_bounded_and_failure_atomic(self):
        self.assertIn("#ifndef CORE_UTF8FORMATBUFFER_H", self.buffer)
        self.assertIn("#if defined(PIRATES_MODERN)", self.buffer)
        self.assertIn("prefix is caller-owned legacy storage", self.buffer)
        self.assertNotIn("Utf8Text::IsValid(bytes)", self.buffer)
        self.assertIn("target_compile_definitions(utf8_format_buffer_check PRIVATE PIRATES_MODERN)", self.cmake)
        self.assertIn("text.Bytes().find('\\0')", self.source)
        for operation in ("CopyUtf8TextToBuffer", "AppendUtf8TextToBuffer"):
            self.assertIn(f"inline bool {operation}", self.buffer)
        self.assertIn("std::memchr(destination, '\\0', capacity)", self.buffer)
        self.assertIn("std::memcpy", self.buffer)
        self.assertIn("Utf8Text::IsValid", self.buffer)
        self.assertNotRegex(self.buffer, r"\b(?:strcpy|strcat)\s*\(")

    def test_native_helper_test_is_registered(self):
        self.assertIn("utf8_format_buffer_check", self.cmake)
        self.assertIn("core.utf8_format_buffer", self.cmake)


if __name__ == "__main__":
    unittest.main()
