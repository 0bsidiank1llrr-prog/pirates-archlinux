"""The keypad faces without their painted digits, for the WASD control scheme (docs/features/controls.md).

Each of the eight keypad faces (keypad_nav.tga ...) is a 256 x 256 RGBA picture: the frame, the minimise tab, nine
icons and the number pad's nine digits, gold with a soft black drop shadow, in each key's top left corner. In the WASD
scheme the game draws the bound key's label there instead (sailing/SailingLoop.cpp DrawKeypadKeyLabel), so this
writes copies with the digits and their shadows taken out and every other pixel left as it is:

1. The digit's own pixels. A clean instance of each digit (one with nothing under it) is the template; it is found
   in each face by an integer shift (the faces were not all made with the digits at the same sub-pixel position, so
   the mask is grown by a pixel or two where the match is not exact, and digit-gold pixels near it are taken too).
2. The shadow. It is black, so where it lies over an icon it only darkened it: the shadow's alpha is modelled as the
   digit's alpha blurred, shifted and scaled (SHADOW, refitted per instance: fit_shadow), and the icon is recovered
   by undoing the "over" (icon = (out - shadow) / (1 - shadow alpha)). Where that leaves almost nothing, or the
   shadow is too dark to trust the model, the pixel joins the hole.
3. The holes. Where a digit crossed an icon that has a mirror image (most do: the arrows, the dance's hands, the
   hourglass, the duel's crosses), the hole is filled by seamless cloning from the mirrored icon (HAND); the rest by
   fill(): Laplace's equation from the pixels around, in two layers so that an icon's outline stays sharp.

The output is checked against the input: outside the digits' areas (template, grown mask and modelled shadow) every
pixel must be the original's, bit for bit.

Reads unpacked/ (tools/fpk), writes dist/pirates64_assets/keypad_*_wasd.tga in the originals' exact TGA layout
(header and footer copied) and, with --check, before / after sheets under build/keypad_clean/ and the count of
changed pixels outside the edited areas (must be 0).

    python tools/assets/clean_keypad.py [--check]
"""
import argparse
import csv
from pathlib import Path

import numpy as np
from PIL import Image, ImageDraw
from scipy import ndimage
from scipy.sparse import lil_matrix
from scipy.sparse.linalg import splu

ROOT = Path(__file__).resolve().parents[2]
UNPACKED = ROOT / 'unpacked'
OUT_DIR = ROOT / 'dist' / 'pirates64_assets'
CHECK_DIR = ROOT / 'build' / 'keypad_clean'

# name the game loads (sailing/GameModels.cpp; the lookup is by lower-case file name, and the .tga is the one
# loaded: SceneModel::Load passes the name on unchanged) -> the clean copy's name, and the digits' look: the dance
# face's digits have a darker, wider shadow than the others'.
FACES = [
    ('keypad_nav.tga', 'A'),
    ('keypad_shipbattles.tga', 'A'),
    ('keypad_duel.tga', 'A'),
    ('keypad_dance.tga', 'dance'),
    ('keypad_landbattle_a.tga', 'A'),
    ('keypad_landbattle_b.tga', 'A'),
    ('keypad_landbattle_c.tga', 'A'),
    ('keypad_landparty.tga', 'A'),
]

# Per key (0..8 = 7 8 9 / 4 5 6 / 1 2 3): the face with that digit on empty background and the digit's box there
# (x0, y0, x1, y1, inclusive, texture pixels).
TEMPLATES = [
    ('keypad_duel.tga', (39, 44, 52, 62)),
    ('keypad_landbattle_c.tga', (106, 44, 117, 63)),
    ('keypad_duel.tga', (169, 44, 181, 63)),
    ('keypad_duel.tga', (39, 110, 57, 129)),
    ('keypad_landbattle_b.tga', (102, 110, 116, 129)),
    ('keypad_nav.tga', (172, 110, 184, 129)),
    ('keypad_landbattle_c.tga', (40, 178, 48, 197)),
    ('keypad_landbattle_c.tga', (109, 177, 123, 196)),
    ('keypad_duel.tga', (171, 176, 183, 195)),
]

# The drop shadow: alpha = strength * gaussian(digit alpha, sigma) moved by (dx, dy). Fitted on clean instances
# (rms error about 2/255 for 'A', 7/255 for the dance's). Where the modelled shadow is darker than recover_max the
# model is not trusted (the digit hid its shadow there, so the fit never saw it, and dividing by 1 - alpha magnifies
# the error) and the pixel is filled instead of undone. gold_grow: the dance's digits are not quite the template's
# shape, so digit-gold pixels (GOLD) this close to the template are taken out too.
SHADOW = {
    'A': dict(sigma=1.6, dx=2.0, dy=3.0, strength=0.67, recover_max=0.55, gold_grow=0),
    'dance': dict(sigma=2.3, dx=2.25, dy=3.5, strength=1.55, recover_max=0.3, gold_grow=3),
}

