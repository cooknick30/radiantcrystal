#!/usr/bin/env python3
"""The Fast Ship S.S. Aqua, drawn with FireRed's S.S. Anne.

Crystal's Fast Ship is Red's S.S. Anne with a second deck plan: a ring of
corridor around the cabins, four cabins entered from the corridor above them,
four from the corridor below, the captain's cabin in a corner. FireRed's S.S.
Anne has every piece of that but spreads it over three decks, so no layout of
FireRed's is Crystal's deck square for square. The rooms below are put
together from FireRed's own squares (its metatiles, numbers kept, on the
tileset data/tilesets/secondary/frlg_ship) in Crystal's plan:

- 1F: the top of FireRed's 1F corridor (the door to the gangway at the top of
  its passage, the doorways down into the cabins: four of FireRed's seven),
  both wings with FireRed's stairs down in the right one, and below the cabins
  FireRed's 2F corridor with its doors up into the cabins. The captain's
  corridor, reached through B1F only as in Crystal, is the end of FireRed's
  3F corridor with its stairs down.

Crystal's people, doors and scene squares move into the matching spots, once
(a layout that already has the new width is left alone). Warp numbers stay
Crystal's. The scenes that walk somebody are redrawn by hand in the maps'
scripts.

rebuild.py leaves these layouts alone. Run this after changing anything here:

    python3 porting/crystal_art/frlg_ship.py --firered ../pokefirered
    rm -f build/*/data/maps.o build/*/data/tilesets.o && make
"""
import argparse
import collections
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import gba  # noqa: E402
import frlg_floors as ff  # noqa: E402
import frlg_pokecenter as pc  # noqa: E402

TILESET = 'frlg_ship'
CAMEL = 'FrlgShip'
FR_SECONDARY = 'ss_anne'
FR_METATILES = 0x140            # FireRed's S.S. Anne numbers 0x280..0x3BF stay as they are

# FireRed behaviours -> this game's. What FireRed's engine says by itself
# about a porthole or a bin, Crystal's own signs say here.
BEHAVIOURS = {
    'MB_NORMAL': 'MB_NORMAL', 'MB_SOUTH_ARROW_WARP': 'MB_SOUTH_ARROW_WARP',
    'MB_WARP_DOOR': 'MB_NON_ANIMATED_DOOR',     # (the engine's door animations are drawn for its own tilesets)
    'MB_UP_RIGHT_STAIR_WARP': 'MB_STAIRCASE_UP_EAST', 'MB_UP_LEFT_STAIR_WARP': 'MB_STAIRCASE_UP_WEST',
    'MB_DOWN_RIGHT_STAIR_WARP': 'MB_STAIRCASE_DOWN_EAST', 'MB_DOWN_LEFT_STAIR_WARP': 'MB_STAIRCASE_DOWN_WEST',
    'MB_PORTHOLE': 'MB_NORMAL', 'MB_TRASH_BIN': 'MB_NORMAL', 'MB_CUP': 'MB_NORMAL',
    'MB_REGION_MAP': 'MB_NORMAL', 'MB_BOOKSHELF': 'MB_NORMAL',
    'MB_KITCHEN': 'MB_NORMAL', 'MB_FOOD_SMELLS_TASTY': 'MB_NORMAL',
}

BLACK = 0x288
FLOOR, FLOOR_LEFT, FLOOR_UNDER_WALL, FLOOR_UNDER_WALL_LEFT, FLOOR_UNDER_WALL_END = 0x298, 0x2A4, 0x29D, 0x29C, 0x2A5
PLANKS, PLANKS_LEFT = 0x299, 0x2A2                 # the wings' floor runs the other way
RIM_TOP, RIM_TOP_DOOR, RIM_TOP_LEFT, RIM_LEFT, RIM_RIGHT = 0x28C, 0x3BF, 0x286, 0x28E, 0x28F
RIM_BOTTOM, RIM_BOTTOM_LEFT, RIM_BOTTOM_RIGHT = 0x284, 0x2BE, 0x2B6
RIM_INNER_LEFT, RIM_INNER_RIGHT = 0x28B, 0x28D      # where a wall begins on the cabins' block or under a rim
WALL, WALL_LEFT_END, WALL_RIGHT_END, PORTHOLE, DOOR = 0x294, 0x293, 0x295, 0x282, 0x281
DOORWAY, DOORWAY_NOTCH = 0x395, 0x2AD               # the way down into a cabin: the square that leaves, the gap below it


