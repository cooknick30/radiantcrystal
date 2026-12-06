"""Suicune for the title, converted from the Crystal box art
(porting/title_screen/source/crystal_boxart.png): the backdrop is matted away,
the figure is shrunk to GBA size and split over three 15-colour palettes."""
import os
import numpy as np
from scipy import ndimage as ndi
from PIL import Image
import gbaimg as G

HERE = os.path.dirname(os.path.abspath(__file__))
SOURCE = os.path.join(HERE, 'source', 'crystal_boxart.png')
CROP = (380, 30, 800, 440)     # Suicune and its ring in the source image
WIDTH = 112
NPAL = 5
DITHER = 0.35
SATURATION, CONTRAST = 1.15, 1.08
FG_THRESHOLD = 55       # colour distance from the fitted backdrop that counts as figure
EDGE_TRIM = 3           # source pixels shaved off the outside of the figure (kills the glow)
OUTLINE = (16, 18, 48)  # 1 px dark outline drawn round the figure at GBA size


def _basis(y, x):
    return np.stack([np.ones_like(x), x, y, x * x, x * y, y * y, x ** 3, y ** 3, x * x * y, x * y * y], -1)


def cutout():
    """Matte Suicune and its ring off the box art's blue backdrop.

    The backdrop is a smooth gradient, so it is fitted with a cubic surface from the crop's
    border and everything far enough from it is figure. The ring is an ellipse whose
    inside is close to the backdrop colour in places, so it is fitted and added whole.
    The soft white glow the box art puts round Suicune is trimmed off."""
    im = np.array(Image.open(SOURCE).convert('RGB')).astype(float)
    x0, y0, x1, y1 = CROP
    c = im[y0:y1, x0:x1]
    h, w, _ = c.shape
    yy, xx = np.mgrid[0:h, 0:w].astype(float)
    band = np.zeros((h, w), bool)
    band[:12] = band[-12:] = True
    band[:, :12] = band[:, -12:] = True
    coef = np.linalg.lstsq(_basis(yy[band] / h, xx[band] / w), c[band], rcond=None)[0]
    bg = _basis(yy / h, xx / w) @ coef
    d = ndi.gaussian_filter(np.sqrt(((c - bg) ** 2).sum(-1)), 1.2)
    # ring: sample its outer edge along clean directions and fit a conic
    cx, cy = 203, 188
    ds = ndi.gaussian_filter(np.sqrt(((c - bg) ** 2).sum(-1)), 2)
    pts = []
    for ang in list(range(20, 80, 5)) + list(range(140, 305, 5)):
        t = np.radians(ang)
        rs = [r for r in range(100, 215)
              if 0 <= int(cx + r * np.cos(t)) < w and 0 <= int(cy + r * np.sin(t)) < h
              and ds[int(cy + r * np.sin(t)), int(cx + r * np.cos(t))] > 25]
        if rs:
            pts.append((cx + max(rs) * np.cos(t), cy + max(rs) * np.sin(t)))
    P = np.array(pts)
    px, py = P[:, 0], P[:, 1]
    k = np.linalg.lstsq(np.c_[px * px, px * py, py * py, px, py], np.ones(len(px)), rcond=None)[0]
    ring = (k[0] * xx * xx + k[1] * xx * yy + k[2] * yy * yy + k[3] * xx + k[4] * yy) > 1
    ring = ndi.binary_erosion(ring, iterations=5)
    fg = ndi.binary_opening(d > FG_THRESHOLD, iterations=2)
    lab, n = ndi.label(fg | ring)
    sizes = ndi.sum(np.ones((h, w)), lab, range(1, n + 1))
    m = ndi.binary_fill_holes(lab == np.argmax(sizes) + 1)
    m = (ndi.binary_erosion(m, iterations=EDGE_TRIM) | ring) & m
    ys, xs = np.nonzero(m)
    t0, t1, l0, l1 = ys.min(), ys.max() + 1, xs.min(), xs.max() + 1
    out = np.zeros((t1 - t0, l1 - l0, 4), np.uint8)
    out[..., :3] = c[t0:t1, l0:l1]
    out[..., 3] = m[t0:t1, l0:l1] * 255
    return Image.fromarray(out)


