#!/usr/bin/env python3
"""connection_audit.py [-v]: the game draws a connected map's squares with the
CURRENT map's tilesets. For every connection, read the neighbour's squares
within STRIP of the shared edge and check each metatile id means the same
square in both maps' tilesets: the same Crystal quadrant and variant by each
tileset's variants.txt, or (squares drawn alike share a slot, and the slot
has one name) the same picture and behaviour. Prints the breaks per
connection and a total. Run from the repo root."""
import glob, json, os, re, struct, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from render import render_map, mdir  # noqa: E402

STRIP = 8
NUM_PRIMARY = 640


def tsdir(label):
    camel = label[len('gTileset_'):]
    return os.path.join('data/tilesets/secondary', re.sub(r'(?<!^)(?=[A-Z])', '_', camel).lower())


_mean = {}


def meanings(label):
    """id -> meaning for a secondary tileset (None: not a Crystal port tileset)."""
    if label in _mean:
        return _mean[label]
    vf = os.path.join(tsdir(label), 'variants.txt')
    m = None
    if label.startswith('gTileset_Crystal'):
        m = {}
        if os.path.exists(vf):
            for line in open(vf):
                if line.strip() and not line.startswith('#'):
                    a, b, *n = line.split()
                    m[int(a, 16)] = (int(b, 16), n[0] if n else '', n[1] if len(n) > 1 else own(label))
    _mean[label] = m
    return m


def own(label):
    """Crystal tileset name of a converted tileset, as variants.txt spells it."""
    t = label[len('gTileset_Crystal'):]
    for b in ('JohtoModern', 'Johto', 'Kanto', 'Frontier', 'Cave'):
        if t.startswith(b):
            return {'JohtoModern': 'johto_modern'}.get(b, b.lower())
    return re.sub(r'(?<!^)(?=[A-Z])', '_', t).lower()


def base(label):
    t = label[len('gTileset_Crystal'):]
    for b in ('JohtoModern', 'Johto', 'Kanto', 'Frontier'):
        if t.startswith(b):
            return b
    return t


_keys = {}


def crystal_key(b, idx):
    """A plain Crystal quadrant as (tiles, collision), so the same square in
    two Crystal tilesets compares equal."""
    if b not in _keys:
        sys.path.insert(0, 'porting/crystal_port')
        from crystal import Crystal
        from convert_maps import TilesetBuilder
        tb = TilesetBuilder.__new__(TilesetBuilder)
        tb.c = Crystal(os.environ.get('CRYSTAL', '../pokecrystal'))
        _keys[b] = tb._keys_of(b)[0]
    return _keys[b][idx - NUM_PRIMARY]


def meaning(label, i):
    if i < NUM_PRIMARY:
        return ('primary', i)
    m = meanings(label)
    if i not in m:
        return ('missing', label, i)
    idx, name, b = m[i]
    if name == 'base':
        return ('base', crystal_key(b, idx))
    return (b, idx, name)


_attrs = {}


def behaviour(label, i):
    if label not in _attrs:
        _attrs[label] = open(os.path.join(mdir('.', label), 'metatile_attributes.bin'), 'rb').read()
    k = i - NUM_PRIMARY
    return _attrs[label][k * 2:k * 2 + 2] if k >= 0 else i


def main():
    verbose = '-v' in sys.argv
    L = {l['id']: l for l in json.load(open('data/layouts/layouts.json'))['layouts'] if l}
    maps = {}
    for f in glob.glob('data/maps/*/map.json'):
        j = json.load(open(f))
        maps[j['id']] = j
    total = 0
    for j in sorted(maps.values(), key=lambda j: j['name']):
        lay = L.get(j['layout'])
        if not lay or not lay['secondary_tileset'].startswith('gTileset_Crystal'):
            continue
        for c in j.get('connections') or []:
            o = maps.get(c['map'])
            if not o or c['direction'] not in ('up', 'down', 'left', 'right'):
                continue
            ol = L[o['layout']]
            if not ol['secondary_tileset'].startswith('gTileset_Crystal'):
                continue      # Emerald leftovers wired to Johto ids
            w, h = ol['width'], ol['height']
            d = open(ol['blockdata_filepath'], 'rb').read()
            g = struct.unpack('<%dH' % (w * h), d)
            d = c['direction']
            ys = range(h - STRIP, h) if d == 'up' else range(STRIP) if d == 'down' else range(h)
            xs = range(w - STRIP, w) if d == 'left' else range(STRIP) if d == 'right' else range(w)
            bad = []
            pics = []

            def alike(x, y, i):
                if not pics:
                    raw = open(ol['blockdata_filepath'], 'rb').read()
                    pics.extend([render_map('.', lay['name'], raw=(raw, w, h)).convert('RGB'),
                                 render_map('.', ol['name']).convert('RGB')])
                box = (x * 16, y * 16, x * 16 + 16, y * 16 + 16)
                return (pics[0].crop(box).tobytes() == pics[1].crop(box).tobytes()
                        and behaviour(lay['secondary_tileset'], i) == behaviour(ol['secondary_tileset'], i))
            for y in ys:
                for x in xs:
                    if not (0 <= y < h and 0 <= x < w):
                        continue
                    i = g[y * w + x] & 0x3FF
                    a = meaning(lay['secondary_tileset'], i)
                    b = meaning(ol['secondary_tileset'], i)
                    if a != b and not alike(x, y, i):
                        bad.append((x, y, a, b))
            if bad:
                total += len(bad)
                print('%-28s %-5s -> %-24s %4d  e.g. %s' % (j['name'], d, o['name'], len(bad),
                                                          bad[0] if verbose else bad[0][:2]))
    print('connection breaks:', total)


if __name__ == '__main__':
    main()
