"""Leftover-GBC audit: rebuilds every Crystal tileset while recording quadrants
that have no GBA art (they fall back to Crystal tiles), then lists the map cells
that use them, worst first. Flat single-colour quadrants (void/black) are ignored.

    python3 porting/crystal_art/tools/gbc_audit.py   (from the repo root)
"""
import sys, os, json, struct, re, runpy, collections
sys.path.insert(0, 'porting/crystal_art'); sys.path.insert(0, 'porting/crystal_port')
import art
miss = collections.defaultdict(set)
orig = art.Context.art
def patched(self, index, tids):
    r = orig(self, index, tids)
    if r is None:
        miss[(self.base, self.roof)].add(index + 0x280)
    return r
art.Context.art = patched
sys.argv = ['rebuild.py', '--crystal', '/home/user/pokecrystal'] + sys.argv[1:]
import io, contextlib
with contextlib.redirect_stdout(io.StringIO()):
    runpy.run_path('porting/crystal_art/rebuild.py', run_name='__main__')
json.dump({'%s|%s' % k: sorted(v) for k, v in miss.items()}, open('/tmp/gbcmiss.json', 'w'))
# usage
L = json.load(open('data/layouts/layouts.json'))['layouts']
mt = open('data/tilesets/metatiles.inc').read()
attr = dict(re.findall(r'gMetatiles_(\w+)::\s*\.incbin "data/tilesets/secondary/([^/]+)/', mt))
tot = collections.Counter(); where = collections.defaultdict(list)
for l in L:
    if not l or 'blockdata_filepath' not in l: continue
    d = attr.get(l['secondary_tileset'].replace('gTileset_', ''))
    if not d or not d.startswith('crystal_'): continue
    key = None
    for (b, r), ids in miss.items():
        stem = 'crystal_' + b + ('_' + r if r else '')
        if re.fullmatch(re.escape(stem) + r'(_(out|in|cave))?(_g\d+)?', d):
            key = (b, r); break
    if not key: continue
    g = open(l['blockdata_filepath'], 'rb').read(); W = l['width']
    # map.bin holds packed metatile ids; variants.txt maps them back to the
    # Crystal quadrant (base art only: variants always have their own rule)
    vmap = {}
    vf = os.path.join('data/tilesets/secondary', d, 'variants.txt')
    if os.path.exists(vf):
        for line in open(vf):
            p = line.split()
            if p and not line.startswith('#') and p[2] == 'base' and len(p) == 3:
                vmap[int(p[0], 16)] = int(p[1], 16)
    for i in range(0, len(g), 2):
        m = vmap.get(struct.unpack_from('<H', g, i)[0] & 0x3FF)
        if m is not None and m in miss[key]:
            tot[(key, m)] += 1; where[(key, m)].append((l['name'], (i//2) % W, (i//2)//W))
from crystal import Crystal
c = Crystal('/home/user/pokecrystal')
def flat(b, m):
    tiles = art.quad_keys(c, b)[m - 0x280][0]
    ts = c.tileset('TILESET_' + b.upper())
    vals = set()
    for t in tiles:
        for row in (c.tile_pixels(ts, t) or [[0]]): vals |= set(row)
    return len(vals) == 1
for k in list(tot):
    if flat(k[0][0], k[1]): del tot[k]
print('GBC cells:', sum(tot.values()), 'kinds', len(tot))
for (k, m), n in tot.most_common(60):
    print(k, hex(m), n, where[(k, m)][:2])

# per map, chapter order

permap = collections.Counter()
for (k, m), n in tot.items():
    for w in where[(k, m)]: permap[w[0]] += 1
json.dump({'%s|%s|%x' % (k[0], k[1], m): where[(k, m)] for (k, m) in tot}, open('/tmp/gbcwhere.json', 'w'))
print('--- per layout ---')
for m, n in permap.most_common(): print(n, m)
