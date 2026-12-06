"""Full-body Suicune for the title screen, drawn from a simple skeleton rig in a proud
standing pose (one forepaw raised) and shaded like the rest of the title art. Faces left."""
import math
import numpy as np
from PIL import Image, ImageDraw

S = 4                 # supersample factor
K = 1.1               # rig units -> pixels
CW, CH = 140, 106

# part ids (draw order = list order; later overwrites earlier)
FAR_LEG, RIBBON_FAR, MANE_BACK, BODY, NEAR_LEG, RIBBON, MANE, HEAD, MUZZLE, CREST, CREST_IN, SPOT, EYE, STRAND = range(1, 15)

PAL = [
    (16, 16, 48),      # 1 outline
    (50, 84, 170),     # 2 blue shadow
    (92, 146, 230),    # 3 blue
    (150, 200, 250),   # 4 blue light
    (150, 166, 214),   # 5 white shadow
    (222, 232, 250),   # 6 white
    (255, 255, 255),   # 7 white highlight
    (74, 44, 150),     # 8 purple shadow
    (124, 80, 218),    # 9 purple
    (176, 136, 250),   # 10 purple light
    (210, 30, 52),     # 11 red eye
    (34, 52, 120),     # 12 deep blue (far legs, crest inside)
]
SHADES = {  # part -> (shadow, base, light)
    BODY: (2, 3, 4), NEAR_LEG: (2, 3, 4), FAR_LEG: (12, 2, 3), HEAD: (2, 3, 4),
    MUZZLE: (5, 6, 7), CREST: (5, 6, 7), CREST_IN: (12, 2, 3), SPOT: (5, 6, 7),
    RIBBON: (5, 6, 7), RIBBON_FAR: (5, 5, 6), MANE: (8, 9, 10), MANE_BACK: (8, 8, 9), EYE: (11, 11, 11), STRAND: (8, 8, 8),
}

FRONT = [(55, 75), (22, 18), (-12, -8), (-38, -30), (-15, -105), (28, -40)]
HIND = [(-45, -75, -55), (-5, -95, -35), (38, -25, 35), (48, 5, 35), (18, -28, 12), (-18, -55, -25)]
BOB = [-2, 0, 1, 0, -1, -2]
# standing pose: index 6 = near legs, index 7 = far legs
FRONT += [(6, 2), (38, -62)]
HIND += [(26, -34, 14), (10, -38, 6)]
BOB += [0, 0]
STAND = 6


def P(x, y):
    return (x * S * K, y * S * K)


def seg(d, a, b, w, pid):
    (x0, y0), (x1, y1) = a, b
    ang = math.atan2(y1 - y0, x1 - x0)
    nx, ny = -math.sin(ang) * w[0] / 2, math.cos(ang) * w[0] / 2
    mx, my = -math.sin(ang) * w[1] / 2, math.cos(ang) * w[1] / 2
    d.polygon([P(x0 + nx, y0 + ny), P(x1 + mx, y1 + my), P(x1 - mx, y1 - my), P(x0 - nx, y0 - ny)], fill=pid)
    r0, r1 = w[0] / 2, w[1] / 2
    d.ellipse([P(x0 - r0, y0 - r0), P(x0 + r0, y0 + r0)], fill=pid)
    d.ellipse([P(x1 - r1, y1 - r1), P(x1 + r1, y1 + r1)], fill=pid)


def limb(d, root, angles, lens, widths, pid):
    pts = [root]
    x, y = root
    for a, L in zip(angles, lens):
        x += math.sin(math.radians(a)) * L
        y += math.cos(math.radians(a)) * L
        pts.append((x, y))
    for i in range(len(lens)):
        seg(d, pts[i], pts[i + 1], (widths[i], widths[i + 1]), pid)
    # paw
    px, py = pts[-1]
    d.ellipse([P(px - 2.6, py - 2), P(px + 3.2, py + 1.6)], fill=pid)
    return pts


def smooth(points, n=8):
    """Catmull-Rom through points, closed=False."""
    out = []
    pts = [points[0]] + points + [points[-1]]
    for i in range(1, len(pts) - 2):
        p0, p1, p2, p3 = pts[i - 1], pts[i], pts[i + 1], pts[i + 2]
        for k in range(n):
            t = k / n
            t2, t3 = t * t, t * t * t
            x = 0.5 * ((2 * p1[0]) + (-p0[0] + p2[0]) * t + (2 * p0[0] - 5 * p1[0] + 4 * p2[0] - p3[0]) * t2 + (-p0[0] + 3 * p1[0] - 3 * p2[0] + p3[0]) * t3)
            y = 0.5 * ((2 * p1[1]) + (-p0[1] + p2[1]) * t + (2 * p0[1] - 5 * p1[1] + 4 * p2[1] - p3[1]) * t2 + (-p0[1] + 3 * p1[1] - 3 * p2[1] + p3[1]) * t3)
            out.append((x, y))
    out.append(points[-1])
    return out


