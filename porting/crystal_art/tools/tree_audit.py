"""Tree audit: checks every converted map's forest pieces against FireRed's
tree grammar. Each tree pair (left and right half) must play the same role
(T tip, U crown, L body, B trunk), and down a column the roles must follow
FireRed's order T -> U -> (L -> U)* -> B. A trunk B or crown U at the top
of a column needs its tip above it (a "|tipL/R" variant), or it ends flat.
Small trees must use the rounded SMALL_TREE art, never FireRed's hedge piece
(General 0x005), which reads as a tree cut off at the tile border.
Prints every break.

    python3 porting/crystal_art/tools/tree_audit.py   (from the repo root)
"""
import json, struct, re, collections

NEXT = {'T': 'U', 'U': 'LB', 'R': 'LB', 'L': 'U'}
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
        return n if re.fullmatch(r'[TULBR][LR]E?', n) else ''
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
            if a[0] in 'UB' and y > 0:
                above = vt.get(struct.unpack_from('<H', g, ((y - 1) * W + x) * 2)[0] & 0x3FF, '')
                if not nm(x, y - 1) and not above.endswith('|tip' + a[1]):
                    bad[(l['name'], 'flat top ' + a[0], x, y)] += 1
            if y + 1 < H and a[0] in NEXT:
                below = nm(x, y + 1)
                if not below or below[0] not in NEXT[a[0]]:
                    bad[(l['name'], 'column', x, y)] += 1
# small trees: any metatile still built exactly like FireRed's hedge piece
hedge = open('data/tilesets/primary/general/metatiles.bin', 'rb').read()[5 * 16:6 * 16]
import glob
for f in sorted(glob.glob('data/tilesets/secondary/crystal_*/metatiles.bin')):
    m = open(f, 'rb').read()
    for i in range(0, len(m), 16):
        if m[i:i + 16] == hedge:
            bad[(f.split('/')[3], 'hedge-piece small tree', i // 16 + 0x280, 0)] += 1
print('tree pairs checked:', pairs, 'breaks:', len(bad))
kinds = collections.Counter((k[1], k[0]) for k in bad)
for (kind, where), n in sorted(kinds.items(), key=lambda t: -t[1]):
    print('%5d  %-24s %s' % (n, kind, where))
for k in list(bad)[:40]:
    print(*k)
