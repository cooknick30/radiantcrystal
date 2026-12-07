#!/usr/bin/env python3
"""Ground audit: the see-through parts of a square (roof corners, fence ends,
rocks, signs) must show the ground around it. Flags each 4x4 corner of a
square that is grass while the ground just across both of its sides is path
or sand, or the other way round: a patch of the wrong ground stuck on the
corner, like a roof's corner showing grass on a dirt road.

    python3 porting/crystal_art/tools/ground_audit.py [Layout_Name ...]"""
import json, os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from render import render_map  # noqa: E402


def kind(p):
    r, g, b = p[:3]
    if g > r + 25 and g > b - 10 and g > 140:
        return 'grass'
    if r > 180 and g > 150 and b < 170 and r - b > 40:
        return 'dirt'
    return None


def patch(px, x0, y0):
    ks = [kind(px[x0 + i, y0 + j]) for i in range(4) for j in range(4)]
    for k in ('grass', 'dirt'):
        if ks.count(k) >= 12:
            return k
    return None


def audit(name):
    im = render_map('.', name).convert('RGB')
    px = im.load()
    W, H = im.width // 16, im.height // 16
    bad = []
    for y in range(1, H - 1):
        for x in range(1, W - 1):
            # only squares with something drawn on the ground (roof, fence, rock, sign)
            other = sum(kind(px[x * 16 + i, y * 16 + j]) is None for i in range(16) for j in range(16))
            if other < 64:
                continue
            for cx, cy in ((0, 0), (12, 0), (0, 12), (12, 12)):
                k = patch(px, x * 16 + cx, y * 16 + cy)
                if k is None:
                    continue
                hx = x * 16 + (cx - 4 if cx == 0 else cx + 4)      # across the side edge
                vy = y * 16 + (cy - 4 if cy == 0 else cy + 4)      # across the top/bottom edge
                a, b = patch(px, hx, y * 16 + cy), patch(px, x * 16 + cx, vy)
                if a and b and a == b != k and patch(px, hx, vy) == a:
                    bad.append((x, y, cx, cy, k))
    return bad


def main():
    names = sys.argv[1:]
    if not names:
        L = json.load(open('data/layouts/layouts.json'))['layouts']
        names = [l['name'] for l in L if l and any(k in l.get('secondary_tileset', '') for k in ('Johto', 'Kanto'))]
    total = 0
    for n in names:
        b = audit(n)
        if b:
            total += len(b)
            print('%-40s %3d  e.g. %s' % (n, len(b), b[:4]))
    print('ground breaks:', total)


if __name__ == '__main__':
    main()