def ribbon(d, root, length, phase, amp, thick, pid, lift=0.0):
    pts = []
    for i in range(24):
        t = i / 23
        x = root[0] - t * length
        y = root[1] - lift * t * 10 + math.sin(t * 5.0 + phase) * amp * t + t * t * 4
        pts.append((x, y))
    for i in range(23):
        t = i / 23
        w = thick * (1 - 0.75 * t) + 0.6
        seg(d, pts[i], pts[i + 1], (w, thick * (1 - 0.75 * (i + 1) / 23) + 0.6), pid)


def draw_frame(f):
    img = Image.new('L', (CW * S, CH * S), 0)
    d = ImageDraw.Draw(img)
    by = BOB[f] + 62          # body centre line
    ph = f / 6 * 2 * math.pi
    st = f == STAND
    L = 9 if st else 0          # head lift for the proud stance
    mb = 1.45 if st else 1.0    # mane billow
    hip = (46, by + 2)
    sho = (80, by + 3)
    # far legs (lagging one frame)
    ff = FRONT[(f - 1) % 6] if f < 6 else FRONT[7]; hf = HIND[(f - 1) % 6] if f < 6 else HIND[7]
    limb(d, (sho[0] - 3, sho[1] + 1), ff, (11, 12), (6.5, 4.2, 3.4), FAR_LEG)
    limb(d, (hip[0] + 2, hip[1]), hf, (11, 10, 8), (9, 4.8, 3.6, 3.2), FAR_LEG)
    # far ribbon
    ribbon(d, (40, by - 4), 40, ph + 1.3, 7, 5.6, RIBBON_FAR, lift=1.2 if st else -0.2)
    # body: deep chest, tucked waist
    body = smooth([(36, by + 1), (42, by - 6), (58, by - 6), (74, by - 8), (86, by - 6), (90, by + 2),
                   (86, by + 10), (74, by + 10), (60, by + 6), (46, by + 8), (37, by + 6)], 6)
    d.polygon([P(*p) for p in body], fill=BODY)
    # neck rising to the head
    neck = smooth([(76, by - 6), (86, by - 16 - L * 0.5), (94, by - 23 - L), (102, by - 24 - L), (104, by - 14 - L), (96, by - 2 - L * 0.4), (88, by + 6)], 6)
    d.polygon([P(*p) for p in neck], fill=BODY)
    # near legs
    fn = FRONT[f]; hn = HIND[f]
    limb(d, sho, fn, (11, 12), (8, 4.8, 3.8), NEAR_LEG)
    limb(d, hip, hn, (12, 10, 8), (12, 5.4, 4, 3.4), NEAR_LEG)
    # body markings: white diamonds
    for (cx, cy, r) in [(60, by + 0, 2.6), (70, by + 3, 2.2), (51, by + 2, 2.0)]:
        d.polygon([P(cx, cy - r * 1.5), P(cx + r, cy), P(cx, cy + r * 1.5), P(cx - r, cy)], fill=SPOT)
    # mane: a flowing cloak, voluminous at the head and tearing into flame-like tips at the back
    w = [math.sin(ph + k * 1.1) * 1.4 for k in range(12)]
    top = [(100, by - 28 - L), (94, by - 35 * mb - L * 0.6 + w[0] * 0.5), (84, by - 38 * mb - L * 0.3 + w[1] * 0.5),
           (74, by - 36 * mb + w[2]), (64, by - 33 * mb + w[3]), (54, by - 29 * mb + w[4]), (44, by - 25 * mb + w[5]),
           (34, by - 22 * mb + w[6]), (22, by - 21 * mb + w[7] * 1.5), (12, by - 23 * mb + w[8] * 2)]
    tail = [(20, by - 16 + w[9] * 1.5), (8, by - 14 + w[10] * 2), (22, by - 11 + w[11]), (14, by - 6 + w[0] * 2)]
    bottom = [(30, by - 8), (40, by - 10 + w[2] * 0.5), (50, by - 7), (60, by - 10 + w[4] * 0.5), (70, by - 7),
              (80, by - 11), (90, by - 12 - L * 0.5), (98, by - 18 - L)]
    outline = smooth(top, 5) + tail + smooth(bottom, 5)
    d.polygon([P(*p) for p in outline], fill=MANE)
    # strands
    for k, off in enumerate([-6, -12, -18]):
        pts = []
        for i in range(10):
            t = i / 9
            x = 92 - t * (64 + k * 6)
            y = by - 22 - L * (1 - t) + off * mb * (1 - t) * 0.55 + t * 8 + math.sin(t * 7 + ph + k) * 1.2
            pts.append((x, y))
        for i in range(9):
            seg(d, pts[i], pts[i + 1], (1.1, 1.1), STRAND)
    # near ribbon, streaming out from the hips over the mane tips
    ribbon(d, (44, by - 6), 46, ph, 8, 6.6, RIBBON, lift=2.2 if st else 0.9)
    # head
    hx, hy = 106, by - 22 - L
    head = smooth([(hx - 8, hy - 2), (hx - 3, hy - 6.5), (hx + 4, hy - 6), (hx + 10, hy - 3), (hx + 16, hy + 0),
                   (hx + 17, hy + 4), (hx + 10, hy + 7), (hx + 2, hy + 9), (hx - 6, hy + 7)], 6)
    d.polygon([P(*p) for p in head], fill=HEAD)
    # white muzzle / jaw mask sweeping back into cheek streamers
    muz = smooth([(hx + 3, hy + 1.5), (hx + 11, hy + 1), (hx + 17.5, hy + 3), (hx + 14, hy + 6.5), (hx + 6, hy + 8),
                  (hx - 4, hy + 9), (hx - 13, hy + 13), (hx - 5, hy + 5)], 6)
    d.polygon([P(*p) for p in muz], fill=MUZZLE)
    # crest: tall hexagonal plate rising up and back from the forehead
    cx, cy = hx - 1, hy - 5
    cs = 1.3 if st else 1.0
    crest = [(cx + 5, cy + 1.5), (cx + 7, cy - 6), (cx - 1, cy - 20), (cx - 8.5, cy - 9), (cx - 9, cy - 3), (cx - 4, cy + 2)]
    d.polygon([P(cx + (x - cx) * cs, cy + (y - cy) * cs) for x, y in crest], fill=CREST)
    inner = [(cx + 1.5, cy - 1.5), (cx + 3, cy - 6), (cx - 1, cy - 14), (cx - 5, cy - 7.5), (cx - 5, cy - 3.5), (cx - 2.5, cy - 0.8)]
    d.polygon([P(cx + (x - cx) * cs, cy + (y - cy) * cs) for x, y in inner], fill=CREST_IN)
    # side horn of the crest
    seg(d, (cx - 2, cy + 1), (cx - 12, cy + 4), (2.6, 1.2), CREST)
    # eye
    d.polygon([P(hx + 5, hy - 1.5), P(hx + 9, hy - 0.8), P(hx + 6, hy + 1.2)], fill=EYE)
    return img