UNSHOWN = {0x325: 0x324, 0x326: 0x324}      # carpet under a wall: as plain carpet


class Pieces:
    """FireRed's squares by number, each with the collision and height FireRed
    gives it most often."""

    def __init__(self, fr, *layouts):
        self.grids = {name: fr.layout(name)[1] for name in layouts}
        seen = collections.defaultdict(collections.Counter)
        for grid in self.grids.values():
            for row in grid:
                for v in row:
                    seen[v & 0x3FF][v] += 1
        self.usual = {n: c.most_common(1)[0][0] for n, c in seen.items()}
        self.border = fr.layout(layouts[0])[2]

    def new(self, w, h):
        self.g = [[self.usual[BLACK]] * w for _ in range(h)]
        return self.g

    def put(self, x, y, n, solid=None):
        # (a square no layout of FireRed's shows: walked on like the square it is a variant of)
        v = self.usual[n] if n in self.usual else (self.usual[UNSHOWN[n]] & ~0x3FF) | n
        if solid is not None:
            v = (v & ~0xC00) | (0x400 if solid else 0)
        self.g[y][x] = v

    def row(self, x, y, *ns):
        for k, n in enumerate(ns):
            self.put(x + k, y, n)

    def n(self, x, y):
        return self.g[y][x] & 0x3FF


# ---- 1F ------------------------------------------------------------------------------
# Crystal (32x18): the door to the gangway (25,1) at the top of a passage, the
# top corridor with four doorways down into the north cabins (15|19|23|27,8),
# the bottom corridor with four doors up into the south cabins (15|19|23|27,15),
# stairs down on the right (30,14); and, cut off from all that on the bottom
# left, a short corridor with the captain's door (3,13) and its own stairs
# down (6,12): the captain is reached through B1F only.
# Here (39x23): FireRed's 1F, eight squares in from the left: the door (27,1)
# at the top of FireRed's passage (26..28), the top corridor on rows 8..10 with
# the doorways (13|19|25|31,10), the wings (9..11 and 34..37), the cabins'
# block (12..33), the bottom corridor on rows 19..21 with the doors
# (13|19|25|31,18), the stairs down stepped onto from their right (36,14). The
# captain's corridor (1..6, rows 18..21) is the end of FireRed's 3F corridor:
# his door (3,17), the stairs down stepped onto from their left (4,18).
W_1F, H_1F = 39, 23
X_1F = 8                                # FireRed's 1F starts here
CABIN_COLUMNS = (13, 19, 25, 31)
EXIT_1F = (27, 1)
STAIRS_1F = (34, 13)                    # top left square of FireRed's 3x3 stairs down
CAPTAINS_DOOR = (3, 17)
CAPTAINS_STAIRS = (4, 18)