# Below BLACK_LEVEL (max of R, G, B) a pixel is black: the shadows' colour. Undoing the shadow over nothing leaves
# the model's error as a faint alpha, which would show as a ghost of the digit; a black pixel left with no more than
# RESIDUE is filled instead (from the empty background or the icon's own soft shadow around it).
BLACK_LEVEL = 16
RESIDUE = 0.2
# Where the digit is exactly the template's: pixels under a digit layer at least this opaque are lost (undoing them
# would magnify the 8-bit rounding past what the eye forgives); the rest is undone.
EXACT_LOST = 0.7
# A clone in colour 'icon' keeps the donor's pixels at least this opaque (the icon), and empties the rest.
ICON_ALPHA = 0.7


def is_gold(img):
    """The digits' colours: yellow to dark gold, little blue (skin and the icons' metal have more)."""
    r, g, b, a = img[..., 0], img[..., 1], img[..., 2], img[..., 3]
    return (a > 128) & (r > 150) & (g > 100) & (b < 80) & (r >= g)

# Hand work, by (face, key): 'grow' widens the digit mask by more pixels; 'fill' adds rectangles (x0, y0, x1, y1,
# inclusive) to the hole; 'shift' forces the template's position; 'clone' fills the hole by seamless cloning from a
# key's icon mirrored ('h' left-right, 'v' up-down): most icons the digits cross have a mirror image on the same face
# (the arrows, the dance's hands) or are symmetric themselves (the hourglass, the lattice, the target). Its 'radius'
# is the position search's, 'colour' see clone(), 'clip' (x0, y0, x1, y1) limits the clone to a rectangle (the rest
# of the hole is filled plainly); 'no_back' fills without the background layer and 'soft' with the plain Laplace
# fill (see fill()).
NAV, SHIP, DUEL, DANCE = 'keypad_nav.tga', 'keypad_shipbattles.tga', 'keypad_duel.tga', 'keypad_dance.tga'
LBA, LBB, LBC, PARTY = ('keypad_landbattle_a.tga', 'keypad_landbattle_b.tga', 'keypad_landbattle_c.tga',
                        'keypad_landparty.tga')


def mirror(face, key, flip, radius=8, colour='auto', clip=None):
    return dict(face=face, key=key, flip=flip, radius=radius, colour=colour, clip=clip)


HAND = {
    (NAV, 0): dict(clone=mirror(NAV, 0, 'h')),
    # the curved arrows are not placed symmetrically: the copy's left edge would bring the frame's right border along
    (NAV, 3): dict(clone=mirror(NAV, 5, 'h', 12, clip=(42, 0, 255, 255))),
    # (SHIP, 3): no donor; the 4's strokes are thin here and filled from around them
    (PARTY, 0): dict(clone=mirror(PARTY, 0, 'h')),
    (PARTY, 1): dict(clone=mirror(LBA, 7, 'v', colour='icon')),
    (PARTY, 3): dict(clone=mirror(PARTY, 5, 'h', colour='icon')),
    (PARTY, 5): dict(clone=mirror(PARTY, 3, 'h', colour='icon')),
    (PARTY, 4): dict(no_back=True, inexact=True),
    (LBC, 3): dict(clone=mirror(LBC, 3, 'h', 12)),
    (DUEL, 0): dict(soft=True),
    # the 2 over the red cross's arm: not exactly the template's there (gold shows through when undone)
    (DUEL, 7): dict(inexact=True, clone=mirror(DUEL, 1, '', 12, 'gain', clip=(0, 0, 255, 189))),
    (DANCE, 1): dict(clone=mirror(DANCE, 1, 'h', 12)),
    (DANCE, 3): dict(clone=mirror(DANCE, 5, 'h')),
    (DANCE, 5): dict(clone=mirror(DANCE, 3, 'h')),
    (DANCE, 6): dict(clone=mirror(DANCE, 8, 'h')),
    (DANCE, 7): dict(clone=mirror(DANCE, 7, 'h', 12)),
    (DANCE, 8): dict(clone=mirror(DANCE, 6, 'h')),
}
for _face in (LBA, LBB):
    # the mirrored arrows' icons only: their drop shadows would fall to the wrong side
    for _dst, _src, _flip in ((0, 2, 'h'), (1, 7, 'v'), (3, 5, 'h'), (5, 3, 'h'), (6, 8, 'h'), (8, 6, 'h')):
        HAND[_face, _dst] = dict(clone=mirror(_face, _src, _flip, colour='icon'))
    # the 2's shaft from the 8's, but not down to its head's barb: the two heads are not the same distance from the
    # shafts' ends
    # (and the shadow left of the shaft, where the model leaves a smudge, is taken from the copy too)
    # (left of the shaft the copy stops above the 8's head, whose barb and shadow would come along); the head's left
    # barb from its right one, mirrored about the shaft, without the right one's drop shadow (it falls to the right)
    HAND[_face, 7] = dict(clone=[mirror(_face, 1, 'v', clip=(124, 0, 255, 255)),
                                 mirror(_face, 1, 'v', clip=(0, 0, 123, 184)),
                                 mirror(_face, 7, 'h', colour='icon', clip=(0, 185, 123, 255))],
                          fill=[(106, 176, 124, 197)])


