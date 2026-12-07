"""Radiant Crystal logo: faceted ice-crystal lettering drawn from Inter Black outlines."""
import numpy as np
from PIL import Image, ImageDraw, ImageFont, ImageFilter

FONT = '/usr/share/fonts/opentype/inter/Inter-Black.otf'
S = 4
LW, LH = 240, 64

PAL = [
    (14, 12, 46),      # 1 outline
    (58, 50, 140),     # 2 outer rim
    (255, 255, 255),   # 3 top highlight
    (206, 240, 255),   # 4 ice light
    (148, 212, 252),   # 5 ice
    (96, 160, 246),    # 6 lower blue light
    (64, 110, 226),    # 7 lower blue
    (92, 70, 204),     # 8 lower violet
    (232, 214, 255),   # 9 CRYSTAL top
    (190, 150, 255),   # 10 CRYSTAL mid
    (140, 92, 236),    # 11 CRYSTAL low
    (100, 60, 190),    # 12 CRYSTAL deep
    (170, 250, 255),   # 13 inner bevel glint
]


def text_mask(txt, size, spacing, skew=0.0):
    f = ImageFont.truetype(FONT, size * S)
    widths = [f.getbbox(c)[2] - f.getbbox(c)[0] for c in txt]
    tw = sum(widths) + spacing * S * (len(txt) - 1)
    asc = f.getbbox('A')
    th = asc[3] - asc[1]
    im = Image.new('L', (tw + 8 * S, th + 8 * S), 0)
    d = ImageDraw.Draw(im)
    x = 4 * S
    for c, wdt in zip(txt, widths):
        bb = f.getbbox(c)
        d.text((x - bb[0], 4 * S - asc[1]), c, font=f, fill=255)
        x += wdt + spacing * S
    if skew:
        im = im.transform(im.size, Image.AFFINE, (1, skew, -skew * im.height / 2, 0, 1, 0), Image.BICUBIC)
    small = im.resize((im.width // S, im.height // S), Image.BOX)
    a = np.asarray(small) > 120
    ys, xs = np.nonzero(a)
    return a[ys.min():ys.max() + 1, xs.min():xs.max() + 1]


def grow(m, r=1, diag=True):
    o = m.copy()
    h, w = m.shape
    for dy in range(-r, r + 1):
        for dx in range(-r, r + 1):
            if not diag and abs(dx) + abs(dy) > r:
                continue
            sh = np.zeros_like(m)
            sh[max(0, dy):h + min(0, dy), max(0, dx):w + min(0, dx)] = m[max(0, -dy):h - max(0, dy), max(0, -dx):w - max(0, dx)]
            o |= sh
    return o


def shade_word(m, ramp_top, ramp_bot, split=0.48):
    h, w = m.shape
    idx = np.zeros((h, w), dtype=np.uint8)
    ys = np.arange(h)[:, None].repeat(w, 1)
    xs = np.arange(w)[None, :].repeat(h, 0)
    t = ys / max(1, h - 1)
    # chrome horizon: slanted split line gives a faceted crystal look
    sp = split + (xs % 37 - 18) / 400.0
    top = t < sp
    tt = np.clip(t / sp, 0, 1)
    bt = np.clip((t - sp) / (1 - sp), 0, 1)
    nt = len(ramp_top); nb = len(ramp_bot)
    it = np.minimum((tt * nt).astype(int), nt - 1)
    ib = np.minimum((bt * nb).astype(int), nb - 1)
    vt = np.array(ramp_top)[it]; vb = np.array(ramp_bot)[ib]
    idx = np.where(top, vt, vb).astype(np.uint8)
    idx[~m] = 0
    # bevel: pixels on the upper-left inner edge glint, lower-right inner edge darken
    up = np.zeros_like(m); up[1:] = m[:-1]
    lf = np.zeros_like(m); lf[:, 1:] = m[:, :-1]
    dn = np.zeros_like(m); dn[:-1] = m[1:]
    edge_tl = m & (~up | ~lf)
    edge_br = m & ~dn
    idx[edge_tl & top] = 3
    idx[edge_tl & ~top] = ramp_top[-1]
    idx[edge_br] = ramp_bot[-1]
    return idx


def logo(LW=LW, LH=LH, rad_size=30, cry_size=15, cry_spacing=3, top_word=None, top_size=16):
    rad = text_mask('RADIANT', rad_size, 1, skew=0.0)
    cry = text_mask('CRYSTAL', cry_size, cry_spacing)
    canvas = np.zeros((LH, LW), dtype=np.uint8)
    full = np.zeros((LH, LW), dtype=bool)
    words = []
    ry = 4
    if top_word:
        top = text_mask(top_word, top_size, 2)
        tx = (LW - top.shape[1]) // 2
        words.append((top, shade_word(top, [3, 4], [5, 6]), tx, 3))
        ry = 3 + top.shape[0] + 4
    rx = (LW - rad.shape[1]) // 2
    cx = (LW - cry.shape[1]) // 2; cy = ry + rad.shape[0] + 5
    ri = shade_word(rad, [3, 4, 5], [6, 7, 8])
    ci = shade_word(cry, [9, 10], [10, 11, 12], split=0.5)
    for (m, ii, ox, oy) in words + [(rad, ri, rx, ry), (cry, ci, cx, cy)]:
        sub = canvas[oy:oy + m.shape[0], ox:ox + m.shape[1]]
        sub[m] = ii[m]
        full[oy:oy + m.shape[0], ox:ox + m.shape[1]] |= m
    # diamonds flanking CRYSTAL
    for dx in (cx - 12, cx + cry.shape[1] + 5):
        my = cy + cry.shape[0] // 2
        for k in range(-3, 4):
            for j in range(-(3 - abs(k)), 4 - abs(k)):
                yy, xx = my + k, dx + 3 + j
                canvas[yy, xx] = 13 if k < 0 else 10
                full[yy, xx] = True
    o1 = grow(full, 1, diag=True) & ~full
    o2 = grow(full, 2, diag=False) & ~full & ~o1
    canvas[o1] = 1
    canvas[o2] = 2
    return canvas


def to_rgb(idx):
    o = np.zeros(idx.shape + (4,), dtype=np.uint8)
    for i, c in enumerate(PAL):
        o[idx == i + 1] = (*c, 255)
    return o


if __name__ == '__main__':
    lg = logo()
    Image.fromarray(to_rgb(lg)).resize((LW * 3, LH * 3), Image.NEAREST).save('/tmp/look/logo.png')


def subtitle(size=11, spacing=2):
    """RADIANT CRYSTAL on one line, in crystal lettering, as a version subtitle."""
    rad = text_mask('RADIANT', size, spacing)
    cry = text_mask('CRYSTAL', size, spacing)
    gap = 7
    h = max(rad.shape[0], cry.shape[0])
    w = rad.shape[1] + gap + cry.shape[1]
    canvas = np.zeros((h + 4, w + 4), dtype=np.uint8)
    full = np.zeros_like(canvas, dtype=bool)
    for m, ii, ox in [(rad, shade_word(rad, [3, 4, 5], [6, 7, 8]), 2), (cry, shade_word(cry, [9, 10], [10, 11, 12], split=0.5), 2 + rad.shape[1] + gap)]:
        sub = canvas[2:2 + m.shape[0], ox:ox + m.shape[1]]
        sub[m] = ii[m]
        full[2:2 + m.shape[0], ox:ox + m.shape[1]] |= m
    o1 = grow(full, 1, diag=True) & ~full
    o2 = grow(full, 2, diag=False) & ~full & ~o1
    canvas[o1] = 1
    canvas[o2] = 2
    return canvas


# Version logo under the Pokemon wordmark: two lines of chunky, slanted ice lettering
VPAL = [
    (10, 10, 40),      # 1 outline
    (40, 34, 118),     # 2 outer rim
    (24, 18, 70),      # 3 drop shadow
    (255, 255, 255),   # 4 glint
    (222, 248, 255),   # 5 ice white
    (176, 234, 255),   # 6 ice light
    (128, 206, 255),   # 7 ice
    (86, 160, 250),    # 8 deep ice
    (62, 112, 232),    # 9 blue
    (82, 72, 214),     # 10 blue violet
    (238, 222, 255),   # 11 CRYSTAL top
    (204, 170, 255),   # 12 CRYSTAL light
    (164, 118, 250),   # 13 CRYSTAL mid
    (122, 76, 220),    # 14 CRYSTAL low
    (88, 48, 176),     # 15 CRYSTAL deep
]


def version_logo(size=25, spacing=1, skew=0.18, gap=3):
    """RADIANT over CRYSTAL in big faceted ice letters with a bevel, outline, outer rim
    and drop shadow, so it reads as a logo like FireRed/LeafGreen's version name."""
    rad = text_mask('RADIANT', size, spacing, skew=skew)
    cry = text_mask('CRYSTAL', size, spacing, skew=skew)
    pad = 4
    w = max(rad.shape[1], cry.shape[1] + 6) + 2 * pad + 2
    h = rad.shape[0] + gap + cry.shape[0] + 2 * pad + 2
    canvas = np.zeros((h, w), dtype=np.uint8)
    full = np.zeros((h, w), dtype=bool)
    places = [(rad, shade_word(rad, [4, 5, 6], [7, 8, 9, 10], split=0.5), pad, pad),
              (cry, shade_word(cry, [11, 12], [13, 14, 15], split=0.5), pad + 6, pad + rad.shape[0] + gap)]
    for m, ii, ox, oy in places:
        # shade_word uses the old palette's bevel index 3 for glints: map it to 4 here
        ii = np.where(ii == 3, 4, ii)
        sub = canvas[oy:oy + m.shape[0], ox:ox + m.shape[1]]
        sub[m] = ii[m]
        full[oy:oy + m.shape[0], ox:ox + m.shape[1]] |= m
    # sparkle glints: a few bright pixels on the upper facets
    o1 = grow(full, 1, diag=True) & ~full
    o2 = grow(full, 2, diag=False) & ~full & ~o1
    shadow = np.zeros_like(full)
    shadow[2:, 1:] = (full | o1 | o2)[:-2, :-1]
    shadow &= ~(full | o1 | o2)
    canvas[o1] = 1
    canvas[o2] = 2
    canvas[shadow] = 3
    ys, xs = np.nonzero(canvas)
    return canvas[:ys.max() + 1, :xs.max() + 1]
