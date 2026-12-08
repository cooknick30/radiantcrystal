#!/usr/bin/env python3
"""Seam pixel audit: the game draws a connected map's squares with the CURRENT
map's tilesets and palettes. For every connection A -> B, draw B's squares
within sight of the shared edge twice, with B's own tilesets and with A's, and
count the squares that come out different (a roof in another shade, a merged
colour): the patchwork a player sees at the map edge. Offline twin of
porting/playtest/regress/live_seams.py.

    python3 porting/crystal_art/tools/seam_pixel_audit.py [-v] [MapName ...]"""
import glob, json, os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from render import render_map  # noqa: E402

DEPTH = {'up': 5, 'down': 5, 'left': 8, 'right': 8}     # squares on screen past the edge
SIDE = {'up': 8, 'down': 8, 'left': 5, 'right': 5}      # and to either side of the player


def main():
    verbose = '-v' in sys.argv
    only = [a for a in sys.argv[1:] if not a.startswith('-')]
    L = {l['id']: l for l in json.load(open('data/layouts/layouts.json'))['layouts'] if l}
    maps = {}
    for p in glob.glob('data/maps/*/map.json'):
        m = json.load(open(p))
        maps[m['id']] = m
    cache = {}

    def own(lay):
        if lay['name'] not in cache:
            cache[lay['name']] = render_map('.', lay['name'])
        return cache[lay['name']]
    total = 0
    for mid, m in sorted(maps.items()):
        if only and m['name'] not in only:
            continue
        la = L.get(m['layout'])
        for c in m.get('connections') or []:
            mb = maps.get(c['map'])
            lb = L.get(mb['layout']) if mb else None
            if (not la or not lb or c['direction'] not in DEPTH
                    or 'Crystal' not in la['secondary_tileset'] or 'Crystal' not in lb['secondary_tileset']):
                continue
            if la['secondary_tileset'] == lb['secondary_tileset']:
                continue
            d, off = c['direction'], c['offset']
            WA, HA, WB, HB = la['width'], la['height'], lb['width'], lb['height']
            raw = open(lb['blockdata_filepath'], 'rb').read()
            a = render_map('.', la['name'], raw=(raw, WB, HB)).load()
            b = own(lb).load()
            bad = []
            for y in range(HB):
                for x in range(WB):
                    if d in ('up', 'down'):
                        depth = HB - 1 - y if d == 'up' else y
                        along = x + off          # B's column in A's coordinates
                        ok = depth < DEPTH[d] and -SIDE[d] <= along < WA + SIDE[d]
                    else:
                        depth = WB - 1 - x if d == 'left' else x
                        along = y + off
                        ok = depth < DEPTH[d] and -SIDE[d] <= along < HA + SIDE[d]
                    if ok and any(a[x * 16 + i, y * 16 + j] != b[x * 16 + i, y * 16 + j]
                                  for j in range(16) for i in range(16)):
                        bad.append((x, y))
            if bad:
                total += len(bad)
                print('%-28s %-5s -> %-28s %3d  %s' % (m['name'], d, mb['name'], len(bad), bad[:6] if verbose else ''))
    print('seam squares:', total)


if __name__ == '__main__':
    main()
