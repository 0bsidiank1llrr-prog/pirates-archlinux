# Sharp text

The user (2026-11-13), on the soft text at 1440p and above: "if we could somehow make the font sharper"; on the
method: "Isn't this a good usecase for good old 'slap it into a GAN'? Or just trace it by hand idc."; "We should do
the fonts for the release tho." Wanted for 0.2.0.

## Why the text is soft

The game draws all its text from bitmap fonts (ui/FFont.cpp): a texture of glyphs plus a .fnt of where each is. The
main font, `NewFontWithButtons_150`, ships as one 512 x 512 DXT5 texture without mipmaps, about 25 pixels to a
capital (Firaxis's tool made 67 / 75 / 100 / 120 / 150 sizes; only 150 is in the packs). DrawHudText scales a
texel to `height / 768 * size / 100` screen pixels (the 4:3 interface is 640 units wide; size 100 is the common
one, 50 to 150 occur), so at 2560 x 1440 the texture is magnified 1.9x and at 3840 x 2160 2.8x (4.2x at size 150),
bilinearly. Its DXT5 blocks add their own noise.

Fonts the game loads (everything else in the packs is never loaded: `newfont18_gold`, `piratesxmenufontgold3`):

| .fnt | texture | where |
|---|---|---|
| NewFontWithButtons_150 | 512 x 512 DXT5, white + black shadow, recoloured | everything: HUD, boxes, town card, menus, world labels |
| capt kidd 30pt / 48pt | 512 x 512 / 1024 x 512 DXT3, gold baked in | pause-menu pages, status, log, map, Pedia, trade screen headings, main and options menus |
| piratesHand | 512 x 512 DXT5, white | the pages' handwriting (log, trade, Hall of Fame) |
| signupfont_48pt | 1024 x 512 DXT3, white | the new-game sign-up, the credits |

## What we do

Ship each font's texture again at 4x (2x for the 1024-wide ones), `pirates64_assets\fonts\<fnt name>_hd.dds` beside
the exe: every glyph at exactly four (two) times its original place, uncompressed A8R8G8B8 with a full mip chain.
The .fnt is the original's. FFont::Load (`PIRATES_MODERN`) loads our texture when the file is there and is a whole
multiple of the size the .fnt was made for, and keeps the .fnt's texture size (512) as the font's
`m_textureWidth / m_textureHeight`. Those two are the only place the texture's size enters the layout (BuildFontText
turns a glyph's width and the line height into texture fractions with them); glyph u, v are already fractions. So
every quad, advance, line break, measurement and the text cache are the original's to the bit, and only the texels
are finer. A missing file gives the original texture.

Mipmaps rather than picking an atlas by screen height: one file, and at 1024 x 768 (a quarter of the 4x texture's
density, an eighth at size 50) trilinear filtering samples a properly filtered level, where the original, which has
no mipmaps, aliases. The mip chain is made by our script (alpha-weighted box filter), not by the engine. The
texturing property stays FILTER_TRILERP like the original's; with Trilinear Filtering switched off in the options the
mip filter is none and the 4x texture is sampled at level 0 only, which aliases at low resolutions (not looked at:
the option is on by default).

Memory: 22 MB per 2048 x 2048 texture with mips (11 MB for the 2x ones), 89 MB for all five, about 11 MB
compressed in the release archive.

## How the textures are made (`tools/assets/font_hires.py`)

Main font. Each pixel is modelled as a white face (coverage f, a slight shade c) over a black drop shadow (coverage
s): alpha = f + s (1 - f), colour x alpha = c f. The shadow is fitted (offset 0.75 right, 1.5 down, Gaussian blur
1.0, opacity 0.55, in original pixels) and f is what the alpha leaves once the shadow is taken out (up and left of
a glyph f is exactly the alpha). Only f is upscaled, per glyph with empty padding so no glyph sees its neighbours;
the shadow is re-made from the upscaled face with the fitted parameters, and c is the original's shade, smoothed
(the DXT5 noise in it read as blotches magnified) and magnified. Candidates for f:

- `gan-<model>`: a learned 4x upscaler (Real-ESRGAN family; `realesr-general-x4v3`, `RealESRGAN_x4plus`,
  `RealESRGAN_x4plus_anime_6B`; weights pinned in `tools/assets/font_models.lock.toml`).
- `trace`: f supersampled 8x (cubic), thresholded at half coverage, traced with potrace, filled at 4x with 8 x 8
  supersampling.
- `gantrace-<model>`: the GAN's f traced the same way (the GAN's shapes, outline edges exact).

