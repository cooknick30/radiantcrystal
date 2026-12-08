#!/usr/bin/env python3
"""Shore audit: every place where open water meets land in a rendered map must
show a rim on the water's edge (FireRed's rock lip), not a hard cut.

    python3 porting/crystal_art/tools/shore_audit.py [Layout_Name ...]

A square is water when most of it is sea blue, land when almost none of it
is; for each water square beside a land square the 3-pixel strip of the
water square along their shared side must hold rim (non-blue) pixels."""
import json, os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from render import render_map  # noqa: E402

REPO = '.'


PLANKS = ((222, 205, 131), (189, 164, 90), (238, 230, 156))      # FireRed's pier


def plank(p):
    return any(max(abs(a - b) for a, b in zip(p[:3], c)) <= 12 for c in PLANKS)


def blue(p):
    r, g, b = p[:3]
    return b - r > 70


def frac(px, x0, y0, w, h):
    n = sum(blue(px[x, y]) for y in range(y0, y0 + h) for x in range(x0, x0 + w))
    return n / (w * h)


def audit(name):
    im = render_map(REPO, name).convert('RGB')
    px = im.load()
    W, H = im.width // 16, im.height // 16
    kind = {}
    for y in range(H):
        for x in range(W):
            f = frac(px, x * 16, y * 16, 16, 16)
            kind[x, y] = 'w' if f > 0.85 else 'l' if f < 0.1 else '?'
            # a rock standing in the water: sea shows at its corners
            corners = sum(frac(px, x * 16 + cx, y * 16 + cy, 2, 2) > 0.5 for cx in (0, 14) for cy in (0, 14))
            if kind[x, y] in ('l', '?') and corners >= 1:
                kind[x, y] = 'rock'
            # a wooden pier stands in the water on posts: no rim beside it
            if sum(plank(px[x * 16 + i, y * 16 + j]) for j in range(16) for i in range(16)) >= 64:
                kind[x, y] = 'pier'
    bad = []
    for (x, y), k in kind.items():
        if k != 'w':
            continue
        for dx, dy, strip in ((0, -1, (0, 0, 16, 3)), (0, 1, (0, 13, 16, 3)),
                              (-1, 0, (0, 0, 3, 16)), (1, 0, (13, 0, 3, 16))):
            if kind.get((x + dx, y + dy)) != 'l':
                continue
            sx, sy, w, h = strip
            if frac(px, x * 16 + sx, y * 16 + sy, w, h) > 0.75:
                bad.append((x, y, dx, dy))
    return bad


def main():
    names = sys.argv[1:]
    if not names:
        L = json.load(open('data/layouts/layouts.json'))['layouts']
        names = [l['name'] for l in L if l and any(k in l.get('secondary_tileset', '') for k in ('Johto', 'Kanto'))]
    total = 0
    for n in names:
        try:
            b = audit(n)
        except Exception as e:
            print(n, 'ERROR', e)
            continue
        if b:
            total += len(b)
            print('%-40s %3d  e.g. %s' % (n, len(b), b[:4]))
    print('shore breaks:', total)


if __name__ == '__main__':
    main()