def ship_1f(fr):
    p = Pieces(fr, 'SSAnne_1F_Corridor', 'SSAnne_2F_Corridor', 'SSAnne_3F_Corridor', 'SSAnne_B1F_Corridor')
    a = p.grids['SSAnne_1F_Corridor']
    g = p.new(W_1F, H_1F)
    # FireRed's 1F down to the top of the cabins' block
    for y in range(17):
        g[y][X_1F:X_1F + 31] = a[min(y, 12)]
    # FireRed's stairs up in the corridor's top left corner: plain wall and floor
    p.put(9, 6, RIM_TOP)
    p.row(9, 7, WALL, WALL, WALL)
    p.row(9, 8, FLOOR_UNDER_WALL_LEFT, FLOOR_UNDER_WALL, FLOOR_UNDER_WALL)
    for y in (9, 10):
        p.row(9, y, FLOOR_LEFT, FLOOR, FLOOR)
    # four of FireRed's seven doorways
    for x in range(12, 34):
        if p.n(x, 10) == DOORWAY and x not in CABIN_COLUMNS:
            p.put(x, 10, FLOOR)
            p.put(x, 11, RIM_BOTTOM)
    assert all(p.n(x, 10) == DOORWAY and p.n(x, 11) == DOORWAY_NOTCH for x in CABIN_COLUMNS)
    assert p.n(*EXIT_1F) == DOOR and g[EXIT_1F[1]][EXIT_1F[0]] & 0xC00     # (never stepped onto: the sailor lets you out)
    # FireRed's stairs down, a little higher up its wing
    for dy in range(3):
        g[STAIRS_1F[1] + dy][STAIRS_1F[0]:STAIRS_1F[0] + 3] = a[16 + dy][26:29]
    # the wall along the bottom corridor, as on FireRed's 2F
    p.put(12, 17, RIM_INNER_LEFT)
    p.put(12, 18, WALL_LEFT_END)
    for x in range(13, 33):
        p.put(x, 17, RIM_TOP)
        p.put(x, 18, PORTHOLE if x % 6 == 4 else WALL)
    p.put(33, 17, RIM_INNER_RIGHT)
    p.put(33, 18, WALL_RIGHT_END)
    for x in CABIN_COLUMNS:
        p.put(x, 17, RIM_TOP_DOOR)
        p.put(x, 18, DOOR, solid=False)     # (this engine warps from a door stepped onto)
    for y in (17, 18):
        p.row(8, y, RIM_LEFT, PLANKS_LEFT, PLANKS, PLANKS)
        p.row(34, y, PLANKS_LEFT, PLANKS, PLANKS, PLANKS, RIM_RIGHT)
    # the bottom corridor
    for y in (19, 20, 21):
        p.row(8, y, RIM_LEFT, FLOOR_LEFT, *[FLOOR] * 28 + [RIM_RIGHT])
    p.row(12, 19, *[FLOOR_UNDER_WALL] * 22 + [FLOOR_UNDER_WALL_END])
    p.row(8, 22, RIM_BOTTOM_LEFT, *[RIM_BOTTOM] * 29 + [RIM_BOTTOM_RIGHT])
    # the captain's corridor: the right end of FireRed's 3F corridor (its stairs down under the wall)
    c = p.grids['SSAnne_3F_Corridor']
    p.row(0, 16, RIM_TOP_LEFT, *[RIM_TOP] * 6 + [0x287])
    p.row(0, 17, RIM_LEFT, WALL, PORTHOLE, WALL, *[v & 0x3FF for v in c[1][18:22]])
    p.row(0, 18, RIM_LEFT, FLOOR_UNDER_WALL_LEFT, FLOOR_UNDER_WALL, FLOOR_UNDER_WALL)
    p.row(0, 19, RIM_LEFT, FLOOR_LEFT, FLOOR, FLOOR)
    for y in (18, 19):
        g[y][4:8] = c[y - 16][18:22]
    for y in (20, 21):
        p.row(0, y, RIM_LEFT, FLOOR_LEFT, *[FLOOR] * 5 + [RIM_RIGHT])
    p.row(0, 22, RIM_BOTTOM_LEFT, *[RIM_BOTTOM] * 6 + [RIM_BOTTOM_RIGHT])
    p.put(CAPTAINS_DOOR[0], CAPTAINS_DOOR[1] - 1, RIM_TOP_DOOR)
    p.put(*CAPTAINS_DOOR, DOOR, solid=False)
    assert fr.metatile(p.n(*CAPTAINS_STAIRS))[1] == 'MB_DOWN_RIGHT_STAIR_WARP'
    assert fr.metatile(p.n(STAIRS_1F[0] + 2, STAIRS_1F[1] + 1))[1] == 'MB_DOWN_LEFT_STAIR_WARP'
    return {'width': W_1F, 'height': H_1F}, g, p.border


TRIGGERS_1F = [((26, 8), 'FastShip1F_WorriedGrandpaSceneLeft'), ((27, 8), 'FastShip1F_WorriedGrandpaSceneMiddle'),
               ((28, 8), 'FastShip1F_WorriedGrandpaSceneRight')]


