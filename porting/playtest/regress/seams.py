#!/usr/bin/env python3
"""Find water/land borders drawn with no transition (a hard 16px-grid edge).

For each walkable land block next to a water block, compare each block's
2-pixel strip along the shared edge with a strip 5 pixels further in. A
shore graphic (sand rim, foam, outline) makes them differ; plain grass or
sand butting into plain water does not. Reads the PNGs render_maps.py wrote.

    python3 regress/seams.py [RENDER_DIR]   -> seams.json + crops/ for review
"""
import os, sys, json
from PIL import Image
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import mapdata as MD

R = sys.argv[1] if len(sys.argv) > 1 else os.path.join(HERE, '..', 'out', 'regress', 'render')
WATERISH = {v for k, v in MD.MB.items() if any(w in k for w in ('WATER', 'OCEAN', 'POND', 'CURRENT', 'WATERFALL'))} | set(MD.WATER)
LANDISH = {MD.MB.get(n) for n in ('MB_NORMAL', 'MB_TALL_GRASS', 'MB_SAND', 'MB_LONG_GRASS', 'MB_SHORT_GRASS')} - {None}


def strip(px, bx, by, side, depth):
    """Pixels of block (bx,by) `depth` pixels in from `side` (16 px long, 2 px thick)."""
    out = []
    for i in range(16):
        for t in range(2):
            d = depth + t
            x, y = {'L': (d, i), 'R': (15 - d, i), 'U': (i, d), 'D': (i, 15 - d)}[side]
            out.append(px[bx * 16 + x, by * 16 + y])
    return out


def same(a, b):
    """True when the edge strip `a` uses only colours found further in (`b`):
    textured sand or grass still matches, an outline or rim colour does not."""
    inner = set(b)
    return sum(1 for p in a if p not in inner) <= 3


def scan(mid, L, im):
    px = im.load()
    hits = []
    for y in range(L.h):
        for x in range(L.w):
            if L.behavior(x, y) not in LANDISH or L.collision(x, y):
                continue
            for dx, dy, s_land, s_water in ((1, 0, 'R', 'L'), (-1, 0, 'L', 'R'), (0, 1, 'D', 'U'), (0, -1, 'U', 'D')):
                wx, wy = x + dx, y + dy
                if not (0 <= wx < L.w and 0 <= wy < L.h) or L.behavior(wx, wy) not in WATERISH:
                    continue
                w = strip(px, wx, wy, s_water, 0)
                blue = sum(1 for r, g, b in w if b > r + 40 and b > g) / len(w)
                if same(strip(px, x, y, s_land, 0), sum((strip(px, x, y, s_land, d) for d in (3, 5, 7)), [])) and blue >= 0.9:
                    hits.append((x, y, s_land))
    return hits


if __name__ == '__main__':
    M = MD.maps()
    res = {}
    os.makedirs(os.path.join(R, 'crops'), exist_ok=True)
    for mid in sorted(MD.reachable()):
        p = os.path.join(R, 'maps', mid + '.png')
        if not os.path.exists(p):
            continue
        im = Image.open(p).convert('RGB')
        h = scan(mid, M[mid]['layout_obj'], im)
        if h:
            res[mid] = h
            x, y, _ = h[len(h) // 2]
            im.crop((max(0, x * 16 - 64), max(0, y * 16 - 48), x * 16 + 80, y * 16 + 64)).resize((288, 224), Image.NEAREST) \
              .save(os.path.join(R, 'crops', mid + '.png'))
    json.dump(res, open(os.path.join(R, 'seams.json'), 'w'), indent=0)
    for mid, h in sorted(res.items(), key=lambda kv: -len(kv[1])):
        print('%-40s %4d hard water edges, e.g. %s' % (mid, len(h), h[:3]))