def downsample(lbl):
    a = np.asarray(lbl).reshape(CH, S, CW, S).transpose(0, 2, 1, 3).reshape(CH, CW, S * S)
    out = np.zeros((CH, CW), dtype=np.uint8)
    for y in range(CH):
        for x in range(CW):
            v = a[y, x]
            cov = (v > 0).sum()
            if cov < S * S * 0.45:
                continue
            vals, cnt = np.unique(v[v > 0], return_counts=True)
            # prefer the top-most (highest id) part when it covers a fair share
            best = vals[np.argmax(cnt)]
            top = vals.max()
            if cnt[list(vals).index(top)] >= S * S * 0.3:
                best = top
            out[y, x] = best
    return out


def shade(parts):
    h, w = parts.shape
    idx = np.zeros((h, w), dtype=np.uint8)
    inside = parts > 0
    def at(arr, dx, dy, fill=0):
        o = np.full_like(arr, fill)
        ys0, ys1 = max(0, dy), min(h, h + dy)
        xs0, xs1 = max(0, dx), min(w, w + dx)
        o[ys0:ys1, xs0:xs1] = arr[ys0 - dy:ys1 - dy, xs0 - dx:xs1 - dx]
        return o
    for y in range(h):
        for x in range(w):
            p = parts[y, x]
            if not p:
                continue
            sh, base, lt = SHADES[p]
            # light from upper right: lit if pixel up-right is a different part or empty
            up = parts[y - 1, x] if y > 0 else 0
            ur = parts[y - 1, x + 1] if (y > 0 and x < w - 1) else 0
            dn2 = parts[y + 2, x] if y < h - 2 else 0
            dn1 = parts[y + 1, x] if y < h - 1 else 0
            lf = parts[y, x - 1] if x > 0 else 0
            c = base
            if up != p or ur != p:
                c = lt
            elif dn1 != p or (dn2 != p and lf != p):
                c = sh
            idx[y, x] = c
    # outlines: empty pixels touching the creature become outline; also boundaries between
    # different parts get a darker line on the back-most part
    out = idx.copy()
    for y in range(h):
        for x in range(w):
            if parts[y, x]:
                continue
            for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
                xx, yy = x + dx, y + dy
                if 0 <= xx < w and 0 <= yy < h and parts[yy, xx]:
                    out[y, x] = 1
                    break
    order = {p: i for i, p in enumerate([FAR_LEG, RIBBON_FAR, MANE_BACK, BODY, NEAR_LEG, RIBBON, MANE, HEAD, MUZZLE, CREST, CREST_IN, SPOT, EYE, STRAND])}
    for y in range(h):
        for x in range(w):
            p = parts[y, x]
            if not p or p in (SPOT, EYE, CREST_IN, STRAND):
                continue
            for dx, dy in ((1, 0), (0, -1), (-1, 0), (0, 1)):
                xx, yy = x + dx, y + dy
                if 0 <= xx < w and 0 <= yy < h:
                    q = parts[yy, xx]
                    if q and q != p and order.get(q, 0) > order[p] and q not in (SPOT, EYE, CREST_IN, STRAND) \
                            and not (p == BODY and q == NEAR_LEG and dy < 0) and not ({p, q} <= {BODY, HEAD}):
                        out[y, x] = 1 if p in (FAR_LEG, RIBBON_FAR) else SHADES[p][0]
                        if p in (BODY, NEAR_LEG, HEAD, MANE, RIBBON):
                            out[y, x] = 1
                        break
    return out