def events_1f(m):
    spots = {
        'FastShip1FSailor1Script': (27, 2),             # in front of the door
        'FastShip1FSailor2Script': (12, 10),            # beside the first doorway, as in Crystal
        'FastShip1FSailor3Script': (23, 21),            # paces the bottom corridor
        'FastShip1F_ObjectEvent': (21, 8),              # the gentleman: runs in along the top corridor's top row
    }
    for o in m['object_events']:
        o['x'], o['y'] = spots[o['script']]
    doors = [EXIT_1F] + [(x, 10) for x in reversed(CABIN_COLUMNS)] + [(x, 18) for x in CABIN_COLUMNS] \
        + [CAPTAINS_DOOR, CAPTAINS_STAIRS, (STAIRS_1F[0] + 2, STAIRS_1F[1] + 1)]
    assert len(m['warp_events']) == len(doors)
    for w, (x, y) in zip(m['warp_events'], doors):
        w['x'], w['y'] = x, y
    # Crystal's passage is two squares wide, FireRed's three
    first = m['coord_events'][0]
    m['coord_events'] = [dict(first, x=x, y=y, script=script) for (x, y), script in TRIGGERS_1F]
    assert not m.get('bg_events')


# ---- B1F -----------------------------------------------------------------------------
# Crystal (32x16): an upside-down U of corridor, the dining room and the bunk
# room hanging off its top side, stairs up at the foot of each leg (5,11)
# (31,13), and in the right leg the sailor who slides across its two squares
# to bar the way until his lazy mate is found.
# Here (39x18): FireRed's 2F corridor, which is a U the right way up: the
# corridor along the bottom (rows 13..16), FireRed's stairs up at its left end
# (stepped onto at (3,14), to the captain's corridor) and at the top of its
# right wing ((35,4), to the deck), the two rooms above the corridor in place
# of FireRed's six cabin doors, each entered through a gap two squares wide.
# The dining room is FireRed's kitchen (its floor, its tables laid with
# plates), the bunk room one of FireRed's cabins made wider (its wall, carpet
# and beds). The sailor bars the right wing between the stairs and the
# corridor, beside a bin that leaves two squares to cross: (35,7) (36,7).
# FireRed's left wing stays as a dead end without its stairs down.
W_B1F, H_B1F = 39, 18
DY_B1F, DX_B1F = 2, 5                   # FireRed's rows are two lower; its columns from 27 on, five further right
STAIRS_B1F = ((3, 14), (35, 4))         # to 1F's captain's corridor, to 1F's right wing
SAILOR_SQUARES = ((35, 7), (36, 7))
SAILOR_BIN = (37, 7)
DINING = (7, 14, (10, 11))              # floor columns first..last, the gap's two columns
BUNKS = (17, 29, (23, 24))
ROOM_FLOOR_ROWS = range(2, 10)
BIN_B1F = (26, 16)                      # Crystal's trash can stood in the bunk room: FireRed's bin stands on planks
CURTAIN_LEFT, CURTAIN_RIGHT, PLANKS_UNDER_WALL = 0x2E6, 0x2E7, 0x29B
PLANKS_UNDER_CURTAIN_LEFT, PLANKS_UNDER_CURTAIN_RIGHT = 0x2EE, 0x2EF
ROOF_TOP_LEFT, ROOF_TOP_RIGHT = 0x283, 0x285        # where a strip of roof ends at a gap
RIM_TOP_RIGHT = 0x287
CABIN_WALL, CABIN_PORTHOLE = 0x292, 0x33B
CARPET, CARPET_CORNER, CARPET_UNDER_WALL, CARPET_LEFT = 0x324, 0x325, 0x326, 0x327
BED = ((0x308, 0x309, 0x30A), (0x310, 0x311, 0x312))
PLANT_ON_CARPET = (0x30B, 0x313)
TABLE = ((0x2C8, 0x2C9), (0x2D4, 0x2D1), (0x2D4, 0x2D1), (0x2D0, 0x2D1), (0x2D4, 0x2D1), (0x2D8, 0x2D9))
BIN_ON_PLANKS, BIN_ON_FLOOR = 0x28A, 0x289


