"""The WASD keypad's key labels as pictures in the look of the keypad faces' painted digits (docs/features/controls.md).

The faces' digits are a serif in bevelled, shiny gold with a soft black drop shadow, painted into the art; no font
the game ships has that face or that gold. So the labels are made here, one small TGA per label:
1. The glyphs: Crimson Text SemiBold (artifacts/fonts/crimsontext, from Google Fonts' repository; SOURCE.txt beside it
   has the URL and hash): of the open fonts fetched and the serifs installed with Windows (Goudy Old Style, Book
   Antiqua, Palatino, Times, Garamond, Calisto, Perpetua, Cambria, Constantia, Georgia, ...) overlaid on the painted
   1-9 (build/keypad_font_overlay.png, build/keypad_label_font_candidates.png), it and Calisto MT Bold come closest,
   and SemiBold has the digits' stroke weight. Scaled so its figures are the painted digits' height.
2. The gold: learned from the painted digits themselves. Every opaque pixel of the nine digits gives its colour and
   where it sits in the glyph (the slope of the blurred outline, the depth from the edge, the height in the glyph);
   a glyph's pixel takes the mean colour of the painted pixels nearest in those terms. The bevel and the highlights
   come with it.
3. The shadow: the digits' own (clean_keypad.SHADOW['A']: black, 0.67 x the alpha blurred 1.6 px, moved 2 px right and
   3 px down), baked under the glyph.
Each label is made at 1, 2 and 4 times the faces' pixel size: the HUD draws quads with bilinear filtering and no
mipmaps, so the game picks the set it magnifies or minifies least (sailing/SailingLoop.cpp). A label's picture is
centred on its glyphs (across: their ink; down: the middle of the figures' height), so drawing it centred on a
digit's centre puts it where the digit was.

    python tools/assets/keypad_labels.py [--check]

Writes dist/pirates64_assets/labels/<name>_<k>x.tga (name: a..z, 0..9, space, f1..f12); --check writes
build/keypad_labels_digits.png (the generated 1-9 beside the painted ones, 6x, on the plain and highlighted keys)
and build/keypad_labels_all.png.
"""
import argparse
from pathlib import Path

import numpy as np
from PIL import Image, ImageDraw, ImageFont
from scipy import ndimage
from scipy.spatial import cKDTree

import clean_keypad as ck

ROOT = ck.ROOT
FONT = ROOT / 'artifacts' / 'fonts' / 'crimsontext' / 'CrimsonText-SemiBold.ttf'
FONT_SHA256 = '802e84000740fec2a9fbe0ae09b6b6811bd86a78a0173b15d44450a1530e9410'
OUT_DIR = ck.OUT_DIR / 'labels'
SCALES = (1, 2, 4)
LABELS = ([chr(c) for c in range(ord('A'), ord('Z') + 1)] + [str(d) for d in range(10)] + ['Space'] +
          [f'F{n}' for n in range(1, 13)])
# Labels longer than one glyph are set smaller, as the game would shrink them anyway: "Space" to this share of the
# digits' height (it then still fits a key's corner at the game's 14-unit width limit, about 22 face pixels), the
# F keys to 80 % (two glyphs where the digit had one).
SHRINK = {'Space': 0.5}
BLUR = 0.8        # face pixels: the outline's slope is taken on the alpha blurred this much
DEPTH_MAX = 3.0   # face pixels: deeper than this from the edge is "inside"
NEIGHBOURS = 8
RENDER = 512      # font size of the master rendering (pixels)


def painted_digits():
    """For each digit 1-9: its alpha and straight colour (the template's body), cut to its ink."""
    faces = {n: ck.read_tga(ck.source_path(n)) for n in {t[0] for t in ck.TEMPLATES}}
    out = {}
    for key in range(9):
        a, c = ck.template(faces, key)
        ys, xs = np.nonzero(a > 0)
        y0, y1, x0, x1 = ys.min(), ys.max() + 1, xs.min(), xs.max() + 1
        out['789456123'[key]] = (a[y0 - 3:y1 + 3, x0 - 3:x1 + 3], c[y0 - 3:y1 + 3, x0 - 3:x1 + 3, :3])
    return out


