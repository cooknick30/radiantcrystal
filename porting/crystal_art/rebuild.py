#!/usr/bin/env python3
"""Rebuild every converted Crystal tileset with the current art, and re-pick
the art's context variants in every layout that uses one.

Only data/tilesets/secondary/crystal_*/ and the layouts' map.bin/border.bin
change; map scripts and events are left alone, so this is safe to run after
editing a spec or an art sheet.

    python3 porting/crystal_art/rebuild.py --crystal ../pokecrystal [tileset prefix ...]
"""
import argparse
import json
import os
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', 'crystal_port'))
import convert_maps as cm  # noqa: E402
from crystal import Crystal  # noqa: E402


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--crystal', default='../pokecrystal')
    ap.add_argument('--repo', default='.')
    ap.add_argument('only', nargs='*', help='tileset name prefixes, e.g. crystal_johto')
    a = ap.parse_args()
    c = Crystal(a.crystal)
    repo = cm.Repo(a.repo)
    tb = cm.TilesetBuilder(c, repo)
    maps = [m for line in open(repo.p('porting/crystal_port/chapters.txt'))
            if not line.startswith('#') for m in line.split()]
    by_label = {}
    # Every map.bin is read back into Crystal quadrants before it is drawn
    # again, so a square that was ever written wrongly would stay wrong. The
    # maps converted from Crystal are put right from its own block data first.
    edges = tb.edges()
    conv = cm.MapConverter(c, repo, [])
    lays = {l['id']: l for l in repo.layouts['layouts'] if l}
    bits_of, restored = {}, 0
    for m in maps:
        f = repo.p('data/maps', conv.dest(m), 'map.json')
        if not os.path.exists(f):
            continue
        lid = json.load(open(f)).get('layout')
        src = cm.source_squares(c, c.maps[m])
        lay = lays.get(lid)
        if lid in bits_of or lid not in edges.grids or not edges.grids[lid][0] or not lay \
                or (lay['width'], lay['height']) != (len(src[0]), len(src)):
            continue
        grid = edges.grids[lid][0]
        data = open(repo.p(lay['blockdata_filepath']), 'rb').read()
        old = struct.unpack('<%dH' % (len(data) // 2), data)
        for y, row in enumerate(src):
            for x, (q, bits) in enumerate(row):
                if grid[y][x] != q or old[y * lay['width'] + x] & ~0x3FF != bits:
                    restored += 1
                    print(f'{lay["name"]} ({x},{y}): square {grid[y][x]:X} restored to Crystal\'s {q:X}')
                grid[y][x] = q
        bits_of[lid] = [[bits for _, bits in row] for row in src]
    again = True
    while again:
        # a tileset that had to merge a colour it shows at a map edge notes it
        # in tb.link (gba._pack_tight); the tilesets built before it that show
        # the colour too are built again, until all of them agree
        again = False
        for m in maps:
            info = c.maps[m]
            roof = c.roof_for_group(info.group) if info.tileset in ('TILESET_JOHTO', 'TILESET_JOHTO_MODERN') else None
            name = tb._name(info, roof)
            if a.only and not any(name.startswith(o) for o in a.only):
                continue
            if tb.key(info) in tb.built and any(col in tb.link for col in tb.stats[name]['edge']):
                del tb.built[tb.key(info)]
            again = again or tb.key(info) not in tb.built    # a build: look at all of them once more
            ts = tb.get(info)
            by_label[ts['label']] = ts
    changed = 0
    for lay in repo.layouts['layouts']:
        if not lay or lay.get('secondary_tileset') not in by_label:
            continue
        ts = by_label[lay['secondary_tileset']]
        W, H = lay['width'], lay['height']
        ids = None
        if lay['id'] in edges.grids and edges.grids[lay['id']][0] and edges.grids[lay['id']][1]:
            ids = cm.variant_grid_in_context(ts, lay, edges, tb.base_of)
        for k, (key, w, h) in enumerate((('blockdata_filepath', W, H), ('border_filepath', lay.get('border_width', 2),
                                                                         lay.get('border_height', 2)))):
            path = repo.p(lay[key])
            data = open(path, 'rb').read()
            if len(data) != w * h * 2:
                continue
            vals = struct.unpack('<%dH' % (w * h), data)
            grid = [list(vals[y * w:(y + 1) * w]) for y in range(h)]
            if ids is not None:
                bits = bits_of[lay['id']] if k == 0 and lay['id'] in bits_of else [[e & ~0x3FF for e in row] for row in grid]
                new = [[b | n for b, n in zip(brow, nrow)]
                       for brow, nrow in zip(bits, cm.checked(ids[k], lay['name']))]
            else:
                new = cm.variant_grid(ts, grid)
            out = struct.pack('<%dH' % (w * h), *[v for row in new for v in row])
            if out != data:
                open(path, 'wb').write(out)
                changed += 1
    for name, st in sorted(tb.stats.items()):
        print(f'{name}: {st["metatiles"]} metatiles ({st["gba_art"]} with GBA art), '
              f'{st["tiles"]} tiles, {st["palettes"]} palettes, {st["merges"]} color merges'
              + (f' (largest {st["worst"]:.0f})' if st.get('worst') else ''))
    print(f'{restored} squares restored from Crystal')
    print(f'{changed} layout files updated')


if __name__ == '__main__':
    main()