def room_shell(p, first, last, gap, wall):
    """A room above B1F's corridor: rims, back wall, and the gap through the
    corridor's wall (rows 10..12) down to the corridor."""
    left, right = first - 1, last + 1
    p.row(left, 0, RIM_TOP_LEFT, *[RIM_TOP] * (last - first + 1) + [RIM_TOP_RIGHT])
    p.row(left, 1, RIM_LEFT, *wall + [RIM_RIGHT])
    for y in ROOM_FLOOR_ROWS:
        p.put(left, y, RIM_LEFT)
        p.put(right, y, RIM_RIGHT)
    p.row(left, 10, RIM_BOTTOM_LEFT, *[RIM_BOTTOM] * (last - first + 1) + [RIM_BOTTOM_RIGHT])
    g0, g1 = gap
    p.put(g0 - 1, 10, ROOF_TOP_RIGHT)
    p.put(g1 + 1, 10, ROOF_TOP_LEFT)
    p.put(g0 - 1, 11, RIM_INNER_RIGHT)
    p.put(g1 + 1, 11, RIM_INNER_LEFT)
    p.put(g0 - 1, 12, WALL_RIGHT_END)
    p.put(g1 + 1, 12, WALL_LEFT_END)
    for y in (10, 11, 12):
        p.row(g0, y, PLANKS_LEFT, PLANKS)
    p.row(g0, 13, FLOOR_UNDER_WALL_END, FLOOR)


def ship_b1f(fr):
    p = Pieces(fr, 'SSAnne_2F_Corridor', 'SSAnne_1F_Corridor', 'SSAnne_B1F_Corridor', 'SSAnne_Kitchen',
               'SSAnne_Room2', 'SSAnne_CaptainsOffice')
    b = p.grids['SSAnne_2F_Corridor']
    g = p.new(W_B1F, H_B1F)
    for y in range(16):
        for x in range(34):
            if x <= 5 or x >= 27:
                g[y + DY_B1F][x if x <= 5 else x + DX_B1F] = b[y][x]
    # FireRed's stairs down at the top of the left wing: plain floor
    p.row(1, 4, PLANKS_UNDER_CURTAIN_LEFT, PLANKS_UNDER_WALL, PLANKS_UNDER_WALL, PLANKS_UNDER_WALL)
    p.row(1, 5, PLANKS_LEFT, PLANKS, PLANKS, PLANKS)
    # the corridor and its wall between the wings
    for x in range(6, 32):
        p.put(x, 11, RIM_TOP)
        p.put(x, 12, PORTHOLE if x % 4 == 0 else WALL)
        p.put(x, 13, FLOOR_UNDER_WALL)
        for y in (14, 15, 16):
            p.put(x, y, FLOOR)
        p.put(x, 17, RIM_BOTTOM)
    # the dining room: FireRed's kitchen
    first, last, gap = DINING
    n = last - first + 1
    room_shell(p, first, last, gap, [CURTAIN_LEFT] + [PORTHOLE if k % 3 == 0 else WALL for k in range(n - 2)]
               + [CURTAIN_RIGHT])
    p.row(first, 2, PLANKS_UNDER_CURTAIN_LEFT, *[PLANKS_UNDER_WALL] * (n - 2) + [PLANKS_UNDER_CURTAIN_RIGHT])
    for y in ROOM_FLOOR_ROWS[1:]:
        p.row(first, y, PLANKS_LEFT, *[PLANKS] * (n - 1))
    for x in (first + 1, last - 2):
        for dy, pair in enumerate(TABLE):
            p.row(x, 3 + dy, *pair)
    # the bunk room: a cabin of FireRed's, wider
    first, last, gap = BUNKS
    n = last - first + 1
    room_shell(p, first, last, gap, [CABIN_PORTHOLE if k % 3 == 2 else CABIN_WALL for k in range(n)])
    p.row(first, 2, CARPET_CORNER, *[CARPET_UNDER_WALL] * (n - 1))
    for y in ROOM_FLOOR_ROWS[1:]:
        p.row(first, y, CARPET_LEFT, *[CARPET] * (n - 1))
    for x in range(first + 1, last, 3):
        for dy, three in enumerate(BED):
            p.row(x, 2 + dy, *three)
    for dy, n_ in enumerate(PLANT_ON_CARPET):
        p.put(first, 8 + dy, n_)
    # the bins: one narrows the right wing to the sailor's two squares, one is Crystal's trash can
    assert p.n(*SAILOR_BIN) == PLANKS and all(p.n(x, y) in (PLANKS, PLANKS_LEFT) for x, y in SAILOR_SQUARES)
    p.put(*SAILOR_BIN, BIN_ON_PLANKS)
    p.put(*BIN_B1F, BIN_ON_FLOOR)
    assert fr.metatile(p.n(*STAIRS_B1F[0]))[1] == 'MB_UP_LEFT_STAIR_WARP'
    assert fr.metatile(p.n(*STAIRS_B1F[1]))[1] == 'MB_UP_RIGHT_STAIR_WARP'
    return {'width': W_B1F, 'height': H_B1F}, g, p.border


