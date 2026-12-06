#!/usr/bin/env python3
"""Render a converted layout to PNG from the engine's own data files.

Reads data/layouts/<Map>/map.bin, the secondary tileset's metatiles.bin,
tiles.png and palettes, exactly as the game would combine them, so the
picture shows what the converter produced. Optionally renders the same map
straight from pokecrystal for a side-by-side check.

    python3 porting/crystal_port/render_layout.py EcruteakCity out.png [--crystal ../pokecrystal]
"""
import argparse
import json
import os
import struct
import sys

from PIL import Image

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))


def read_jasc(path):
    lines = open(path).read().split()
    n = int(lines[2])
    vals = list(map(int, lines[3:3 + n * 3]))
    return [tuple(vals[i:i + 3]) for i in range(0, n * 3, 3)]


def render_engine(repo, label):
    layouts = json.load(open(os.path.join(repo, 'data/layouts/layouts.json')))['layouts']
    lay = next(l for l in layouts if l and l['name'] == label + '_Layout')
    W, H = lay['width'], lay['height']
    camel = lay['secondary_tileset'][len('gTileset_'):]
    # find directory by matching the graphics.inc entry
    gfx = open(os.path.join(repo, 'data/tilesets/graphics.inc')).read()
    i = gfx.index(f'gTilesetTiles_{camel}::')
    tdir = os.path.dirname(gfx[i:].split('"')[1])
    tiles_img = Image.open(os.path.join(repo, tdir, 'tiles.png'))
    tpx = tiles_img.load()
    pals = {}
    for s in range(7, 13):
        p = os.path.join(repo, tdir, 'palettes', '%02d.pal' % s)
        if os.path.exists(p):
            pals[s] = read_jasc(p)
    meta = open(os.path.join(repo, tdir, 'metatiles.bin'), 'rb').read()
    grid = open(os.path.join(repo, lay['blockdata_filepath']), 'rb').read()
    out = Image.new('RGB', (W * 16, H * 16))
    opx = out.load()
    for my in range(H):
        for mx in range(W):
            (e,) = struct.unpack_from('<H', grid, (my * W + mx) * 2)
            mid = (e & 0x3FF) - 640
            ent = struct.unpack_from('<8H', meta, mid * 16)
            for layer in range(2):
                for q in range(4):
                    v = ent[layer * 4 + q]
                    tile = (v & 0x3FF) - 640
                    hf, vf, pal = v & 0x400, v & 0x800, v >> 12
                    tx, ty = (tile % 16) * 8, (tile // 16) * 8
                    ox, oy = mx * 16 + (q % 2) * 8, my * 16 + (q // 2) * 8
                    for y in range(8):
                        for x in range(8):
                            sx = 7 - x if hf else x
                            sy = 7 - y if vf else y
                            ci = tpx[tx + sx, ty + sy]
                            if ci == 0:
                                if layer == 0:
                                    opx[ox + x, oy + y] = pals[pal][0]
                                continue
                            opx[ox + x, oy + y] = pals[pal][ci]
    return out


def render_crystal(cpath, label):
    from crystal import Crystal
    c = Crystal(cpath)
    info = c.maps[label]
    ts = c.tileset(info.tileset)
    roof = c.roof_for_group(info.group) if info.tileset in ('TILESET_JOHTO', 'TILESET_JOHTO_MODERN') else None
    roof_tiles = c.roof_pixels(roof) if roof else None
    pals = c.map_palettes(info)
    blocks = c.blocks(info)
    out = Image.new('RGB', (info.width * 32, info.height * 32))
    opx = out.load()
    for by in range(info.height):
        for bx in range(info.width):
            b = blocks[by * info.width + bx]
            blk = ts['metatiles'][b * 16:b * 16 + 16]
            for i, tid in enumerate(blk):
                if roof_tiles and 0x0A <= tid < 0x13:
                    px = roof_tiles[tid - 0x0A]
                else:
                    px = c.tile_pixels(ts, tid) or [[0] * 8] * 8
                pal = pals.get(ts['palmap'][tid] if tid < len(ts['palmap']) else 'GRAY', pals['GRAY'])
                for y in range(8):
                    for x in range(8):
                        r, g, bb = pal[px[y][x]]
                        opx[bx * 32 + (i % 4) * 8 + x, by * 32 + (i // 4) * 8 + y] = (
                            r * 255 // 31, g * 255 // 31, bb * 255 // 31)
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('map')
    ap.add_argument('out')
    ap.add_argument('--repo', default='.')
    ap.add_argument('--crystal')
    a = ap.parse_args()
    eng = render_engine(a.repo, a.map)
    if a.crystal:
        cry = render_crystal(a.crystal, a.map)
        diff = sum(1 for p, q in zip(eng.getdata(), cry.getdata()) if p != q)
        print(f'{a.map}: {eng.size[0]}x{eng.size[1]} px, {diff} pixels differ from pokecrystal')
        both = Image.new('RGB', (eng.width * 2 + 8, eng.height), (255, 255, 255))
        both.paste(cry, (0, 0))
        both.paste(eng, (eng.width + 8, 0))
        both.save(a.out)
    else:
        eng.save(a.out)


if __name__ == '__main__':
    main()