def features(alpha, scale, top, height):
    """Per pixel: the slope of the blurred outline (x, y; per face pixel), the depth from the edge (face pixels, to
    DEPTH_MAX) and the height in the glyph (0 at the figures' top, 1 at the baseline)."""
    blurred = ndimage.gaussian_filter(alpha, BLUR * scale)
    gy, gx = np.gradient(blurred)
    depth = np.minimum(ndimage.distance_transform_edt(alpha > 0.5) / scale, DEPTH_MAX)
    v = (np.arange(alpha.shape[0])[:, None] - top) / height
    v = np.broadcast_to(v, alpha.shape)
    return np.stack([gx * scale, gy * scale, depth / DEPTH_MAX, np.clip(v, -0.2, 1.2)], axis=-1)


WEIGHTS = np.array([1.0, 1.0, 0.8, 0.5])


def material(digits):
    """The kd-tree of the painted digits' opaque pixels' features, and their colours."""
    feats, cols = [], []
    for ch, (a, c) in digits.items():
        ys = np.nonzero((a > 0.5).any(axis=1))[0]
        f = features(a, 1, ys.min(), ys.max() + 1 - ys.min())
        m = a > 0.9
        feats.append(f[m] * WEIGHTS)
        cols.append(c[m])
    return cKDTree(np.concatenate(feats)), np.concatenate(cols)


def render(text, height):
    """Alpha of text at a size whose figures are height pixels tall; and the figures' top and baseline rows."""
    font = ImageFont.truetype(str(FONT), RENDER)
    ref = font.getbbox('0123456789')
    fig_h = ref[3] - ref[1]
    s = height / fig_h
    size = max(8, round(RENDER * s))
    font = ImageFont.truetype(str(FONT), size)
    ref = font.getbbox('0123456789')
    pad = size
    w = font.getbbox(text)[2] + 2 * pad
    im = Image.new('L', (w, size * 3), 0)
    ImageDraw.Draw(im).text((pad, size), text, font=font, fill=255)
    a = np.array(im) / 255
    return a, size + ref[1], size + ref[3]


def bake(text, scale, tree, colours, digit_height):
    """The label's premultiplied RGBA at scale x the faces' pixels, centred as described above."""
    k = SHRINK.get(text, 0.8 if len(text) > 1 else 1.0)
    h = digit_height * scale * k
    a, top, base = render(text, h)
    f = features(a, scale, top, base - top)
    m = a > 0.01
    dist, idx = tree.query(f[m] * WEIGHTS, k=NEIGHBOURS)
    w = 1 / (dist + 1e-3)
    colour = np.zeros(a.shape + (3,))
    colour[m] = (colours[idx] * w[..., None]).sum(axis=1) / w.sum(axis=1)[:, None]
    sh = ck.SHADOW['A']
    shadow = sh['strength'] * ndimage.shift(ndimage.gaussian_filter(a, sh['sigma'] * scale),
                                           (sh['dy'] * scale, sh['dx'] * scale), order=1)
    shadow = np.clip(shadow, 0, 1)
    alpha = a + shadow * (1 - a)
    premult = colour * a[..., None]
    # centred: across on the ink, down on the figures' middle
    xs = np.nonzero((a > 0.5).any(axis=0))[0]
    cx = (xs.min() + xs.max() + 1) / 2
    cy = (top + base) / 2
    ys_all, xs_all = np.nonzero(alpha > 1 / 255)
    half_w = max(cx - xs_all.min(), xs_all.max() + 1 - cx)
    half_h = max(cy - ys_all.min(), ys_all.max() + 1 - cy)
    x0, x1 = int(np.floor(cx - half_w)), int(np.ceil(cx + half_w))
    y0, y1 = int(np.floor(cy - half_h)), int(np.ceil(cy + half_h))
    # the centre on a pixel boundary: an even size around a whole-pixel centre
    x0 = int(round(cx)) - (int(round(cx)) - x0)
    out = np.zeros((y1 - y0, x1 - x0, 4))
    out[..., :3] = premult[y0:y1, x0:x1]
    out[..., 3] = alpha[y0:y1, x0:x1]
    return out


def write_tga(path, premult):
    a = np.clip(premult[..., 3:4], 0, 1)
    rgb = np.where(a > 1e-6, premult[..., :3] / np.maximum(a, 1e-6), 0)
    rgba = np.concatenate([np.clip(rgb, 0, 255), a * 255], axis=2)
    h, w = rgba.shape[:2]
    pixels = np.clip(np.rint(rgba), 0, 255).astype(np.uint8)[..., [2, 1, 0, 3]][::-1]
    header = bytes([0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, w & 255, w >> 8, h & 255, h >> 8, 32, 8])
    path.write_bytes(header + pixels.tobytes())


