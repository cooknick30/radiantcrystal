"""Suicune for the title, converted from the official Ken Sugimori artwork
(porting/title_screen/source/suicune_art.png): the grey paper is keyed out, the figure is
shrunk to GBA size with a dark outline and split over five 15-colour palettes."""
import os
import numpy as np
from scipy import ndimage as ndi
from PIL import Image
import gbaimg as G

HERE = os.path.dirname(os.path.abspath(__file__))
SOURCE = os.path.join(HERE, 'source', 'suicune_art.png')
SQUARE = (32, 34, 632, 634)   # the artwork's light-grey square in the screenshot
BOX = 116               # Suicune is scaled to fit this many pixels each way
NPAL = 5
DITHER = 0.35
SATURATION, CONTRAST = 1.12, 1.05
OUTLINE = (12, 14, 44)  # 1 px dark outline drawn round the figure at GBA size


def cutout():
    """Key the light-grey paper out from behind Suicune. The art has a closed ink outline,
    so the grey is flood-filled from the edges, and grey pockets enclosed by the ribbons
    are removed as well."""
    im = np.array(Image.open(SOURCE).convert('RGB')).astype(int)
    x0, y0, x1, y1 = SQUARE
    c = im[y0:y1, x0:x1]
    paper = np.abs(c - np.median(c[:4].reshape(-1, 3), 0)).sum(-1) < 24
    lab, n = ndi.label(paper)
    border = set(np.unique(np.r_[lab[0], lab[-1], lab[:, 0], lab[:, -1]])) - {0}
    # enclosed pockets count as paper only if they are the neutral grey itself; the
    # whitish highlights in the mane and ribbons are faintly tinted and stay
    neutral = np.abs(c - 229).sum(-1) < 6
    frac = ndi.mean(neutral, lab, range(1, n + 1))
    bg = np.isin(lab, list(border) + [i + 1 for i, f in enumerate(frac) if f > 0.9])
    m = ~bg
    m = ndi.binary_opening(m, iterations=1)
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
    k = (BOX - 2) / max(im.width, im.height)
    W = round(im.width * k); H = round(im.height * k)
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
