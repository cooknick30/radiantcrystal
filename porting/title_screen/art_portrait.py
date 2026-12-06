"""Large Suicune close-up for the FireRed/LeafGreen-style title: head, crest, mane and
chest in profile, facing left. Drawn from shapes and shaded procedurally."""
import math
import numpy as np
from PIL import Image, ImageDraw
from scipy import ndimage

S = 4
W, H = 128, 136

PAL = [
    (8, 8, 28),        # 1 outline
    (30, 52, 120),     # 2 blue darkest
    (52, 92, 178),     # 3 blue dark
    (84, 140, 226),    # 4 blue
    (140, 196, 250),   # 5 blue light
    (128, 140, 196),   # 6 white shadow
    (204, 216, 242),   # 7 white
    (255, 255, 255),   # 8 white light
    (54, 30, 118),     # 9 purple darkest
    (92, 56, 182),     # 10 purple dark
    (136, 92, 226),    # 11 purple
    (186, 150, 252),   # 12 purple light
    (220, 36, 60),     # 13 red
    (110, 12, 30),     # 14 dark red
]
RAMPS = {
    'blue': [2, 3, 4, 5],
    'white': [6, 7, 7, 8],
    'purple': [9, 10, 11, 12],
    'crestin': [2, 2, 3, 4],
}

LIGHT = np.array([-0.55, -0.75, 0.45])
LIGHT /= np.linalg.norm(LIGHT)


def P(x, y):
    return (x * S, y * S)


def curve(points, n=10, closed=True):
    pts = list(points)
    if closed:
        pts = [pts[-1]] + pts + [pts[0], pts[1]]
    else:
        pts = [pts[0]] + pts + [pts[-1]]
    out = []
    for i in range(1, len(pts) - 2):
        p0, p1, p2, p3 = pts[i - 1], pts[i], pts[i + 1], pts[i + 2]
        for k in range(n):
            t = k / n
            t2, t3 = t * t, t * t * t
            out.append(tuple(0.5 * ((2 * p1[j]) + (-p0[j] + p2[j]) * t + (2 * p0[j] - 5 * p1[j] + 4 * p2[j] - p3[j]) * t2
                                    + (-p0[j] + 3 * p1[j] - 3 * p2[j] + p3[j]) * t3) for j in (0, 1)))
    return out


def poly(d, pts, smooth=True, n=10):
    if smooth:
        pts = curve(pts, n)
    d.polygon([P(*p) for p in pts], fill=255)


def stroke(d, pts, w0, w1):
    pts = curve(pts, 8, closed=False)
    for i in range(len(pts) - 1):
        t = i / (len(pts) - 1)
        w = (w0 * (1 - t) + w1 * t) * S / 2
        (x0, y0), (x1, y1) = pts[i], pts[i + 1]
        d.ellipse([x0 * S - w, y0 * S - w, x0 * S + w, y0 * S + w], fill=255)
        a = math.atan2(y1 - y0, x1 - x0)
        nx, ny = -math.sin(a) * w, math.cos(a) * w
        d.polygon([(x0 * S + nx, y0 * S + ny), (x1 * S + nx, y1 * S + ny), (x1 * S - nx, y1 * S - ny), (x0 * S - nx, y0 * S - ny)], fill=255)


def layer(fn):
    im = Image.new('L', (W * S, H * S), 0)
    fn(ImageDraw.Draw(im))
    return np.asarray(im.resize((W, H), Image.BOX)) > 110


# ---------------- shapes ----------------
def mane_back(d):
    poly(d, [(54, 34), (66, 18), (84, 10), (100, 14), (112, 8), (126, 14), (122, 28), (127, 40), (120, 52),
             (127, 66), (118, 78), (126, 92), (114, 102), (120, 118), (104, 116), (96, 104), (80, 92), (64, 70)])


def mane_front(d):
    # lobes overlapping the back mass, giving it a billowing cloud-like front
    poly(d, [(56, 40), (64, 26), (78, 20), (90, 26), (98, 22), (108, 30), (104, 42), (112, 50), (104, 62),
             (110, 74), (98, 82), (86, 74), (74, 66), (62, 58)])


def ribbon(d):
    stroke(d, [(92, 104), (108, 96), (122, 80), (124, 62), (118, 52)], 9, 3)


def neck(d):
    poly(d, [(44, 72), (60, 54), (72, 58), (84, 76), (96, 102), (106, 136), (26, 136), (28, 116), (34, 96), (38, 82)])


def head(d):
    poly(d, [(58, 38), (46, 35), (34, 40), (24, 47), (14, 53), (5, 58), (3, 63), (8, 67), (20, 72), (32, 77),
             (46, 79), (58, 72), (66, 60), (64, 46)])


def muzzle(d):
    poly(d, [(4, 65), (14, 66), (26, 67), (38, 67), (50, 68), (62, 70), (76, 76), (90, 84), (80, 86), (64, 82),
             (52, 82), (40, 80), (26, 76), (12, 71), (5, 68)])


def streamer(d):
    stroke(d, [(54, 70), (70, 80), (86, 92), (96, 106), (94, 118)], 6, 2)


def crest(d):
    poly(d, [(38, 42), (36, 30), (44, 12), (54, 0), (64, 2), (68, 14), (62, 32), (56, 44)], smooth=False)


