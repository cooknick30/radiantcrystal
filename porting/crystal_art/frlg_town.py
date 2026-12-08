#!/usr/bin/env python3
"""Town buildings FireRed has a room of its own for, on FireRed's floor plans.

As with the gyms, the League and the labs (frlg_gym.py, frlg_league.py,
frlg_lab.py): each room below uses FireRed's layout square for square on a
tileset built from FireRed's own metatiles (FireRed's numbers kept), and
Crystal's people, signs and doors move into the matching spots, once (a
layout that already has FireRed's width is left alone). Warp numbers stay
Crystal's; both of Crystal's exit squares stand on FireRed's one mat square
that leaves.

- Celadon's and Goldenrod's Game Corners: FireRed's Celadon Game Corner.
  Crystal's six columns of six machines are FireRed's six columns of five, one
  square to the left: the sixth machine of each column goes (none of them is a
  special one), everybody keeps his stool. Celadon's two clerks stand at
  FireRed's two clerks' spots; Goldenrod's coin, TM and Pokémon vendors share
  FireRed's one counter. FireRed's stairs down (to the hideout) lead nowhere
  here and are shut. Celadon's second poster is FireRed's poster drawn twice.
- Celadon's prize room: FireRed's. Crystal's two prize windows are two clerks
  behind FireRed's counter.
- Celadon's and Olivine's cafés: FireRed's Celadon restaurant. The cook stands
  in FireRed's kitchen behind the counter. FireRed's restaurant has no trash
  can: Celadon's LEFTOVERS lie on the plate on the counter instead.
- Goldenrod's Bike Shop: FireRed's Cerulean Bike Shop.
- The Safari Zone's main office (empty, the zone is closed): FireRed's.

rebuild.py leaves these layouts alone. Run this after changing anything here:

    python3 porting/crystal_art/frlg_town.py --firered ../pokefirered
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

# FireRed behaviours -> this game's. What FireRed's engine says by itself
# about a shelf or a sink, Crystal does not say: plain.
BEHAVIOURS = {
    'MB_NORMAL': 'MB_NORMAL', 'MB_COUNTER': 'MB_COUNTER', 'MB_SOUTH_ARROW_WARP': 'MB_SOUTH_ARROW_WARP',
    'MB_POKEMART_SHELF': 'MB_NORMAL', 'MB_KITCHEN': 'MB_NORMAL', 'MB_DRESSER': 'MB_NORMAL', 'MB_CUP': 'MB_NORMAL',
    'MB_NEATLY_LINED_UP_TOOLS': 'MB_NORMAL', 'MB_BOOKSHELF': 'MB_NORMAL', 'MB_WINDOW': 'MB_NORMAL',
    # the stairs down to FireRed's hideout: shut (game_corner_layout)
    'MB_DOWN_RIGHT_STAIR_WARP': 'MB_NORMAL',
    # the plate on the restaurant's counter is part of the counter: the cook is talked to across it
    'MB_FOOD_SMELLS_TASTY': 'MB_COUNTER',
}
ANY = 'BG_EVENT_PLAYER_FACING_ANY'


def face(d):
    return {'movement_type': 'MOVEMENT_TYPE_FACE_' + d}


def place(m, objects, warp, signs=None):
    """objects: script -> (x, y) or (x, y, changes), or a function of the
    object; signs: script -> squares (every old sign of that script goes, one
    stands on each square), None drops the script's signs."""
    for o in m['object_events']:
        spot = objects(o) if callable(objects) else objects[o['script']]
        o['x'], o['y'] = spot[0], spot[1]
        o.update(spot[2] if len(spot) > 2 else {})
    for w in m['warp_events']:
        w['x'], w['y'] = warp
    out = []
    signs = signs or {}
    left = {b.get('script') for b in m.get('bg_events', [])} - set(signs)
    assert not left, left
    for script, squares in signs.items():
        old = [b for b in m['bg_events'] if b.get('script') == script]
        assert old, script
        out += [dict(old[0], x=x, y=y, player_facing_dir=ANY) for x, y in squares or ()]
    if 'bg_events' in m:
        m['bg_events'] = out
    assert not m.get('coord_events')


