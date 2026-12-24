"""Tie the real PiratesTextFormatter suffix to the Modern name-table UTF-8 path."""

from pathlib import Path
import re
import unittest

ROOT = Path(__file__).resolve().parents[1]
FORMATTER = (ROOT / "src/core/TextFormat.cpp").read_text(encoding="utf-8")
NAME_TABLES = (ROOT / "src/game/NameTables.cpp").read_text(encoding="utf-8")


def extract_function(source: str, signature: str) -> str:
    start = source.index(signature)
    opening = source.index("{", start)
    depth = 0
    for index in range(opening, len(source)):
        if source[index] == "{":
            depth += 1
        elif source[index] == "}":
            depth -= 1
            if depth == 0:
                return source[start:index + 1]
    raise AssertionError(f"unterminated function: {signature}")


class NameTablesFormatterContractTests(unittest.TestCase):
    def test_real_russian_formatter_value_selects_modern_utf8_resource_reader(self):
        base = extract_function(FORMATTER, "String TextFormatter::GetLanguageCode()")
        pirates = extract_function(FORMATTER, "String PiratesTextFormatter::GetLanguageCode()")

        russian_case = re.search(
            r"case LANGUAGE_RUSSIAN:\s*.*?code\s*=\s*\"([^\"]+)\";",
            base,
            re.DOTALL,
        )
        self.assertIsNotNone(russian_case)
        self.assertEqual(russian_case.group(1), "enu")

        prefix = re.search(
            r"code\s*=\s*\"([^\"]*)\"\s*\+\s*TextFormatter::GetLanguageCode\(\);",
            pirates,
        )
        self.assertIsNotNone(prefix)
        self.assertEqual(prefix.group(1), "_")
        self.assertIn("_strupr(code.m_chars);", pirates)

        # Apply the transformations implemented by the production formatter.
        actual_code = (prefix.group(1) + russian_case.group(1)).upper()
        self.assertEqual(actual_code, "_ENU")

        reader = extract_function(NAME_TABLES, "bool Open(const char* baseName)")
        self.assertIn("String suffix = g_textFormatter.GetLanguageCode();", reader)
        self.assertIn("baseName, suffix.m_chars);", reader)
        self.assertIn("if (russianPath != NULL)", reader)
        self.assertIn("ReadUtf8TextAsset(russianPath, document)", reader)
        self.assertIn("NameTableText::DecodeUtf8Lines(document.Bytes(), m_utf8Lines)", reader)

    def test_formatter_suffix_is_not_the_unwrapped_base_language_code(self):
        selector = (ROOT / "src/game/NameTablesResource.h").read_text(encoding="utf-8")
        self.assertIn('strcmp(languageCode, "_ENU") == 0', selector)
        self.assertNotIn('strcmp(languageCode, "enu") == 0', selector)


if __name__ == "__main__":
    unittest.main()