def read_tga(path):
    data = path.read_bytes()
    w, h = data[12] | data[13] << 8, data[14] | data[15] << 8
    assert data[2] == 2 and data[16] == 32 and (data[17] & 0x0f) == 8, path
    pixels = np.frombuffer(data, np.uint8, w * h * 4, 18).reshape(h, w, 4)
    if not data[17] & 0x20:
        pixels = pixels[::-1]
    rgba = pixels[..., [2, 1, 0, 3]].astype(np.float64)
    return rgba, data


def write_tga(path, rgba, original):
    """Same header, same footer, same row order as the original."""
    w, h = original[12] | original[13] << 8, original[14] | original[15] << 8
    pixels = np.clip(np.rint(rgba), 0, 255).astype(np.uint8)[..., [2, 1, 0, 3]]
    if not original[17] & 0x20:
        pixels = pixels[::-1]
    path.write_bytes(original[:18] + pixels.tobytes() + original[18 + w * h * 4:])


def source_path(name):
    with open(UNPACKED / 'index.tsv', newline='', encoding='utf-8') as f:
        for row in csv.reader(f, delimiter='\t'):
            if row and not row[0].startswith('#') and row[1].lower() == name:
                return UNPACKED / row[0] / row[1]
    raise FileNotFoundError(name)


def premultiply(rgba):
    a = rgba[..., 3:4] / 255.0
    return np.concatenate([rgba[..., :3] * a, a], axis=2)


def unpremultiply(p):
    a = np.clip(p[..., 3:4], 0, 1)
    rgb = np.where(a > 1e-6, p[..., :3] / np.maximum(a, 1e-6), 0)
    rgb = np.clip(rgb, 0, 255)
    rgb[a[..., 0] < 0.5 / 255] = 0
    return np.concatenate([rgb, a * 255], axis=2)


def template(faces, key):
    """The digit's alpha and colour on a 256 x 256 canvas, and its core (fully opaque body pixels)."""
    name, (x0, y0, x1, y1) = TEMPLATES[key]
    img = faces[name][0]
    alpha = np.zeros(img.shape[:2])
    box = img[y0:y1 + 1, x0:x1 + 1]
    body = box[..., :3].max(axis=2) >= BLACK_LEVEL
    alpha[y0:y1 + 1, x0:x1 + 1] = np.where(body, box[..., 3] / 255.0, 0)
    colour = np.zeros_like(img)
    colour[y0:y1 + 1, x0:x1 + 1] = box
    return alpha, colour


def register(img, alpha, colour, key, name):
    """The integer shift that puts the template's opaque core on matching pixels, and the share that match."""
    if (name, key) in HAND and 'shift' in HAND[name, key]:
        dx, dy = HAND[name, key]['shift']
        return dx, dy, None
    core = alpha > 0.94
    ys, xs = np.nonzero(core)
    best = None
    for dy in range(-4, 5):
        for dx in range(-4, 5):
            t = img[ys + dy, xs + dx]
            ok = (t[:, 3] > 240) & (np.abs(t[:, :3] - colour[ys, xs, :3]).max(axis=1) <= 28)
            score = ok.mean()
            if best is None or score > best[2] + 1e-9 or (abs(score - best[2]) < 1e-9 and abs(dx) + abs(dy) <
                                                          abs(best[0]) + abs(best[1])):
                best = (dx, dy, score)
    return best


