"""Read pret/pokecrystal map, tileset and event data.

Everything here is a plain parser over the pokecrystal source tree; nothing
is assembled. Coordinates are kept in Crystal's own units: blocks (32x32 px)
for map dimensions and connection offsets, and 16x16 px steps for events.
"""
import os
import re
from dataclasses import dataclass, field

from PIL import Image


def _strip_comment(line):
    out, q = [], False
    for ch in line:
        if ch == '"':
            q = not q
        if ch == ';' and not q:
            break
        out.append(ch)
    return ''.join(out).strip()


def _args(rest):
    """Split macro arguments on commas outside of quotes."""
    out, cur, q = [], [], False
    for ch in rest:
        if ch == '"':
            q = not q
        if ch == ',' and not q:
            out.append(''.join(cur).strip())
            cur = []
        else:
            cur.append(ch)
    if cur or out:
        out.append(''.join(cur).strip())
    return out


def _num(s):
    s = s.strip()
    if s.startswith('$'):
        return int(s[1:], 16)
    if s.startswith('%'):
        return int(s[1:], 2)
    return int(s)


@dataclass
class Connection:
    direction: str
    label: str
    const: str
    offset: int  # blocks


@dataclass
class MapInfo:
    label: str
    const: str
    group: int
    num: int
    width: int  # blocks
    height: int  # blocks
    tileset: str
    environment: str
    landmark: str
    music: str
    palette: str
    border_block: int = 0
    blk_path: str = ''
    connections: list = field(default_factory=list)


@dataclass
class Events:
    warps: list
    coords: list
    bgs: list
    objects: list


# Maps drawn wider than Crystal has them: label -> block columns added on the
# right, every one the map's own border block (solid, never walkable; nothing
# on the map moves). Past a map's edge the game can only repeat one border
# block, so where two maps' borders meet in view the picture breaks: north of
# Cherrygrove, east of Route 30, Cherrygrove's sea border lay over its own
# trees and straight on the Pokemon Center's roof. With Route 30 running on
# over Cherrygrove's full width those squares are Route 30's forest, drawn
# like any other trees (tips, pond rims, the roof's top row).
WIDENED = {'Route30': 5, 'Route35': 5, 'Route6': 5}


