#!/usr/bin/env python3
"""ledgeview.py Layout_Name out.png [x0 y0 x1 y1]: render with jump tiles marked
(red arrow = the direction the player hops)."""
import json, os, re, struct, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from render import render_map  # noqa: E402
from PIL import ImageDraw

JUMP = {0x38: (1, 0), 0x39: (-1, 0), 0x3A: (0, -1), 0x3B: (0, 1),
        0x3C: (1, -1), 0x3D: (-1, -1), 0x3E: (1, 1), 0x3F: (-1, 1)}


def behaviors(lay):
    mt = open('data/tilesets/metatiles.inc').read()
    attr = dict(re.findall(r'gMetatileAttributes_(\w+)::[^\n]*\s*\.incbin "([^"]+)"', mt))
    p = open(attr[lay['primary_tileset'][9:]], 'rb').read()
    s = open(attr[lay['secondary_tileset'][9:]], 'rb').read()
    return lambda m: (p[m * 2] if m < 0x280 else s[(m - 0x280) * 2])


def jumps(name):
    L = json.load(open('data/layouts/layouts.json'))['layouts']
    lay = next(l for l in L if l and l['name'] == name)
    beh = behaviors(lay)
    W, H = lay['width'], lay['height']
    d = open(lay['blockdata_filepath'], 'rb').read()
    out = {}
    for y in range(H):
        for x in range(W):
            b = beh(struct.unpack_from('<H', d, 2 * (y * W + x))[0] & 0x3ff)
            if b in JUMP:
                out[x, y] = JUMP[b]
    return out


if __name__ == '__main__':
    name, outp = sys.argv[1:3]
    im = render_map('.', name).convert('RGB')
    if len(sys.argv) > 3:
        x0, y0, x1, y1 = map(int, sys.argv[3:7])
    else:
        x0, y0, x1, y1 = 0, 0, im.width // 16, im.height // 16
    S = 4
    im = im.crop((x0 * 16, y0 * 16, x1 * 16, y1 * 16)).resize(((x1 - x0) * 16 * S, (y1 - y0) * 16 * S))
    dr = ImageDraw.Draw(im)
    for (x, y), (dx, dy) in jumps(name).items():
        if not (x0 <= x < x1 and y0 <= y < y1):
            continue
        cx, cy = ((x - x0) * 16 + 8) * S, ((y - y0) * 16 + 8) * S
        dr.rectangle(((x - x0) * 16 * S, (y - y0) * 16 * S, (x - x0 + 1) * 16 * S - 1, (y - y0 + 1) * 16 * S - 1), outline='red')
        dr.line((cx - dx * 20, cy - dy * 20, cx + dx * 20, cy + dy * 20), fill='red', width=5)
        dr.ellipse((cx + dx * 20 - 6, cy + dy * 20 - 6, cx + dx * 20 + 6, cy + dy * 20 + 6), fill='red')
    im.save(outp)