def poisson(values, solve, fixed, guide=None):
    """Solves for the solve pixels: Laplace's equation (guide None) or Poisson's with the guide's gradients (seamless
    cloning), the fixed pixels as boundary and no flow across any other neighbour. Components of solve with no fixed
    neighbour are left out. Returns (values with the solved pixels replaced, solved mask)."""
    h, w = solve.shape
    lab, _ = ndimage.label(solve)
    touching = np.unique(lab[ndimage.binary_dilation(fixed) & solve])
    solve = np.isin(lab, touching[touching > 0])
    ys, xs = np.nonzero(solve)
    idx = -np.ones(solve.shape, np.int64)
    idx[ys, xs] = np.arange(len(ys))
    out = values.copy()
    if len(ys) == 0:
        return out, solve
    A = lil_matrix((len(ys), len(ys)))
    b = np.zeros((len(ys), values.shape[2]))
    for i, (y, x) in enumerate(zip(ys, xs)):
        for ny, nx in ((y - 1, x), (y + 1, x), (y, x - 1), (y, x + 1)):
            if not (0 <= ny < h and 0 <= nx < w):
                continue
            if idx[ny, nx] >= 0:
                A[i, idx[ny, nx]] = -1
            elif fixed[ny, nx]:
                b[i] += values[ny, nx]
            else:
                continue
            A[i, i] += 1
            if guide is not None:
                b[i] += guide[y, x] - guide[ny, nx]
    lu = splu(A.tocsc())
    for c in range(values.shape[2]):
        out[ys, xs, c] = lu.solve(b[:, c])
    return out, solve


def smoothstep(e0, e1, x):
    t = np.clip((x - e0) / (e1 - e0), 0, 1)
    return t * t * (3 - 2 * t)


def fill(p, solve, fixed, no_back=None, soft=None):
    """Fills the solve pixels of the premultiplied image p from the fixed ones around them. A plain Laplace fill
    leaves a soft ramp where the hole crosses an icon's outline, so the hole is filled as two layers: the icon (from
    its opaque pixels only) over the background (from the rest: empty, or the icons' soft shadows), with the icon's
    coverage switching from 0 to 1 along the middle of the Laplace alpha's ramp between the two: a sharp outline
    continued across the hole. In no_back the background layer is left empty (where the hole's surroundings are
    thin half-transparent lines, which would otherwise fill it with a haze). In soft the plain Laplace fill is kept
    (an icon that is itself a soft gradient, such as a sword's motion trail)."""
    opaque = fixed & (p[..., 3] >= 0.9)
    whole, _ = poisson(p, solve, fixed)
    back, back_ok = poisson(p, solve, fixed & ~opaque)
    back = np.where(back_ok[..., None], back, 0)
    if no_back is not None:
        back[no_back] = 0
    straight = np.where(p[..., 3:4] > 1e-6, p[..., :3] / np.maximum(p[..., 3:4], 1e-6), 0)
    icon, icon_ok = poisson(straight, solve, opaque)
    t = (whole[..., 3] - back[..., 3]) / np.maximum(1 - back[..., 3], 1e-6)
    e = np.where(icon_ok, smoothstep(0.35, 0.65, t), 0)[..., None]
    out = p.copy()
    filled = e * np.concatenate([icon, np.ones_like(e)], axis=2) + (1 - e) * back
    if soft is not None:
        filled[soft] = whole[soft]
    out[solve] = filled[solve]
    return out


def transformed(img, flip, oy, ox):
    """img sampled at (y + oy, x + ox), x mirrored first for 'h' (x -> -x) and y for 'v'; zero outside."""
    h, w = img.shape[:2]
    ys, xs = np.mgrid[0:h, 0:w]
    sy = (-ys if 'v' in flip else ys) + oy
    sx = (-xs if 'h' in flip else xs) + ox
    ok = (sy >= 0) & (sy < h) & (sx >= 0) & (sx < w)
    out = np.zeros_like(img)
    out[ok] = img[sy[ok], sx[ok]]
    return out


