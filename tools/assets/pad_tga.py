"""The gamepad art as the game reads it (docs/features/gamepad.md, D4-D6).

The painted glyphs and the engraved controllers are made as PNGs (build/gamepad_art/README.md), which the engine
cannot read: Gamebryo's image readers are TGA, BMP, DDS and its own; its PNG reader is a tool library the game does
not link. Each PNG in dist/pirates64_assets/pad/ is written beside itself as a 32-bit uncompressed TGA, which
ui/PadGlyphs.cpp loads with its mipmaps; the release ships the TGAs and the anchor files (tools/package/manifest.toml),
not the PNGs. backdrop_map.png is left out: the controls page draws the game's own chart (pauseMenuBG.dds).

    python -I tools/assets/pad_tga.py [--check]

--check only reports TGAs that are missing or older than their PNG (exit 1 if any).
"""
import argparse
import sys
from pathlib import Path

from PIL import Image

ROOT = Path(__file__).resolve().parents[2]
PAD = ROOT / 'dist' / 'pirates64_assets' / 'pad'
SKIP = {'backdrop_map.png'}


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--check', action='store_true')
    args = ap.parse_args()
    stale = []
    for png in sorted(PAD.glob('*.png')):
        if png.name in SKIP:
            continue
        tga = png.with_suffix('.tga')
        if tga.exists() and tga.stat().st_mtime >= png.stat().st_mtime:
            continue
        stale.append(tga)
        if not args.check:
            Image.open(png).convert('RGBA').save(tga, compression=None)
    for tga in stale:
        print(('stale ' if args.check else 'wrote ') + str(tga.relative_to(ROOT)))
    return 1 if args.check and stale else 0


if __name__ == '__main__':
    sys.exit(main())
