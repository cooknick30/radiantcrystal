#!/usr/bin/env python3
"""Professor Elm's and Professor Oak's labs on FireRed's own floor plan.

Crystal's two labs are one 10x12 room. FireRed's lab (its
PalletTown_ProfessorOaksLab layout, 13x14) is the same idea drawn larger: the
professor at the top, the table of Poké Balls to his right, the computers on
the back wall, the big machine on the left, two rows of bookshelves with the
way to the door between them. As with the gyms and the League (frlg_gym.py,
frlg_league.py), both labs use FireRed's layout square for square on a
tileset built from FireRed's own metatiles (data/tilesets/secondary/frlg_lab,
FireRed's numbers kept), and Crystal's people, Poké Balls, signs and door
move into the matching spots, once (a layout that already has FireRed's width
is left alone). Warp numbers stay Crystal's.

- Elm's healing machine is FireRed's big machine on the left.
- The three starters lie on FireRed's table.
- The computer(s) are the two on the back wall; the window is the back
  wall's; the travel tips are the left row of bookshelves.
- FireRed's lab has no trash can: Crystal's one line about it goes.

The scenes that walk somebody (meeting Elm, taking a starter, the officer,
the aide's gifts) are redrawn by hand in the map's scripts.

rebuild.py leaves these layouts alone. Run this after changing anything here:

    python3 porting/crystal_art/frlg_lab.py --firered ../pokefirered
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

TILESET = 'frlg_lab'
CAMEL = 'FrlgLab'
FR_SECONDARY = 'lab'
FR_LAYOUT = 'PalletTown_ProfessorOaksLab'

# FireRed behaviours -> this game's. What FireRed's engine says about a
# bookshelf or a computer by itself, Crystal's own signs say here.
BEHAVIOURS = {
    'MB_NORMAL': 'MB_NORMAL', 'MB_SOUTH_ARROW_WARP': 'MB_SOUTH_ARROW_WARP',
    'MB_SIGNPOST': 'MB_NORMAL', 'MB_POWER_PLANT_MACHINE': 'MB_NORMAL', 'MB_BOOKSHELF': 'MB_NORMAL',
    'MB_PORTHOLE': 'MB_NORMAL', 'MB_COMPUTER': 'MB_NORMAL', 'MB_BLINKING_LIGHTS': 'MB_NORMAL',
}
MAT = (6, 12)
SHELVES_TOP = [(9, 1), (10, 1), (11, 1), (12, 1)]
SHELVES_LEFT = [(0, 8), (1, 8), (2, 8), (3, 8), (4, 8)]
SHELVES_RIGHT = [(8, 8), (9, 8), (10, 8), (11, 8), (12, 8)]
COMPUTERS = [(2, 1), (3, 1)]
POSTERS = [(6, 1), (7, 1)]
WINDOW = [(8, 1)]
MACHINE = [(1, 5), (2, 5), (2, 4)]      # read from below it and from its right


def signs(m, where):
    """where: script -> squares. Every sign of that script goes; one stands on each square."""
    out = []
    for script, squares in where:
        old = [b for b in m['bg_events'] if b.get('script') == script]
        assert old, script
        # (Crystal reads Elm's computer from behind its desk: here it stands at the wall)
        out += [dict(old[0], x=x, y=y, player_facing_dir='BG_EVENT_PLAYER_FACING_ANY') for x, y in squares]
    left = {b.get('script') for b in m['bg_events']} - {s for s, _ in where}
    assert left <= {'ElmsLabTrashcan', 'OaksLabTrashcan'}, left
    m['bg_events'] = out


def elm(m):
    spots = {
        'ElmsLab_ProfElmScript': (6, 3),                # where FireRed's professor stands
        'ElmsLab_ElmsAideScript': (2, 10),
        'ElmsLab_CyndaquilPokeBallScript': (8, 4),      # on FireRed's table
        'ElmsLab_TotodilePokeBallScript': (9, 4),
        'ElmsLab_ChikoritaPokeBallScript': (10, 4),
        'ElmsLab_CopScript': (6, 4),                    # in front of Elm, facing him
    }
    for o in m['object_events']:
        o['x'], o['y'] = spots[o['script']]
    for w in m['warp_events']:
        w['x'], w['y'] = MAT
    signs(m, [('ElmsLabHealingMachine', MACHINE), ('ElmsLabPC', COMPUTERS), ('ElmsLabWindow', WINDOW),
              ('ElmsLabTravelTip1', SHELVES_LEFT[0:1]), ('ElmsLabTravelTip2', SHELVES_LEFT[1:2]),
              ('ElmsLabTravelTip3', SHELVES_LEFT[2:3]), ('ElmsLabTravelTip4', SHELVES_LEFT[3:4]),
              ('ElmsLabBookshelf', SHELVES_TOP + SHELVES_LEFT[4:] + SHELVES_RIGHT)])
    # Crystal's lines across the way to the door, two squares wide, are three
    # wide in FireRed: the top of the passage between the bookshelves (the
    # officer, "you can't leave yet") and its bottom (the aide's gifts)
    lines = []
    for e in m['coord_events']:
        if e['x'] != 4:
            continue                    # one of each pair
        row = 9 if 'Aide' in e['script'] else 7
        for k, x in enumerate((5, 6, 7)):
            script = e['script']
            if script == 'ElmsLab_MeetCopScript':
                script = ('ElmsLab_MeetCopScript', 'ElmsLab_MeetCopScript2', 'ElmsLab_MeetCopScript3')[k]
            elif script.endswith('1'):
                script = script[:-1] + str(k + 1)
            lines.append(dict(e, x=x, y=row, script=script))
    assert len(lines) == 12
    m['coord_events'] = lines


def oak(m):
    spots = {
        'OaksLab_Oak': (6, 3),
        'OaksAssistant1Script': (2, 10),        # FireRed's own aides' spots
        'OaksAssistant2Script': (11, 10),
        'OaksAssistant3Script': (4, 6),
    }
    for o in m['object_events']:
        o['x'], o['y'] = spots[o['script']]
    for w in m['warp_events']:
        w['x'], w['y'] = MAT
    signs(m, [('OaksLabPC', COMPUTERS), ('OaksLabPoster1', POSTERS[:1]), ('OaksLabPoster2', POSTERS[1:]),
              ('OaksLabBookshelf', SHELVES_TOP + SHELVES_LEFT + SHELVES_RIGHT)])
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
    # pc.build draws the Centers' escalator frames and knows the Centers' behaviours
    pc.ESCALATOR, pc.BEHAVIOURS = [], BEHAVIOURS
    pc.build(repo, fr, ours, primary, TILESET, CAMEL, 'FrlgHallOfFame',
             [(FR_LAYOUT, ['NewBarkTown_ProfessorElmsLab'], elm), (FR_LAYOUT, ['OaksLab'], oak)],
             pack_tries=400)


if __name__ == '__main__':
    main()
