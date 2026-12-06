"""Small OBJ art: PRESS START text, twinkle sparkles and water splashes."""
import numpy as np

# misc OBJ palette: 1 outline, 2 white, 3 pale blue, 4 blue, 5 cyan glint
PAL = [(14, 12, 46), (255, 255, 255), (196, 226, 255), (120, 160, 240), (150, 250, 255)]

GLYPHS = {
    'P': ["1111.", "1...1", "1...1", "1111.", "1....", "1....", "1...."],
    'R': ["1111.", "1...1", "1...1", "1111.", "1.1..", "1..1.", "1...1"],
    'E': ["11111", "1....", "1....", "1111.", "1....", "1....", "11111"],
    'S': [".1111", "1....", "1....", ".111.", "....1", "....1", "1111."],
    'T': ["11111", "..1..", "..1..", "..1..", "..1..", "..1..", "..1.."],
    'A': [".111.", "1...1", "1...1", "11111", "1...1", "1...1", "1...1"],
    ' ': ["....."] * 7,
}


def press_start():
    W, H = 96, 16
    idx = np.zeros((H, W), dtype=np.uint8)
    txt = 'PRESS START'
    adv = 7
    total = len(txt) * adv - 2
    x0 = (W - total) // 2
    y0 = 4
    for i, ch in enumerate(txt):
        g = GLYPHS[ch]
        for y, row in enumerate(g):
            for x, c in enumerate(row):
                if c == '1':
                    for dy in (0, 1):  # 2px wide strokes horizontally? keep 1px but bold
                        pass
                    xx, yy = x0 + i * adv + x, y0 + y
                    idx[yy, xx] = 2 if y < 4 else 3
                    idx[yy, xx + 1] = idx[yy, xx + 1] or (2 if y < 4 else 3)
    m = idx > 0
    out = idx.copy()
    for dy in (-1, 0, 1):
        for dx in (-1, 0, 1):
            sh = np.roll(np.roll(m, dy, 0), dx, 1)
            out[(sh) & (out == 0)] = 1
    return out


def sparkle_frames():
    frames = []
    for r in (2, 4, 6, 3):
        a = np.zeros((16, 16), dtype=np.uint8)
        c = 7
        for k in range(-r, r + 1):
            v = 2 if abs(k) <= r // 3 else (3 if abs(k) <= 2 * r // 3 else 5)
            a[c + k, c] = max(a[c + k, c], v) if a[c + k, c] == 0 else a[c + k, c]
            a[c, c + k] = a[c, c + k] or v
        a[c, c] = 2
        if r >= 4:
            for d in (-1, 1):
                a[c + d, c + d] = 3
                a[c + d, c - d] = 3
        frames.append(a)
    return frames


def splash_frames():
    frames = []
    for t in range(4):
        a = np.zeros((16, 16), dtype=np.uint8)
        rx = min(7, 2 + t * 2)
        for x in range(8 - rx, 8 + rx + 1):
            a[14, x] = 3 if t < 3 else 4
        for k, (dx, h) in enumerate([(-3, 5), (0, 7), (3, 5), (-5, 3), (5, 3)]):
            hh = h - abs(t - 1) * 2
            if hh <= 0:
                continue
            x = 8 + dx + (dx * t) // 3
            y = 13 - hh
            if 0 <= x < 16:
                a[y, x] = 2 if t < 2 else 3
                if y + 1 < 14:
                    a[y + 1, x] = 3
        frames.append(a)
    return frames


def mote_frames():
    """8x8 rising ice motes, large to small."""
    frames = []
    for r in (3, 2, 1, 0):
        a = np.zeros((8, 8), dtype=np.uint8)
        c = 3
        for dy in range(-r, r + 1):
            for dx in range(-r, r + 1):
                if abs(dx) + abs(dy) <= r:
                    a[c + dy, c + dx] = 5 if abs(dx) + abs(dy) == r and r > 0 else (2 if abs(dx) + abs(dy) <= r // 2 else 3)
        a[c, c] = 2
        frames.append(a)
    return frames


AURA_PAL = [tuple(int(v * i / 15) for v in (175, 235, 255)) for i in range(1, 16)]


def aura():
    """64x64 radiant halo for Suicune: a soft core with uneven light rays. Shown as an
    affine OBJ at double size and added onto the night sky (semi-transparent OBJ), so
    each index is a brightness step of AURA_PAL."""
    n = 64
    yy, xx = np.mgrid[0:n, 0:n] + 0.5
    dx, dy = xx - n / 2, yy - n / 2
    r = np.hypot(dx, dy) / (n / 2)
    th = np.arctan2(dy, dx)
    core = np.exp(-(r / 0.62) ** 2) * 0.95
    rays = (((np.cos(th * 9) + 1) / 2) ** 8 * 0.9 + ((np.cos(th * 5 + 1.3) + 1) / 2) ** 12 * 0.7)
    rays *= np.clip(1 - r, 0, 1) ** 0.8 * np.clip(r * 3, 0, 1)
    inten = np.clip(core + rays, 0, 1) * np.clip((1 - r) * 6, 0, 1)
    bayer = np.array([[0, 8, 2, 10], [12, 4, 14, 6], [3, 11, 1, 9], [15, 7, 13, 5]]) / 16 - 0.47
    v = inten * 15 + bayer[(yy.astype(int) % 4), (xx.astype(int) % 4)] * 0.9
    idx = np.clip(np.round(v), 0, 15).astype(np.uint8)
    return idx
