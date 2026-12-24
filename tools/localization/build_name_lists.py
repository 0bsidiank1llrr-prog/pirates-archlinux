#!/usr/bin/env python3
"""Build UTF-8 Modern and CP1251 Matching name-list resources from the Russian 1C assets."""

from __future__ import annotations

import argparse
import json
import re
import sys
from pathlib import Path

NAME_FILES = {
    "citynames_enu.txt": ("CityNames_ENU.txt", "CityNames_CP1251_ENU.txt"),
    "location_names_enu.txt": ("Location_Names_ENU.txt", "Location_Names_CP1251_ENU.txt"),
    "shipnames_enu.txt": ("ShipNames_ENU.txt", "ShipNames_CP1251_ENU.txt"),
    "piratenames_enu.txt": ("PirateNames_ENU.txt", "PirateNames_CP1251_ENU.txt"),
}
GENDERED_FILES = {"citynames_enu.txt", "location_names_enu.txt", "shipnames_enu.txt"}


def read_text(path: Path) -> str:
    """Read strict UTF-8 or UTF-16LE text, accepting and removing its BOM."""
    data = path.read_bytes()
    try:
        if data.startswith(b"\xff\xfe"):
            if len(data) % 2:
                raise ValueError(f"{path}: odd byte count in UTF-16LE file")
            text = data.decode("utf-16")
        elif data.startswith(b"\xfe\xff"):
            raise ValueError(f"{path}: UTF-16BE is not a supported source encoding")
        else:
            text = data.decode("utf-8-sig")
    except UnicodeDecodeError as error:
        raise ValueError(f"{path}: expected strict UTF-8 or UTF-16LE text") from error
    if "\x00" in text:
        raise ValueError(f"{path}: embedded NUL is not allowed in a name table")
    return text


def structure(text: str, resource: str) -> list[tuple[str, str]]:
    """Describe line types and section labels, and validate localized gender markers."""
    result = []
    for line_number, line in enumerate(text.splitlines(), start=1):
        if not line.strip():
            result.append(("blank", ""))
        elif line.startswith("#"):
            result.append(("section", line))
        elif line.startswith(";"):
            result.append(("comment", line))
        else:
            if resource in GENDERED_FILES:
                parts = line.rsplit(",", 1)
                if len(parts) != 2 or parts[1].strip() not in {"M", "F", "N"}:
                    raise ValueError(
                        f"{resource}:{line_number}: expected a name followed by its M/F/N gender"
                    )
            result.append(("data", ""))
    return result


def clean_runtime_text(text: str) -> str:
    """Remove 1C-only case markup which the game's name-record parser does not understand."""
    return re.sub(r"\^U\[([^\]]+)\]", r"\1", text)



def apply_source_metadata_overrides(resource: str, text: str) -> str:
    """Apply reviewed Russian gender corrections to the external 1C source table.

    The 1C source is still the text source of truth, but its ship-name gender
    markers contain known regressions relative to the checked-in Russian
    table. The versioned override manifest is keyed by section and exact name,
    and accepts either the source value or the corrected value so an upstream
    correction does not become a hard failure.
    """
    manifest_path = Path(__file__).with_name("name_table_metadata_overrides.json")
    manifest = json.loads(manifest_path.read_text(encoding="utf-8"))
    rules = manifest.get(resource, [])
    if not rules:
        return text

    by_section: dict[str, list[dict[str, str]]] = {}
    seen: dict[tuple[str, str], int] = {}
    for rule in rules:
        key = (rule["section"], rule["name"])
        if key in seen:
            raise ValueError(f"{resource}: duplicate metadata override for {key!r}")
        seen[key] = 0
        by_section.setdefault(rule["section"], []).append(rule)

    result = []
    current_section = ""
    for raw_line in text.splitlines(keepends=True):
        line = raw_line.rstrip("\r\n")
        ending = raw_line[len(line):]
        if line.startswith("#"):
            current_section = line
        for rule in by_section.get(current_section, []):
            name, separator, gender = line.rpartition(",")
            if separator and name == rule["name"]:
                actual = gender.strip()
                allowed = {rule["source_gender"], rule["gender"]}
                if actual not in allowed:
                    raise ValueError(
                        f"{resource}: {current_section}: {name!r} has unexpected gender "
                        f"{actual!r}; expected {rule['source_gender']!r} or {rule['gender']!r}"
                    )
                seen[(rule["section"], rule["name"])] += 1
                if seen[(rule["section"], rule["name"])] > 1:
                    raise ValueError(
                        f"{resource}: {current_section}: {name!r} occurs more than once"
                    )
                if actual != rule["gender"]:
                    line = f"{name}, {rule['gender']}"
                break
        result.append(line + ending)

    missing = [key for key, count in seen.items() if count != 1]
    if missing:
        raise ValueError(f"{resource}: metadata override source rows were not found exactly once: {missing!r}")
    return "".join(result)