class Crystal:
    def __init__(self, root):
        self.root = root
        self.maps = {}  # label -> MapInfo
        self.by_const = {}
        self._read_constants()
        self._read_headers()
        self._read_attributes()
        self._read_blocks()
        self._tileset_cache = {}

    def path(self, *p):
        return os.path.join(self.root, *p)

    # ---- map tables -------------------------------------------------------
    def _read_constants(self):
        self.const_info = {}
        group = 0
        num = 0
        for line in open(self.path('constants/map_constants.asm')):
            line = _strip_comment(line)
            m = re.match(r'newgroup\s+(\w+)', line)
            if m:
                group += 1
                num = 0
                continue
            m = re.match(r'map_const\s+(\w+)\s*,\s*(\d+)\s*,\s*(\d+)', line)
            if m:
                num += 1
                self.const_info[m.group(1)] = (group, num, int(m.group(2)), int(m.group(3)))

    def _read_headers(self):
        self.header = {}
        for line in open(self.path('data/maps/maps.asm')):
            line = _strip_comment(line)
            m = re.match(r'map\s+(.*)', line)
            if not m or line.startswith('map_'):
                continue
            a = _args(m.group(1))
            if len(a) < 7:
                continue
            self.header[a[0]] = dict(tileset=a[1], environment=a[2], landmark=a[3],
                                     music=a[4], phone=a[5], palette=a[6])

    def _read_attributes(self):
        cur = None
        for line in open(self.path('data/maps/attributes.asm')):
            line = _strip_comment(line)
            m = re.match(r'map_attributes\s+(.*)', line)
            if m:
                label, const, border = _args(m.group(1))[:3]
                g, n, w, h = self.const_info[const]
                hd = self.header[label]
                cur = MapInfo(label, const, g, n, w + WIDENED.get(label, 0), h, hd['tileset'], hd['environment'],
                              hd['landmark'], hd['music'], hd['palette'], _num(border))
                self.maps[label] = cur
                self.by_const[const] = cur
                continue
            m = re.match(r'connection\s+(.*)', line)
            if m and cur is not None:
                a = _args(m.group(1))
                if len(a) == 4 and a[0] in ('north', 'south', 'east', 'west'):
                    cur.connections.append(Connection(a[0], a[1], a[2], int(a[3])))

    def _read_blocks(self):
        labels = []
        for line in open(self.path('data/maps/blocks.asm')):
            line = _strip_comment(line)
            m = re.match(r'(\w+)_Blocks:', line)
            if m:
                labels.append(m.group(1))
                continue
            m = re.match(r'INCBIN\s+"([^"]+)"', line)
            if m:
                for lab in labels:
                    if lab in self.maps:
                        self.maps[lab].blk_path = self.path(m.group(1))
                labels = []

    def blocks(self, info):
        data = open(info.blk_path, 'rb').read()
        extra = WIDENED.get(info.label, 0)
        width = info.width - extra
        need = width * info.height
        if len(data) < need:
            raise ValueError(f'{info.label}: block data {len(data)} < {need}')
        if extra:
            return b''.join(data[y * width:(y + 1) * width] + bytes([info.border_block]) * extra
                            for y in range(info.height))
        return data[:need]

    # ---- events -----------------------------------------------------------
    def map_source(self, label):
        p = self.path('maps', label + '.asm')
        return open(p, encoding='utf-8').read()

    def events(self, label):
        warps, coords, bgs, objects = [], [], [], []
        for raw in self.map_source(label).splitlines():
            line = _strip_comment(raw)
            m = re.match(r'(warp_event|coord_event|bg_event|object_event)\s+(.*)', line)
            if not m:
                continue
            a = _args(m.group(2))
            kind = m.group(1)
            if kind == 'warp_event':
                warps.append(dict(x=_num(a[0]), y=_num(a[1]), dest=a[2], idx=_num(a[3])))
            elif kind == 'coord_event':
                coords.append(dict(x=_num(a[0]), y=_num(a[1]), scene=a[2], script=a[3]))
            elif kind == 'bg_event':
                bgs.append(dict(x=_num(a[0]), y=_num(a[1]), kind=a[2], script=a[3]))
            else:
                objects.append(dict(x=_num(a[0]), y=_num(a[1]), sprite=a[2], move=a[3],
                                    rx=_num(a[4]), ry=_num(a[5]), h1=a[6], h2=a[7],
                                    pal=a[8], type=a[9], sight=_num(a[10]),
                                    script=a[11], flag=a[12]))
        return Events(warps, coords, bgs, objects)

    def labels(self, label):
        """Return {label: [lines]} for every label block in the map source."""
        out, cur = {}, None
        for raw in self.map_source(label).splitlines():
            m = re.match(r'^([A-Za-z_][\w.]*)::?\s*(;.*)?$', raw)
            if m:
                cur = m.group(1)
                out[cur] = []
                continue
            if cur is not None:
                out[cur].append(raw)
        return out

    # ---- tilesets ---------------------------------------------------------
    def tileset_name(self, const):
        # TILESET_JOHTO_MODERN -> johto_modern
        return const[len('TILESET_'):].lower()

    def tileset(self, const):
        if const in self._tileset_cache:
            return self._tileset_cache[const]
        name = self.tileset_name(const)
        meta = open(self.path('data/tilesets', name + '_metatiles.bin'), 'rb').read()
        coll = []
        for line in open(self.path('data/tilesets', name + '_collision.asm')):
            line = _strip_comment(line)
            m = re.match(r'tilecoll\s+(.*)', line)
            if m:
                coll.append([c.strip() for c in _args(m.group(1))])
        img = Image.open(self.path('gfx/tilesets', name + '.png')).convert('L')
        pals = self._palette_map(name)
        ts = dict(name=name, metatiles=meta, collision=coll, image=img, palmap=pals)
        self._tileset_cache[const] = ts
        return ts

    def _palette_map(self, name):
        """Return a list of 256 GBC palette names indexed by VRAM tile id."""
        out = []
        for line in open(self.path('gfx/tilesets', name + '_palette_map.asm')):
            line = _strip_comment(line)
            m = re.match(r'tilepal\s+(\d)\s*,\s*(.*)', line)
            if m:
                out.extend(_args(m.group(2)))
            elif line.startswith('db $ff'):
                out.extend(['TEXT', 'TEXT'])
        # bank 0 = ids 0x00-0x5f, then 0x60-0x7f text, bank 1 = 0x80-0xdf
        return out

    def tile_pixels(self, ts, tile_id):
        """8x8 list of GBC shades (0 = lightest) for a VRAM tile id, or None."""
        if 0x60 <= tile_id < 0x80:
            return None
        png_index = tile_id if tile_id < 0x60 else tile_id - 0x20
        img = ts['image']
        per_row = img.width // 8
        tx, ty = png_index % per_row, png_index // per_row
        if ty * 8 >= img.height:
            return None
        px = img.load()
        out = []
        for y in range(8):
            row = []
            for x in range(8):
                v = px[tx * 8 + x, ty * 8 + y]
                row.append(3 - round(v / 85))
            out.append(row)
        return out

    def roof_pixels(self, roof):
        img = Image.open(self.path('gfx/tilesets/roofs', roof + '.png')).convert('L')
        px = img.load()
        tiles = []
        per_row = img.width // 8
        for i in range((img.width // 8) * (img.height // 8)):
            tx, ty = i % per_row, i // per_row
            tiles.append([[3 - round(px[tx * 8 + x, ty * 8 + y] / 85) for x in range(8)]
                          for y in range(8)])
        return tiles

    def roof_for_group(self, group):
        roofs = ['new_bark', 'violet', 'azalea', 'olivine', 'goldenrod']
        names = {'ROOF_NEW_BARK': 0, 'ROOF_VIOLET': 1, 'ROOF_AZALEA': 2,
                 'ROOF_OLIVINE': 3, 'ROOF_GOLDENROD': 4}
        table = []
        on = False
        for line in open(self.path('data/maps/roofs.asm')):
            line = _strip_comment(line)
            if line.startswith('MapGroupRoofs'):
                on = True
                continue
            if on and line.startswith('db'):
                v = line[2:].strip()
                table.append(-1 if v == '-1' else names[v])
            if on and line.startswith('assert_table_length'):
                break
        idx = table[group] if group < len(table) else -1
        return None if idx == -1 else roofs[idx]

    def _rgb_list(self, relpath):
        vals = []
        for raw in open(self.path(relpath)):
            m = re.match(r'RGB\s+(.*)', _strip_comment(raw.strip()))
            if m:
                vals.extend(int(x) for x in re.findall(r'\d+', m.group(1)))
        return [tuple(vals[i:i + 3]) for i in range(0, len(vals) - 2, 3)]

    SPECIAL_PALS = {
        'TILESET_POKECOM_CENTER': 'gfx/tilesets/pokecom_center.pal',
        'TILESET_BATTLE_TOWER_INSIDE': 'gfx/tilesets/battle_tower_inside.pal',
        'TILESET_ICE_PATH': 'gfx/tilesets/ice_path.pal',
        'TILESET_HOUSE': 'gfx/tilesets/house.pal',
        'TILESET_RADIO_TOWER': 'gfx/tilesets/radio_tower.pal',
        'TILESET_MANSION': 'gfx/tilesets/mansion_1.pal',
    }
    PAL_NAMES = ['GRAY', 'RED', 'GREEN', 'WATER', 'YELLOW', 'BROWN', 'ROOF', 'TEXT']

    def map_palettes(self, info, period=1):
        """The 8 GBC BG palettes a map loads, as {name: [4 x (r,g,b)]}.

        Mirrors LoadMapPals: special tileset palettes, else the environment's
        row of bg_tiles.pal, then the map group's roof colors outdoors.
        period: 0 morn, 1 day, 2 nite, 3 dark.
        """
        special = self.SPECIAL_PALS.get(info.tileset)
        if special and not (info.tileset == 'TILESET_ICE_PATH' and info.environment == 'INDOOR'):
            rgb = self._rgb_list(special)
            pals = [rgb[i * 4:i * 4 + 4] for i in range(8)]
            return dict(zip(self.PAL_NAMES, pals))
        rgb = self._rgb_list('gfx/tilesets/bg_tiles.pal')
        all_pals = [rgb[i * 4:i * 4 + 4] for i in range(len(rgb) // 4)]
        rows = {
            'outdoor': [[0, 1, 2, 0x28, 4, 5, 6, 7], [8, 9, 10, 0x28, 12, 13, 14, 15],
                        [16, 17, 18, 0x29, 20, 21, 22, 23], list(range(24, 32))],
            'indoor': [[0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 7]] * 2
                      + [[16, 17, 18, 19, 20, 21, 22, 7], [24, 25, 26, 27, 28, 29, 30, 7]],
            'dungeon': [list(range(0, 8)), list(range(8, 16)), list(range(16, 24)), list(range(24, 32))],
        }
        env = {'TOWN': 'outdoor', 'ROUTE': 'outdoor', 'INDOOR': 'indoor', 'GATE': 'indoor'}.get(
            info.environment, 'dungeon')
        pals = [list(all_pals[i]) for i in rows[env][period]]
        if info.environment in ('TOWN', 'ROUTE'):
            roof = self._rgb_list('gfx/tilesets/roofs.pal')
            base = info.group * 4 + (2 if period == 2 else 0)
            pals[6][1], pals[6][2] = roof[base], roof[base + 1]
        return dict(zip(self.PAL_NAMES, pals))

    # ---- text -------------------------------------------------------------
    def text_block(self, labels, label):
        """Convert a Crystal text label to an Emerald string, or None."""
        lines = labels.get(label)
        if lines is None:
            return None
        parts = []
        for raw in lines:
            line = _strip_comment(raw)
            if not line:
                continue
            m = re.match(r'(text|line|cont|para|next)\s+"(.*)"\s*$', line)
            if m:
                cmd, s = m.groups()
                s = convert_chars(s)
                if cmd == 'text':
                    parts.append(s)
                elif cmd in ('line', 'next'):
                    parts.append('\\n' + s)
                elif cmd == 'cont':
                    parts.append('\\l' + s)
                elif cmd == 'para':
                    parts.append('\\p' + s)
                continue
            if line in ('done', 'prompt', 'text_end'):
                break
            if re.match(r'(text|line|para|cont)\s*$', line):
                parts.append({'text': '', 'line': '\\n', 'para': '\\p', 'cont': '\\l'}[line])
                continue
            return None  # text_ram, text_decimal, text_far... need a human
        return ''.join(parts)


CHAR_MAP = [
    ('<PLAY_G>', '{PLAYER}'),
    ('<PLAYER>', '{PLAYER}'), ('<RIVAL>', '{RIVAL}'), ('<PKMN>', 'POKéMON'),
    ('<POKE>', 'POKé'), ('#MON', 'POKéMON'), ('#', 'POKé'), ('<……>', '……'),
    ('<PK><MN>', 'POKéMON'), ('<……', '……'), ('<ROCKET>', 'ROCKET'), ('<TM>', 'TM'),
    ('<TRAINER>', 'TRAINER'), ('<USER>', '{STR_VAR_1}'), ('<TARGET>', '{STR_VAR_2}'),
    ('<DEXEND>', '.'), ('<LV>', 'Lv'), ('<DO>', ''), ('<ENEMY>', ''),
    ('¥', '¥'), ('<KOUGEKI>', ''), ('<SCROLL>', ''), ('@', ''), ('<PLAY_G>', '{PLAYER}'),
    ('<POKEMON>', 'POKéMON'), ('<DOT>', '.'), ('<COLON>', ':'), ('<ID>', 'ID'), ('<WBR>', ''),
]


def convert_chars(s):
    for a, b in CHAR_MAP:
        s = s.replace(a, b)
    return s