def face(d):
    return {'movement_type': 'MOVEMENT_TYPE_FACE_' + d}


def events_b1f(m):
    spots = {
        # the sailor on duty: one of the two shows, on the wing's left or right square
        'FastShipB1FSailorScript': None,
        'FastShipB1F_TrainerPicnickerDebra': (2, 7),            # the top left of Crystal's corridor: the left wing
        'FastShipB1F_TrainerSailorJeff': (7, 8, face('UP')),    # in the dining room, left of the tables
        'FastShipB1F_TrainerTeacherShirley': (7, 8, face('UP')),
        'FastShipB1F_TrainerBlackbeltWai': (14, 9),             # ... and right of them
        'FastShipB1F_TrainerSchoolboyNate': (10, 5),            # ... and between them
        'FastShipB1F_TrainerSchoolboyRicky': (11, 7),
        'FastShipB1F_TrainerJugglerFritz': (26, 5, face('RIGHT')),      # in the bunk room, as in Crystal
        'FastShipB1F_TrainerFisherJonah': (25, 6, face('UP')),
        'FastShipB1F_TrainerSailorGarrett': (16, 14, face('RIGHT')),    # along the corridor between the rooms
        'FastShipB1F_TrainerSailorKenneth': (20, 15, face('RIGHT')),
    }
    sailors = iter(SAILOR_SQUARES)
    for o in m['object_events']:
        spot = spots[o['script']] or next(sailors) + (face('UP'),)
        o['x'], o['y'] = spot[0], spot[1]
        o.update(spot[2] if len(spot) > 2 else {})
    for w, (x, y) in zip(m['warp_events'], STAIRS_B1F):
        w['x'], w['y'] = x, y
    assert len(m['warp_events']) == 2
    # the sailor slides across as the player comes down from the stairs
    for e, (x, y) in zip(m['coord_events'], SAILOR_SQUARES):
        e['x'], e['y'] = x, y - 1
    (bin_,) = m['bg_events']
    m['bg_events'] = [dict(bin_, x=x, y=y, player_facing_dir='BG_EVENT_PLAYER_FACING_ANY')
                      for x, y in (BIN_B1F, SAILOR_BIN)]


# ---- the cabins ----------------------------------------------------------------------
# Crystal keeps three cabins in a map, one above the other with unseen rows
# between them. Its north cabins are entered through a door at the top (from
# 1F's doorways down), its south cabins and the captain's cabin over a mat at
# the bottom (from 1F's doors up). FireRed's S.S. Anne has a cabin of each
# kind: Room1 (the door in its back wall) and Room2 (the mat that leaves on
# its bottom row), and the captain's office. The office has stairs down where
# Crystal's cabin has its way out, so the stairs make way for floor and a
# doorway like 1F's opens in the bottom rim. The captain sits in FireRed's
# chair behind the desk, the girl beside him (on his right: FireRed's desk
# stands against the left wall), the bin beyond her.
CABIN_GAP = 5                           # unseen rows between two cabins
NORTH_CABIN, SOUTH_CABIN, OFFICE = 'SSAnne_Room1', 'SSAnne_Room2', 'SSAnne_CaptainsOffice'
NORTH_DOOR, SOUTH_MAT, OFFICE_EXIT = (2, 1), (4, 7), (4, 8)
NORTH_BED = ((4, 5), (4, 6))
OFFICE_BIN = (5, 3)
CAPTAINS_CHAIR, CHAIR = (2, 2), 0x30C


