#!/usr/bin/env python3
"""Route gates on FireRed's own floor plans.

Crystal's gates are 10x8 rooms with the exits on the map's edge. FireRed's
(its SaffronCity_EastWestEntrance and SaffronCity_NorthSouthEntrance layouts)
have two-square walls, windows, potted plants, a carpet and the long counters
the guard stands behind. As with the Centers and Marts (frlg_pokecenter.py,
frlg_mart.py), every gate uses FireRed's layout square for square on a
tileset built from FireRed's own metatiles (data/tilesets/secondary/frlg_gate,
FireRed's numbers kept):

- gates crossed left to right: FireRed's east-west gate (13x9)
- gates crossed top to bottom: FireRed's north-south gate (9x11)
- the two Underground Path entrances: FireRed's UndergroundPath_Entrance
- the Victory Road gate: FireRed's Route22_NorthEntrance (its League gate),
  with the two lower statues giving way to the mats for Route 28 and Route 22,
  which Crystal's gate has and FireRed's does not: victory_road_layout()

Crystal's guards and travellers move into the matching spots, once (a layout
that already has FireRed's width is left alone). Warp numbers stay Crystal's.
Crystal's exits are two squares wide and FireRed's one, so both of a side's
warps sit on FireRed's one mat square, as the Marts' do.

Scenes that walk somebody (the Route 43 toll, the restless forest, the
badge check, the bicycle checks) are redrawn by hand in each map's scripts.

The two National Park gates are FireRed's rooms as well: park_east_west() and
park_north_south() place the Bug-Catching Contest's officers and the ten
contestants who wait for the results; the walks of its scenes are in the two
maps' scripts and in data/scripts (the contest ends on Route 36's park mat).

rebuild.py leaves these layouts alone. Run this after changing anything here:

    python3 porting/crystal_art/frlg_gate.py --firered ../pokefirered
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

TILESET = 'frlg_gate'
CAMEL = 'FrlgGate'
FR_SECONDARY = 'generic_building_2'
FR_EAST_WEST = 'SaffronCity_EastWestEntrance'
FR_NORTH_SOUTH = 'SaffronCity_NorthSouthEntrance'
FR_UNDERGROUND = 'UndergroundPath_Entrance'
FR_LEAGUE = 'Route22_NorthEntrance'
VICTORY_ROAD = 'VictoryRoadGate (made here)'

# crossed left to right
EAST_WEST = [
    'Route15FuchsiaGate', 'Route16Gate', 'Route17Route18Gate', 'Route31_Gatehouse', 'Route32_Gatehouse',
    'Route34_IlexEastGatehouse', 'Route38EcruteakGate', 'Route42EcruteakGate', 'Route7SaffronGate',
    'Route8SaffronGate',
]
# crossed top to bottom
NORTH_SOUTH = [
    'Route19FuchsiaGate', 'Route29Route46Gate', 'Route2Gate', 'Route34_IlexNorthGatehouse',
    'Route35_GoldenrodGatehouse', 'Route36_RuinsOfAlphGatehouse', 'Route40BattleTowerGate', 'Route43Gate',
    'Route43MahoganyGate', 'Route5SaffronGate', 'Route6SaffronGate', 'SafariZoneFuchsiaGateBeta',
]
UNDERGROUND = ['Route5UndergroundPathEntrance', 'Route6UndergroundPathEntrance']

# FireRed behaviours -> this game's
BEHAVIOURS = {
    'MB_NORMAL': 'MB_NORMAL', 'MB_COUNTER': 'MB_COUNTER',
    'MB_SOUTH_ARROW_WARP': 'MB_SOUTH_ARROW_WARP', 'MB_EAST_ARROW_WARP': 'MB_EAST_ARROW_WARP',
    'MB_WEST_ARROW_WARP': 'MB_WEST_ARROW_WARP',
    'MB_PORTHOLE': 'MB_NORMAL',                         # the windows say nothing in Crystal
    'MB_CAVE_DOOR': 'MB_NON_ANIMATED_DOOR',             # the door in the back wall
    'MB_DOWN_LEFT_STAIR_WARP': 'MB_STAIRCASE_DOWN_WEST',    # down to the Underground Path
}


def fail(o, room):
    raise SystemExit('%s at (%d,%d) %s: no square for it in FireRed\'s %s'
                     % (o['script'], o['x'], o['y'], o['movement_type'], room))


# ---- gates crossed left to right ---------------------------------------------
# Crystal: the guard (5,2) inside a counter open to the back wall, the walkway
# on rows 4-5 between the mats (0,4) (0,5) and (9,4) (9,5), open corners left
# and right of the counter (rows 1-3) and below the walkway (rows 6-7).
# FireRed: the guard (6,2) behind the long counter (2..10,3), the floor on
# rows 4-6 between the mats (1,5) and (11,5), a second counter (2..10,7), and
# a pocket of floor at each end of the guard's counter, (1,3) and (11,3), and
# the lane behind the second counter (2..10,8).
def east_west_object(o):
    x, y = o['x'], o['y']
    if (x, y) == (5, 2):                # the guard
        return 6, 2
    if y <= 3:                          # the corner left or right of the guard's counter
        o['movement_range_x'] = o['movement_range_y'] = 0      # a pocket: nobody paces into the mat's way
        return (1, 3) if x <= 4 else (11, 3)
    if y >= 6:                          # the corner below the walkway: behind the lower counter
        o['movement_range_x'] = o['movement_range_y'] = 0      # (FireRed's lower pockets hold the plants)
        return (3, 8) if x <= 4 else (9, 8)
    fail(o, 'east-west gate')


def east_west(m):
    for o in m['object_events']:
        o['x'], o['y'] = east_west_object(o)
    for w in m['warp_events']:
        assert w['x'] in (0, 9) and w['y'] in (4, 5)
        w['x'], w['y'] = (1 if w['x'] == 0 else 11), 5
    # the bicycle checks' line across the walkway (5,4) (5,5): in front of the
    # guard, across FireRed's three rows
    events = m.get('coord_events', [])
    if events:
        assert all(e['x'] == 5 and e['y'] in (4, 5) for e in events)
        m['coord_events'] = [dict(events[0], x=6, y=y) for y in (4, 5, 6)]
    assert not m.get('bg_events')


# ---- gates crossed top to bottom ---------------------------------------------
# Crystal: the door mats (4,0) (5,0) and (4,7) (5,7), the guard (0,4) behind
# the left counter, another counter on the right (somebody behind it at (9,y)),
# the walkway x=2..7 between them.
# FireRed: the door (4,1), the mat (4,9), the carpet's lane x=3..5 between two
# long counters (2,2..9) and (6,2..9), the guard behind the left one at (1,5),
# room behind the right one at (7,2..9).
def north_south_object(o):
    x, y = o['x'], o['y']
    if x == 0:                          # the guard behind the left counter
        return 1, y + 1
    if x == 9:                          # behind the right counter
        return 7, y + 1
    if y == 7:                          # on Crystal's mat: beside FireRed's (see the map's scripts)
        return (3 if x == 4 else 5), 9
    if 2 <= x <= 7 and 1 <= y <= 6:     # the walkway: the lane, same side, same way down
        return (3 if x <= 3 else 4 if x <= 5 else 5), y + 1
    fail(o, 'north-south gate')


def north_south(m):
    for o in m['object_events']:
        o['x'], o['y'] = north_south_object(o)
    for w in m['warp_events']:
        assert w['x'] in (4, 5) and w['y'] in (0, 7)
        w['x'], w['y'] = 4, (1 if w['y'] == 0 else 9)
    for e in m.get('coord_events', []):
        # the square beside the woman on Crystal's mat (4,7): FireRed's mat
        assert (e['x'], e['y']) == (4, 7)
        e['x'], e['y'] = 4, 9
    assert not m.get('bg_events')


# ---- the Underground Path's entrances ------------------------------------------
# Crystal: the mat (3,7) (4,7), the stairs down (4,3), open floor around them.
# FireRed: the mat (6,8), the stairs (7,4), stepped onto from their right.
def underground(m):
    for o in m['object_events']:
        if (o['x'], o['y']) != (2, 2):
            fail(o, 'Underground Path entrance')
        o['x'], o['y'] = 4, 7           # the open floor left of the stairs
    for w in m['warp_events']:
        w['x'], w['y'] = {(3, 7): (6, 8), (4, 7): (6, 8), (4, 3): (7, 4)}[(w['x'], w['y'])]
    assert not m.get('coord_events') and not m.get('bg_events')


# ---- the Victory Road gate -------------------------------------------------------
# Crystal: a cross. Its south arm comes in from Route 26 past the guard (8,11),
# who checks badges on (10,11); the north arm leaves for Victory Road; a mat
# at the end of the west arm leads to Route 28 and one at the end of the east
# arm to Route 22, each arm blocked by a black belt until late in the game.
# FireRed's League gate: the door to the north (7,1) with the guard beside the
# one square in front of it (7,2), the mat to the south (7,10), six statues.
# Here the two lower statues give way to Crystal's two side mats, (4,10) and
# (10,10), and each black belt stands on his.
def victory_road_layout(fr):
    lay, grid, border = fr.layout(FR_LEAGUE)
    grid = [row[:] for row in grid]
    floor = grid[8][2]
    assert floor & 0x3FF == 0x281 and not floor & 0xC00
    for x0 in (3, 9):
        for x in range(x0, x0 + 3):
            grid[8][x] = grid[9][x] = floor             # the statue and its plinth
            grid[10][x] = grid[10][x - x0 + 6]          # the mat
            grid[11][x] = grid[11][x - x0 + 6]          # its door frame
    return lay, grid, border


VICTORY_ROAD_OBJECTS = {     # by script: square, facing
    # beside the square in front of the door, facing it (as Crystal's faces his walkway)
    'VictoryRoadGateOfficerScript': (6, 2, 'MOVEMENT_TYPE_FACE_RIGHT'),
    'VictoryRoadGateLeftBlackBeltScript': (4, 10, 'MOVEMENT_TYPE_FACE_RIGHT'),      # on Route 28's mat
    'VictoryRoadGateRightBlackBeltScript': (10, 10, 'MOVEMENT_TYPE_FACE_LEFT'),     # on Route 22's mat
}
VICTORY_ROAD_WARPS = {'MAP_ROUTE_22': (10, 10), 'MAP_ROUTE_26': (7, 10), 'MAP_VICTORY_ROAD': (7, 1),
                      'MAP_ROUTE_28': (4, 10)}


def victory_road(m):
    for o in m['object_events']:
        o['x'], o['y'], o['movement_type'] = VICTORY_ROAD_OBJECTS[o['script']]
    for w in m['warp_events']:
        w['x'], w['y'] = VICTORY_ROAD_WARPS[w['dest_map']]
    (check,) = m['coord_events']
    check['x'], check['y'] = 7, 2       # the square in front of the door


# ---- the National Park's two gates ------------------------------------------------
# Route 36's (crossed left to right). Crystal: the park's mats (0,4) (0,5) with
# the contest day's officer above them (0,3), the everyday officer inside the
# counter (3,2) (he also reads out the results), the ten contestants in rows
# 5-7 looking up at him, the walkway (row 4) free in front of them, the
# contest's notice on the back wall (6,0).
# FireRed: the park's mat (1,5) with the contest day's officer above it (1,4),
# the everyday officer in the guard's place (6,2), the contestants on rows 5-6
# in front of his counter, row 4 free between them and the counter (the way
# from mat to mat, and where the officer is spoken to), the notice on the
# counter two squares from him (9,3): FireRed's back wall is behind the counter.
# The player joins the contestants on (2,6): the contest sets him down on the
# park's mat (1,5), and both of Crystal's walks from there end on that square.
PARK_36 = 'Route36_NationalParkGatehouse'
PARK_36_OBJECTS = {     # by script: square, facing
    'Route36NationalParkGate_Route36OfficerScriptContest': (1, 4),
    'Route36NationalParkGateOfficerScript': (6, 2),
    'Route36NationalParkGate_BugCatchingContestant1BScript': (3, 5),
    'Route36NationalParkGate_BugCatchingContestant2BScript': (5, 5),
    'Route36NationalParkGate_BugCatchingContestant3BScript': (3, 6),
    'Route36NationalParkGate_BugCatchingContestant4BScript': (7, 5),
    'Route36NationalParkGate_BugCatchingContestant5BScript': (9, 5),
    'Route36NationalParkGate_BugCatchingContestant6BScript': (6, 6),
    'Route36NationalParkGate_BugCatchingContestant7BScript': (4, 6),
    'Route36NationalParkGate_BugCatchingContestant8BScript': (9, 6),
    'Route36NationalParkGate_BugCatchingContestant9BScript': (10, 6),
    'Route36NationalParkGate_BugCatchingContestant10BScript': (7, 6),
}


def park_east_west(m):
    assert len(m['object_events']) == len(PARK_36_OBJECTS)
    for o in m['object_events']:
        o['x'], o['y'] = PARK_36_OBJECTS[o['script']]
    for w in m['warp_events']:
        assert w['x'] in (0, 9) and w['y'] in (4, 5)
        w['x'], w['y'] = (1 if w['x'] == 0 else 11), 5
    (sign,) = m['bg_events']
    assert (sign['x'], sign['y']) == (6, 0)
    sign['x'], sign['y'] = 9, 3
    assert not m.get('coord_events')


# Route 35's (crossed top to bottom). Crystal: the park's mats (3,0) (4,0) with
# the contest day's officer beside the square below them (2,1), the everyday
# officer behind the left counter (0,3), a boy pacing on the floor (6,5), the
# contest's notice on the back wall right of the mats (5,0).
# FireRed: the park's door (4,1), with the contest day's officer beside the
# square below it (3,2): Crystal's walks to and from the mats fit the door
# unchanged (a contestant who comes back early is met in the doorway and
# steps down beside the officer); the everyday officer behind
# the left counter (1,4); the boy in the lane; the notice on the back wall
# right of the door (5,1).
PARK_35 = 'Route35_NationalParkGatehouse'
PARK_35_OBJECTS = {
    'Route35NationalParkGate_Route35OfficerScriptContest': (3, 2),
    'Route35NationalParkGateYoungsterScript': (5, 6),
    'Route35NationalParkGateOfficerScript': (1, 4),
}


def park_north_south(m):
    assert len(m['object_events']) == len(PARK_35_OBJECTS)
    for o in m['object_events']:
        o['x'], o['y'] = PARK_35_OBJECTS[o['script']]
    for w in m['warp_events']:
        assert w['x'] in (3, 4) and w['y'] in (0, 7)
        w['x'], w['y'] = 4, (1 if w['y'] == 0 else 9)
    (sign,) = m['bg_events']
    assert (sign['x'], sign['y']) == (5, 0)
    sign['x'], sign['y'] = 5, 1
    assert not m.get('coord_events')


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--firered', default='../pokefirered')
    ap.add_argument('--repo', default='.')
    a = ap.parse_args()
    repo = a.repo
    ours = ff.consts(os.path.join(repo, 'include/constants/metatile_behaviors.h'))
    primary = gba.Primary(os.path.join(repo, 'data/tilesets/primary/general'))
    fr = ff.FireRed(a.firered, FR_SECONDARY)
    layout = fr.layout
    fr.layout = lambda name: victory_road_layout(fr_plain) if name == VICTORY_ROAD else layout(name)
    fr_plain = ff.FireRed(a.firered, FR_SECONDARY)
    # pc.build draws the Centers' escalator frames and knows the Centers' behaviours
    pc.ESCALATOR, pc.BEHAVIOURS = [], BEHAVIOURS
    pc.build(repo, fr, ours, primary, TILESET, CAMEL, 'CrystalGateIn',
             [(FR_EAST_WEST, EAST_WEST, east_west), (FR_NORTH_SOUTH, NORTH_SOUTH, north_south),
              (FR_UNDERGROUND, UNDERGROUND, underground), (VICTORY_ROAD, ['VictoryRoadGate'], victory_road),
              (FR_EAST_WEST, [PARK_36], park_east_west), (FR_NORTH_SOUTH, [PARK_35], park_north_south)])


if __name__ == '__main__':
    main()
