#!/usr/bin/env python3
"""Poké Marts on FireRed's own floor plan.

Crystal's 13 Marts share one 12x8 room: a counter in the top left corner,
shelves along the back wall, one long shelf in the middle and one on the
right. FireRed's Mart (its Mart layout, 11x9) has two-square walls, slanted
side walls, a potted plant, a poster, glass cases on the back wall, the
counter as an L with a glass table below it, two tall shelves and the mat with
its door frame. As with the Centers (frlg_pokecenter.py), drawing FireRed's
pieces into Crystal's room never looked like FireRed, so every Mart uses
FireRed's layout square for square on a tileset built from FireRed's own
metatiles (data/tilesets/secondary/frlg_mart, FireRed's numbers kept).

The buy menu (src/shop.c) shows the room beside its list and loads its own
colours over palette 11, so the room's art keeps out of it (keep_free).

Crystal's clerk and shoppers move into the matching spots of FireRed's room,
once (a layout that already has FireRed's width is left alone): place() below.
Warp numbers stay Crystal's; both of Crystal's exit warps stand on FireRed's
middle mat square, the one that leaves.

rebuild.py leaves these layouts alone. Run this after changing anything here:

    python3 porting/crystal_art/frlg_mart.py --firered ../pokefirered
    rm -f build/*/data/maps.o build/*/data/tilesets.o && make
"""
import argparse
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import gba  # noqa: E402
import frlg_floors as ff  # noqa: E402
import frlg_pokecenter as pc  # noqa: E402

TILESET = 'frlg_mart'
CAMEL = 'FrlgMart'
FR_SECONDARY = 'mart'
FR_LAYOUT = 'Mart'

# the 13 maps on Crystal's Mart room (map folder = layout folder)
MAPS = [
    'AzaleaTown_Mart', 'BlackthornMart', 'CeruleanMart', 'CherrygroveCity_Mart', 'EcruteakMart',
    'FuchsiaMart', 'LavenderMart', 'OlivineMart', 'PewterMart', 'SaffronMart', 'VermilionMart',
    'VioletCity_Mart', 'ViridianMart',
]

# FireRed behaviours -> this game's
BEHAVIOURS = {
    'MB_NORMAL': 'MB_NORMAL', 'MB_COUNTER': 'MB_COUNTER', 'MB_SOUTH_ARROW_WARP': 'MB_SOUTH_ARROW_WARP',
    # the shelves and the glass cases say what Crystal's Mart shelves say
    'MB_POKEMART_SHELF': 'MB_SHOP_SHELF', 'MB_NEATLY_LINED_UP_TOOLS': 'MB_SHOP_SHELF',
    # the paper on the counter opens Emerald's Mystery Event questionnaire: counter
    'MB_QUESTIONNAIRE': 'MB_COUNTER',
    # the poster on the back wall: Crystal's Marts have none to read
    'MB_ADVERTISING_POSTER': 'MB_NORMAL',
}


# ---- where Crystal's squares went -------------------------------------------
# Crystal: the clerk (1,3) behind the counter (2,2..3), the open aisle along
# the back shelves (rows 2-3), a shelf at (4..9,4..5), another along the right
# wall (11,4..7), open floor below (rows 6-7), the mat (2,7) (3,7).
# FireRed: the clerk (2,3) behind the counter (3,2..4), the aisle along the
# back wall (4..9,2), the floor in the middle (4..6,3..7), the shelves
# (7..8,4..6) and (10,4..6) with a lane between them (9,3..7), the open floor
# below the counter (0..2,5) (0,6), the bottom row (0..10,7), the mat (4,7).
def place(o):
    x, y = o['x'], o['y']
    mt = o['movement_type']
    if (x, y) == (1, 3):            # the clerk
        return 2, 3
    if y == 2:                      # the aisle along the back shelves
        return min(max(x + 1, 4), 9), 2
    if (x, y) == (2, 5):            # below the counter, facing it or the room
        return 2, 5
    if (x, y) == (1, 6):            # the corner left of the mat
        if mt == 'MOVEMENT_TYPE_FACE_UP':
            return 1, 7             # looking at the glass table, as Crystal's looked at the counter's end
        return 0, 6
    if y == 6 and 5 <= x <= 9:      # in front of the middle shelf: in front of FireRed's
        return x + 1, 7
    raise SystemExit('%s at (%d,%d) %s: no square for it in FireRed\'s Mart' % (o['script'], x, y, mt))


def move(m):
    for o in m['object_events']:
        o['x'], o['y'] = place(o)
    # Crystal's mat (2,7) (3,7): both on FireRed's middle square, the one that leaves
    for w in m['warp_events']:
        w['x'], w['y'] = 4, 7
    assert not m.get('coord_events') and not m.get('bg_events')


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--firered', default='../pokefirered')
    ap.add_argument('--repo', default='.')
    a = ap.parse_args()
    repo = a.repo
    ours = ff.consts(os.path.join(repo, 'include/constants/metatile_behaviors.h'))
    primary = gba.Primary(os.path.join(repo, 'data/tilesets/primary/general'))
    fr = ff.FireRed(a.firered, FR_SECONDARY)
    # pc.build draws the Centers' escalator frames and knows the Centers'
    # behaviours: a Mart has no escalator and its own furniture
    pc.ESCALATOR, pc.BEHAVIOURS = [], BEHAVIOURS
    pc.build(repo, fr, ours, primary, TILESET, CAMEL, 'CrystalMartIn', [(FR_LAYOUT, MAPS, move)],
             keep_free=[pc.SHOP_PALETTE])


if __name__ == '__main__':
    main()