def office(p):
    rows = [list(r) for r in p.grids[OFFICE]]
    p.g = rows
    assert p.n(*OFFICE_BIN) == BIN_ON_FLOOR and p.n(*CAPTAINS_CHAIR) == CHAIR
    for y in (6, 7, 8):
        p.row(1, y, FLOOR_LEFT, FLOOR, FLOOR)
    p.put(*OFFICE_EXIT, DOORWAY)
    p.put(OFFICE_EXIT[0], OFFICE_EXIT[1] + 1, DOORWAY_NOTCH)
    return rows


def cabins(*kinds):
    """A map of cabins one above the other; .tops lists each cabin's first row."""
    heights = {NORTH_CABIN: 8, SOUTH_CABIN: 9, OFFICE: 10}
    tops, y = [], 0
    for kind in kinds:
        tops.append(y)
        y += heights[kind] + CABIN_GAP
    width, height = (9 if OFFICE in kinds else 6), y - CABIN_GAP

    def make(fr):
        p = Pieces(fr, NORTH_CABIN, SOUTH_CABIN, OFFICE, 'SSAnne_1F_Corridor', 'SSAnne_2F_Corridor')
        g = p.new(width, height)
        for kind, top in zip(kinds, tops):
            rows = office(p) if kind == OFFICE else p.grids[kind]
            for dy, row in enumerate(rows):
                g[top + dy][:len(row)] = row
            if kind == NORTH_CABIN:         # a door is stepped onto
                x, y = NORTH_DOOR
                assert g[top + y][x] & 0x3FF == DOOR
                g[top + y][x] &= ~0xC00
        p.g = g
        return {'width': width, 'height': height}, g, p.border
    make.tops = tops
    return make


CABINS_N = cabins(NORTH_CABIN, NORTH_CABIN, NORTH_CABIN)        # NE, NNE, NNW
CABINS_W = cabins(NORTH_CABIN, SOUTH_CABIN, SOUTH_CABIN)        # NW, SW, SSW
CABINS_E = cabins(SOUTH_CABIN, SOUTH_CABIN, OFFICE)             # SSE, SE, the captain's


def place(m, tops, spots, doors, signs):
    """spots: script -> (cabin, x, y[, changes]); doors: (cabin, x, y) per warp;
    signs: script -> [(cabin, x, y)] (a script not listed loses its signs)."""
    for o in m['object_events']:
        spot = spots[o['script']]
        o['x'], o['y'] = spot[1], tops[spot[0]] + spot[2]
        o.update(spot[3] if len(spot) > 3 else {})
    assert len(m['warp_events']) == len(doors)
    for w, (c, x, y) in zip(m['warp_events'], doors):
        w['x'], w['y'] = x, tops[c] + y
    kept = []
    for script, where in signs.items():
        first = next(b for b in m['bg_events'] if b['script'] == script)
        kept += [dict(first, x=x, y=tops[c] + y, player_facing_dir='BG_EVENT_PLAYER_FACING_ANY') for c, x, y in where]
    m['bg_events'] = kept
    assert not m.get('coord_events')


def events_n(m):
    pre = 'FastShipCabins_NNW_NNE_NE_'
    place(m, CABINS_N.tops, {
        pre + 'TrainerCooltrainermSean': (0, 3, 3),                 # mid room, looking around
        pre + 'TrainerCooltrainerfCarol': (0, 1, 4, face('UP')),    # by the left wall, facing the back
        pre + 'TrainerPokemaniacEthan': (0, 1, 4, face('UP')),
        pre + 'TrainerHikerNoland': (1, 3, 5, face('UP')),          # at the foot of the room, facing the back
        pre + 'FastShipLazySailorScript': (2, 4, 3),                # two right of the door: his way out is Crystal's
        pre + 'TrainerGentlemanEdward': (2, 5, 6),                  # bottom right
        pre + 'TrainerBurglarCorey': (2, 3, 6, face('UP')),         # bottom, facing the back
    }, [(c,) + NORTH_DOOR for c in (0, 1, 2)],
        {})     # FireRed's cabins have no bin


