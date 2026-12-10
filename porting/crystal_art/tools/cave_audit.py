"""Cave audit: squares that block the player but are drawn exactly like a
square the player can stand on in the same map (a wall that looks like floor),
in every map on the cave tilesets. Light ground nobody can walk to is rock, so
only ground that can be reached counts as floor.

    python3 porting/crystal_art/tools/cave_audit.py [layout name filter]
"""
import json
import os
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(HERE, '..'))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'crystal_port'))
import convert_maps as cm  # noqa: E402
from crystal import Crystal  # noqa: E402
from render import render_map  # noqa: E402
import art as crystal_art  # noqa: E402

flt = sys.argv[1] if len(sys.argv) > 1 else ''
c = Crystal(os.environ.get('POKECRYSTAL', '.deps/pokecrystal'))
repo = cm.Repo('.')
conv = cm.MapConverter(c, repo, [])
crystal_art.load_spec('cave', c)
tiler = crystal_art._module('cave').TILER
lays = {l['id']: l for l in repo.layouts['layouts'] if l}
maps = [m for line in open(repo.p('porting/crystal_port/chapters.txt'))
        if not line.startswith('#') for m in line.split()]
total, seen_lay = 0, set()
for m in maps:
    f = repo.p('data/maps', conv.dest(m), 'map.json')
    if not os.path.exists(f):
        continue
    lay = lays.get(json.load(open(f)).get('layout'))
    if not lay or lay['id'] in seen_lay or flt not in lay['name'] \
            or lay['secondary_tileset'] not in ('gTileset_CrystalCaveCave', 'gTileset_CrystalDarkCaveCave'):
        continue
    seen_lay.add(lay['id'])
    grid = [[q for q, _ in row] for row in cm.source_squares(c, c.maps[m])]
    reach = tiler.analyse(grid)['seen']
    W, H = lay['width'], lay['height']
    cells = struct.unpack('<%dH' % (W * H), open(repo.p(lay['blockdata_filepath']), 'rb').read())
    im = render_map('.', lay['name']).convert('RGB')
    floor, wall = {}, {}
    for i, v in enumerate(cells):
        x, y = i % W, i // W
        pic = im.crop((x * 16, y * 16, x * 16 + 16, y * 16 + 16)).tobytes()
        if v & 0xC00:
            wall.setdefault(pic, []).append((x, y))
        elif (x, y) in reach:
            floor.setdefault(pic, []).append((x, y))
    bad = sorted(p for pic in wall if pic in floor for p in wall[pic])
    if bad:
        total += len(bad)
        print('%-28s %s' % (lay['name'][:-7], ' '.join('%d,%d' % p for p in bad[:24])
                            + (' ... %d in all' % len(bad) if len(bad) > 24 else '')))
print('walls drawn as floor:', total)
