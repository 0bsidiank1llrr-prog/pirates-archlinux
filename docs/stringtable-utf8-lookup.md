# StringTable lossless UTF-8 lookup

## Purpose

UTF-8 TSV catalogues are the source of localized translation text. The table retains validated UTF-8 bytes while continuing to expose the existing CP1251 view for code that still uses the legacy \`String\` API.

## API

\`\`\`cpp
Utf8Text translation;
if (stringTable.LookupUtf8(keyHash, &translation)) {
    // translation.Bytes() is the exact UTF-8 text from the catalogue row.
}
\`\`\`

\`LookupUtf8\` is available in the Modern build for tables opened from UTF-8 \`.tsv\` catalogues. It returns \`false\` for a missing hash, a null output pointer, or a legacy binary STBL table. On every failure, the caller's \`Utf8Text\` remains unchanged.

## Preservation guarantees

- Both static \`strings.tsv\` and optional \`strings-dynamic.tsv\` rows are strictly validated as UTF-8. Embedded NUL and a leading UTF-8 BOM in a translation are rejected. The original translation bytes are retained.
- No normalization, case folding, best-fit conversion or replacement is performed by \`LookupUtf8\`.
- Russian \`Ё/ё\`, European diacritics, combining sequences and non-BMP Unicode scalar values are preserved byte-for-byte.
- Empty translations are valid entries and return \`true\` with an empty \`Utf8Text\`.
- Malformed UTF-8 causes catalogue loading to fail with \`STE_BAD_ENCODING\`; no partial catalogue remains exposed after \`StringTable::Open\` fails.
- Duplicate hashes are still rejected, including collisions between static and dynamic catalogues.

## Legacy API compatibility

\`Lookup(unsigned int, String*)\` remains the CP1251 compatibility interface. For CP1251-representable text it returns the same legacy byte sequence as before, including the existing dash compatibility mapping. The UTF-8 copy is maintained separately and does not change this API's conversion.

A translation that is valid UTF-8 but cannot be represented in CP1251 is retained for \`LookupUtf8\`, but is not inserted into the legacy CP1251 map; consequently the old \`Lookup\` returns \`false\` for that key rather than fabricating a lossy replacement. This lets Unicode-aware callers opt into the new lossless API without modifying legacy \`String\` semantics.

The TSV schema, hash algorithm, static/dynamic merge order, duplicate handling, and missing-translation behavior are unchanged. This API does not modify \`TextFormatter\`, rendering, the global \`String\` type, or legacy STBL serialization.
