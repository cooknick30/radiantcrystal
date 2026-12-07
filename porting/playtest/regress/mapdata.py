"""Static model of every map: layouts, tilesets, warps, connections, events.

Used by the regression scripts (static_maps.py, warp_sweep.py). Everything is
read from the source tree (data/maps, data/layouts, data/tilesets), so it
reflects what the next build will contain.
"""
import json, os, re, struct
from collections import deque

ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..'))
P = lambda *a: os.path.join(ROOT, *a)

NUM_TILES_IN_PRIMARY = NUM_METATILES_IN_PRIMARY = 640
NUM_TILES_TOTAL = NUM_METATILES_TOTAL = 1024
NUM_PALS_IN_PRIMARY, NUM_PALS_TOTAL = 7, 13
for l in open(P('include', 'fieldmap.h')):
    m = re.match(r'#define (NUM_\w+)\s+(\d+)', l)
    if m:
        globals()[m.group(1)] = int(m.group(2))

MB = {}
for l in open(P('include', 'constants', 'metatile_behaviors.h')):
    m = re.match(r'#define (MB_\w+)\s+(0x[0-9A-Fa-f]+|\d+)', l)
    if m:
        MB[m.group(1)] = int(m.group(2), 0)
MBNAME = {v: k for k, v in MB.items()}

def _mb(*names):
    return {MB[n] for n in names if n in MB}

# Behaviours that warp when the player steps onto (or into) the tile.
STEP_WARP = _mb('MB_ANIMATED_DOOR', 'MB_LADDER', 'MB_UP_ESCALATOR', 'MB_DOWN_ESCALATOR',
                'MB_NON_ANIMATED_DOOR', 'MB_WATER_DOOR', 'MB_DEEP_SOUTH_WARP',
                'MB_LAVARIDGE_GYM_B1F_WARP', 'MB_LAVARIDGE_GYM_1F_WARP', 'MB_AQUA_HIDEOUT_WARP',
                'MB_MT_PYRE_HOLE', 'MB_MOSSDEEP_GYM_WARP', 'MB_WARP_OR_BRIDGE')
# Behaviours that warp when the player stands on the tile and walks in a direction.
ARROW_WARP = {
    'UP': _mb('MB_NORTH_ARROW_WARP', 'MB_STAIRS_OUTSIDE_ABANDONED_SHIP'),
    'DOWN': _mb('MB_SOUTH_ARROW_WARP', 'MB_WATER_SOUTH_ARROW_WARP', 'MB_SHOAL_CAVE_ENTRANCE'),
    'LEFT': _mb('MB_WEST_ARROW_WARP', 'MB_STAIRCASE_UP_WEST', 'MB_STAIRCASE_DOWN_WEST'),
    'RIGHT': _mb('MB_EAST_ARROW_WARP', 'MB_STAIRCASE_UP_EAST', 'MB_STAIRCASE_DOWN_EAST'),
}
ALL_ARROW = set().union(*ARROW_WARP.values())
WATER = _mb('MB_POND_WATER', 'MB_SEMI_DEEP_WATER', 'MB_DEEP_WATER', 'MB_OCEAN_WATER',
            'MB_SOOTOPOLIS_DEEP_WATER', 'MB_NO_SURFACING', 'MB_WATERFALL', 'MB_INTERIOR_DEEP_WATER',
            'MB_EASTWARD_CURRENT', 'MB_WESTWARD_CURRENT', 'MB_NORTHWARD_CURRENT', 'MB_SOUTHWARD_CURRENT')


def _sym_paths(inc, pattern):
    out, cur = {}, None
    for l in open(P('data', 'tilesets', inc)):
        m = re.match(r'(\w+)::', l)
        if m:
            cur = m.group(1)
            continue
        m = re.search(r'\.incbin "([^"]+)"', l)
        if m and cur and cur not in out:
            out[cur] = m.group(1)
    return out


