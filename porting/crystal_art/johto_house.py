#!/usr/bin/env python3
"""Nine old Johto rooms on Emerald's and FireRed's rooms.

Crystal draws them with its traditional house art (tatami, paper walls).
Emerald has rooms of the same kind, and each takes one of them, square for
square (emerald_floors.py, frlg_floors.py), on a tileset of that room's own
metatiles. Crystal's people, signs and doors move into the matching spots,
once (a layout that already has the new width is left alone). Warp numbers
stay Crystal's.

- Violet City's two houses, Ecruteak's two houses: Emerald's Tunnelers' Rest
  House (Route 116), the tatami room with low tables and cushions.
- Kurt's house: Emerald's two-room house (Wanda's, Verdanturf). The room
  with the bed is the workshop.
- Mahogany Mart 1F and the Mt. Moon gift shop: Emerald's Herb Shop
  (Lavaridge). The hidden stairs of the Mahogany Mart are the stairway of
  Emerald's Department Store (the same tileset): it takes the place of the
  three shelves on the back wall (the map's scripts draw it).
- Route 39's barn: FireRed's Day Care (Route 5); MooMoo lies in the grass
  pen. The Day Care's PC goes.
- Dance Theater: Emerald's Battle Arena, the battle room. The tatami arena
  is the stage; the Kimono Girls dance along its front edge and are spoken
  to from the floor below. Three rows of the room's stone floor and the
  Arena lobby's door mat are added below for the audience.

The scenes' walks are redrawn by hand in the maps' scripts.
rebuild.py leaves these layouts alone. Run this after changing anything here:

    python3 porting/crystal_art/johto_house.py --firered ../pokefirered --emerald ../pokeemerald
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
import emerald_floors as ef  # noqa: E402
import frlg_facility as fac  # noqa: E402
from frlg_facility import place, face  # noqa: E402

SOLID = 1 << 10
PLAIN = ('MB_SHOP_SHELF', 'MB_PICTURE_BOOK_SHELF', 'MB_PORTHOLE', 'MB_TELEVISION', 'MB_ANIMATED_DOOR')
BEHAVIOURS = dict(fac.BEHAVIOURS, **{n: 'MB_NORMAL' for n in PLAIN})
BEHAVIOURS['MB_IMPASSABLE_SOUTH_AND_NORTH'] = 'MB_IMPASSABLE_SOUTH_AND_NORTH'


def moving(kind):
    return {'movement_type': 'MOVEMENT_TYPE_' + kind}


# ---- the tatami room (Emerald's Tunnelers' Rest House) ----------------------------------
# two low tables (1..2,4..5) and (7..8,4..5) with cushions beside them: (0,4)
# and (3,5) at the left table, (6,5), (9,4) and (9,5) at the right one;
# a chest (1..2,1) and a cupboard (7..8,1) on the back wall; the door mat (4,8) (5,8)
RADIO = [(7, 1), (8, 1)]        # (Crystal's radio stands on the back wall: the cupboard takes its sign)
TATAMI_DOOR = [(4, 8), (5, 8)]


def nickname_house(m):          # VioletCity_House1
    place(m, {
        'VioletNicknameSpeechHouseTeacherScript': (0, 4, face('RIGHT')),       # on the cushion at the left table
        'VioletNicknameSpeechHouseLassScript': (6, 5, face('RIGHT')),          # on the cushion at the right table
        'VioletNicknameSpeechHouseBirdScript': (5, 2),                         # hops along the back wall
    }, TATAMI_DOOR)


def kyles_house(m):             # VioletCity_House2
    place(m, {
        'VioletKylesHousePokefanMScript': (0, 4),
        'VioletKylesHouse_Kyle': (5, 4),                                                        # walks up and down between the tables
    }, TATAMI_DOOR)


def itemfinder_house(m):
    place(m, {
        'EcruteakItemfinderHouse_EcruteakItemfinderGuy': (0, 4, face('RIGHT')),
        'EcruteakItemfinderHouse_EcruteakHistoryBook': (2, 4),                                         # the book lies on his table
    }, TATAMI_DOOR, {'EcruteakItemfinderHouse_ItemFinderHouseRadio': RADIO})


def lugia_house(m):
    place(m, {
        'EcruteakLugiaSpeechHouseGrampsScript': (0, 4),
        'EcruteakLugiaSpeechHouseYoungsterScript': (3, 5),                     # across the table from him, facing left
    }, TATAMI_DOOR, {'EcruteakLugiaSpeechHouse_LugiaSpeechHouseRadio': RADIO})


def kurts_house(m):
    # Emerald's two-room house: the living room on the left, the room behind
    # the partition (x 13..16) is the workshop
    place(m, {
        'KurtsHouse_Kurt1': (7, 2),                                # in line with the door (7,7): he runs straight out
        'KurtsHouse_KurtsGranddaughter1': (9, 4),
        'KurtsHouseSlowpoke': (10, 4),
        'KurtsHouse_Kurt2': (13, 2),                               # at the shelf in the workshop, his back to the room
        'KurtsHouse_KurtsGranddaughter2': (13, 4, face('UP')),     # watching him work
    }, [(7, 7), (8, 7)], {
        'KurtsHouseBookshelf': [(10, 1), (11, 1)],
        'KurtsHouseCelebiStatue': [(3, 1)],             # on the chest of drawers
        'KurtsHouseOakPhoto': [(2, 1)],                 # stuck on the fridge
        'KurtsHouseRadio': [(13, 1)],                   # on the workshop's shelf
    })


# ---- the shop (Emerald's Herb Shop) -------------------------------------------------------
# the counter (0..4,3) with its till (5,2); the clerk's side is (0..4,2);
# shelves on the right wall (10,3..5) and on the back wall (0..1) (7..9)
SHOP_DOOR = [(3, 7), (4, 7)]
# Emerald's Department Store stairway, raw secondary metatiles: the wall left
# of it, the stairs down, the wall right of it; top and bottom halves
STAIRS = (0x10D, 0x107, 0x109, 0x051, 0x10E, 0x10F)
STAIRS_AT = 8                   # the middle one of the three shelves (7..9, 0..1)


def mahogany_mart(m):
    pharmacist, black_belt, lance, dragonite, granny = m['object_events']
    assert 'LANCE' in lance['graphics_id'] and 'DRAGONITE' in dragonite['graphics_id']
    pharmacist.update(x=7, y=2)                                    # in front of the shelves that hide the stairs
    black_belt.update(x=1, y=5)
    lance.update(x=4, y=5)                                         # the two face the black belt, as in Crystal
    dragonite.update(x=3, y=5)
    granny.update(x=4, y=2)                                        # behind the till, spoken to over it from (6,2)
    for w, at in zip(m['warp_events'], SHOP_DOOR + [(STAIRS_AT, 1)]):
        w['x'], w['y'] = at


def gift_shop(m):
    clerk_morning, clerk_day, lass_morning, lass_day = m['object_events']
    clerk_morning.update(x=2, y=2)                                 # behind the counter
    clerk_day.update(x=4, y=2)                                     # behind the till, facing right
    lass_morning.update(x=2, y=5)
    lass_day.update(x=7, y=4)
    for w, at in zip(m['warp_events'], SHOP_DOOR):
        w['x'], w['y'] = at


# ---- the barn (FireRed's Day Care) ----------------------------------------------------------
def barn_layout(fr):
    lay, grid, border = fr.layout('Route5_PokemonDayCare')
    grid = [row[:] for row in grid]
    for y in (0, 1, 2):             # the PC (10,0..1) and its shadow: the wall and floor beside it
        assert grid[y][10] != grid[y][9]
        grid[y][10] = grid[y][9]
    return lay, grid, border


def barn(m):
    place(m, {
        'Route39Barn_MoomooScript': (2, 2),                                    # in the grass pen
        'Route39BarnTwin1Script': (1, 2),                          # either side of her, as in Crystal
        'Route39BarnTwin2Script': (3, 2),
    }, (4, 7))


# ---- the Dance Theater (Emerald's Battle Arena battle room) ---------------------------------
STAGE_FRONT = 8                 # the arena's last row; the floor below it is row 9
PANELS = (4, 11)
THEATER_ROWS = 14


def theater_layout(em):
    lay, grid, border = em.layout('BattleFrontier_BattleArenaBattleRoom')
    _, lobby, _ = em.layout('BattleFrontier_BattleArenaLobby')
    assert lay['height'] == 11 and len(set(grid[10])) == 1
    grid = [row[:] for row in grid]
    for y in range(3, STAGE_FRONT):                 # the stage and the walkways beside it: nobody walks up
        grid[y] = [v | SOLID for v in grid[y]]
    for x in range(4, 12):
        grid[STAGE_FRONT][x] |= SOLID
    for x in PANELS:                                # the fittings at the stage's front corners (the signs)
        grid[STAGE_FRONT + 1][x] |= SOLID
    while len(grid) < THEATER_ROWS:
        grid.append(grid[10][:])
    assert lobby[12][7] & 0x3FF != lobby[12][5] & 0x3FF and lobby[12][5] & 0x3FF == grid[10][0] & 0x3FF
    grid[-1][6:9] = lobby[12][6:9]                  # the lobby's door mat, its arrow on (7,13)
    return dict(lay, height=len(grid)), grid, border


def dance_theater(m):
    place(m, {
        # the five dance in a line along the stage's front edge
        'DanceTheater_TrainerKimonoGirlNaoko': (5, STAGE_FRONT),
        'DanceTheater_TrainerKimonoGirlSayo': (6, STAGE_FRONT),
        'DanceTheater_TrainerKimonoGirlZuki': (7, STAGE_FRONT),
        'DanceTheater_TrainerKimonoGirlKuni': (8, STAGE_FRONT),
        'DanceTheater_TrainerKimonoGirlMiki': (9, STAGE_FRONT),
        'DanceTheaterGrannyScript': (2, 10),                       # the audience, on the floor below
        'DanceTheaterRhydon': (4, 11),
        'DanceTheaterSurfGuy': (5, 12),
        'DanceTheaterCooltrainerMScript': (12, 11),
    }, (7, 13), {'DanceTheaterFancyPanel': [(x, STAGE_FRONT + 1) for x in PANELS]})


#          tileset, reader, pc.build options, [(layout, map folder, mover, layout maker)]
ROOMS = [
    ('emerald_tatami_house', ('em', 'generic_building', 'building'), {}, [
        ('Route116_TunnelersRestHouse', 'VioletCity_House1', nickname_house, None),
        ('Route116_TunnelersRestHouse', 'VioletCity_House2', kyles_house, None),
        ('Route116_TunnelersRestHouse', 'EcruteakItemfinderHouse', itemfinder_house, None),
        ('Route116_TunnelersRestHouse', 'EcruteakLugiaSpeechHouse', lugia_house, None),
        ('VerdanturfTown_WandasHouse', 'AzaleaTown_KurtsHouse', kurts_house, None)]),
    # (both shops sell: the buy menu loads its own colours over palette 11)
    ('emerald_herb_shop', ('em', 'shop', 'building'), {'keep_free': [pc.SHOP_PALETTE], 'stairs': True}, [
        ('LavaridgeTown_HerbShop', 'MahoganyMart1F', mahogany_mart, None),
        ('LavaridgeTown_HerbShop', 'MountMoonGiftShop', gift_shop, None)]),
    ('frlg_day_care', ('fr', 'fan_club_daycare'), {}, [('Route5_PokemonDayCare', 'Route39Barn', barn, barn_layout)]),
    ('emerald_arena', ('em', 'battle_arena', 'building'), {}, [
        ('BattleFrontier_BattleArenaBattleRoom', 'DanceTheater', dance_theater, theater_layout)]),
]


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--firered', default='../pokefirered')
    ap.add_argument('--emerald', default='../pokeemerald')
    ap.add_argument('--repo', default='.')
    a = ap.parse_args()
    repo = a.repo
    ours = ff.consts(os.path.join(repo, 'include/constants/metatile_behaviors.h'))
    primary = gba.Primary(os.path.join(repo, 'data/tilesets/primary/general'))
    pc.ESCALATOR, pc.BEHAVIOURS = [], BEHAVIOURS
    after = 'EmeraldSpaceCenter'
    for name, source, options, rooms in ROOMS:
        options = dict(options)
        fr = ff.FireRed(a.firered, source[1]) if source[0] == 'fr' else ef.Emerald(a.emerald, source[1], source[2])
        also = []
        if options.pop('stairs', False):
            also = [fr.number(k) for k in STAIRS]           # the first numbers: the scripts name them
            assert also == list(range(ff.NPM, ff.NPM + len(STAIRS)))
        made = {layout: make for layout, _, _, make in rooms if make}
        plain = argparse.Namespace(layout=fr.layout)
        fr.layout = lambda n, made=made, plain=plain: made[n](plain) if n in made else plain.layout(n)
        camel = ''.join(w.capitalize() for w in name.split('_'))
        by_layout = {}
        for layout, folder, move, _ in rooms:
            by_layout.setdefault(layout, []).append((folder, move))
        entries = []
        for layout, users in by_layout.items():
            _, grid, border = fr.layout(layout)
            assert max(v & 0x3FF for row in grid + border for v in row) < pc.EXTRA, layout
            for folder, move in users:                      # (one mover per map)
                entries.append((layout, [folder], move))
        pc.build(repo, fr, ours, primary, name, camel, after, entries, also=also, pack_tries=400, **options)
        after = camel


if __name__ == '__main__':
    main()
