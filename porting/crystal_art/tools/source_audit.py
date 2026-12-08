"""Source audit: every square of every converted map against Crystal's own
block data. rebuild.py reads each map.bin back into Crystal quadrants (with
the tileset's variants.txt) before it draws the map again, so a square that
was once written wrongly would stay wrong: this compares the quadrant, the
wall bit and the elevation of every square, and of the border block, with
the source. rebuild.py puts the map squares right by itself; this is the check.

    python3 porting/crystal_art/tools/source_audit.py
"""
import json
import os
import re
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'crystal_port'))
import convert_maps as cm  # noqa: E402
from crystal import Crystal  # noqa: E402

c = Crystal(os.environ.get('POKECRYSTAL', '.deps/pokecrystal'))
repo = cm.Repo('.')
conv = cm.MapConverter(c, repo, [])
tb = cm.TilesetBuilder(c, repo)
edges = cm.EdgeContext(repo)     # what lies around each map: a Mart or Center may lie across two (art.footprint)
lays = {l['id']: l for l in repo.layouts['layouts'] if l}
maps = [m for line in open(repo.p('porting/crystal_port/chapters.txt'))
        if not line.startswith('#') for m in line.split()]
total = 0
seen = set()
for m in maps:
    info = c.maps[m]
    f = repo.p('data/maps', conv.dest(m), 'map.json')
    if not os.path.exists(f):
        continue
    lay = lays.get(json.load(open(f)).get('layout'))
    if not lay or not lay.get('secondary_tileset', '').startswith('gTileset_Crystal') or lay['id'] in seen:
        continue
    seen.add(lay['id'])
    src = cm.source_squares(c, info, edges.padded(lay['id'], tb.base_of) if lay['id'] in edges.grids and edges.grids[lay['id']][0] else None)
    W, H = len(src[0]), len(src)
    if (lay['width'], lay['height']) != (W, H):
        print('%-40s size %dx%d, Crystal %dx%d' % (lay['name'], lay['width'], lay['height'], W, H))
        total += 1
        continue
    camel = lay['secondary_tileset'][len('gTileset_'):]
    vfile = repo.p('data/tilesets/secondary', re.sub(r'(?<!^)(?=[A-Z])', '_', camel).lower(), 'variants.txt')
    to_base = {}
    for line in open(vfile):
        if line.strip() and not line.startswith('#'):
            p = line.split()
            if len(p) == 3:                       # (a fourth column: another tileset's square)
                to_base[int(p[0], 16)] = int(p[1], 16)
    bad = []
    data = open(repo.p(lay['blockdata_filepath']), 'rb').read()
    vals = struct.unpack('<%dH' % (W * H), data)
    for y in range(H):
        for x in range(W):
            e, (want, bits) = vals[y * W + x], src[y][x]
            got = to_base.get(e & 0x3FF, e & 0x3FF)
            if got != want or (e & ~0x3FF) != bits:
                bad.append(('%d,%d' % (x, y), got, e & ~0x3FF, want, bits))
    data = open(repo.p(lay['border_filepath']), 'rb').read()
    if len(data) == 8:
        info2 = type('B', (), dict(tileset=info.tileset, width=1, height=1))
        bsrc = cm.source_squares(type('C', (), dict(tileset=c.tileset, blocks=lambda _i: bytes([info.border_block]))), info2)
        for i, e in enumerate(struct.unpack('<4H', data)):
            want, bits = bsrc[i // 2][i % 2]
            got = to_base.get(e & 0x3FF, e & 0x3FF)
            if got != want or (e & ~0x3FF) != bits:
                bad.append(('border %d' % i, got, e & ~0x3FF, want, bits))
    if bad:
        total += len(bad)
        print('%-40s %s' % (lay['name'], ' '.join('%s(%X/%X want %X/%X)' % b for b in bad[:12])
                            + (' ... %d in all' % len(bad) if len(bad) > 12 else '')))
print('squares that differ from Crystal:', total)
