#!/usr/bin/env python3
"""Build a Pirates! STBL string table from a UTF-8 TSV source/translation catalogue.

The runtime hashes the source string byte-by-byte with hash = hash * 33 + signed_char.
The default source encoding is CP1252 (the game's original narrow text encoding); Russian
translations are written as CP1251. The output is a little-endian STBL v1 file.
"""
from __future__ import annotations

import argparse
import csv
import struct
import sys
from pathlib import Path

HEADER = struct.Struct("<4s6I")
UINT32_MAX = 0xFFFFFFFF
INT32_MAX = 0x7FFFFFFF


def source_hash(source: str, encoding: str = "cp1252") -> int:
    """Return the same 32-bit hash that TextFormatter::Translate computes."""
    value = 0
    for byte in source.encode(encoding):
        signed_byte = byte if byte < 0x80 else byte - 0x100
        value = (value * 33 + signed_byte) & UINT32_MAX
    return value


def read_catalog(path: Path) -> list[tuple[str, str]]:
    """Read source/translation rows from a UTF-8 TSV file."""
    with path.open("r", encoding="utf-8-sig", newline="") as stream:
        reader = csv.DictReader(stream, delimiter="\t")
        required = {"source", "translation"}
        if reader.fieldnames is None or not required.issubset(reader.fieldnames):
            raise ValueError("TSV header must contain 'source' and 'translation' columns")

        entries = []
        for row in reader:
            source = row.get("source") or ""
            translation = row.get("translation") or ""
            if not source and not translation:
                continue
            if not source:
                raise ValueError(f"line {reader.line_num}: translation has no source text")
            entries.append((source, translation))
        return entries


def build_table(
    entries: list[tuple[str, str]],
    language_id: int = 25,
    source_encoding: str = "cp1252",
    translation_encoding: str = "cp1251",
) -> bytes:
    """Create an STBL v1 table. Empty translations are deliberately omitted."""
    if not 0 <= language_id <= UINT32_MAX:
        raise ValueError("language ID must fit in an unsigned 32-bit integer")

    rows: list[tuple[int, bytes]] = []
    seen: dict[int, str] = {}
    for source, translation in entries:
        if not source:
            raise ValueError("source text cannot be empty")
        if not translation:
            continue

        source_bytes = source.encode(source_encoding)
        text_bytes = translation.encode(translation_encoding)
        if b"\0" in source_bytes or b"\0" in text_bytes:
            raise ValueError("source and translation strings cannot contain NUL bytes")
        if len(text_bytes) > INT32_MAX:
            raise ValueError("a translation is too long for the game's string reader")

        key = source_hash(source, source_encoding)
        previous = seen.get(key)
        if previous is not None:
            raise ValueError(
                f"duplicate source hash 0x{key:08X}: {previous!r} and {source!r}"
            )
        seen[key] = source
        rows.append((key, text_bytes))

    entry_size = max((len(text) for _, text in rows), default=0)
    count = len(rows)
    index_size = count * 8

    index = bytearray()
    data = bytearray()
    for entry_index, (key, text) in enumerate(rows):
        index.extend(struct.pack("<II", key, entry_index))
        data.extend(struct.pack("<I", len(text)))
        data.extend(text)
        data.extend(b"\0" * (entry_size - len(text)))

    header = HEADER.pack(b"STBL", 1, language_id, 0, count, entry_size, index_size)
    result = header + bytes(index) + bytes(data)
    expected_size = HEADER.size + index_size + count * (entry_size + 4)
    if len(result) != expected_size:
        raise AssertionError("internal STBL size calculation failed")
    return result


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("catalogue", type=Path, help="UTF-8 TSV with source and translation columns")
    parser.add_argument("-o", "--output", type=Path, help="output STBL path")
    parser.add_argument("--language-tag", default="RUS", help="three-letter output filename tag (default: RUS)")
    parser.add_argument("--language-id", type=int, default=25, help="game language ID stored in the STBL header")
    parser.add_argument("--source-encoding", default="cp1252", help="encoding used for source-string hashing")
    parser.add_argument("--translation-encoding", default="cp1251", help="encoding used for translated strings")
    args = parser.parse_args()

    output = args.output or args.catalogue.with_name(f"str_{args.language_tag.upper()}.STR")
    try:
        entries = read_catalog(args.catalogue)
        result = build_table(
            entries,
            language_id=args.language_id,
            source_encoding=args.source_encoding,
            translation_encoding=args.translation_encoding,
        )
        output.parent.mkdir(parents=True, exist_ok=True)
        output.write_bytes(result)
    except (OSError, UnicodeError, ValueError, struct.error) as error:
        parser.error(str(error))

    translated = struct.unpack_from("<I", result, 16)[0]
    print(f"Wrote {translated} translations to {output} ({len(result)} bytes)")
    return 0


if __name__ == "__main__":
    sys.exit(main())
