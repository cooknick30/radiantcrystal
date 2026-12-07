#!/usr/bin/env python3
"""Night audit: the day/night system repaints a few palette colours at night
(lit windows: General palette 2 colour 15, palette 7 colours 10-14; see
gTilesetPalOverrides_General). No converted Crystal tile may draw with them,
or it turns window-yellow in the evening.

    python3 porting/crystal_art/tools/night_audit.py"""
import glob, os, struct, sys
from PIL import Image

LIT = {2: {15}, 7: {10, 11, 12, 13, 14}}
NPT = 640


def main():
    bad = 0
    for d in sorted(glob.glob('data/tilesets/secondary/crystal_*')):
        mpath = os.path.join(d, 'metatiles.bin')
        if not os.path.exists(mpath):
            continue
        tiles = Image.open(os.path.join(d, 'tiles.png'))
        tw, px = tiles.width // 8, tiles.load()
        meta = open(mpath, 'rb').read()
        hits = set()
        for k in range(len(meta) // 2):
            v = struct.unpack_from('<H', meta, k * 2)[0]
            t, pal = v & 0x3FF, v >> 12
            if pal not in LIT or t < NPT:
                continue
            t -= NPT
            tx, ty = (t % tw) * 8, (t // tw) * 8
            if ty >= tiles.height:
                continue
            if any(px[tx + x, ty + y] in LIT[pal] for y in range(8) for x in range(8)):
                hits.add((k // 8, pal))
        if hits:
            bad += len(hits)
            print('%-45s %3d metatiles, e.g. %s' % (os.path.basename(d), len(hits),
                  ['%X/pal%d' % (m + 0x280, p) for m, p in sorted(hits)[:4]]))
    print('night-lit breaks:', bad)


if __name__ == '__main__':
    main()
