"""Night sky over Lake of Rage style lake: gradient, aurora, moon, stars, mountains, lake base.
Everything here is drawn procedurally for Radiant Crystal."""
import numpy as np
from PIL import Image, ImageDraw, ImageFilter

W, H = 240, 160
HORIZON = 100


def lerp(a, b, t):
    return np.array(a, float) * (1 - t) + np.array(b, float) * t


def grad(stops, n):
    out = np.zeros((n, 3))
    for y in range(n):
        t = y / (n - 1)
        for i in range(len(stops) - 1):
            t0, c0 = stops[i]; t1, c1 = stops[i + 1]
            if t0 <= t <= t1:
                out[y] = lerp(c0, c1, (t - t0) / (t1 - t0 + 1e-9))
    return out


def sky(seed=7):
    rng = np.random.default_rng(seed)
    img = np.zeros((H, W, 3))
    g = grad([(0, (8, 10, 40)), (0.35, (22, 30, 92)), (0.75, (64, 54, 150)), (1.0, (150, 120, 210))], HORIZON)
    img[:HORIZON] = g[:, None, :]
    # aurora: soft curtains with vertical striations
    ys, xs = np.mgrid[0:HORIZON, 0:W]
    a = np.zeros((HORIZON, W))
    for k, (cy, amp, freq, ph, width, st) in enumerate([
            (34, 12, 0.020, 0.3, 9, 1.0), (48, 9, 0.028, 2.1, 7, 0.8), (26, 7, 0.035, 4.0, 5, 0.5)]):
        centre = cy + amp * np.sin(xs * freq + ph) + 4 * np.sin(xs * freq * 2.7 + ph * 1.3)
        dy = ys - centre
        band = np.where(dy < 0, np.exp(-(dy / (width * 0.6)) ** 2), np.exp(-(dy / (width * 2.2)) ** 2))
        stri = 0.65 + 0.35 * np.sin(xs * 0.9 + np.sin(xs * 0.13) * 3) ** 2
        a += st * band * stri
    a = np.clip(a, 0, 1.2)
    fade = np.clip(1 - np.abs(xs - 120) / 150, 0.2, 1)
    a *= fade
    aur = np.zeros((HORIZON, W, 3))
    aur[:] = (60, 230, 200)
    top = np.clip((ys - 10) / 50, 0, 1)[:, :, None]
    aur = aur * top + np.array((150, 110, 255)) * (1 - top)
    img[:HORIZON] = img[:HORIZON] * (1 - 0.55 * a[:, :, None]) + aur * 0.55 * a[:, :, None]
    # moon
    mx, my, mr = 206, 26, 11
    d = np.sqrt((xs - mx) ** 2 + (ys - my) ** 2)
    glow = np.exp(-((d - mr).clip(0)) / 14.0) * (d > mr)
    img[:HORIZON] += glow[:, :, None] * np.array((60, 70, 110)) * 0.9
    disc = d <= mr
    shade = np.clip(((xs - mx) * -0.5 + (ys - my) * -0.6) / mr, -1, 1)
    moon = lerp((200, 214, 240), (250, 252, 255), (shade[:, :, None] + 1) / 2)
    img[:HORIZON] = np.where(disc[:, :, None], moon, img[:HORIZON])
    # craters
    for cx, cy, cr in [(203, 22, 3), (210, 30, 2), (200, 31, 2)]:
        dd = np.sqrt((xs - cx) ** 2 + (ys - cy) ** 2)
        img[:HORIZON][(dd <= cr) & disc] = (180, 196, 226)
    # stars
    for i in range(90):
        x = rng.integers(0, W); y = rng.integers(0, HORIZON - 24)
        if np.hypot(x - mx, y - my) < mr + 6:
            continue
        b = rng.random()
        c = (255, 255, 255) if b > 0.6 else (170, 200, 255)
        img[y, x] = lerp(img[y, x], c, 0.6 + 0.4 * b)
        if b > 0.93 and 2 < x < W - 2 and y > 2:
            for dx, dy in [(-1, 0), (1, 0), (0, -1), (0, 1)]:
                img[y + dy, x + dx] = lerp(img[y + dy, x + dx], c, 0.5)
    # mountains
    xs1 = np.arange(W)
    def ridge(base, peaks, rough, s):
        r = np.random.default_rng(s)
        h = np.full(W, float(base))
        for px, ph, pw in peaks:
            h -= ph * np.exp(-((xs1 - px) / pw) ** 2)
        n = np.cumsum(r.normal(0, rough, W)); n -= np.linspace(n[0], n[-1], W)
        return h + n * 0.6
    far = ridge(HORIZON - 4, [(30, 22, 26), (95, 14, 30), (170, 26, 22), (228, 16, 26)], 0.6, 3)
    near = ridge(HORIZON, [(10, 10, 20), (60, 8, 28), (140, 12, 30), (200, 9, 24)], 0.8, 5)
    for x in range(W):
        for y in range(int(far[x]), HORIZON):
            t = (y - far[x]) / 30
            c = lerp((70, 64, 140), (44, 40, 100), min(1, t))
            # snow caps on tall peaks
            if y < far[x] + 3 and far[x] < HORIZON - 16:
                c = (160, 160, 220)
            img[y, x] = c
        for y in range(int(near[x]), HORIZON):
            img[y, x] = (28, 26, 72)
    # lake base
    lg = grad([(0, (40, 44, 120)), (0.3, (26, 34, 100)), (1.0, (10, 16, 52))], H - HORIZON)
    img[HORIZON:] = lg[:, None, :]
    # mountain reflection (darker, squashed)
    for x in range(W):
        top = HORIZON
        hgt = int((HORIZON - far[x]) * 0.5)
        for y in range(HORIZON, min(H, HORIZON + hgt)):
            img[y, x] = lerp(img[y, x], (34, 32, 86), 0.7)
    # moon reflection column
    for y in range(HORIZON + 1, H):
        t = (y - HORIZON) / (H - HORIZON)
        half = 3 + t * 9
        for x in range(int(mx - half - 4), int(mx + half + 4)):
            if 0 <= x < W:
                k = np.exp(-((x - mx) / half) ** 2) * (0.7 - 0.4 * t)
                if (y % 3) == 0:
                    k *= 1.4
                img[y, x] = lerp(img[y, x], (210, 220, 255), min(1, k))
    # horizon glow line
    img[HORIZON] = lerp(img[HORIZON], (120, 110, 200), 0.6)
    return np.clip(img, 0, 255)


if __name__ == '__main__':
    im = sky()
    Image.fromarray(im.astype(np.uint8)).resize((W * 3, H * 3), Image.NEAREST).save('/tmp/look/sky_full.png')
