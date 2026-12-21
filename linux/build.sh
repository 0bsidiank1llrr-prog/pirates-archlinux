#!/usr/bin/env bash
# Native Arch Linux build. The game and its dependencies are built on the host; no container is used.
set -euo pipefail

ROOT="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd)"
cd "$ROOT"

BUILD_DIR="${BUILD_DIR:-build/linux}"
DXVK_VERSION="v3.2.1"
DXVK_SOURCE_DIR="${DXVK_SOURCE_DIR:-$ROOT/build/dxvk}"
DXVK_BUILD_DIR="${DXVK_BUILD_DIR:-$ROOT/build/dxvk-build}"
WINE_INCLUDE="${WINE_INCLUDE:-/usr/include/wine/windows}"

if [[ "$BUILD_DIR" = /* ]]; then
    BUILD_DIR_ABS="$BUILD_DIR"
else
    BUILD_DIR_ABS="$ROOT/$BUILD_DIR"
fi

missing_commands=()
for command in clang clang++ cmake ninja meson git python3 pkg-config flex bison; do
    command -v "$command" >/dev/null 2>&1 || missing_commands+=("$command")
done

missing_modules=()
for module in sdl3 libavformat libavcodec libswscale libswresample libavutil libvkd3d-shader; do
    pkg-config --exists "$module" || missing_modules+=("$module")
done

if [[ -n "${missing_commands[*]}" || -n "${missing_modules[*]}" || ! -d "$WINE_INCLUDE" ]]; then
    echo "Missing Arch Linux build dependencies." >&2
    [[ -n "${missing_commands[*]}" ]] && printf 'Commands: %s\n' "${missing_commands[*]}" >&2
    [[ -n "${missing_modules[*]}" ]] && printf 'pkg-config modules: %s\n' "${missing_modules[*]}" >&2
    [[ -d "$WINE_INCLUDE" ]] || printf 'Wine headers not found: %s\n' "$WINE_INCLUDE" >&2
    echo >&2
    echo "Install the required packages with:" >&2
    echo "  sudo pacman -S --needed base-devel clang cmake ffmpeg flex bison git glslang ninja pkgconf python sdl3 vkd3d vulkan-headers vulkan-icd-loader wine meson" >&2
    echo >&2
    echo "Set WINE_INCLUDE=/path/to/wine/windows to use another Wine header location." >&2
    exit 1
fi

# Prepare Gamebryo once. The Linux patch is applied on top of the shared port.
if [[ ! -d build/gamebryo/src ]]; then
    python3 tools/gamebryo/port.py prepare
fi

if ! git apply --reverse --check -p2 --directory=build/gamebryo/src linux/gamebryo-linux.patch >/dev/null 2>&1; then
    python3 linux/tools/enginepatch.py apply
fi

# The source list is generated from the checked-in project manifest; casefix handles Windows-era include casing.
python3 linux/tools/gensources.py
python3 linux/tools/casefix.py "$WINE_INCLUDE"

# Build the pinned DXVK Native SDL3 backend locally. The installed .so lives beside the game binary.
if [[ ! -f "$DXVK_SOURCE_DIR/meson.build" ]]; then
    if [[ -e "$DXVK_SOURCE_DIR" ]]; then
        echo "DXVK source directory exists but is not a DXVK checkout: $DXVK_SOURCE_DIR" >&2
        exit 1
    fi
    mkdir -p "$(dirname "$DXVK_SOURCE_DIR")"
    git clone --depth 1 --branch "$DXVK_VERSION" --recurse-submodules --shallow-submodules \
        https://github.com/doitsujin/dxvk.git "$DXVK_SOURCE_DIR"
fi

if [[ -f "$DXVK_BUILD_DIR/build.ninja" ]]; then
    meson configure "$DXVK_BUILD_DIR" --prefix "$BUILD_DIR_ABS" --libdir lib
else
    rm -rf "$DXVK_BUILD_DIR"
    CC=clang CXX=clang++ meson setup "$DXVK_BUILD_DIR" "$DXVK_SOURCE_DIR" \
        --buildtype=release --prefix "$BUILD_DIR_ABS" --libdir lib \
        -Dnative_sdl3=enabled -Dnative_sdl2=disabled -Dnative_glfw=disabled \
        -Denable_d3d8=false -Denable_d3d10=false -Denable_d3d11=false -Denable_dxgi=false
fi

ninja -C "$DXVK_BUILD_DIR"
ninja -C "$DXVK_BUILD_DIR" install

mkdir -p "$BUILD_DIR_ABS"
extra_cmake_args=()
if [[ -n "${CMAKE_ARGS:-}" ]]; then
    read -r -a extra_cmake_args <<< "$CMAKE_ARGS"
fi

cmake -S linux -B "$BUILD_DIR_ABS" -G Ninja \
    -DCMAKE_C_COMPILER=clang \
    -DCMAKE_CXX_COMPILER=clang++ \
    -DCMAKE_EXPORT_COMPILE_COMMANDS=ON \
    -DWINE_INCLUDE="$WINE_INCLUDE" \
    -DDXVK_PREFIX="$BUILD_DIR_ABS" \
    "${extra_cmake_args[@]}"

ninja -C "$BUILD_DIR_ABS" "$@"
echo "Built: $BUILD_DIR_ABS/pirates64"