def frames():
    return [shade(downsample(draw_frame(f))) for f in range(6)]


def to_rgb(idx, pal=PAL):
    h, w = idx.shape
    o = np.zeros((h, w, 4), dtype=np.uint8)
    for i, c in enumerate(pal):
        o[idx == i + 1] = (*c, 255)
    return o


if __name__ == '__main__':
    fr = frames()
    sheet = Image.new('RGBA', (CW * 3, CH * 2), (40, 50, 110, 255))
    for i, a in enumerate(fr):
        im = Image.fromarray(to_rgb(a))
        sheet.alpha_composite(im, ((i % 3) * CW, (i // 3) * CH))
    sheet.resize((sheet.width * 3, sheet.height * 3), Image.NEAREST).save('/tmp/look/suicune_sheet.png')



def fullbody():
    """Shade the standing pose with the portrait's volumetric ramps; returns indices into
    art_portrait.PAL, mirrored to face left."""
    from scipy import ndimage
    import art_portrait as AP
    parts = downsample(draw_frame(STAND))
    ramp_of = {FAR_LEG: 'blue', BODY: 'blue', NEAR_LEG: 'blue', HEAD: 'blue', MUZZLE: 'white', CREST: 'white',
               SPOT: 'white', RIBBON: 'white', RIBBON_FAR: 'white', MANE: 'purple', MANE_BACK: 'purple',
               CREST_IN: 'crestin'}
    idx = np.zeros(parts.shape, dtype=np.uint8)
    for p, rn in ramp_of.items():
        m = parts == p
        if not m.any():
            continue
        ramp = AP.RAMPS[rn]
        if p in (FAR_LEG, RIBBON_FAR, MANE_BACK):
            ramp = [ramp[0], ramp[0], ramp[1], ramp[2]]
        sig = 2.5 if p in (NEAR_LEG, FAR_LEG, RIBBON, RIBBON_FAR, SPOT, CREST) else 4.0
        sh = AP.shade_mask(m, ramp, sig)
        idx[m] = sh[m]
    idx[parts == STRAND] = 10
    idx[parts == EYE] = 13
    allm = parts > 0
    out = idx.copy()
    out[ndimage.binary_dilation(allm, structure=np.ones((3, 3))) & ~allm] = 1
    order = {p: i for i, p in enumerate([FAR_LEG, RIBBON_FAR, MANE_BACK, BODY, NEAR_LEG, RIBBON, MANE, HEAD, MUZZLE, CREST, CREST_IN, SPOT, EYE, STRAND])}
    skip = (SPOT, EYE, CREST_IN, STRAND)
    h, w = parts.shape
    for y in range(h):
        for x in range(w):
            p = parts[y, x]
            if not p or p in skip:
                continue
            for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
                xx, yy = x + dx, y + dy
                if 0 <= xx < w and 0 <= yy < h:
                    q = parts[yy, xx]
                    if q and q != p and q not in skip and order[q] > order[p] and not ({p, q} <= {BODY, HEAD}) \
                            and not (p == BODY and q == NEAR_LEG and dy < 0):
                        out[y, x] = 1
                        break
    return out[:, ::-1].copy()