def cell_centre(key):
    return 67.2 + 64 * (key // 3), 62.4 + 64 * (key % 3)


def straight_colour(p):
    return np.where(p[..., 3:4] > 1e-6, p[..., :3] / np.maximum(p[..., 3:4], 1e-6), 0)


def clone(p, hole, known, source, src_key, dst_key, flip, radius, colour):
    """Fills hole from a mirrored copy of an icon (the donor): its position is the one whose pixels agree best with
    the known pixels around the hole. colour 'copy': the donor's own pixels, colour and alpha; 'gain': the same with
    its colour matched to the target's around the hole first; 'poisson': seamless cloning (Poisson's equation on the
    alpha and the straight colour with the donor's gradients), for thin holes, where a donor lit from the other side
    would show the hole's shape; 'icon': the donor's pixels where it is opaque, nothing elsewhere. Returns (filled, offset, agreement error)."""
    cy_s, cx_s = cell_centre(src_key)
    cy_d, cx_d = cell_centre(dst_key)
    gy = round(cy_s + cy_d) if 'v' in flip else round(cy_s - cy_d)
    gx = round(cx_s + cx_d) if 'h' in flip else round(cx_s - cx_d)
    ring = ndimage.binary_dilation(hole, iterations=5) & known & (p[..., 3] > 0.02)
    best = None
    for oy in range(gy - radius, gy + radius + 1):
        for ox in range(gx - radius, gx + radius + 1):
            g = transformed(source, flip, oy, ox)
            err = np.abs(g[ring, 3] - p[ring, 3]).mean() + np.abs(g[ring, :3] - p[ring, :3]).mean() / 255
            if best is None or err < best[0]:
                best = (err, oy, ox, g)
    err, oy, ox, g = best
    if colour in ('copy', 'gain', 'icon'):
        # the donor's own pixels, colour and alpha, so its edges stay as crisp as drawn; 'gain' first matches its
        # colour to the target's on the opaque pixels around the hole (a mirror image lit from the other side);
        # 'icon' does that and keeps only the donor's icon: its half-transparent outskirts (its own drop shadow, which
        # a mirror image would cast to the wrong side) become empty
        if colour in ('gain', 'icon'):
            both = ring & (p[..., 3] >= 0.9) & (g[..., 3] >= 0.9)
            if both.sum() >= 8:
                gain = np.clip(p[both, :3].sum(axis=0) / np.maximum(g[both, :3].sum(axis=0), 1e-6), 0.75, 1.33)
                g = g.copy()
                g[..., :3] = np.minimum(g[..., :3] * gain, g[..., 3:4] * 255)
        if colour == 'icon':
            g = np.where(g[..., 3:4] >= ICON_ALPHA, g, 0)
        out = p.copy()
        out[hole] = g[hole]
        return out, (oy, ox), err
    alpha, _ = poisson(p[..., 3:4], hole, known, guide=g[..., 3:4])
    alpha = np.clip(alpha, 0, 1)
    rgb, _ = poisson(straight_colour(p), hole, known, guide=straight_colour(g))
    # where the result is mostly transparent (an outline's edge, a shadow) the solved colour is unstable and can take
    # a hue neither side has: the copy's own colour is used there
    rgb = np.where(alpha < 0.5, straight_colour(g), np.clip(rgb, 0, 255))
    out = p.copy()
    out[hole] = np.concatenate([rgb * alpha, alpha], axis=2)[hole]
    return out, (oy, ox), err


def analyse(faces, name, look, log):
    """The holes (digit and the shadow that cannot be undone), per key, and the face with the rest of the shadow
    undone (premultiplied)."""
    img, _ = faces[name]
    p = premultiply(img)
    edited = np.zeros(img.shape[:2], bool)
    holes = []
    exacts = []
    sh = SHADOW[look]
    for key in range(9):
        alpha, colour = template(faces, key)
        dx, dy, score = register(img, alpha, colour, key, name)
        a = ndimage.shift(alpha, (dy, dx), order=0)
        c = ndimage.shift(colour, (dy, dx, 0), order=0)
        hand = HAND.get((name, key), {})
        black = img[..., :3].max(axis=2) < BLACK_LEVEL
        # Exact: the digit is the template's, pixel for pixel (its opaque core matches to 3 levels). Then the digit
        # layer is known exactly (the template's body, over the fitted shadow), and every pixel it does not cover
        # fully is undone exactly: only the opaque core is lost.
        core = a > 0.985
        exact = np.abs(img[core] - c[core]).max(axis=1).__le__(6).mean() >= 0.9
        if exact and not hand.get('inexact'):
            body = a > 0
            shadow, fit = fit_shadow(img, a, ndimage.binary_dilation(body), black, sh)
            layer = np.where(body[..., None], premultiply(c), 0)
            layer[~body, 3] = np.clip(shadow[~body], 0, 0.98)
            la = layer[..., 3]
            footprint = la > 1 / 255
            lost = footprint & (la >= EXACT_LOST)
            undo = footprint & ~lost
            u = 1 - la[undo][:, None]
            q = (p[undo] - layer[undo]) / u
            q[:, 3] = np.clip(q[:, 3], 0, 1)
            q[:, :3] = np.clip(q[:, :3], 0, q[:, 3:4] * 255)
            q[q[:, 3] <= 2 / 255] = 0
            p[undo] = q
            # the shadow's model is not exact: over nothing it leaves a faint black ghost, which is filled instead
            residue = np.zeros_like(lost)
            residue[undo] = (q[:, 3] <= RESIDUE) & (q[:, :3].max(axis=1) < BLACK_LEVEL * np.maximum(q[:, 3], 1e-6))
            residue &= ~body
            hole = lost | residue
            for (x0, y0, x1, y1) in hand.get('fill', ()):
                hole[y0:y1 + 1, x0:x1 + 1] = True
            holes.append(hole)
            exacts.append(True)
            edited |= footprint | hole
            log.append(f'  key {key}: exact at {dx:+d},{dy:+d}, shadow {fit}, undone {int(undo.sum())} px, '
                       f'lost {int(lost.sum())} px')
            continue
        grow = hand.get('grow', 1 if score is None or score > 0.97 else 2)
        digit = ndimage.binary_dilation(a > 0, iterations=grow)
        if sh['gold_grow']:
            digit |= ndimage.binary_dilation(a > 0, iterations=sh['gold_grow']) & is_gold(img)
        shadow, fit = fit_shadow(img, a, digit, black, sh)
        in_shadow = (shadow > 2 / 255) & ~digit
        too_dark = in_shadow & (shadow > sh['recover_max'])
        recover = in_shadow & ~too_dark
        s = shadow[recover][:, None]
        p[recover, 3] = np.clip((p[recover, 3] - s[:, 0]) / (1 - s[:, 0]), 0, 1)
        p[recover, :3] = np.minimum(p[recover, :3] / (1 - s), p[recover, 3:4] * 255)
        residue = recover & black & (p[..., 3] <= RESIDUE)
        hole = digit | too_dark | residue
        # undone pixels between the digit's strokes would be boundary values inside the fill, where any error in the
        # model shows as a blot: they are filled too
        hole = ndimage.binary_fill_holes(ndimage.binary_closing(hole, iterations=2)) & (in_shadow | digit)
        for (x0, y0, x1, y1) in hand.get('fill', ()):
            hole[y0:y1 + 1, x0:x1 + 1] = True
        holes.append(hole)
        exacts.append(False)
        edited |= hole | in_shadow
        log.append(f'  key {key}: shift {dx:+d},{dy:+d} match {"hand" if score is None else f"{score:.2f}"} '
                   f'grow {grow}, digit {int(digit.sum())} px, shadow {fit}, recovered {int(recover.sum())} px')
    return p, holes, edited, exacts


def fit_shadow(img, a, digit, black, sh):
    """The digit's shadow alpha. The template sits on whole pixels but some faces' digits do not, so the shadow's
    offset (within a pixel) and strength (within 15 %) are fitted to this instance's visible shadow: its black
    pixels next to the digit, leaving out those darker than the model by far (an icon's own shadow adds there)."""
    ys, xs = np.nonzero(ndimage.binary_dilation(a > 0, iterations=10))
    y0, y1, x0, x1 = ys.min(), ys.max() + 1, xs.min(), xs.max() + 1
    blur = ndimage.gaussian_filter(a, sh['sigma'])[y0:y1, x0:x1]
    seen = (black & ~digit)[y0:y1, x0:x1]
    observed = img[y0:y1, x0:x1, 3] / 255
    best = None
    for ddy in np.arange(-1, 1.01, 0.25):
        for ddx in np.arange(-1, 1.01, 0.25):
            moved = ndimage.shift(blur, (sh['dy'] + ddy, sh['dx'] + ddx), order=1)
            use = seen & (moved > 0.02) & (observed < sh['strength'] * moved + 0.15)
            if use.sum() < 10:
                continue
            k = (moved[use] * observed[use]).sum() / max((moved[use] ** 2).sum(), 1e-9)
            k = np.clip(k, sh['strength'] * 0.85, sh['strength'] * 1.15)
            err = ((k * moved - observed)[use] ** 2).mean()
            if best is None or err < best[0]:
                best = (err, ddy, ddx, k)
    if best is None:
        best = (0.0, 0.0, 0.0, sh['strength'])
    err, ddy, ddx, k = best
    shadow = k * ndimage.shift(ndimage.gaussian_filter(a, sh['sigma']), (sh['dy'] + ddy, sh['dx'] + ddx), order=1)
    return shadow, f'{ddx:+.2f},{ddy:+.2f} x{k:.2f} rms {np.sqrt(err) * 255:.1f}'


def clean_faces(faces):
    """{name: (clean straight RGBA, edited mask, log)}. Two passes: every hole filled plainly first, so that a
    mirrored copy taken from a face never brings that face's own digit along; then the clones, from those."""
    stage = {}
    for name, look in FACES:
        log = []
        p, holes, edited, exacts = analyse(faces, name, look, log)
        unknown = np.logical_or.reduce(holes)
        stage[name] = (p, holes, edited, log, fill(p, unknown, ~unknown), exacts)
    results = {}
    for name, look in FACES:
        p, holes, edited, log, _, exacts = stage[name]
        known = ~np.logical_or.reduce(holes)
        for key in range(9):
            specs = HAND.get((name, key), {}).get('clone', [])
            for spec in specs if isinstance(specs, list) else [specs]:
                part = holes[key] & ~known
                if spec['clip'] is not None:
                    x0, y0, x1, y1 = spec['clip']
                    inside = np.zeros_like(part)
                    inside[y0:y1 + 1, x0:x1 + 1] = True
                    part &= inside
                colour = spec['colour']
                if colour == 'auto':
                    # a digit's thin strokes (exact): the donor's structure blended into the colours around them; a
                    # whole area: the donor's own pixels
                    colour = 'poisson' if exacts[key] else 'gain'
                p, offset, err = clone(p, part, known, stage[spec['face']][4], spec['key'], key, spec['flip'],
                                       spec['radius'], colour)
                known |= part
                log.append(f'  key {key}: cloned from {spec["face"]} key {spec["key"]} flipped {spec["flip"]} at '
                           f'{offset}, colour {colour}, agreement error {err:.3f}')
        no_back = np.zeros_like(known)
        soft = np.zeros_like(known)
        for key in range(9):
            if HAND.get((name, key), {}).get('no_back'):
                no_back |= holes[key]
            if HAND.get((name, key), {}).get('soft'):
                soft |= holes[key]
        p = fill(p, ~known, known, no_back, soft)
        out = unpremultiply(p)
        img = faces[name][0]
        out[~edited] = img[~edited]
        results[name] = (out, edited, log)
    return results


def keypad_sheet(face, bases, scale):
    """The face over a 3 x 3 of key bases as DrawKeypad lays them out, in face pixels (a key is 64 of them)."""
    canvas = Image.new('RGBA', (256, 256), (70, 90, 110, 255))
    for i in range(9):
        cx = round(30.4 + 64 * (i % 3) + 32)
        cy = round(35.2 + 64 * (i // 3) + 32)
        base = bases[i]
        canvas.alpha_composite(base, (cx - base.width // 2, cy - base.height // 2))
    canvas.alpha_composite(Image.fromarray(np.clip(np.rint(face), 0, 255).astype(np.uint8), 'RGBA'))
    return canvas.resize((256 * scale, 256 * scale), Image.LANCZOS)


def compare_sheets(faces, written, edited_by_face):
    """For judging by eye: build/keypad_compare_1.png (nav, shipbattles, duel, dance) and _2.png (landparty,
    landbattle_a, _b, _c), originals on top and clean faces below, 3x over the plain keys (and _highlight over the
    highlighted ones); build/keypad_compare_cases.png, 6x, every key where the digit's area holds icon pixels:
    original | clean, over a plain key and over a highlighted one."""
    up = Image.open(source_path('button_up.dds')).convert('RGBA')
    highlight = Image.open(source_path('button_highlight.dds')).convert('RGBA')
    order = [n for n, _ in FACES]
    groups = [[order[i] for i in (0, 1, 2, 3)], [order[i] for i in (7, 4, 5, 6)]]
    for variant, base in (('', up), ('_highlight', highlight)):
        for gi, names in enumerate(groups):
            sheet = Image.new('RGB', (768 * 4 + 24, 768 * 2 + 8), (0, 0, 0))
            for col, name in enumerate(names):
                for row, face in enumerate((faces[name][0], written[name])):
                    tile = keypad_sheet(face, [base] * 9, 1).resize((768, 768), Image.LANCZOS)
                    sheet.paste(tile, (col * 776, row * 776))
            sheet.save(ROOT / 'build' / f'keypad_compare_{gi + 1}{variant}.png')
    tiles = []
    for name in order:
        before, after = faces[name][0], written[name]
        for key in range(9):
            x0, y0, x1, y1 = TEMPLATES[key][1]
            x0, y0, x1, y1 = max(x0 - 6, 0), max(y0 - 6, 0), x0 + 34, y0 + 34
            area = np.zeros(before.shape[:2], bool)
            area[y0:y1, x0:x1] = True
            if (edited_by_face[name] & area & (after[..., 3] > 128)).sum() < 8:
                continue
            row = []
            for base in (up, highlight):
                b = np.array(base.resize((256, 256), Image.LANCZOS) if base.width != 256 else base).astype(float)
                for face in (before, after):
                    a = face[..., 3:4] / 255
                    comp = face[..., :3] * a + b[..., :3] * (1 - a)
                    crop = Image.fromarray(comp[y0:y1, x0:x1].astype(np.uint8)).resize(((x1 - x0) * 6, (y1 - y0) * 6),
                                                                                    Image.NEAREST)
                    row.append(crop)
            w = sum(t.width for t in row) + 4 * 3 + 8
            line = Image.new('RGB', (w, row[0].height + 14), (0, 0, 0))
            ImageDraw.Draw(line).text((2, 1), f'{Path(name).stem} key {key} (digit {"789456123"[key]}): '
                                               'original | clean on a plain key, original | clean on a highlighted key',
                                      fill=(255, 255, 255))
            x = 0
            for i, t in enumerate(row):
                line.paste(t, (x, 14))
                x += t.width + (12 if i == 1 else 4)
            tiles.append(line)
    W = max(t.width for t in tiles)
    cols = 2
    rows = (len(tiles) + cols - 1) // cols
    H = max(t.height for t in tiles)
    sheet = Image.new('RGB', (W * cols + 16, (H + 8) * rows), (40, 40, 40))
    for i, t in enumerate(tiles):
        sheet.paste(t, ((i % cols) * (W + 16), (i // cols) * (H + 8)))
    sheet.save(ROOT / 'build' / 'keypad_compare_cases.png')
    print(f'build/keypad_compare_cases.png: {len(tiles)} keys')


def check(faces, written):
    """Before / after sheets, 3x, over the key bases: plain keys, highlighted keys and dimmed keys (DrawKeypad draws
    button_dimmed over the face)."""
    CHECK_DIR.mkdir(parents=True, exist_ok=True)
    up = Image.open(source_path('button_up.dds')).convert('RGBA')
    highlight = Image.open(source_path('button_highlight.dds')).convert('RGBA')
    dimmed = Image.open(source_path('button_dimmed.dds')).convert('RGBA')
    for name, clean in written.items():
        before = faces[name][0]
        for variant, base, cover in (('up', up, None), ('highlight', highlight, None), ('dimmed', up, dimmed)):
            row = []
            for face in (before, clean):
                sheet = keypad_sheet(face, [base] * 9, 1)
                if cover is not None:
                    for i in range(9):
                        cx = round(30.4 + 64 * (i % 3) + 32)
                        cy = round(35.2 + 64 * (i // 3) + 32)
                        sheet.alpha_composite(cover, (cx - cover.width // 2, cy - cover.height // 2))
                row.append(sheet.resize((768, 768), Image.LANCZOS))
            pair = Image.new('RGB', (768 * 2 + 8, 768), (0, 0, 0))
            pair.paste(row[0], (0, 0))
            pair.paste(row[1], (776, 0))
            pair.save(CHECK_DIR / f'{Path(name).stem}_{variant}.png')


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('--check', action='store_true', help='write before / after sheets to build/keypad_clean')
    args = ap.parse_args()
    names = {n for n, _ in FACES} | {t[0] for t in TEMPLATES}
    for spec in HAND.values():
        if 'clone' in spec:
            clones = spec['clone'] if isinstance(spec['clone'], list) else [spec['clone']]
            names.update(c['face'] for c in clones)
    faces = {n: read_tga(source_path(n)) for n in names}
    OUT_DIR.mkdir(parents=True, exist_ok=True)
    written = {}
    edited_by_face = {}
    for name, (clean, edited, log) in clean_faces(faces).items():
        out = OUT_DIR / (Path(name).stem + '_wasd.tga')
        write_tga(out, clean, faces[name][1])
        # read back: the same size and layout, and outside the edited areas the original's pixels bit for bit
        back, data = read_tga(out)
        before, original = faces[name]
        assert len(data) == len(original) and data[:18] == original[:18] and back.shape == before.shape, out
        changed = np.abs(back - before).max(axis=2) > 0
        outside = int((changed & ~edited).sum())
        print(f'{out.relative_to(ROOT)}: {int(changed.sum())} pixels changed, {outside} outside the digits\' areas')
        print('\n'.join(log))
        if outside:
            raise SystemExit(f'{out}: pixels changed outside the digits\' areas')
        written[name] = back
        edited_by_face[name] = edited
    if args.check:
        check(faces, written)
        compare_sheets(faces, written, edited_by_face)


if __name__ == '__main__':
    main()
