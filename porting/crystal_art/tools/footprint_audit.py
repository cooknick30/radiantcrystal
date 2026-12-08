#!/usr/bin/env python3
"""Building-footprint audit: a building or roof must end in its own outline,
never in a straight cut against the ground. Flags every square whose top
pixel row runs 8+ pixels of bright, saturated fill (roof or wall paint, not
an outline) directly under ground (grass, path, sand) in the square above:
the top of that building was cut off. Same for the left and right sides.

    python3 porting/crystal_art/tools/footprint_audit.py [Layout_Name ...]"""
import json, os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from render import render_map  # noqa: E402


BRIDGE = {(172, 148, 74), (197, 172, 106)}      # Nugget Bridge's plank edges: it runs on into the next map


def ground(p):
    r, g, b = p[:3]
    grass = g > r + 25 and g > b - 10 and g > 140
    sand = r > 180 and g > 160 and b < 170 and r - b > 40
    path = abs(r - g) < 20 and abs(g - b) < 25 and r > 190
    return grass or sand or path


def fill(p):
    r, g, b = p[:3]
    water = b - r > 70
    return max(r, g, b) - min(r, g, b) > 50 and r + g + b > 330 and not ground(p) and not water and tuple(p[:3]) not in BRIDGE


def run(pxs):
    best = cur = 0
    for v in pxs:
        cur = cur + 1 if v else 0
        best = max(best, cur)
    return best


def audit(name):
    im = render_map('.', name).convert('RGB')
    px = im.load()
    W, H = im.width // 16, im.height // 16
    bad = []
    for x in range(W):          # roofs reaching past the top of the map
        if run(fill(px[x * 16 + i, 0]) for i in range(16)) >= 8:
            bad.append((x, 0, 'map edge'))
    for y in range(1, H):
        for x in range(W):
            top = [px[x * 16 + i, y * 16] for i in range(16)]
            above = [px[x * 16 + i, y * 16 - 1] for i in range(16)]
            both = [fill(a) and ground(b) for a, b in zip(top, above)]
            if run(both) >= 8:
                bad.append((x, y))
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
            print('%-40s %3d  e.g. %s' % (n, len(b), b[:5]))
    print('footprint breaks:', total)


if __name__ == '__main__':
    main()