The four gamepad buttons and the coin are pictures: their premultiplied colour and alpha are upscaled by the GAN.

Capt Kidd, the handwriting and the sign-up font (`ganalpha`): only the alpha (the shape) through the GAN; the colour
is the original's, carried outwards into the empty pixels and magnified cubically. The GAN's own colour brightened
and saturated the Capt Kidd gold and wiped its grain.

Fidelity check: the 4x result box-filtered back to 1x against the original, per glyph (rms of alpha about 0.035 for
every candidate; printed by `build`).

    build/fontvenv/Scripts/python tools/assets/font_hires.py build --font main [--method gan|trace|gantrace|ganalpha] [--model M]
    build/fontvenv/Scripts/python tools/assets/font_hires.py sheet --font main     # build/font_hires/main/*.png
    build/fontvenv/Scripts/python tools/assets/font_hires.py ship --font main --method gan-realesr-general-x4v3

The venv: `tools/assets/font_requirements.txt` (torch 2.11 cu128 on Python 3.14; weights download to
`artifacts/models/realesrgan/` and are checked against the lock).

## Shipped (pending the user's look)

- Main font: `gan-realesr-general-x4v3`. Of the candidates it has the cleanest outlines: the pure trace wobbles (it
  traces DXT5 noise at 25 pixels a glyph), `gantrace` inherits a few small dents, `x4plus` leaves texture in the
  strokes, `anime_6B` rounds the serifs most. At 2160p the edge softness of the GAN result is under a screen pixel.
  Known: the gamepad buttons got a darker rim than the original's.
- Capt Kidd 30pt / 48pt, piratesHand, signupfont_48pt: `ganalpha-realesr-general-x4v3`. The handwriting's thinnest
  strokes come out thinner, with a few gaps.

## Verified (headless, build/run64_font)

Before (fonts folder renamed away) and after, same career (cdb forces srand), at 1024 x 768, 1527 x 1046,
2560 x 1440 and 3840 x 2160 (the hidden window can be larger than the 2560 x 1440 desktop): town card, governor box,
sailing HUD and keypad, status page, pause menu, main menu, options, video options. `compare.py` writes the 100%
crops (`shots/compare_<size>_<shot>.png`) and registers every differing text region after against before: on the
static screens every region is within 0.11 px up to 1440p and 0.53 px at 2160p (the finer glyph shapes move the
centroid, nothing moved by a pixel), with the same line breaks. The sea and the governor scene move under the text,
so their numbers are the background's; their crops show the same placement. At 1024 x 768 the mipmapped text is as
crisp as the original and does not alias. cdb read back 512 x 512 / 34 for the font's texture size and line height
in both runs.

## The Captain Kidd demo TTF

`artifacts/fonts/captain_kidd/CAPTKD__.TTF` (supplied by the user; the Scriptorium shareware demo, not shipped):
A-Z and a-z only, and its a-z are small capitals. Fitted at one size over the Capt Kidd 48pt capitals
(`tools/assets/font_ttf_compare.py`, build/font_hires/ttf_compare_kidd48.png): B-Z match outline for outline (IoU
0.73-0.86, the rest is the atlas's drop shadow); the game's A is a different swash A, its R has a straight leg, its
Q a shorter tail. The game's lowercase is not in the demo. The Capt Kidd atlas's lowercase and the main font's are the
same design by eye (two-storey g, curled y, p, q, j; build/font_hires/ttf_compare_lowercase.png), so the main font
looks like a relative of Captain Kidd with plainer capitals; if so, a full Captain Kidd would guide a trace of the
main font's lowercase. The demo cannot (no lowercase), and its capitals are not the main font's. No atlas was made from the TTF:
it covers 24 of the 186 glyphs.