def events_w(m):
    pre = 'FastShipCabins_SW_SSW_NW_'
    place(m, CABINS_W.tops, {
        pre + 'TrainerFirebreatherLyle': (1, 1, 5),
        pre + 'TrainerBugCatcherKen': (1, 5, 4),
        pre + 'TrainerBeautyCassie': (2, 1, 4),
        pre + 'TrainerGuitaristClyde': (2, 3, 5),
    }, [(0,) + NORTH_DOOR] + [(c,) + SOUTH_MAT for c in (1, 1, 2, 2)],
        {pre + 'FastShipBed': [(0,) + xy for xy in NORTH_BED]})


def events_e(m):
    pre = 'FastShipCabins_SE_SSE_CaptainsCabin_'
    place(m, CABINS_E.tops, {
        pre + 'TrainerPokefanmColin': (0, 5, 6, face('LEFT')),      # watches the row above the mat, as in Crystal
        pre + 'TrainerTwinsMegandpeg1': (0, 2, 4, face('DOWN')),
        pre + 'TrainerTwinsMegandpeg2': (0, 3, 4, face('DOWN')),
        pre + 'TrainerPsychicRodney': (0, 5, 5, face('LEFT')),
        pre + 'TrainerPokefanmJeremy': (0, 3, 3, face('DOWN')),     # between the table and the bed
        pre + 'TrainerPokefanfGeorgia': (0, 5, 5, face('RIGHT')),
        pre + 'SSAquaGrandpa': (1, 4, 5, face('RIGHT')),            # two above the mat, the girl on his right
        pre + 'SSAquaGranddaughterAfter': (1, 5, 5),
        pre + 'TrainerSupernerdShawn': (1, 1, 4),
        pre + 'SSAquaCaptain': (2,) + CAPTAINS_CHAIR + (face('DOWN'),),     # in his chair behind the desk
        pre + 'SSAquaGranddaughterBefore': (2, 3, 2),               # beside him: talked to from (4,2) only
    }, [(c,) + xy for c, xy in ((0, SOUTH_MAT), (0, SOUTH_MAT), (1, SOUTH_MAT), (1, SOUTH_MAT),
                                (2, OFFICE_EXIT), (2, OFFICE_EXIT))],
        {pre + 'FastShipCaptainsCabinTrashcan': [(2,) + OFFICE_BIN]})


#        FireRed layout name (or a made one), map folder, events mover, layout maker
ROOMS = [('FastShip1F', 'FastShip1F', events_1f, ship_1f),
         ('FastShipB1F', 'FastShipB1F', events_b1f, ship_b1f),
         ('FastShipCabins_NNW_NNE_NE', 'FastShipCabins_NNW_NNE_NE', events_n, CABINS_N),
         ('FastShipCabins_SW_SSW_NW', 'FastShipCabins_SW_SSW_NW', events_w, CABINS_W),
         ('FastShipCabins_SE_SSE_CaptainsCabin', 'FastShipCabins_SE_SSE_CaptainsCabin', events_e, CABINS_E)]


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--firered', default='../pokefirered')
    ap.add_argument('--repo', default='.')
    a = ap.parse_args()
    repo = a.repo
    ours = ff.consts(os.path.join(repo, 'include/constants/metatile_behaviors.h'))
    primary = gba.Primary(os.path.join(repo, 'data/tilesets/primary/general'))
    # pc.build draws the Centers' escalator frames, knows the Centers'
    # behaviours and keeps 255 of FireRed's numbers: the S.S. Anne has more
    pc.ESCALATOR, pc.BEHAVIOURS = [], BEHAVIOURS
    pc.FR_SECONDARY_METATILES, pc.EXTRA = FR_METATILES, ff.NPM + FR_METATILES + 1
    fr = ff.FireRed(a.firered, FR_SECONDARY)
    plain = ff.FireRed(a.firered, FR_SECONDARY)
    # FireRed draws the ship over its outdoor primary set, not the indoor one
    fr.pri = plain.pri = ff.FRTileset(os.path.join(a.firered, 'data/tilesets/primary/general'))
    made = {name: make for name, _, _, make in ROOMS if make}
    fr.layout = lambda n: made[n](plain) if n in made else plain.layout(n)
    pc.build(repo, fr, ours, primary, TILESET, CAMEL, 'FrlgSafariOffice',
             [(name, [folder], move) for name, folder, move, _ in ROOMS], pack_tries=400)


if __name__ == '__main__':
    main()
