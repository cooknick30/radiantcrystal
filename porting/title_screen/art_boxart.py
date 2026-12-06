"""Suicune for the title, converted from the Crystal box-art image Nick supplied
(porting/title_screen/source/crystal_boxart.png): the background is flood-filled away,
the figure is shrunk to GBA size and split over three 15-colour palettes."""
import os
from collections import deque
import numpy as np
from PIL import Image
import gbaimg as G

HERE = os.path.dirname(os.path.abspath(__file__))
SOURCE = os.path.join(HERE, 'source', 'crystal_boxart.png')
CROP = (405, 55, 770, 415)     # Suicune and its ring in the source image
WIDTH = 132
NPAL = 3


def cutout():
    im = np.array(Image.open(SOURCE).convert('RGB')).astype(int)
    x0, y0, x1, y1 = CROP
    c = im[y0:y1, x0:x1]
    h, w, _ = c.shape
    bg = np.zeros((h, w), bool)
    q = deque()
    for x in range(w):
        for y in (0, h - 1):
            bg[y, x] = True; q.append((y, x))
    for y in range(h):
        for x in (0, w - 1):
            bg[y, x] = True; q.append((y, x))
    while q:      # the backdrop is a smooth blue gradient: grow through small steps only
        y, x = q.popleft()
        for dy, dx in ((1, 0), (-1, 0), (0, 1), (0, -1)):
            yy, xx = y + dy, x + dx
            if 0 <= yy < h and 0 <= xx < w and not bg[yy, xx] \
                    and np.abs(c[yy, xx] - c[y, x]).sum() <= 10 and c[yy, xx][2] > 150:
                bg[yy, xx] = True; q.append((yy, xx))
    out = np.zeros((h, w, 4), np.uint8)
    out[..., :3] = c; out[..., 3] = (~bg) * 255
    return Image.fromarray(out)


def figure():
    """Returns (index image 0..15, per-tile palette slot 0..NPAL-1, list of NPAL palettes).
    The image is padded to whole tiles."""
    im = cutout()
    W = WIDTH; H = round(im.height * W / im.width)
    a = np.array(im).astype(float); a[..., :3] *= a[..., 3:4] / 255
    s = np.array(Image.fromarray(a.astype(np.uint8)).resize((W, H), Image.LANCZOS)).astype(float)
    al = np.array(im.getchannel('A').resize((W, H), Image.LANCZOS)).astype(float)
    rgb = np.clip(s[..., :3] * 255 / np.maximum(al[..., None], 1), 0, 255)
    m = al > 110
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
        pals.append(G.make_palette(np.concatenate(px), 15))
    idx = np.zeros((Hp, Wp), np.uint8)
    slot = np.zeros((th, tw), int)
    for (ty, tx) in keys:
        blk = R[ty * 8:ty * 8 + 8, tx * 8:tx * 8 + 8]; mm = M[ty * 8:ty * 8 + 8, tx * 8:tx * 8 + 8]
        best = None
        for k, p in enumerate(pals):
            ii = G.dither_to_palette(blk, p, 0.6)
            err = ((np.array(p, float)[ii] - blk) ** 2).sum(-1)[mm].sum()
            if best is None or err < best[0]:
                best = (err, k, ii)
        ii = best[2] + 1
        ii[~mm] = 0
        idx[ty * 8:ty * 8 + 8, tx * 8:tx * 8 + 8] = ii
        slot[ty, tx] = best[1]
    return idx, slot, pals