def crest_in(d):
    poly(d, [(43, 38), (42, 30), (48, 16), (55, 7), (60, 9), (62, 17), (57, 31), (52, 39)], smooth=False)


def crest_horn(d):
    stroke(d, [(50, 46), (62, 46), (74, 42), (84, 36)], 5, 1.5)


def brow(d):
    stroke(d, [(14, 51), (24, 45), (36, 46)], 2.6, 1.4)


def eye(d):
    poly(d, [(18, 51), (25, 47), (33, 49), (30, 54), (22, 55)], smooth=False)


def nose(d):
    d.ellipse([P(2, 58), P(8, 62.5)], fill=255)


def spots(d):
    for cx, cy, r in [(52, 96, 4), (64, 110, 3.5), (44, 120, 3.2), (72, 92, 2.8)]:
        d.polygon([P(cx, cy - r * 1.6), P(cx + r, cy), P(cx, cy + r * 1.6), P(cx - r, cy)], fill=255)


LAYERS = [  # name, function, ramp
    ('mane_back', mane_back, 'purple'),
    ('ribbon', ribbon, 'white'),
    ('neck', neck, 'blue'),
    ('spots', spots, 'white'),
    ('mane_front', mane_front, 'purple'),
    ('streamer', streamer, 'white'),
    ('head', head, 'blue'),
    ('muzzle', muzzle, 'white'),
    ('crest_horn', crest_horn, 'white'),
    ('crest', crest, 'white'),
    ('crest_in', crest_in, 'crestin'),
    ('brow', brow, 'white'),
    ('nose', nose, None),
    ('eye', eye, None),
]


def shade_mask(m, ramp, sigma=5.0, bias=0.0):
    f = ndimage.gaussian_filter(m.astype(float), sigma)
    gy, gx = np.gradient(f)
    nz = np.full_like(f, 0.12)
    n = np.stack([-gx, -gy, nz], -1)
    n /= np.linalg.norm(n, axis=-1, keepdims=True)
    lam = (n @ LIGHT)
    # interior distance gives a rounded body feel
    dist = ndimage.distance_transform_edt(m)
    v = lam * 0.8 + np.clip(dist / 10, 0, 1) * 0.25 + bias
    lv = np.digitize(v, [0.05, 0.35, 0.62])
    return np.array(ramp)[lv]


def portrait():
    idx = np.zeros((H, W), dtype=np.uint8)
    owner = np.zeros((H, W), dtype=np.int16)
    masks = []
    for i, (name, fn, ramp) in enumerate(LAYERS):
        m = layer(fn)
        masks.append(m)
        if ramp:
            sig = 3.0 if name in ('ribbon', 'streamer', 'crest_horn', 'brow', 'spots') else 5.0
            sh = shade_mask(m, RAMPS[ramp], sig)
            idx[m] = sh[m]
        elif name == 'eye':
            idx[m] = 13
            ys, xs = np.nonzero(m)
            idx[m & (np.arange(H)[:, None] > ys.min() + 1)] = 14
            idx[ys.min() + 1, xs.min() + 3] = 8  # glint
        elif name == 'nose':
            idx[m] = 2
        owner[m] = i + 1
    # mane strands: darker flowing lines inside the purple
    allm = owner > 0
    strand = Image.new('L', (W * S, H * S), 0)
    d = ImageDraw.Draw(strand)
    for k in range(6):
        y0 = 20 + k * 14
        stroke(d, [(64 + k * 2, y0 + 8), (84, y0 + 2), (100, y0 + 6 + k), (118, y0 + k * 2)], 1.2, 0.8)
    sm = np.asarray(strand.resize((W, H), Image.BOX)) > 110
    purple_owner = np.isin(owner, [1, 5])
    idx[sm & purple_owner & (idx >= 11)] = 10
    # outlines: outer silhouette, plus lines where a front part overlaps a different-ramp part
    out = idx.copy()
    edge = ndimage.binary_dilation(allm, structure=np.ones((3, 3))) & ~allm
    out[edge] = 1
    for y in range(H):
        for x in range(W):
            o = owner[y, x]
            if not o:
                continue
            for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
                xx, yy = x + dx, y + dy
                if 0 <= xx < W and 0 <= yy < H:
                    q = owner[yy, xx]
                    if q > o and LAYERS[q - 1][0] not in ('spots', 'crest_in', 'eye', 'nose', 'brow') and \
                            LAYERS[o - 1][0] not in ('eye', 'nose'):
                        out[y, x] = 1
                        break
    # keep the bottom edge open (the chest runs off the bottom of the screen)
    out[H - 1][owner[H - 1] > 0] = idx[H - 1][owner[H - 1] > 0]
    return out


def to_rgb(idx, pal=PAL):
    o = np.zeros(idx.shape + (4,), dtype=np.uint8)
    for i, c in enumerate(pal):
        o[idx == i + 1] = (*c, 255)
    return o


if __name__ == '__main__':
    p = portrait()
    bg = Image.new('RGBA', (W, H), (10, 12, 30, 255))
    bg.alpha_composite(Image.fromarray(to_rgb(p)))
    bg.resize((W * 4, H * 4), Image.NEAREST).save('/tmp/look/portrait.png')