class Tileset:
    def __init__(self, name, secondary, tiles, metatiles, attrs):
        self.name, self.secondary = name, secondary
        self.dir = os.path.dirname(metatiles) if metatiles else None
        self.metatiles = open(P(metatiles), 'rb').read() if metatiles and os.path.exists(P(metatiles)) else b''
        self.attrs = open(P(attrs), 'rb').read() if attrs and os.path.exists(P(attrs)) else b''
        self.num_metatiles = len(self.metatiles) // 16
        self.tiles_path = tiles
        self.num_tiles = None
        png = None
        if tiles:
            base = re.sub(r'\.4bpp(\.lz)?$', '', tiles)
            png = P(base + '.png')
        if png and os.path.exists(png):
            from PIL import Image
            w, h = Image.open(png).size
            self.num_tiles = (w // 8) * (h // 8)

    def behavior(self, local_id):
        if 2 * local_id + 2 > len(self.attrs):
            return None
        return struct.unpack_from('<H', self.attrs, 2 * local_id)[0] & 0xFF


_TS = None


def tilesets():
    global _TS
    if _TS is not None:
        return _TS
    tiles = _sym_paths('graphics.inc', 'gTilesetTiles_')
    metas = _sym_paths('metatiles.inc', 'gMetatiles_')
    _TS = {}
    hdr = open(P('data', 'tilesets', 'headers.inc')).read()
    for m in re.finditer(r'(gTileset_\w+)::.*?\n((?:\s*\..*\n)+)', hdr):
        name, body = m.group(1), m.group(2)
        lines = [x.split('@')[0].strip() for x in body.strip().splitlines()]
        sec = 'TRUE' in lines[1]
        ptrs = [x.split()[-1] for x in lines if x.startswith('.4byte')]
        t, mt, at = ptrs[0], ptrs[2], ptrs[3]
        _TS[name] = Tileset(name, sec, tiles.get(t), metas.get(mt), metas.get(at))
    return _TS


class Layout:
    def __init__(self, d):
        self.id, self.name = d['id'], d.get('name')
        self.w, self.h = d.get('width', 0), d.get('height', 0)
        self.primary, self.secondary = d.get('primary_tileset'), d.get('secondary_tileset')
        self.blockpath = d.get('blockdata_filepath')
        self.blocks = None
        if self.blockpath and os.path.exists(P(self.blockpath)):
            b = open(P(self.blockpath), 'rb').read()
            self.blocks = struct.unpack('<%dH' % (len(b) // 2), b)

    def block(self, x, y):
        if not (0 <= x < self.w and 0 <= y < self.h) or not self.blocks:
            return None
        return self.blocks[y * self.w + x]

    def metatile(self, x, y):
        b = self.block(x, y)
        return None if b is None else b & 0x3FF

    def collision(self, x, y):
        b = self.block(x, y)
        return None if b is None else (b >> 10) & 3

    def elevation(self, x, y):
        b = self.block(x, y)
        return None if b is None else b >> 12

    def behavior(self, x, y):
        m = self.metatile(x, y)
        if m is None:
            return None
        ts = tilesets()
        if m < NUM_METATILES_IN_PRIMARY:
            t = ts.get(self.primary)
            return t.behavior(m) if t else None
        t = ts.get(self.secondary)
        return t.behavior(m - NUM_METATILES_IN_PRIMARY) if t else None


_MAPS = _LAYOUTS = None


def layouts():
    global _LAYOUTS
    if _LAYOUTS is None:
        d = json.load(open(P('data', 'layouts', 'layouts.json')))
        _LAYOUTS = {l['id']: Layout(l) for l in d['layouts'] if l}
    return _LAYOUTS


def maps():
    """MAP_ID -> map.json dict (with 'dir' and 'layout_obj')."""
    global _MAPS
    if _MAPS is None:
        _MAPS = {}
        L = layouts()
        for d in sorted(os.listdir(P('data', 'maps'))):
            f = P('data', 'maps', d, 'map.json')
            if not os.path.exists(f):
                continue
            j = json.load(open(f))
            j['dir'] = d
            j['layout_obj'] = L.get(j.get('layout'))
            for k in ('warp_events', 'connections', 'object_events', 'coord_events', 'bg_events'):
                j[k] = j.get(k) or []
            _MAPS[j['id']] = j
    return _MAPS


def map_groups():
    """MAP_ID -> (group, num) from map_groups.json order."""
    g = json.load(open(P('data', 'maps', 'map_groups.json')))
    out = {}
    M = maps()
    name2id = {m['name']: k for k, m in M.items()}
    for gi, gname in enumerate(g['group_order']):
        for ni, n in enumerate(g[gname]):
            if n in name2id:
                out[name2id[n]] = (gi, ni)
    return out


SPECIAL_DEST = {'MAP_DYNAMIC', 'MAP_NONE', 'MAP_UNDEFINED'}


WARP_RE = re.compile(r'\b(?:warp\w*|setwarp|setdynamicwarp|setescapewarp|setdivewarp|setholewarp)\s*\(?\s*(MAP_\w+)')


def map_script_targets(mid):
    """Maps a map's own event scripts warp to (boats, trains, holes, teleports)."""
    m = maps()[mid]
    d = P('data', 'maps', m['dir'])
    out = set()
    for f in os.listdir(d):
        if f.endswith(('.inc', '.pory', '.s')):
            out |= set(WARP_RE.findall(open(os.path.join(d, f), errors='ignore').read()))
    return out


def reachable(start=('MAP_NEW_BARK_TOWN_PLAYERS_HOUSE_2F',)):
    """Maps reachable from the player's room through warps, connections and the
    warps in reached maps' own scripts."""
    M = maps()
    seen, q = set(), deque()
    for s in start:
        seen.add(s); q.append(s)
    while q:
        m = q.popleft()
        nxt = [w['dest_map'] for w in M[m]['warp_events']] + [c['map'] for c in M[m]['connections']]
        nxt += sorted(map_script_targets(m))
        for n in nxt:
            if n in M and n not in seen:
                seen.add(n); q.append(n)
    return seen
