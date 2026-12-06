"""Tree audit: checks every converted map's forest pieces against FireRed's
tree grammar. Each tree pair (left and right half) must play the same role
(T tip, U crown, L body, B trunk), and down a column the roles must follow
FireRed's order T -> U -> (L -> U)* -> B. Prints every break.

    python3 porting/crystal_art/tools/tree_audit.py   (from the repo root)
"""
import json, struct, re, collections

NEXT = {'T': 'U', 'U': 'LB', 'L': 'U'}
L = json.load(open('data/layouts/layouts.json'))['layouts']
bad = collections.Counter(); pairs = 0
for l in L:
    if not l or not l['secondary_tileset'].startswith('gTileset_Crystal'):
        continue
    camel = l['secondary_tileset'][16:]
    d = 'data/tilesets/secondary/crystal_' + re.sub(r'(?<!^)(?=[A-Z])', '_', camel).lower() + '/variants.txt'
    try:
        vt = {int(a, 16): (r[0] if r else '') for a, b, *r in [x.split() for x in open(d) if not x.startswith('#')]}
    except OSError:
        continue
    g = open(l['blockdata_filepath'], 'rb').read(); W, H = l['width'], l['height']

    def nm(x, y):
        n = vt.get(struct.unpack_from('<H', g, (y * W + x) * 2)[0] & 0x3FF, '')
        return n if re.fullmatch(r'[TULB][LR]E?', n) else ''
    for y in range(H):
        for x in range(W):
            a = nm(x, y)
            if not a:
                continue
            if a[1] == 'L':
                b = nm(x + 1, y) if x + 1 < W else ''
                pairs += 1
                if not b or b[0] != a[0] or b[1] != 'R':
                    bad[(l['name'], 'pair', x, y)] += 1
            if y + 1 < H and a[0] in NEXT:
                below = nm(x, y + 1)
                if not below or below[0] not in NEXT[a[0]]:
                    bad[(l['name'], 'column', x, y)] += 1
print('tree pairs checked:', pairs, 'breaks:', len(bad))
for k in list(bad)[:40]:
    print(*k)
