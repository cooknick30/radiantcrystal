"""Invisible-wall audit: squares that block the player but are drawn exactly
like a square the player can walk on in the same map (a wall drawn as plain
floor), in every map on a converted Crystal indoor tileset.

    python3 porting/crystal_art/tools/collision_audit.py [layout name filter]
"""
import json
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from render import render_map, mdir  # noqa: E402

flt = sys.argv[1] if len(sys.argv) > 1 else ''
L = [l for l in json.load(open('data/layouts/layouts.json'))['layouts'] if l]
total = 0
for l in L:
    ts = l['secondary_tileset']
    if not ts.startswith('gTileset_Crystal') or ts.endswith(tuple('0123456789')) or flt not in l['name']:
        continue
    if 'Cave' in ts and 'Lighthouse' not in ts and 'Tower' not in ts:
        continue
    W, H = l['width'], l['height']
    g = open(l['blockdata_filepath'], 'rb').read()
    cells = [struct.unpack_from('<H', g, i * 2)[0] for i in range(W * H)]
    im = render_map('.', l['name']).convert('RGB')
    # ledges (jump behaviours) are not plain floor: leave them out
    attrs = {}
    for label, base in ((l['primary_tileset'], 0), (ts, 0x280)):
        a = open(os.path.join(mdir('.', label), 'metatile_attributes.bin'), 'rb').read()
        for k in range(len(a) // 2):
            attrs[base + k] = struct.unpack_from('<H', a, k * 2)[0] & 0xFF
    jump = {i for i, v in enumerate(cells) if 0x38 <= attrs.get(v & 0x3FF, 0) <= 0x3F}
    walk = set()
    crops = {}
    for i, v in enumerate(cells):
        x, y = i % W, i // W
        c = im.crop((x * 16, y * 16, x * 16 + 16, y * 16 + 16)).tobytes()
        crops[i] = c
        if not v & 0xC00 and i not in jump:
            walk.add(c)
    # flat squares (the black void around rooms, pits) are left out
    flat = {c for c in crops.values() if len(set(c[k:k + 3] for k in range(0, len(c), 3))) == 1}
    bad = [(i % W, i // W) for i, v in enumerate(cells) if v & 0xC00 and crops[i] in walk and crops[i] not in flat]
    if bad:
        total += len(bad)
        print('%-45s %s' % (l['name'], ' '.join('%d,%d' % p for p in bad)))
print('invisible walls:', total)
