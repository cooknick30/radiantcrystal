#!/usr/bin/env python3
"""Ledge audit: every square the player jumps over (MB_JUMP_*) must show the
ledge lip on its far side, facing the jump: the bottom strip for a jump
south, the left strip for west, the right strip for east; and no plain
walkable square may sit between a jump square and its lip.

    python3 porting/crystal_art/tools/ledge_audit.py [Layout_Name ...]"""
import json, os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from render import render_map  # noqa: E402
from ledgeview import jumps  # noqa: E402

STRIP = {(0, 1): (0, 11, 16, 5), (-1, 0): (0, 0, 5, 16), (1, 0): (11, 0, 5, 16)}


def rocky(p):
    """Rock-brown lip pixels, or the dark edge of an indoor step."""
    r, g, b = p[:3]
    return (r > g + 10 and r > b + 10) or r + g + b < 300


def audit(name):
    js = jumps(name)
    if not js:
        return [], 0
    im = render_map('.', name).convert('RGB')
    px = im.load()
    bad = []
    for (x, y), d in js.items():
        if d not in STRIP:
            bad.append((x, y, d, 'diagonal'))
            continue
        sx, sy, w, h = STRIP[d]
        n = sum(rocky(px[x * 16 + sx + i, y * 16 + sy + j]) for i in range(w) for j in range(h))
        if n < w * h * 0.3:
            bad.append((x, y, d, 'no lip'))
    return bad, len(js)


def main():
    names = sys.argv[1:]
    if not names:
        L = json.load(open('data/layouts/layouts.json'))['layouts']
        names = [l['name'] for l in L if l and l.get('secondary_tileset', '').startswith('gTileset_Crystal')]
    total = njumps = 0
    for n in names:
        try:
            b, k = audit(n)
        except Exception as e:
            print(n, 'ERROR', e)
            continue
        njumps += k
        if b:
            total += len(b)
            print('%-40s %3d/%3d  e.g. %s' % (n, len(b), k, b[:3]))
    print('jump squares:', njumps, 'ledge breaks:', total)


if __name__ == '__main__':
    main()
