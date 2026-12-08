#!/usr/bin/env python3
"""Goldenrod's Radio Tower, 1F to 5F, and Lavender's, drawn with Emerald's Weather Institute.

Neither FireRed nor Emerald has a radio station. Emerald's Weather Institute
is the nearest thing: an office building of white partition walls, desks,
bookshelves and plants, with stairs in the back wall, that a villain team
takes over. Crystal's floors keep their own plans and are drawn with its
squares (emerald_floors.py reads Emerald's `lab` tileset; the tileset made
here is data/tilesets/secondary/emerald_radio_tower).

What the Weather Institute has no piece for comes from other Emerald rooms,
laid on the Institute's floor: the Space Center's office desks, stools and
bin, Devon Corp's reception counter, and one beam of Mauville Gym's barriers
for the card key shutter. The wall signs are this game's own plaque.

The plans, against Crystal's:
  * every square is one row further down (the back wall is two squares high);
  * stairs are a doorway in the back wall, three squares wide with its frame,
    so the stairs that stood in a corner stand one square in from it;
  * a desk is the Space Center's (a solid row, its top edge drawn over the
    square behind), a studio booth is a partition with a console desk;
  * the walls that split 3F, 4F and 5F are one partition wide, not two;
  * a reception (Goldenrod's 1F, Lavender's) is a counter with a wall behind
    it, its clerks facing the door (Crystal's stand in a ring of counter and
    face the back wall, which no FireRed or Emerald room does), and the room
    is two rows deeper for it;
  * Lavender's stairs are shut, as in Crystal (its officer stands before them);
  * 3F's shutter is a barrier in the partition's doorway, and the card key
    goes into the barrier itself.

Crystal's people, doors and signs move with their squares, once (a layout
this tool has drawn is left alone). Warp numbers stay Crystal's.

rebuild.py leaves these layouts alone. Run this after changing anything here:

    python3 porting/crystal_art/emerald_radio_tower.py --emerald ../pokeemerald
    rm -f build/*/data/maps.o build/*/data/tilesets.o && make
"""
import argparse
import json
import os
import sys

from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import gba  # noqa: E402
import frlg_floors as ff  # noqa: E402
import frlg_pokecenter as pc  # noqa: E402
import emerald_floors as ef  # noqa: E402
import emerald_station as es  # noqa: E402

TILESET = 'emerald_radio_tower'
CAMEL = 'EmeraldRadioTower'
OLD_TILESET = 'gTileset_CrystalRadioTowerIn'
BORDER_FROM = 'Route119_WeatherInstitute_1F'
W = 18

# the Weather Institute's squares (Emerald's numbers, tileset `lab`)
FLOOR, SHADE_TOP, SHADE_LEFT, SHADE_BOTH, SHADE_CORNER = 0x252, 0x27A, 0x272, 0x26A, 0x277
WALL_TOP, WALL_FACE = ('lab', 0x25F), ('lab', 0x267)
WALL_EDGE = ('lab', 0x25A)          # the strip of a wall's top over the square behind it
PARTITION, PARTITION_START, PARTITION_END = ('lab', 0x26B), ('lab', 0x281), ('lab', 0x273)
PILLAR_CAP, PILLAR = ('lab', 0x268), (('lab', 0x270), ('lab', 0x278))
PILLAR_FOOT = ('lab', 0x280)
STAIRS_UP = ((0x27C, 0x27D, 0x27E), (0x284, 0x285, 0x286), (0x28C, 0x28D, 0x28E))
STAIRS_DOWN = ((0x27C, 0x27D, 0x27E), (0x284, 0x283, 0x286), (0x28C, None, 0x28E))
SHELF = ((0x22C, 0x22D), (0x234, 0x235))
PC_TABLE = ((0x288, 0x289), (0x290, 0x291), (0x298, 0x299))
PLANT, PLANT_TOP, PLANT_TOP_ON_WALL = ('lab', 0x25D), ('lab', 0x255), ('lab', 0x27F)
CONSOLE = ((0x260, 0x261), (0x253, 0x254), (0x28A, 0x28B))     # the Institute's desk with two computers
CHAIR_LEFT, CHAIR_RIGHT = ('lab', 0x25E), ('lab', 0x256)
MAT = (0x206, 0x207)
# the Space Center's (tileset `facility`)
DESK = (((0x363, 0x364), (0x36B, 0x36C)), ((0x362, 0x364), (0x36A, 0x36C)))    # with a computer, plain
STOOL, BIN = ('fac', 0x361), ('fac', 0x205)
# Devon Corp's reception counter: its top edge (over the clerk's feet), its front
COUNTER_EDGE, COUNTER = (0x386, 0x38D, 0x387), (0x38E, 0x39C, 0x38F)
CARPET = (0x380, 0x381, 0x382, 0x383, 0x384, 0x385)
# Mauville Gym's barrier: its upright beam
BEAM = ('gym', 0x248)
# this game's plaque and the bare wall it hangs on
PLAQUE, BARE_WALL = 0x283, 0x282