def _kmeans_palette(px, n):
    """15 colours by k-means (seeded from median cut), snapped to RGB555."""
    px = px.astype(float)
    cent = np.array(G.make_palette(px, n), float)
    for _ in range(25):
        lab = ((px[:, None] - cent[None]) ** 2).sum(-1).argmin(1)
        cent = np.array([px[lab == k].mean(0) if (lab == k).any() else cent[k] for k in range(len(cent))])
    out = []
    for c in cent:
        c = G.rgb5(np.clip(c, 0, 255).astype(int))
        if c not in out:
            out.append(c)
    return out


def figure():
    """Returns (index image 0..15, per-tile palette slot 0..NPAL-1, list of NPAL palettes).
    The image is padded to whole tiles."""
    im = cutout()
    W = WIDTH - 2; H = round(im.height * W / im.width)
    a = np.array(im).astype(float); a[..., :3] *= a[..., 3:4] / 255
    s = np.array(Image.fromarray(a.astype(np.uint8)).resize((W, H), Image.LANCZOS)).astype(float)
    al = np.array(im.getchannel('A').resize((W, H), Image.LANCZOS)).astype(float)
    rgb = np.clip(s[..., :3] * 255 / np.maximum(al[..., None], 1), 0, 255)
    # the box art is pastel on a light backdrop: firm it up so it holds on the dark night
    grey = rgb.mean(-1, keepdims=True)
    rgb = grey + (rgb - grey) * SATURATION
    rgb = np.clip((rgb - 128) * CONTRAST + 128, 0, 255)
    m = al > 128
    rgb = np.pad(rgb, ((1, 1), (1, 1), (0, 0))); m = np.pad(m, 1)
    H, W = m.shape
    edge = ndi.binary_dilation(m) & ~m       # dark sprite-style outline hides any fringe
    rgb[edge] = OUTLINE
    m = m | edge
    Hp, Wp = (H + 7) // 8 * 8, (W + 7) // 8 * 8
    R = np.zeros((Hp, Wp, 3)); R[:H, :W] = rgb
    M = np.zeros((Hp, Wp), bool); M[:H, :W] = m
    th, tw = Hp // 8, Wp // 8
    # group tiles by colour so each group gets its own palette
    feats, keys = [], []
    for ty in range(th):
        for tx in range(tw):
            mm = M[ty * 8:ty * 8 + 8, tx * 8:tx * 8 + 8]
            if mm.any():
                px = R[ty * 8:ty * 8 + 8, tx * 8:tx * 8 + 8][mm]
                hsv = np.array(Image.fromarray(px.reshape(1, -1, 3).astype(np.uint8)).convert('HSV')).reshape(-1, 3).mean(0)
                feats.append(np.concatenate([px.mean(0), [hsv[1]]])); keys.append((ty, tx))
    feats = np.array(feats)
    rng = np.random.default_rng(1)
    cent = feats[rng.choice(len(feats), NPAL, replace=False)]
    for _ in range(30):
        lab = ((feats[:, None] - cent[None]) ** 2).sum(-1).argmin(1)
        cent = np.array([feats[lab == k].mean(0) if (lab == k).any() else cent[k] for k in range(NPAL)])
    pals = []
    for k in range(NPAL):
        px = [R[ty * 8:ty * 8 + 8, tx * 8:tx * 8 + 8][M[ty * 8:ty * 8 + 8, tx * 8:tx * 8 + 8]]
              for (ty, tx), l in zip(keys, lab) if l == k]
        pals.append(_kmeans_palette(np.concatenate(px), 15))
    idx = np.zeros((Hp, Wp), np.uint8)
    slot = np.zeros((th, tw), int)
    for (ty, tx) in keys:
        blk = R[ty * 8:ty * 8 + 8, tx * 8:tx * 8 + 8]; mm = M[ty * 8:ty * 8 + 8, tx * 8:tx * 8 + 8]
        best = None
        for k, p in enumerate(pals):
            ii = G.dither_to_palette(blk, p, DITHER)
            err = ((np.array(p, float)[ii] - blk) ** 2).sum(-1)[mm].sum()
            if best is None or err < best[0]:
                best = (err, k, ii)
        ii = best[2] + 1
        ii[~mm] = 0
        idx[ty * 8:ty * 8 + 8, tx * 8:tx * 8 + 8] = ii
        slot[ty, tx] = best[1]
    return idx, slot, pals