def file_name(text):
    return text.lower()


def over(premult, bg):
    a = np.clip(premult[..., 3:4], 0, 1)
    return premult[..., :3] + bg * (1 - a)


def check(digits, baked):
    up = np.array(Image.open(ck.source_path('button_up.dds')).convert('RGB')).astype(float)
    hi = np.array(Image.open(ck.source_path('button_highlight.dds')).convert('RGB')).astype(float)
    bgs = [up[20, 20], hi[64, 64]]
    tiles = []
    for ch in '123456789':
        a, c = digits[ch]
        # the painted digit with its own shadow: the template's whole box from the clean face
        painted = np.concatenate([c * a[..., None], a[..., None]], axis=2)
        sh = ck.SHADOW['A']
        s = np.clip(sh['strength'] * ndimage.shift(ndimage.gaussian_filter(a, sh['sigma']), (sh['dy'], sh['dx']),
                                                   order=1), 0, 1)
        painted[..., 3] = a + s * (1 - a)
        ours = baked[ch, 1]
        H = max(painted.shape[0], ours.shape[0]) + 2
        W = max(painted.shape[1], ours.shape[1]) + 2
        for bg in bgs:
            for img in (painted, ours):
                t = np.ones((H, W, 3)) * bg
                y = (H - img.shape[0]) // 2
                x = (W - img.shape[1]) // 2
                t[y:y + img.shape[0], x:x + img.shape[1]] = over(img, bg)
                tiles.append(t)
    rows = [np.concatenate([np.pad(t, ((0, 0), (0, 2), (0, 0))) for t in tiles[i * 4:(i + 1) * 4]], axis=1)
            for i in range(9)]
    W = max(r.shape[1] for r in rows)
    sheet = np.concatenate([np.pad(r, ((0, 2), (0, W - r.shape[1]), (0, 0))) for r in rows], axis=0)
    im = Image.fromarray(np.clip(sheet, 0, 255).astype(np.uint8))
    im.resize((im.width * 6, im.height * 6), Image.NEAREST).save(ROOT / 'build' / 'keypad_labels_digits.png')
    # every label, each scale shown at the same on-screen size (the 2x and 4x ones minified)
    rows = []
    for scale in SCALES:
        tiles = []
        for text in LABELS:
            img = baked[text, scale]
            t = Image.fromarray(np.clip(over(img, bgs[0]), 0, 255).astype(np.uint8))
            t = t.resize((max(1, round(t.width / scale * 3)), max(1, round(t.height / scale * 3))), Image.BILINEAR)
            tiles.append(t)
        W = sum(t.width for t in tiles)
        H = max(t.height for t in tiles)
        row = Image.new('RGB', (W, H), tuple(int(v) for v in bgs[0]))
        x = 0
        for t in tiles:
            row.paste(t, (x, (H - t.height) // 2))
            x += t.width
        rows.append(row)
    sheet = Image.new('RGB', (max(r.width for r in rows), sum(r.height for r in rows)), (0, 0, 0))
    y = 0
    for r in rows:
        sheet.paste(r, (0, y))
        y += r.height
    sheet.save(ROOT / 'build' / 'keypad_labels_all.png')


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('--check', action='store_true')
    args = ap.parse_args()
    import hashlib
    if hashlib.sha256(FONT.read_bytes()).hexdigest() != FONT_SHA256:
        raise SystemExit(f'{FONT}: not the recorded file (see SOURCE.txt beside it)')
    digits = painted_digits()
    heights = [np.nonzero((a > 0.5).any(axis=1))[0] for a, _ in digits.values()]
    digit_height = float(np.mean([h.max() + 1 - h.min() for h in heights]))
    tree, colours = material(digits)
    OUT_DIR.mkdir(parents=True, exist_ok=True)
    baked = {}
    for text in LABELS:
        for scale in SCALES:
            img = bake(text, scale, tree, colours, digit_height)
            baked[text, scale] = img
            write_tga(OUT_DIR / f'{file_name(text)}_{scale}x.tga', img)
    print(f'{len(LABELS)} labels x {len(SCALES)} scales -> {OUT_DIR.relative_to(ROOT)} (digit height '
          f'{digit_height:.1f} face pixels)')
    if args.check:
        check(digits, baked)


if __name__ == '__main__':
    main()