def encode_runtime_text(text: str, resource: str) -> bytes:
    """Encode losslessly for the legacy CP1251 NameRecord boundary."""
    cleaned = clean_runtime_text(text)
    # Cp1251::EncodeCodePoint intentionally maps typographic dashes to '-'
    # for the legacy bitmap fonts. Name tables must not silently inherit that loss.
    for character in cleaned:
        code_point = ord(character)
        if character in {"\u2013", "\u2014"}:
            raise ValueError(
                f"{resource}: character {character!r} (U+{code_point:04X}) "
                "cannot be represented losslessly by the legacy name-table path"
            )
        if (code_point < 0x20 and character not in "\r\n") or 0x7F <= code_point <= 0x9F:
            raise ValueError(
                f"{resource}: control character U+{code_point:04X} is not allowed in a name table"
            )
    try:
        return cleaned.encode("cp1251")
    except UnicodeEncodeError as error:
        character = cleaned[error.start:error.end]
        code_point = ord(character[0]) if character else 0
        raise ValueError(
            f"{resource}: character {character!r} (U+{code_point:04X}) cannot be represented in CP1251"
        ) from error


def build_name_lists(gog_unpacked: Path, one_c_source: Path, output: Path) -> list[Path]:
    """Validate all 1C lists first, then write both runtime encodings."""
    pending: list[tuple[Path, bytes]] = []
    for source_name, (utf8_name, cp1251_name) in NAME_FILES.items():
        original_path = gog_unpacked / "lang0" / source_name
        translated_path = one_c_source / source_name
        original = read_text(original_path)
        translated = read_text(translated_path)

        if structure(original, source_name) != structure(translated, source_name):
            raise ValueError(
                f"{source_name}: Russian 1C file does not match the GOG list structure "
                "(line types, section names or entry counts differ)"
            )

        translated = apply_source_metadata_overrides(source_name, translated)
        cleaned = clean_runtime_text(translated)
        # Validate the CP1251 companion before writing any of the four resource pairs.
        cp1251 = encode_runtime_text(translated, source_name)
        pending.append((output / utf8_name, cleaned.encode("utf-8")))
        pending.append((output / cp1251_name, cp1251))

    written = []
    for destination, contents in pending:
        destination.parent.mkdir(parents=True, exist_ok=True)
        destination.write_bytes(contents)
        written.append(destination)
    return written


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument(
        "--gog-unpacked",
        required=True,
        type=Path,
        help="root of extracted GOG resources (contains lang0/)",
    )
    parser.add_argument(
        "--one-c-source",
        required=True,
        type=Path,
        help="Assets/ALLFILES directory from pirates-archlinux-rus (UTF-8 or UTF-16LE)",
    )
    parser.add_argument(
        "--output",
        type=Path,
        default=Path(__file__).resolve().parents[2] / "localization" / "ru",
        help="runtime locale directory (default: localization/ru)",
    )
    args = parser.parse_args()

    try:
        written = build_name_lists(args.gog_unpacked, args.one_c_source, args.output)
    except (OSError, UnicodeError, ValueError) as error:
        parser.error(str(error))

    for path in written:
        print(path)
    print(f"Built {len(written) // 2} Russian name lists as UTF-8 and CP1251 companions.")
    return 0


if __name__ == "__main__":
    sys.exit(main())
