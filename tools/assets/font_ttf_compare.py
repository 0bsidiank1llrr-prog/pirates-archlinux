"""Is the Capt Kidd atlas the Captain Kidd typeface? Overlays the demo TTF's capitals on the game's glyphs.

The user's TTF (artifacts/fonts/captain_kidd/CAPTKD__.TTF, the Scriptorium shareware demo, not shipped) has A-Z and
a-z only, and its a-z are small capitals. Each atlas capital is compared with the TTF's at one size for the whole font
(fitted) and its best offset: IoU of the glyph's opaque pixels and the TTF's filled ones, at 4x. Also renders the
TTF's lowercase next to the main font's and the atlas's lowercase, to see whether the main font is a relative.

    python tools/assets/font_ttf_compare.py   -> build/font_hires/ttf_compare_<font>.png, IoU table on stdout
"""
import sys
from pathlib import Path

import numpy as np
from PIL import Image, ImageDraw, ImageFont
from scipy import ndimage

sys.path.insert(0, str(Path(__file__).resolve().parent))
from font_hires import FONTS, Fnt, ROOT, UNPACKED, WORK, load_atlas  # noqa: E402

TTF = ROOT / 'artifacts' / 'fonts' / 'captain_kidd' / 'CAPTKD__.TTF'
K = 4


def ttf_mask(ch, size, w, h, dx, dy):
    img = Image.new('L', (w, h), 0)
    ImageDraw.Draw(img).text((dx, dy), ch, font=ImageFont.truetype(str(TTF), size), fill=255, anchor='ls')
    return np.asarray(img) > 127


def fit(font):
    fnt = Fnt(UNPACKED / FONTS[font]['fnt'])
    atlas = load_atlas(UNPACKED / FONTS[font]['tex'])
    caps = [chr(c) for c in range(ord('A'), ord('Z') + 1)]
    glyphs = {}
    for ch in caps:
        x, y, w, h = fnt.rect(fnt.index[ch])
        a = atlas[y:y + h, x:x + w, 3]
        big = ndimage.zoom(a, K, order=1) > 0.5
        glyphs[ch] = np.pad(big, 8 * K)
    # the baseline: the bottom of the capitals' opaque rows, most common value
    bottoms = [np.nonzero(g.any(axis=1))[0].max() for g in glyphs.values()]
    base = int(np.median(bottoms)) + 1
    heights = [base - np.nonzero(g.any(axis=1))[0].min() for g in glyphs.values()]
    cap = float(np.median(heights))
    best = None
    for size in np.arange(cap * 0.9, cap * 1.8, cap * 0.05):
        ious = {}
        for ch, g in glyphs.items():
            cols = np.nonzero(g.any(axis=0))[0]
            top = 0.0
            for ox in range(int(cols.min()) - 6 * K, int(cols.min()) + 6 * K, K // 2):
                for oy in range(base - 2 * K, base + 2 * K + 1, K // 2):
                    m = ttf_mask(ch, int(size), g.shape[1], g.shape[0], ox, oy)
                    inter = (m & g).sum()
                    iou = inter / max((m | g).sum(), 1)
                    if iou > top:
                        top = iou
            ious[ch] = top
        score = np.mean(list(ious.values()))
        if best is None or score > best[0]:
            best = (score, size, ious)
    return fnt, atlas, glyphs, base, best


def main():
    for font in ('kidd48',):
        fnt, atlas, glyphs, base, (score, size, ious) = fit(font)
        print(f'{font}: TTF size {size:.0f} px at {K}x, mean IoU {score:.3f}')
        print('  ' + ' '.join(f'{ch}:{v:.2f}' for ch, v in ious.items()))
        # sheet: atlas glyph in grey, TTF outline in red, best offset
        cells = []
        for ch, g in glyphs.items():
            cols = np.nonzero(g.any(axis=0))[0]
            top, arg = 0.0, (0, 0)
            for ox in range(int(cols.min()) - 6 * K, int(cols.min()) + 6 * K, K // 2):
                for oy in range(base - 2 * K, base + 2 * K + 1, K // 2):
                    m = ttf_mask(ch, int(size), g.shape[1], g.shape[0], ox, oy)
                    iou = (m & g).sum() / max((m | g).sum(), 1)
                    if iou > top:
                        top, arg = iou, (ox, oy)
            m = ttf_mask(ch, int(size), g.shape[1], g.shape[0], *arg)
            edge = m & ~ndimage.binary_erosion(m, iterations=2)
            rgb = np.full(g.shape + (3,), 255, np.uint8)
            rgb[g] = (150, 150, 150)
            rgb[edge] = (220, 0, 0)
            cells.append(Image.fromarray(rgb))
        W = sum(c.width for c in cells[:13])
        H = max(c.height for c in cells) * 2
        out = Image.new('RGB', (W, H + 40), (255, 255, 255))
        x = 0
        for i, c in enumerate(cells):
            if i == 13:
                x = 0
            out.paste(c, (x, (i // 13) * (H // 2)))
            x += c.width
        # lowercase: the TTF's, the atlas's and the main font's
        d = ImageDraw.Draw(out)
        d.text((4, H + 2), 'grey: game atlas (opaque at 4x); red: demo TTF outline at the fitted size and offset',
               fill=(0, 0, 0))
        path = WORK / f'ttf_compare_{font}.png'
        out.save(path)
        print(path)
    # lowercase strip
    words = 'abcdefghijklmnopqrstuvwxyz'
    strip = Image.new('RGB', (1400, 260), (40, 60, 90))
    d = ImageDraw.Draw(strip)
    d.text((8, 4), 'demo TTF lowercase:', fill=(255, 255, 0))
    d.text((8, 20), words, font=ImageFont.truetype(str(TTF), 56), fill=(255, 255, 255))
    for row, font in ((1, 'kidd48'), (2, 'main')):
        fnt = Fnt(UNPACKED / FONTS[font]['fnt'])
        atlas = load_atlas(UNPACKED / FONTS[font]['tex'])
        d.text((8, 4 + row * 85), f'{font} atlas lowercase:', fill=(255, 255, 0))
        x = 8
        for ch in words:
            gx, gy, w, h = fnt.rect(fnt.index[ch])
            g = Image.fromarray((atlas[gy:gy + h, gx:gx + w] * 255).astype(np.uint8))
            k = 64 / h
            g = g.resize((max(1, int(w * k)), 64), Image.BICUBIC)
            strip.paste(g, (x, 20 + row * 85), g)
            x += g.width + 2
    path = WORK / 'ttf_compare_lowercase.png'
    strip.save(path)
    print(path)


if __name__ == '__main__':
    main()
