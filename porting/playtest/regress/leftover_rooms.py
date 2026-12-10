"""The rooms whose last Crystal-drawn squares got GBA art (house.py,
elite_four_room.py, tower.py): each is entered, saved in and continued, and
every square that is solid in the map data stops the player's neighbour walk.

    python3 porting/playtest/regress/leftover_rooms.py
    EMU_HOST=hr VBAM_CORE=.deps/vbam/vbam_libretro.so python3 porting/playtest/regress/leftover_rooms.py
"""
import sys, os
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(HERE)); sys.path.insert(0, HERE)
from kanto import *
from rival_name import save_continue

# map, a free square to stand on, a solid square beside it (dx, dy)
ROOMS = [
    ('MAP_GOLDENROD_UNDERGROUND_SWITCH_ROOM_ENTRANCES', (4, 27), (-1, 0)),   # potted tree's side
    ('MAP_GOLDENROD_UNDERGROUND_SWITCH_ROOM_ENTRANCES', (19, 26), (-1, 0)),  # stone block
    ('MAP_TRAINER_HOUSE_1F', (2, 5), (1, 0)),                                # big table
    ('MAP_TRAINER_HOUSE_1F', (2, 11), (-1, 0)),                              # counter
    ('MAP_POKEMON_FAN_CLUB', (4, 6), (0, -1)),
    ('MAP_SAFARI_ZONE_WARDENS_HOME', (4, 6), (0, -1)),
    ('MAP_GOLDENROD_CITY_FLOWER_SHOP', (4, 5), (0, -1)),                     # mat, counter above
    ('MAP_MR_FUJIS_HOUSE', (8, 2), (0, -1)),
    ('MAP_SOUL_HOUSE', (4, 2), (-1, 0)),
    ('MAP_TIN_TOWER_ROOF', (8, 6), (-1, 0)),
    ('MAP_DANCE_THEATER', (7, 11), (0, 0)),
]
KEY = {(1, 0): 'RIGHT', (-1, 0): 'LEFT', (0, -1): 'UP', (0, 1): 'DOWN'}
bad = []


def check(what, ok, detail=''):
    print('%s %s %s' % ('ok  ' if ok else 'FAIL', what, detail), flush=True)
    if not ok:
        bad.append(what)


def main():
    e = Emu()
    for mapc, (x, y), d in ROOMS:
        e.ls(OW_STATE); e.f(5)
        warp(e, mapc, x, y)
        check('%s: arrives at %d,%d' % (mapc, x, y), map_name(e) == mapc and pos(e) == (x, y), (map_name(e), pos(e)))
        if d != (0, 0):
            for _ in range(3):
                e.f(16, KEY[d])
            e.f(20)
            check('%s: the square %s of %d,%d is solid' % (mapc, KEY[d].lower(), x, y), pos(e) == (x, y), pos(e))
        ok = save_continue(e)
        check('%s: save + continue' % mapc, ok and map_name(e) == mapc and pos(e) == (x, y), (map_name(e), pos(e)))
    print('%d failures' % len(bad))
    sys.exit(1 if bad else 0)


if __name__ == '__main__':
    main()