BEHAVIOURS = {
    'MB_NORMAL': 'MB_NORMAL', 'MB_COUNTER': 'MB_COUNTER', 'MB_SOUTH_ARROW_WARP': 'MB_SOUTH_ARROW_WARP',
    'MB_NON_ANIMATED_DOOR': 'MB_NON_ANIMATED_DOOR',
    'MB_TRASH_CAN': 'MB_NORMAL',        # (Crystal's tower has no bin to look into)
}


def layers(reader, n):
    """(bottom, top) of Emerald secondary metatile n, by Emerald's own number; top may be None."""
    i = n - ef.E_NPM
    ent = reader.sec.mt[i * 8:i * 8 + 8]
    out = []
    for k in range(2):
        im = Image.new('RGBA', (16, 16), (0, 0, 0, 0))
        for j in range(4):
            im.alpha_composite(reader._tile(ent[k * 4 + j]), ((j % 2) * 8, (j // 2) * 8))
        out.append(im)
    return out[0], out[1] if out[1].getbbox() else None


class Tower(ef.Emerald):
    """The Weather Institute's squares, and squares made here on its floor and walls."""

    def __init__(self, root, repo):
        ef.Emerald.__init__(self, root, 'lab', primary='building')
        self.src = {'lab': self, 'fac': ef.Emerald(root, 'facility', primary='general'),
                    'gym': ef.Emerald(root, 'mauville_gym', primary='building')}
        self.made = {}
        ours = es.Ours(repo, 'crystal_radio_tower_in')
        self.art = {'plaque': es.over(ours, PLAQUE, BARE_WALL)}
        # the barrier: the gym's one beam three times over, the doorway's width
        beam = layers(self.src['gym'], BEAM[1])[1]
        self.art['barrier'] = Image.new('RGBA', (16, 16), (0, 0, 0, 0))
        for dx in (-5, 0, 5):
            self.art['barrier'].alpha_composite(beam, (max(dx, 0), 0), (max(-dx, 0), 0))
        fac = self.src['fac']
        carpet = {p for n in CARPET for p in layers(fac, n)[0].getdata()}
        for name, n in zip(('counter_left', 'counter', 'counter_right'), COUNTER):
            bottom, top = layers(fac, n)        # the counter's top lies in the carpet's layer: lift it off
            im = Image.new('RGBA', (16, 16), (0, 0, 0, 0))
            im.putdata([p if p not in carpet else (0, 0, 0, 0) for p in bottom.getdata()])
            im.alpha_composite(top)
            self.art[name] = im

    def lab(self, n):
        return self.number(n - ef.E_NPM)

    def image(self, part):
        if part[0] == 'art':
            return self.art[part[1]]
        im = layers(self.src[part[0]], part[1])[1]
        assert im is not None, part
        return im

    def square(self, base, under, top, layer, behaviour):
        """The number of: base (a Weather Institute square, both its layers),
        the art of `under` laid on it, and `top` in its own layer."""
        if not under and top is None:
            return self.lab(base[1])
        key = (base, tuple(under), top, layer, behaviour)
        if key not in self.slot:
            im = Image.new('RGBA', (16, 16), (0, 0, 0, 255))
            for layer_image in layers(self, base[1]):
                if layer_image:
                    im.alpha_composite(layer_image)
            for part in under:
                im.alpha_composite(self.image(part))
            self.made[self.number(key)] = ((im, self.image(top) if top else None), behaviour,
                                           layer if top else 0)
        return self.slot[key]

    def metatile(self, n):
        return self.made[n] if n in self.made else ef.Emerald.metatile(self, n)


class Floor:
    """One floor: squares set piece by piece, shaded and numbered at the end."""

    def __init__(self, tower, height=9, width=W):
        self.t, self.w, self.h = tower, width, height
        self.c = [[dict(base='floor', under=[], top=None, layer=1, behaviour='MB_NORMAL', solid=False,
                        tall=False) for _ in range(width)] for _ in range(height)]
        for x in range(width):
            self.set(x, 0, base=WALL_TOP, solid=True, tall=True)
            self.set(x, 1, base=WALL_FACE, solid=True, tall=True)

    def set(self, x, y, **kw):
        self.c[y][x].update(kw)

    def put(self, x, y, part, layer=1, solid=False, tall=False, behaviour='MB_NORMAL'):
        """A piece of furniture: its own layer over whatever the square is."""
        assert self.c[y][x]['top'] is None, (x, y, part)
        self.set(x, y, top=part, layer=layer, solid=solid or self.c[y][x]['solid'], tall=tall or self.c[y][x]['tall'],
                 behaviour=behaviour)

    def lay(self, x, y, part):
        """Art that lies on the square, under whoever stands there."""
        self.c[y][x]['under'] = self.c[y][x]['under'] + [part]

    # ---- pieces ---------------------------------------------------------------
    def stairs(self, x, up, shut=False):
        """A doorway in the back wall, its frame either side; (x, 1) is the warp."""
        for dy, row in enumerate(STAIRS_UP if up else STAIRS_DOWN):
            for dx, n in enumerate(row):
                if n is not None:
                    self.set(x - 1 + dx, dy, base=('lab', n), solid=dy < 2 and ((dy, dx) != (1, 1) or shut),
                             tall=dy < 2)
        return self

    def sign(self, *xs):
        for x in xs:
            assert self.c[1][x]['base'] == WALL_FACE
            self.lay(x, 1, ('art', 'plaque'))

    def shelf(self, x, y):
        """Two squares wide; y is its upper row (the back wall's face, or the floor)."""
        for dy in (0, 1):
            for dx in (0, 1):
                self.put(x + dx, y + dy, ('lab', SHELF[dy][dx]), solid=True, tall=True)

    def plant(self, *spots):
        for x, y in spots:
            self.put(x, y, PLANT, solid=True)
            if self.c[y - 1][x]['base'] == WALL_FACE:
                self.set(x, y - 1, base=PLANT_TOP_ON_WALL)
            else:
                self.put(x, y - 1, PLANT_TOP, layer=0)

    def partition(self, x, top, bottom=None, start=False):
        """A wall running down the room from row `top` to the last row (or `bottom`)."""
        for y in range(top, (self.h - 1 if bottom is None else bottom) + 1):
            self.set(x, y, base=PARTITION_START if start and y == top else PARTITION, solid=True, tall=True)

    def wall(self, x0, x1, y, left=False, right=False):
        """A wall across the room: its top in row y, its face in row y + 1; a pillar at an end that stands free."""
        for x in range(x0, x1 + 1):
            if (left and x == x0) or (right and x == x1):
                self.put(x, y - 1, PILLAR_CAP, layer=0)
                self.set(x, y, base=PILLAR[0], solid=True, tall=True)
                self.set(x, y + 1, base=PILLAR[1], solid=True, tall=True)
                self.set(x, y + 2, base=PILLAR_FOOT)
            else:
                self.put(x, y - 1, WALL_EDGE, layer=0)
                self.set(x, y, base=WALL_TOP, solid=True, tall=True)
                self.set(x, y + 1, base=WALL_FACE, solid=True, tall=True)

    def desk(self, x, y, computer=True):
        """The Space Center's desk: solid in row y, its top edge over row y - 1; who works at it sits below."""
        (tl, tr), (bl, br) = DESK[0 if computer else 1]
        self.put(x, y - 1, ('fac', tl), layer=0)
        self.put(x + 1, y - 1, ('fac', tr), layer=0)
        self.put(x, y, ('fac', bl), solid=True)
        self.put(x + 1, y, ('fac', br), solid=True)

    def stool(self, *spots):
        for x, y in spots:
            self.put(x, y, STOOL)

    def console(self, x, y):
        """The studio's desk, against the wall whose face is row y: three rows, a chair either side."""
        for dy, row in enumerate(CONSOLE):
            for dx, n in enumerate(row):
                self.put(x + dx, y + dy, ('lab', n), solid=True)
        self.put(x - 1, y + 1, CHAIR_LEFT)
        self.put(x + 2, y + 1, CHAIR_RIGHT)

    def pc_table(self, x, y):
        """A computer on a table against the wall whose face is row y."""
        for dx in (0, 1):
            self.put(x + dx, y - 1, ('lab', PC_TABLE[0][dx]))
            self.put(x + dx, y, ('lab', PC_TABLE[1][dx]))
            self.lay(x + dx, y + 1, ('lab', PC_TABLE[2][dx]))

    def counter(self, x0, x1, y):
        """Devon Corp's counter in row y; the clerks stand in row y - 1, its top edge over their feet."""
        for x in range(x0, x1 + 1):
            k = 0 if x == x0 else 2 if x == x1 else 1
            self.put(x, y - 1, ('fac', COUNTER_EDGE[k]), layer=0)
            self.put(x, y, ('art', ('counter_left', 'counter', 'counter_right')[k]), solid=True, behaviour='MB_COUNTER')

    def mat(self, x, y):
        self.set(x, y, base=('lab', MAT[0]))
        self.set(x + 1, y, base=('lab', MAT[1]))

    def reception(self, x0, x1):
        """A wall, the clerks' row in front of it, the counter; a plant at each end
        of the clerks' row, before the pillars' feet: no way in behind the counter."""
        self.wall(x0, x1, 5, left=True, right=True)
        self.counter(x0, x1, 8)
        for x in (x0, x1):
            self.lay(x, 7, PLANT)
            self.set(x, 7, solid=True)

    # ---- numbering ------------------------------------------------------------
    def shade(self, x, y):
        """The floor under a wall, beside one, or at the corner of one."""
        tall = lambda x, y: x < 0 or (y >= 0 and self.c[y][x]['tall'])     # noqa: E731 (the room's left edge shades too)
        above, left = tall(x, y - 1), tall(x - 1, y)
        return (SHADE_BOTH if above and left else SHADE_TOP if above else SHADE_LEFT if left
                else SHADE_CORNER if tall(x - 1, y - 1) else FLOOR)

    def grid(self):
        g = []
        for y, row in enumerate(self.c):
            g.append([])
            for x, c in enumerate(row):
                base = ('lab', self.shade(x, y)) if c['base'] == 'floor' else c['base']
                n = self.t.square(base, c['under'], c['top'], c['layer'], c['behaviour'])
                g[-1].append(0x3000 | (0x400 if c['solid'] else 0) | n)
        return g


# ---- the five floors (new squares: Crystal's x, Crystal's y + 1) --------------------
GATE = (14, 5)                      # 3F: the doorway the barrier closes


def floor_1f(t):
    f = Floor(t, 11).stairs(15, True)
    f.sign(3, 13)
    f.shelf(0, 1)
    f.plant((5, 2), (6, 2), (7, 2), (9, 2), (10, 2), (11, 2), (17, 2))
    f.pc_table(9, 6)                # the Lucky Number Man's
    f.reception(4, 13)
    f.mat(2, 10)                    # (the lobby's two rows by the door)
    return f


def floor_2f(t):
    f = Floor(t).stairs(1, True).stairs(15, False)
    f.sign(3, 5, 13)
    f.shelf(9, 1)
    f.plant((11, 2), (0, 6), (0, 8), (6, 6), (7, 6))
    f.shelf(4, 5)                   # the prize cabinet
    f.stool((6, 2), (7, 2), (8, 2), (4, 7), (6, 7))
    f.put(5, 7, BIN, solid=True)
    f.partition(11, 4, start=True)
    f.wall(13, 17, 4, left=True)    # Buena's booth
    f.console(15, 5)
    return f


def floor_3f(t):
    f = Floor(t).stairs(1, False).stairs(7, True).stairs(16, True)
    f.sign(3, 9)
    f.plant((11, 2), (12, 2), (13, 2), (0, 8), (13, 8))
    for x in (3, 7):
        f.desk(x, 4)
        f.stool((x, 5))
    for x in (2, 6, 10):
        f.desk(x, 7, computer=x != 6)
        f.stool((x, 8))
    # the partition before the stairs to the upper studios: a doorway, a barrier in it
    x, y = GATE
    f.partition(x, 0, 1)
    f.set(x, y - 3, base=PARTITION_END, solid=True, tall=True)
    f.set(x, y - 2, base=PILLAR[0], solid=True, tall=True)
    f.set(x, y - 1, base=PILLAR[1], solid=True, tall=True)
    f.set(x, y, base=PILLAR_FOOT, solid=True)
    f.lay(x, y, ('art', 'barrier'))
    f.partition(x, y + 1, start=True)
    return f


def floor_4f(t):
    f = Floor(t).stairs(1, True).stairs(8, False).stairs(12, True).stairs(16, False)
    f.sign(6, 14)
    f.plant((3, 2), (4, 2), (5, 2))
    f.desk(5, 4)
    f.desk(1, 6, computer=False)
    f.desk(7, 6)
    f.stool((5, 5), (1, 7), (7, 7))
    f.partition(10, 0)              # two rooms
    f.wall(13, 17, 4, left=True)    # DJ Mary's booth
    f.console(15, 5)
    return f


def floor_5f(t):
    f = Floor(t).stairs(1, False).stairs(12, False)
    f.sign(3, 10, 15)
    f.plant((5, 2), (8, 2), (9, 2))
    f.shelf(16, 1)
    f.partition(6, 0)               # the director's office, the studio
    f.desk(1, 4)
    f.stool((1, 5), (4, 7))
    f.desk(3, 6, computer=False)    # the director's
    f.plant((5, 6))
    f.wall(7, 15, 4, right=True)    # Ben's booth, its doorway at the far end
    f.console(11, 5)
    f.partition(17, 4, start=True)
    return f


def lavender(t):
    f = Floor(t, 11, 20).stairs(15, True, shut=True)
    f.sign(5, 11)
    f.plant((0, 2), (19, 8))
    f.shelf(1, 1)
    f.shelf(18, 1)
    f.stool((6, 2), (7, 2))
    f.reception(4, 9)
    f.wall(12, 19, 4, left=True)    # the studio
    f.console(15, 5)
    f.mat(2, 10)
    return f


FLOORS = [('RadioTower_1F', floor_1f), ('RadioTower_2F', floor_2f), ('RadioTower_3F', floor_3f),
          ('RadioTower_4F', floor_4f), ('RadioTower_5F', floor_5f), ('LavRadioTower1F', lavender)]


# ---- events ----------------------------------------------------------------------
def down_a_row(m):
    for kind in ('object_events', 'warp_events', 'coord_events', 'bg_events'):
        for e in m.get(kind) or []:
            e['y'] += 1


def by_script(m, kind, script):
    (e,) = [e for e in m[kind] if e['script'] == script]
    return e


def events_1f(m):
    down_a_row(m)
    for w in m['warp_events'][:2]:          # the door's mat, two rows further down
        w['y'] = 10
    for script in ('RadioTower1FReceptionistScript', 'RadioTower1FLuckyNumberManScript',
                   'RadioTower1FRadioCardWomanScript'):
        by_script(m, 'object_events', script)['movement_type'] = 'MOVEMENT_TYPE_FACE_DOWN'


def events_2f(m):
    down_a_row(m)
    m['warp_events'][0]['x'] = 1
    # the one who blocks the stairs stands under them; the other beside him
    by_script(m, 'object_events', 'RadioTower2FBlackBelt1Script')['x'] = 1
    by_script(m, 'object_events', 'RadioTower2FBlackBelt2Script')['x'] = 2
    shelves = [e for e in m['bg_events'] if e['script'] == 'RadioTower2FBookshelf']
    assert [e['x'] for e in shelves] == [9, 10, 11]
    m['bg_events'].remove(shelves[2])       # a plant stands where the third shelf was


def events_3f(m):
    down_a_row(m)
    m['warp_events'][0]['x'] = 1
    m['warp_events'][2]['x'] = 16
    slot = by_script(m, 'bg_events', 'RadioTower3F_CardKeySlotScript')
    slot.update(x=GATE[0], y=GATE[1], player_facing_dir='BG_EVENT_PLAYER_FACING_ANY')


def events_4f(m):
    down_a_row(m)
    for w, x in zip(m['warp_events'], (1, 8, 12, 16)):
        w['x'] = x
    by_script(m, 'bg_events', 'RadioTower4FProductionSign')['x'] = 6
    by_script(m, 'bg_events', 'RadioTower4FStudio2Sign')['x'] = 14
    # she watched the booth's doorway from beside it; the doorway's pillar stands there now
    by_script(m, 'object_events', 'RadioTower4F_TrainerGruntF4')['movement_type'] = 'MOVEMENT_TYPE_FACE_UP'


def events_5f(m):
    down_a_row(m)
    m['warp_events'][0]['x'] = 1
    signs = [e for e in m['bg_events'] if e['script'] == 'RadioTower5FStudio1Sign']
    assert [e['x'] for e in signs] == [11, 15]
    signs[0]['x'] = 10


def events_lavender(m):
    down_a_row(m)
    for w in m['warp_events']:
        w['y'] = 10
    by_script(m, 'object_events', 'LavRadioTower1FReceptionistScript')['movement_type'] = 'MOVEMENT_TYPE_FACE_DOWN'


EVENTS = {'LavRadioTower1F': events_lavender, 'RadioTower_1F': events_1f, 'RadioTower_2F': events_2f, 'RadioTower_3F': events_3f,
          'RadioTower_4F': events_4f, 'RadioTower_5F': events_5f}


def build_floors(tower):
    return {name: make(tower) for name, make in FLOORS}


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--emerald', default='../pokeemerald')
    ap.add_argument('--repo', default='.')
    a = ap.parse_args()
    repo = a.repo
    ours = ff.consts(os.path.join(repo, 'include/constants/metatile_behaviors.h'))
    primary = gba.Primary(os.path.join(repo, 'data/tilesets/primary/general'))
    t = Tower(a.emerald, repo)
    plain = t.layout
    border = plain(BORDER_FROM)[2]
    floors = build_floors(t)
    grids = {name: ({'width': f.w, 'height': f.h}, f.grid(), border) for name, f in floors.items()}
    t.layout = lambda name: grids[name]
    # Crystal's events move once: while the layout is still drawn with Crystal's tileset
    layouts = json.load(open(os.path.join(repo, 'data/layouts/layouts.json')))['layouts']
    for name, _ in FLOORS:
        lay = next(l for l in layouts if l and l.get('blockdata_filepath', '').split('/')[-2:-1] == [name])
        if lay['secondary_tileset'] == OLD_TILESET:
            pc.move_events(repo, name, EVENTS[name])
    pc.ESCALATOR, pc.BEHAVIOURS = [], BEHAVIOURS
    pc.build(repo, t, ours, primary, TILESET, CAMEL, 'EmeraldStation',
             [(name, [name], None) for name, _ in FLOORS],
             also=[t.lab(PILLAR_FOOT[1])], pack_tries=400, tight=True)
    # 3F's script opens the doorway by this square's number
    line = 'setmetatile %d, %d, %d, FALSE' % (GATE + (t.lab(PILLAR_FOOT[1]),))
    for ext in ('pory', 'inc'):
        if open(os.path.join(repo, 'data/maps/RadioTower_3F/scripts.' + ext)).read().count(line) != 2:
            raise SystemExit('RadioTower_3F/scripts.%s: the open doorway is "%s"' % (ext, line))


if __name__ == '__main__':
    main()
