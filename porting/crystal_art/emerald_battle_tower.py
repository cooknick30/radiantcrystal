#!/usr/bin/env python3
"""The Battle Tower's inside on Emerald's Battle Tower rooms.

FireRed has no Battle Tower. Emerald's is the same building: a lobby with
the receptionist in front of the way to the elevator, the elevator, a
corridor of battle rooms, the battle room. Each of Crystal's four rooms uses
Emerald's layout square for square (emerald_floors.py) on one tileset built
from Emerald's own metatiles (data/tilesets/secondary/emerald_battle_tower),
and Crystal's people, signs and doors move into the matching spots, once (a
layout that already has Emerald's width is left alone). Warp numbers stay
Crystal's.

- Lobby: the receptionist stands in the first of Emerald's four passages,
  the door to the elevator behind her; the rules are Emerald's board on the
  back wall. The other three passages end at doors that stay shut. Emerald's
  PC is left out (Crystal's lobby has none).
- Corridor: Emerald's has two battle room doors where Crystal's has five:
  levels 10 to 40 use the near one, 50 to 100 the far one. The player comes
  out of the elevator's door in the middle.
- The walks (to the elevator, in and out of it, to the room, in the room)
  are redrawn by hand in the maps' scripts.

rebuild.py leaves these layouts alone. Run this after changing anything here:

    python3 porting/crystal_art/emerald_battle_tower.py --emerald ../pokeemerald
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

TILESET = 'emerald_battle_tower'
CAMEL = 'EmeraldBattleTower'
# Emerald's corridor door, open (its scripts draw it over the shut door):
# the first two numbers handed out, see include/constants/metatile_labels.h
OPEN_DOOR = (0x207 - ef.E_NPM, 0x20F - ef.E_NPM)

# Emerald behaviours -> this game's
BEHAVIOURS = {
    'MB_NORMAL': 'MB_NORMAL', 'MB_COUNTER': 'MB_COUNTER', 'MB_SOUTH_ARROW_WARP': 'MB_SOUTH_ARROW_WARP',
    'MB_NON_ANIMATED_DOOR': 'MB_NON_ANIMATED_DOOR',
    # (a door's animation is found by its metatile number: these have none here)
    'MB_ANIMATED_DOOR': 'MB_NON_ANIMATED_DOOR',
}
ANY = 'BG_EVENT_PLAYER_FACING_ANY'


def lobby(m):
    spots = {
        'BattleTower1FReceptionistScript': (6, 5),      # in the passage to the elevator's door
        'BattleTower1FYoungsterScript': (22, 9),        # the bottom right corner, facing the wall
        'BattleTower1FCooltrainerFScript': (5, 9),
        'BattleTower1FBugCatcherScript': (1, 4),        # the open floor on the left
        'BattleTower1FGrannyScript': (23, 3),           # and on the right
    }
    for o in m['object_events']:
        o['x'], o['y'] = spots[o['script']]
    for w, at in zip(m['warp_events'], [(12, 9), (13, 9), (6, 1)]):     # the mat's two squares, the door
        w['x'], w['y'] = at
    assert [b['script'] for b in m['bg_events']] == ['BattleTower1FRulesSign']
    m['bg_events'][0].update(x=2, y=1, player_facing_dir=ANY)


def elevator(m):
    (o,) = m['object_events']
    o['x'], o['y'] = 1, 5
    for w, at in zip(m['warp_events'], [(1, 6), (2, 6)]):
        w['x'], w['y'] = at


NEAR_DOOR, FAR_DOOR = (12, 1), (15, 1)


def corridor(m):
    (o,) = m['object_events']
    o['x'], o['y'] = 9, 2
    # warp 0: out of the elevator, onto the floor below its door; Crystal's
    # rooms from left to right are levels 90-100, 70-80, 50-60, 30-40, 10-20
    spots = [(8, 2), FAR_DOOR, FAR_DOOR, FAR_DOOR, NEAR_DOOR, NEAR_DOOR]
    assert len(m['warp_events']) == len(spots)
    for w, at in zip(m['warp_events'], spots):
        w['x'], w['y'] = at


def battle_room(m):
    opponent, receptionist = m['object_events']
    opponent['x'], opponent['y'] = 5, 1         # in the door at the back
    receptionist['x'], receptionist['y'] = 1, 7
    for w, at in zip(m['warp_events'], [(4, 8), (5, 8)]):
        w['x'], w['y'] = at


ROOMS = [('BattleFrontier_BattleTowerLobby', ['BattleTower1F'], lobby),
         ('BattleElevator', ['BattleTowerElevator'], elevator),
         ('BattleFrontier_BattleTowerCorridor', ['BattleTowerHallway'], corridor),
         ('BattleFrontier_BattleTowerBattleRoom', ['BattleTowerBattleRoom'], battle_room)]


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--emerald', default='../pokeemerald')
    ap.add_argument('--repo', default='.')
    a = ap.parse_args()
    repo = a.repo
    ours = ff.consts(os.path.join(repo, 'include/constants/metatile_behaviors.h'))
    primary = gba.Primary(os.path.join(repo, 'data/tilesets/primary/general'))
    em = ef.Emerald(a.emerald, 'battle_frontier')
    also = [em.number(k) for k in OPEN_DOOR]
    assert also == [ff.NPM, ff.NPM + 1]
    plain = em.layout

    def layout(name):
        lay, grid, border = plain(name)
        if name == 'BattleFrontier_BattleTowerLobby':
            # Emerald's PC on the back wall goes (Crystal's lobby has none):
            # the wall and the floor beside it are drawn in its place
            grid = [row[:] for row in grid]
            for y in (0, 1, 2):
                assert grid[y][22] != grid[y][23]
                grid[y][22] = grid[y][23]
        return lay, grid, border
    em.layout = layout
    pc.ESCALATOR, pc.BEHAVIOURS = [], BEHAVIOURS
    pc.build(repo, em, ours, primary, TILESET, CAMEL, 'FrlgSafariOffice', ROOMS, also=also, pack_tries=400, tight=True)


if __name__ == '__main__':
    main()
