#!/usr/bin/env python3
"""Kanto's gyms and the Fighting Dojo on FireRed's own floor plans.

Crystal's Kanto gyms are 10 squares wide (Saffron's 20). FireRed's are its
best-known rooms: Brock's rocks, Misty's pool and walkway, Lt. Surge's cans,
Erika's garden, Koga's unseen walls, Sabrina's nine rooms of warp panels.
As with the Centers, Marts and gates (frlg_pokecenter.py, frlg_mart.py,
frlg_gate.py), each of these rooms uses FireRed's layout square for square on
a tileset built from FireRed's own metatiles (data/tilesets/secondary/
frlg_gym_*, FireRed's numbers kept), and Crystal's leader, trainers, guide,
statues, hidden item and doors move into the matching spots, once (a layout
that already has FireRed's width is left alone). Warp numbers stay Crystal's.
Crystal's exits are two squares wide and FireRed's one, so both warps sit on
FireRed's one mat square.

What FireRed's rooms have and Crystal's game does not:

- Vermilion: the beam in front of Lt. Surge and the switches under the cans.
  In Crystal the cans hold nothing but trash and nothing bars the way, so the
  beam is drawn switched off, its gap open: vermilion_layout().
- Viridian: the spin tiles. Crystal's room has only Blue and the guide, and
  this engine has no spin tiles, so they are plain floor here and the room is
  a walk through FireRed's partitions: viridian_layout().
- Celadon: the small trees that need CUT. Crystal's gym has none.

Seafoam's gym (Blaine's cave) has no room in FireRed and stays Crystal's.

One scene walks somebody: the Rocket in Cerulean's gym, redrawn by hand in
CeruleanGym's scripts.

rebuild.py leaves these layouts alone. Run this after changing anything here:

    python3 porting/crystal_art/frlg_gym.py --firered ../pokefirered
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

# FireRed behaviours -> this game's
BEHAVIOURS = {
    'MB_NORMAL': 'MB_NORMAL', 'MB_SOUTH_ARROW_WARP': 'MB_SOUTH_ARROW_WARP',
    'MB_OCEAN_WATER': 'MB_OCEAN_WATER',
    'MB_SIGNPOST': 'MB_NORMAL',             # the statues: Crystal's own signs speak for them
    'MB_WINDOW': 'MB_NORMAL',               # Celadon's window says nothing in Crystal
    'MB_BLINKING_LIGHTS': 'MB_NORMAL',
    'MB_REGULAR_WARP': 'MB_AQUA_HIDEOUT_WARP',      # Saffron's panels: as Crystal's room has them here
}
WATER = 'MB_OCEAN_WATER'


def face(d):
    return 'MOVEMENT_TYPE_FACE_' + d


def mover(objects, warp, signs=None, extra=None):
    """Events mover for a one-door room. objects: by script, (x, y) or
    (x, y, changes); warp: the mat; signs: old square -> new square(s)."""
    def move(m):
        for o in m['object_events']:
            spot = objects[o['script']]
            o['x'], o['y'] = spot[0], spot[1]
            o.update(spot[2] if len(spot) > 2 else {})
        for w in m['warp_events']:
            w['x'], w['y'] = warp
        out = []
        for b in m.get('bg_events', []):
            new = (signs or {})[(b['x'], b['y'])]
            for x, y in ([new] if isinstance(new, tuple) else new):
                out.append(dict(b, x=x, y=y))
        if 'bg_events' in m:
            m['bg_events'] = out
        assert not m.get('coord_events')
        if extra:
            extra(m)
    return move


# ---- Pewter ----------------------------------------------------------------------
# FireRed's own spots for Brock, the camper and the guide.
PEWTER = mover({
    'PewterGymBrockScript': (6, 5),
    'PewterGym_TrainerCamperJerry': (3, 8),
    'PewterGymGuideScript': (7, 12),
}, (6, 14), {(2, 11): (4, 12), (7, 11): (8, 12)})

# ---- Cerulean --------------------------------------------------------------------
# Crystal: Misty at the top of a walkway over the pool, a swimmer on the walkway
# near her, one in the water on each side of it lower down, the Machine Part
# hidden in the water beside the walkway. FireRed's walkway: Misty (8,6), its
# own trainers at (4,7) and, in the water, (10,12).
def cerulean_layout(fr):
    # A person keeps the height of the square he stands on, and the player
    # talks to and is seen by people on his own height only. FireRed's pool is
    # one step lower than the walkway, all but the square its own swimmer
    # stands in (10,12). The same for Crystal's second swimmer.
    lay, grid, border = fr.layout('CeruleanCity_Gym')
    grid = [row[:] for row in grid]
    assert not grid[12][10] >> 12 and grid[12][3] >> 12 == 1
    grid[12][3] &= 0x0FFF
    return lay, grid, border


CERULEAN = mover({
    'CeruleanGym_ObjectEvent': (9, 13),             # the Rocket: see the map's scripts
    'CeruleanGymMistyScript': (8, 6),
    'CeruleanGym_TrainerSwimmerfDiana': (4, 7),
    'CeruleanGym_TrainerSwimmerfBriana': (3, 12, {'elevation': 0}),     # in the water, as FireRed's swimmer
    'CeruleanGym_TrainerSwimmermParker': (10, 12, {'elevation': 0}),
    'CeruleanGymGuideScript': (7, 16),
}, (8, 18), {(3, 8): (3, 10), (2, 13): (6, 17), (6, 13): (10, 17)})

# ---- Vermilion -------------------------------------------------------------------
# Crystal's three rows of five cans are FireRed's, three rows down.
VERMILION_FLOOR = 0x281
VERMILION_GAP = [   # FireRed's own switched-off beam (its scripts' setmetatile rows): metatile, collision
    [(0x293, 1), (0x294, 0), (VERMILION_FLOOR, 0), (0x295, 0), (0x296, 1)],
    [(0x29B, 1), (0x29C, 0), (VERMILION_FLOOR, 0), (0x29D, 0), (0x29E, 1)],
]


def vermilion_layout(fr):
    lay, grid, border = fr.layout('VermilionCity_Gym')
    grid = [row[:] for row in grid]
    floor = grid[5][5]
    assert floor & 0x3FF == VERMILION_FLOOR and not floor & 0xC00
    for dy, row in enumerate(VERMILION_GAP):
        for dx, (n, solid) in enumerate(row):
            grid[6 + dy][3 + dx] = (floor & 0xF000) | (solid << 10) | n
    return lay, grid, border


VERMILION = mover({
    'VermilionGymSurgeScript': (5, 2),
    'VermilionGym_TrainerGentlemanGregory': (8, 11),
    'VermilionGym_TrainerGuitaristVincent': (4, 10),
    'VermilionGym_TrainerJugglerHorton': (0, 13),
    'VermilionGymGuideScript': (8, 17),
}, (5, 19), dict([((x, y), (x, y + 3)) for x in (1, 3, 5, 7, 9) for y in (7, 9, 11)]
                 + [((3, 15), (3, 17)), ((6, 15), (7, 17))]))

# ---- Celadon ---------------------------------------------------------------------
# Crystal: Erika at the top, a beauty left below her, a lass each side further
# down, the twins side by side in the middle.
CELADON = mover({
    'CeladonGymErikaScript': (6, 4),
    'CeladonGym_TrainerBeautyJulia': (4, 6),
    'CeladonGym_TrainerPicnickerTanya': (3, 11),
    'CeladonGym_TrainerLassMichelle': (9, 10),
    'CeladonGym_TrainerTwinsJoAndZoe1': (5, 10),
    'CeladonGym_TrainerTwinsJoAndZoe2': (6, 10),
}, (6, 18), {(3, 15): (4, 16), (6, 15): (8, 16)})

# ---- Fuchsia ---------------------------------------------------------------------
# Janine stands where Koga does; the four who pose as her take the spots of
# FireRed's jugglers and tamers nearest to where Crystal has them.
FUCHSIA = mover({
    'FuchsiaGymJanineScript': (7, 13),
    'FuchsiaGym_LassAliceScript': (4, 6),
    'FuchsiaGym_LassLindaScript': (11, 11),
    'FuchsiaGym_PicnickerCindyScript': (13, 4),
    'FuchsiaGym_CamperBarryScript': (2, 9),
    'FuchsiaGymGuideScript': (11, 19),
}, (7, 21), {(3, 15): (4, 19), (6, 15): (10, 19)})

# ---- Saffron ---------------------------------------------------------------------
# Both games: three rows of three rooms, a warp panel in each corner of the six
# outer rooms and of the top middle one, one panel in Sabrina's room and one in
# the entrance. Each of Crystal's panels moves to the same corner of the same
# room, and keeps its number and its link.
SAFFRON_COLUMNS = {1: 0, 5: 8, 9: 12, 11: 16, 15: 20, 19: 28}
SAFFRON_ROWS = {3: 4, 5: 7, 9: 12, 11: 15, 15: 20, 17: 23}
SAFFRON_OBJECTS = {
    'SaffronGymSabrinaScript': (14, 11),
    'SaffronGymGuideScript': (15, 20),
    'SaffronGym_TrainerMediumDoris': (4, 5),            # the middle of each one's room
    'SaffronGym_TrainerPsychicJared': (24, 5),
    'SaffronGym_TrainerPsychicFranklin': (4, 21),
    'SaffronGym_TrainerMediumRebecca': (24, 21),
}


def saffron(m):
    for o in m['object_events']:
        o['x'], o['y'] = SAFFRON_OBJECTS[o['script']]
    for w in m['warp_events']:
        x, y = w['x'], w['y']
        if w['dest_map'] != m['id']:
            assert (x, y) in ((8, 17), (9, 17))
            w['x'], w['y'] = 14, 23
        elif (x, y) == (11, 9):         # Sabrina's room
            w['x'], w['y'] = 18, 15
        elif (x, y) == (11, 15):        # the entrance
            w['x'], w['y'] = 18, 20
        else:
            w['x'], w['y'] = SAFFRON_COLUMNS[x], SAFFRON_ROWS[y]
    assert len({(w['x'], w['y']) for w in m['warp_events']}) == len(m['warp_events']) - 1
    (statue,) = m['bg_events']
    assert (statue['x'], statue['y']) == (8, 15)
    m['bg_events'] = [dict(statue, x=12, y=20), dict(statue, x=16, y=20)]
    assert not m.get('coord_events')


# ---- Viridian --------------------------------------------------------------------
def viridian_layout(fr):
    lay, grid, border = fr.layout('ViridianCity_Gym')
    plain = collections.Counter(v for row in grid for v in row
                                if not v & 0xC00 and fr.metatile(v & 0x3FF)[1] == 'MB_NORMAL')
    floor = plain.most_common(1)[0][0]
    grid = [[floor if fr.metatile(v & 0x3FF)[1].startswith(('MB_SPIN_', 'MB_STOP_SPINNING')) else v
             for v in row] for row in grid]
    return lay, grid, border


VIRIDIAN = mover({
    'ViridianGymBlueScript': (2, 2),
    'ViridianGymGuideScript': (16, 20),
}, (17, 22), {(3, 13): (15, 20), (6, 13): (19, 20)})

# ---- the Fighting Dojo -------------------------------------------------------------
# FireRed's own spots: the master, a prize on the mat behind him, the scrolls.
DOJO = mover({
    'FightingDojoBlackBelt': (6, 5),
    'FightingDojoFocusBand': (5, 3),
}, (6, 14), {(4, 0): (5, 2), (5, 0): (7, 2)})

# tileset, FireRed's secondary tileset, [(FireRed layout, map folder, events mover, layout maker)]
GYMS = [
    ('pewter', 'pewter_gym', [('PewterCity_Gym', 'PewterGym', PEWTER, None),
                              ('SaffronCity_Dojo', 'FightingDojo', DOJO, None)]),
    ('cerulean', 'cerulean_gym', [('CeruleanCity_Gym', 'CeruleanGym', CERULEAN, cerulean_layout)]),
    ('vermilion', 'vermilion_gym', [('VermilionCity_Gym', 'VermilionGym', VERMILION, vermilion_layout)]),
    ('celadon', 'celadon_gym', [('CeladonCity_Gym', 'CeladonGym', CELADON, None)]),
    ('fuchsia', 'fuchsia_gym', [('FuchsiaCity_Gym', 'FuchsiaGym', FUCHSIA, None)]),
    ('saffron', 'saffron_gym', [('SaffronCity_Gym', 'SaffronGym', saffron, None)]),
    ('viridian', 'viridian_gym', [('ViridianCity_Gym', 'ViridianGym', VIRIDIAN, viridian_layout)]),
]
MAPS = [folder for _, _, rooms in GYMS for _, folder, _, _ in rooms]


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
    after = 'FrlgGate'
    for name, secondary, rooms in GYMS:
        fr = ff.FireRed(a.firered, secondary)
        plain = ff.FireRed(a.firered, secondary)
        made = {layout: make for layout, _, _, make in rooms if make}
        fr.layout = lambda n, made=made, plain=plain: made[n](plain) if n in made else plain.layout(n)
        camel = 'FrlgGym' + name.capitalize()
        pc.build(repo, fr, ours, primary, 'frlg_gym_' + name, camel, after,
                 [(layout, [folder], move) for layout, folder, move, _ in rooms])
        after = camel


if __name__ == '__main__':
    main()
