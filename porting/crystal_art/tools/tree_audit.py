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

NEXT = {'T': 'U', 'U': 'LBX', 'R': 'LB', 'L': 'UB', 'W': 'LB', 'X': 'S'}   # L -> B: body then trunk (map edges)
# S: the foot of a short tree (one row and its tip); X: a trunk with the tip of the short tree below over it
# W: the top crown at the water's edge (FireRed 0xFA/0xFB), its tip on the water above
WING = re.compile(r'\|(mart|pc)xw\d')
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
        n = re.sub(r'\|pc[xrn]?top\d$', '', n)        # a Center's roof top drawn over it
        if WING.search(n):                       # a Mart's or Center's wing stands in front of the tree
            return '*'
        return n if re.fullmatch(r'[TULBRWSX][LR]E?', n) else ''
    for y in range(H):
        for x in range(W):
            a = nm(x, y)
            if not a or a == '*':
                continue
            if a[1] == 'L':
                b = nm(x + 1, y) if x + 1 < W else ''
                pairs += 1
                if b != '*' and (not b or b[0] != a[0] or b[1] != 'R'):
                    bad[(l['name'], 'pair', x, y)] += 1
            if a[0] in 'UBWS' and y > 0:
                above = vt.get(struct.unpack_from('<H', g, ((y - 1) * W + x) * 2)[0] & 0x3FF, '')
                tipped = above.endswith('|tip' + a[1]) or (above.startswith('wtip') and above.endswith(a[1]))
                if not nm(x, y - 1) and not tipped:
                    bad[(l['name'], 'flat top ' + a[0], x, y)] += 1
            if y + 1 < H and a[0] in NEXT:
                below = nm(x, y + 1)
                if below != '*' and (not below or below[0] not in NEXT[a[0]]):
                    bad[(l['name'], 'column', x, y)] += 1
# map edges: the border blocks and connected maps around each map
import os, sys
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'crystal_port'))
from convert_maps import FILLER_ABOVE
names_of = {}


def load(l):
    camel = l['secondary_tileset'][16:]
    d = 'data/tilesets/secondary/crystal_' + re.sub(r'(?<!^)(?=[A-Z])', '_', camel).lower() + '/variants.txt'
    vt = {int(a, 16): (r[0] if r else '') for a, b, *r in [x.split() for x in open(d) if not x.startswith('#')]}

    def grid(path, w, h):
        g = open(path, 'rb').read()
        if len(g) != w * h * 2:
            return None
        return [[vt.get(struct.unpack_from('<H', g, (y * w + x) * 2)[0] & 0x3FF, '') for x in range(w)] for y in range(h)]
    return grid(l['blockdata_filepath'], l['width'], l['height']), grid(l['border_filepath'], 2, 2)


def role(n):
    n = re.sub(r'\|pc[xrn]?top\d$', '', n or '')
    if WING.search(n):
        return '*'
    return n[0] if re.fullmatch(r'[TULBRWSX][LR]E?', n) else ''


lay_by_id = {l['id']: l for l in L if l and l['secondary_tileset'].startswith('gTileset_Crystal')}
maps = {}
for m in os.listdir('data/maps'):
    f = 'data/maps/%s/map.json' % m
    if os.path.exists(f):
        j = json.load(open(f))
        if j.get('layout') in lay_by_id:
            maps[j['id']] = j
for mid, j in maps.items():
    l = lay_by_id[j['layout']]
    try:
        g, border = load(l)
    except OSError:
        continue
    if not g or not border:
        continue
    W, H = l['width'], l['height']
    above = {x: border[1][x & 1] for x in range(W)}
    if l['id'] in FILLER_ABOVE:      # the game draws that map's border block above this one (fieldmap.c)
        lb = load(lay_by_id[FILLER_ABOVE[l['id']]])[1]
        above = {x: lb[1][x & 1] for x in range(W)}
    below = {x: border[H & 1][x & 1] for x in range(W)}
    for c in j.get('connections') or []:
        o = maps.get(c['map'])
        if not o or c['direction'] not in ('up', 'down'):
            continue
        ol = lay_by_id[o['layout']]
        og, _ = load(ol)
        if not og:
            continue
        for x in range(W):
            ox = x - c['offset']
            if 0 <= ox < ol['width']:
                if c['direction'] == 'up':
                    above[x] = og[-1][ox]
                else:
                    below[x] = og[0][ox]
    for r in range(2):                                   # the border on its own
        for cc in range(2):
            a, b = role(border[r][cc]), role(border[1 - r][cc])
            if a and b and b not in NEXT.get(a, ''):
                bad[(l['name'], 'border', cc, r)] += 1
    for x in range(W):
        top, up = role(g[0][x]), role(above[x])
        a = above[x] or ''
        tipped = (a.endswith('|tip' + g[0][x][1:2]) or (a.startswith('wtip') and a.endswith(g[0][x][1:2]))) if top else False
        if top and top not in 'TR*' and up != '*' and not (top in 'UBW' and tipped) and (not up or top not in NEXT.get(up, '')):
            bad[(l['name'], 'edge top ' + (up or '-') + top, x, 0)] += 1
        bot, dn = role(g[H - 1][x]), role(below[x])
        if bot and bot not in 'B*' and dn != '*' and (not dn or dn not in NEXT.get(bot, '')):
            bad[(l['name'], 'edge bottom ' + bot + (dn or '-'), x, H - 1)] += 1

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
