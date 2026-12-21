#!/usr/bin/env python3
"""Build a Pirates! STBL table, optionally importing an existing translated table.

The runtime hashes source strings byte-by-byte with hash = hash * 33 + signed_char.
The game's English source is CP1252; Russian translations use CP1251.
"""
from __future__ import annotations

import argparse
import csv
import struct
import sys
from pathlib import Path

HEADER = struct.Struct("<4s6I")
INDEX_ENTRY = struct.Struct("<II")
ENTRY_LENGTH = struct.Struct("<I")
UINT32_MAX = 0xFFFFFFFF
INT32_MAX = 0x7FFFFFFF


def source_hash(source: str, encoding: str = "cp1252") -> int:
    """Return the same 32-bit hash that TextFormatter::Translate computes."""
    value = 0
    for byte in source.encode(encoding):
        signed_byte = byte if byte < 0x80 else byte - 0x100
        value = (value * 33 + signed_byte) & UINT32_MAX
    return value


def read_catalog(path: Path) -> list[tuple[str, str] | tuple[str, str, str]]:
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
            source_encoding = (row.get("source_encoding") or "").strip()
            if source_encoding:
                entries.append((source, translation, source_encoding))
            else:
                entries.append((source, translation))
        return entries


def read_base_table(data: bytes) -> dict[int, bytes]:
    """Read translated rows from a possibly sparse STBL table.

    The 1C source table indexes every known source string, but stores data rows only
    for translated strings. Indexes at or beyond the actual data-row count therefore
    mean 'not translated' and must not be copied into the output table.
    """
    if len(data) < HEADER.size:
        raise ValueError("base STBL is shorter than its header")

    magic, version, _source_language, wide_chars, count, entry_size, index_size = HEADER.unpack_from(data)
    if magic != b"STBL":
        raise ValueError("base table has an invalid STBL signature")
    if version != 1:
        raise ValueError(f"unsupported base STBL version: {version}")
    if wide_chars != 0:
        raise ValueError("base STBL must contain 8-bit strings")
    if index_size != count * INDEX_ENTRY.size:
        raise ValueError("base STBL index size does not match its entry count")

    data_offset = HEADER.size + index_size
    if data_offset > len(data):
        raise ValueError("base STBL index extends beyond the file")
    stride = entry_size + ENTRY_LENGTH.size
    if stride == 0:
        raise ValueError("base STBL has an invalid entry size")
    data_bytes = len(data) - data_offset
    if data_bytes % stride:
        raise ValueError("base STBL data section is not a whole number of entries")
    data_count = data_bytes // stride
    if data_count > count:
        raise ValueError("base STBL contains more data rows than index entries")

    translations: dict[int, bytes] = {}
    seen_hashes: set[int] = set()
    seen_indexes: set[int] = set()
    for position in range(count):
        key_hash, index = INDEX_ENTRY.unpack_from(data, HEADER.size + position * INDEX_ENTRY.size)
        if key_hash in seen_hashes:
            raise ValueError(f"duplicate hash in base STBL: 0x{key_hash:08X}")
        seen_hashes.add(key_hash)
        if index >= count:
            raise ValueError(f"base STBL index {index} is outside its declared entry count")
        if index >= data_count:
            continue

        if index in seen_indexes:
            raise ValueError(f"duplicate data index in base STBL: {index}")
        seen_indexes.add(index)

        offset = data_offset + index * stride
        length, = ENTRY_LENGTH.unpack_from(data, offset)
        if length > entry_size:
            raise ValueError(f"base STBL entry {index} exceeds its fixed entry width")
        if length:
            translations[key_hash] = data[offset + ENTRY_LENGTH.size:offset + ENTRY_LENGTH.size + length]

    if len(seen_indexes) != data_count:
        raise ValueError("base STBL data rows are not all referenced by its index")
    return translations


def build_table(
    entries: list[tuple[str, str] | tuple[str, str, str]],
    language_id: int = 25,
    source_encoding: str = "cp1252",
    translation_encoding: str = "cp1251",
    base_table: bytes | None = None,
) -> bytes:
    """Create an STBL v1 table, merging non-empty rows from an optional base table."""
    if not 0 <= language_id <= UINT32_MAX:
        raise ValueError("language ID must fit in an unsigned 32-bit integer")

    rows_by_hash = read_base_table(base_table) if base_table is not None else {}
    seen: dict[int, str] = {}
    for entry in entries:
        if len(entry) == 2:
            source, translation = entry
            row_source_encoding = source_encoding
        elif len(entry) == 3:
            source, translation, row_source_encoding = entry
            row_source_encoding = row_source_encoding or source_encoding
        else:
            raise ValueError("each catalogue row must contain source, translation and optional source encoding")

        if not source:
            raise ValueError("source text cannot be empty")

        source_bytes = source.encode(row_source_encoding)
        text_bytes = translation.encode(translation_encoding)
        if b"\0" in source_bytes or b"\0" in text_bytes:
            raise ValueError("source and translation strings cannot contain NUL bytes")
        if len(text_bytes) > INT32_MAX:
            raise ValueError("a translation is too long for the game's string reader")

        key = source_hash(source, row_source_encoding)
        previous = seen.get(key)
        if previous is not None:
            raise ValueError(
                f"duplicate source hash 0x{key:08X}: {previous!r} and {source!r}"
            )
        seen[key] = source
        if text_bytes:
            # Curated entries take precedence over the imported translation corpus.
            rows_by_hash[key] = text_bytes

    rows = list(rows_by_hash.items())
    entry_size = max((len(text) for _, text in rows), default=0)
    count = len(rows)
    index_size = count * INDEX_ENTRY.size

    index = bytearray()
    data = bytearray()
    for entry_index, (key, text) in enumerate(rows):
        index.extend(INDEX_ENTRY.pack(key, entry_index))
        data.extend(ENTRY_LENGTH.pack(len(text)))
        data.extend(text)
        data.extend(b"\0" * (entry_size - len(text)))

    header = HEADER.pack(b"STBL", 1, language_id, 0, count, entry_size, index_size)
    result = header + bytes(index) + bytes(data)
    expected_size = HEADER.size + index_size + count * (entry_size + ENTRY_LENGTH.size)
    if len(result) != expected_size:
        raise AssertionError("internal STBL size calculation failed")
    return result


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("catalogue", type=Path, help="UTF-8 TSV with source/translation columns")
    parser.add_argument("-o", "--output", type=Path, help="output STBL path")
    parser.add_argument("--base-table", type=Path,
                        help="optional translated STBL to import (for example 1C str_enc.str)")
    parser.add_argument("--language-tag", default="RUS", help="three-letter output filename tag (default: RUS)")
    parser.add_argument("--language-id", type=int, default=25, help="language ID stored in the output STBL")
    parser.add_argument("--source-encoding", default="cp1252", help="encoding used for source-string hashing")
    parser.add_argument("--translation-encoding", default="cp1251", help="encoding used for translated strings")
    args = parser.parse_args()

    output = args.output or args.catalogue.with_name(f"str_{args.language_tag.upper()}.STR")
    try:
        entries = read_catalog(args.catalogue)
        if args.base_table is not None:
            base_data = args.base_table.read_bytes()
        elif output.exists():
            # Preserve a previously imported corpus during ordinary catalogue rebuilds.
            base_data = output.read_bytes()
        else:
            base_data = None
        result = build_table(
            entries,
            language_id=args.language_id,
            source_encoding=args.source_encoding,
            translation_encoding=args.translation_encoding,
            base_table=base_data,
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
