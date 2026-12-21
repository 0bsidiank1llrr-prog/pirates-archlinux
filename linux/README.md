# Native Arch Linux build

The native Linux build uses the same game and Gamebryo source as the reconstruction, compiled for x86-64 with Clang.
SDL3 handles windowing, input and audio; DXVK Native provides Direct3D 9 on Vulkan. Wine is not used to run the game.

## Dependencies

On Arch Linux:

~~~bash
sudo pacman -S --needed base-devel clang cmake ffmpeg flex bison git glslang ninja pkgconf python sdl3 vkd3d vulkan-headers vulkan-icd-loader wine meson
~~~

The `wine` package supplies Windows SDK headers used at compile time only. The executable runs natively and does
not need Wine. A working Vulkan driver for the GPU is required.

## Build

From the repository root:

~~~bash
./build.sh
~~~

This prepares the Gamebryo working tree and applies the Linux patch, regenerates the source list and case-correct
header links, builds DXVK Native SDL3 v3.2.1 once, then builds the game with CMake and Ninja. No Docker or separate
build environment is involved.

Output: `build/linux/pirates64`.

Useful overrides:

~~~bash
BUILD_DIR=build/linux-asan CMAKE_ARGS=-DPIRATES_ASAN=ON ./build.sh
WINE_INCLUDE=/custom/wine/windows ./build.sh
~~~

The first invocation needs network access to clone the pinned DXVK source and its submodules. Build products and
the DXVK checkout are kept under `build/`.

## Running

Run the executable with a working directory containing the original game's `Assets/` and `custom/` directories,
plus `pirates64_assets/` and `KeyMap_WASD.ini` from `dist/`. The directory must be writable because the game
creates `Config.ini` there.

~~~bash
PIRATES_GAME_DIR=/path/to/game-data build/linux/pirates64
~~~

Saves are stored under `$PIRATES64_DOCUMENTS/My Games/<folder name>/`, defaulting to
`~/.local/share/pirates64/Documents`. Set `PIRATES64_DEBUG=1` to send diagnostics to stderr.

Controllers are handled by SDL3. Button mappings and options are documented in `docs/features/gamepad.md` and
`dist/README.txt`.