# ---- Game Corners ------------------------------------------------------------------
# Crystal (20x14): machines in columns 1, 6|7, 12|13, 18, rows 6..11, stools
# beside them. FireRed (18x15): columns 0, 5|6, 11|12, 17, rows 6..10.
MACHINE_ROWS = range(6, 11)
EXIT = (9, 13)


def game_corner_layout(fr):
    lay, grid, border = fr.layout('CeladonCity_GameCorner')
    grid = [row[:] for row in grid]
    for y in (0, 1):                    # the poster, once more
        assert grid[y][13] == grid[y][12]
        grid[y][13] = grid[y][11]
    assert not grid[2][15] >> 10 & 3    # the top of the stairs down: shut
    grid[2][15] |= 1 << 10
    return lay, grid, border


def hall(o):
    """Somebody in the machine hall: one square to the left, on the same stool."""
    assert 5 <= o['y'] <= 10 and 1 <= o['x'] <= 18, (o['script'], o['x'], o['y'])
    return o['x'] - 1, o['y']


def machines(m, special=()):
    """Every machine's sign, one column to the left; the sixth row goes."""
    out = {}
    for b in m['bg_events']:
        if b['y'] in MACHINE_ROWS and 6 <= b['y']:
            if b['x'] in (1, 6, 7, 12, 13, 18):
                out.setdefault(b['script'], []).append((b['x'] - 1, b['y']))
        elif b['y'] == 11:
            assert b['script'] not in special, b
            out.setdefault(b['script'], [])
    for s in special:
        assert len(out[s]) == 1, (s, out[s])
    return out


def celadon_game_corner(m):
    desk = {'CeladonGameCornerReceptionistScript': (4, 2), 'CeladonGameCornerClerkScript': (6, 2),
            'CeladonGameCorner_CeladonGymGuideScript': (11, 3)}
    signs = machines(m, ('CeladonGameCornerSodaCanScript', 'CeladonGameCornerLighterScript',
                         'CeladonGameCornerSlotMachineScript'))
    signs.update({'CeladonGameCornerPoster2Script': [(11, 1)], 'CeladonGameCornerPoster1Script': [(13, 1)]})
    place(m, lambda o: desk.get(o['script']) or hall(o), EXIT, signs)


def goldenrod_game_corner(m):
    desk = {'GoldenrodGameCornerCoinVendorScript': (3, 2), 'GoldenrodGameCornerTMVendorScript': (5, 2),
            'GoldenrodGameCornerPrizeMonVendorScript': (7, 2),
            'GoldenrodGameCornerCooltrainerFScript': (11, 4)}       # walks about in front of the counter
    signs = machines(m, ('GoldenrodGameCornerLuckySlotsMachineScript',))
    signs['GoldenrodGameCornerLeftTheirDrinkScript'] = [(8, 3)]     # on the counter's end
    place(m, lambda o: desk.get(o['script']) or hall(o), EXIT, signs)


def prize_room(m):
    place(m, {'CeladonGameCornerPrizeRoomGentlemanScript': (2, 6),
              'CeladonGameCornerPrizeRoomPharmacistScript': (6, 7)}, (4, 8),
          {'CeladonGameCornerPrizeRoomTMVendor': None, 'CeladonGameCornerPrizeRoomPokemonVendor': None})
    # Crystal's two prize windows: two clerks behind FireRed's counter
    for script, x in (('CeladonGameCornerPrizeRoomTMVendor', 2), ('CeladonGameCornerPrizeRoomPokemonVendor', 6)):
        m['object_events'].append({
            'type': 'original', 'graphics_id': 'OBJ_EVENT_GFX_LINK_RECEPTIONIST', 'in_connection': False,
            'x': x, 'y': 2, 'elevation': 3, 'movement_type': 'MOVEMENT_TYPE_FACE_DOWN',
            'movement_range_x': 0, 'movement_range_y': 0, 'trainer_type': 'TRAINER_TYPE_NONE',
            'trainer_sight_or_berry_tree_id': '0', 'script': script, 'flag': '0'})


