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
}

BLACK = 0x288
FLOOR, FLOOR_LEFT, FLOOR_UNDER_WALL, FLOOR_UNDER_WALL_LEFT, FLOOR_UNDER_WALL_END = 0x298, 0x2A4, 0x29D, 0x29C, 0x2A5
PLANKS, PLANKS_LEFT = 0x299, 0x2A2                 # the wings' floor runs the other way
RIM_TOP, RIM_TOP_DOOR, RIM_TOP_LEFT, RIM_LEFT, RIM_RIGHT = 0x28C, 0x3BF, 0x286, 0x28E, 0x28F
RIM_BOTTOM, RIM_BOTTOM_LEFT, RIM_BOTTOM_RIGHT = 0x284, 0x2BE, 0x2B6
RIM_INNER_LEFT, RIM_INNER_RIGHT = 0x28B, 0x28D      # where a wall begins on the cabins' block or under a rim
WALL, WALL_LEFT_END, WALL_RIGHT_END, PORTHOLE, DOOR = 0x294, 0x293, 0x295, 0x282, 0x281
DOORWAY, DOORWAY_NOTCH = 0x395, 0x2AD               # the way down into a cabin: the square that leaves, the gap below it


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
        v = self.usual[n]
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


#        FireRed layout name (or a made one), map folder, events mover, layout maker
ROOMS = [('FastShip1F', 'FastShip1F', events_1f, ship_1f)]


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
    made = {name: make for name, _, _, make in ROOMS if make}
    fr.layout = lambda n: made[n](plain) if n in made else plain.layout(n)
    pc.build(repo, fr, ours, primary, TILESET, CAMEL, 'FrlgSafariOffice',
             [(name, [folder], move) for name, folder, move, _ in ROOMS], pack_tries=400)


if __name__ == '__main__':
    main()
