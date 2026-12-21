#!/usr/bin/env bash
# Wine's Windows SDK headers for the macOS build: the same files the Linux Docker image gets from
# apt's libwine-dev (Ubuntu 24.04 noble, 9.0~repack-4build3; linux/docker/Dockerfile). Headers only.
# Downloads the pinned .deb, checks its sha256, unpacks with ar/tar (no dpkg) and copies
# usr/include/wine/wine/windows (the only dir linux/CMakeLists.txt uses: WINE_INCLUDE) to
#   build/macos-deps/wine/include/wine/windows        (point WINE_INCLUDE there)
# The headers are architecture-independent: the amd64 and arm64 debs have identical usr/include
# trees (diff -r, 1209 files under windows/), so the amd64 deb is used. Idempotent.
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
OUT="$ROOT/build/macos-deps/wine"
DEST="$OUT/include/wine/windows"
DEB=libwine-dev_9.0~repack-4build3_amd64.deb
URL="https://archive.ubuntu.com/ubuntu/pool/universe/w/wine/$DEB"
SHA256=b9599eb86a630087248394795cb09abe023745f1230057f9762e152f83101f0a
STAMP="$OUT/.stamp-$SHA256"

if [ -f "$STAMP" ] && [ -d "$DEST" ]; then echo "wine headers up to date: $DEST"; exit 0; fi

WORK="$(mktemp -d "${TMPDIR:-/tmp}/wine-headers.XXXXXX")"   # fresh dir; the archive is untrusted data
trap 'rm -rf "$WORK"' EXIT
mkdir "$WORK/dl" "$WORK/x"

curl -fsSL -o "$WORK/dl/$DEB" "$URL"
echo "$SHA256  $WORK/dl/$DEB" | shasum -a 256 -c - >/dev/null || { echo "sha256 mismatch for $DEB" >&2; exit 1; }

(cd "$WORK/dl" && ar x "$DEB" data.tar.zst)
# bsdtar reads zstd; -P is not given, so absolute/.. paths are refused; extract just the one directory.
tar -xf "$WORK/dl/data.tar.zst" -C "$WORK/x" ./usr/include/wine/wine/windows

rm -rf "$OUT"
mkdir -p "$DEST"
cp -R "$WORK/x/usr/include/wine/wine/windows/." "$DEST/"
touch "$STAMP"
echo "wine headers: $(find "$DEST" -type f | wc -l | tr -d ' ') files in $DEST"