# ---- cafés -------------------------------------------------------------------------
# FireRed's restaurant: two tables on the left, each with two chairs above it
# (row 2, row 6) and two on its right (3,3) (3,4), (3,7) (3,8); the kitchen
# behind the counter (column 10) on the right.
def celadon_cafe(m):
    place(m, {
        'CeladonCafeChef': (11, 5),                     # behind the counter, facing it
        'CeladonCafeTeacher': (3, 3),                   # right of the upper table, as in Crystal
        'CeladonCafeFisher1': (3, 7),                   # right of the lower table
        'CeladonCafeFisher3': (1, 2, face('DOWN')),     # at the upper table: FireRed's chairs are above it
        'CeladonCafeFisher2': (1, 6, face('DOWN')),     # at the lower table
    }, (6, 9), {'EatathonContestPoster': [(4, 1), (5, 1)],
                'CeladonCafeTrashcan': [(10, 4)]})      # the plate on the counter


def olivine_cafe(m):
    place(m, {
        'OlivineCafeStrengthSailorScript': (3, 3),      # right of the upper table
        'OlivineCafeFishingGuruScript': (11, 4),        # in the kitchen, along the counter (talked to across it)
        'OlivineCafeSailorScript': (6, 7),              # on the floor, looking up
    }, (6, 9))


# ---- the rest ----------------------------------------------------------------------
def bike_shop(m):
    place(m, {'GoldenrodBikeShopClerkScript': (9, 3)}, (5, 8),      # FireRed's clerk's spot
          {'GoldenrodBikeShopBicycle': [(4, 3), (4, 4), (4, 5), (2, 3), (1, 4), (2, 5), (2, 7), (2, 8)]})


def safari_office(m):
    place(m, {}, (6, 9))


#          tileset, FireRed secondary, [(FireRed layout, map folder, mover, layout maker)]
ROOMS = [
    ('game_corner', 'game_corner', [
        ('CeladonCity_GameCorner', 'CeladonGameCorner', celadon_game_corner, game_corner_layout),
        ('CeladonCity_GameCorner', 'GoldenrodCity_GameCorner', goldenrod_game_corner, game_corner_layout)]),
    # (a tileset of its own: both rooms' colours do not fit one)
    ('prize_room', 'game_corner', [
        ('CeladonCity_GameCorner_PrizeRoom', 'CeladonGameCornerPrizeRoom', prize_room, None)]),
    ('restaurant', 'restaurant_hotel', [
        ('CeladonCity_Restaurant', 'CeladonCafe', celadon_cafe, None),
        ('CeladonCity_Restaurant', 'OlivineCafe', olivine_cafe, None)]),
    ('bike_shop', 'bike_shop', [('CeruleanCity_BikeShop', 'GoldenrodCity_BikeShop', bike_shop, None)]),
    ('safari_office', 'safari_zone_building', [
        ('FuchsiaCity_SafariZone_Office', 'SafariZoneMainOffice', safari_office, None)]),
]


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--firered', default='../pokefirered')
    ap.add_argument('--repo', default='.')
    a = ap.parse_args()
    repo = a.repo
    ours = ff.consts(os.path.join(repo, 'include/constants/metatile_behaviors.h'))
    primary = gba.Primary(os.path.join(repo, 'data/tilesets/primary/general'))
    # pc.build draws the Centers' escalator frames and knows the Centers' behaviours
    pc.ESCALATOR, pc.BEHAVIOURS = [], BEHAVIOURS
    after = 'FrlgLab'
    for name, secondary, rooms in ROOMS:
        fr = ff.FireRed(a.firered, secondary)
        plain = ff.FireRed(a.firered, secondary)
        made = {layout: make for layout, _, _, make in rooms if make}
        fr.layout = lambda n, made=made, plain=plain: made[n](plain) if n in made else plain.layout(n)
        camel = 'Frlg' + ''.join(w.capitalize() for w in name.split('_'))
        pc.build(repo, fr, ours, primary, 'frlg_' + name, camel, after,
                 [(layout, [folder], move) for layout, folder, move, _ in rooms], pack_tries=400,
                 tight=name == 'game_corner')     # (the usual packer merges 17 colours there)
        after = camel


if __name__ == '__main__':
    main()
