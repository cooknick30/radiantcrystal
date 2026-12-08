#!/usr/bin/env python3
"""Seven work rooms on FireRed's and Emerald's rooms.

Crystal draws them with its facility and lab art. Each takes the room of
FireRed or Emerald that is the same kind of place, square for square
(frlg_floors.py, emerald_floors.py), on a tileset of that room's own
metatiles, and Crystal's people, signs and doors move into the matching
spots, once (a layout that already has the new width is left alone). Warp
numbers stay Crystal's.

- Mr. Pokémon's house: FireRed's Sea Cottage (Bill's house).
- Ruins of Alph research center: FireRed's Cinnabar lab, the research room.
- Underground Path: FireRed's north-south tunnel, its top fifteen rows and
  its bottom thirteen (Crystal's length; both ends of the cut are the same
  plain floor).
- Silph Co. 1F: FireRed's Silph Co. lobby. The stairs are shut off (the guard
  stands at their foot, as in Crystal); the elevator stays shut.
- Earl's Pokémon Academy: Emerald's Pokémon School (Rustboro). It has no
  bookshelf: Crystal's two bookshelf signs go.
- Trainer House B1F: Emerald's Mystery Events House basement. It has no
  counter: the receptionist stands beside the stairs.
- Power Plant: Emerald's Space Center, 1F. Its way upstairs stays shut (a
  guard stands in front of it).

The scenes' walks are redrawn by hand in the maps' scripts.
rebuild.py leaves these layouts alone. Run this after changing anything here:

    python3 porting/crystal_art/frlg_facility.py --firered ../pokefirered --emerald ../pokeemerald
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
import frlg_deptstore as ds  # noqa: E402
import emerald_floors as ef  # noqa: E402

SOLID = 1 << 10
ANY = 'BG_EVENT_PLAYER_FACING_ANY'
# FireRed's and Emerald's behaviours -> this game's (furniture that only
# FireRed's engine reads is plain here)
PLAIN = ('MB_BLINKING_LIGHTS', 'MB_BLUEPRINTS', 'MB_BLUEPRINT', 'MB_WARP_DOOR', 'MB_PC', 'MB_COMPUTER', 'MB_BOOKSHELF',
         'MB_POKEMART_SHELF', 'MB_CUP', 'MB_PAINTING', 'MB_PUDDLE', 'MB_SIGNPOST')
BEHAVIOURS = dict({n: 'MB_NORMAL' for n in PLAIN}, **{
    'MB_NORMAL': 'MB_NORMAL', 'MB_COUNTER': 'MB_COUNTER', 'MB_SOUTH_ARROW_WARP': 'MB_SOUTH_ARROW_WARP',
    'MB_NON_ANIMATED_DOOR': 'MB_NON_ANIMATED_DOOR',
    'MB_IMPASSABLE_EAST': 'MB_IMPASSABLE_EAST', 'MB_IMPASSABLE_WEST': 'MB_IMPASSABLE_WEST',
    'MB_UP_RIGHT_STAIR_WARP': 'MB_STAIRCASE_UP_EAST', 'MB_UP_LEFT_STAIR_WARP': 'MB_STAIRCASE_UP_WEST',
    'MB_DOWN_RIGHT_STAIR_WARP': 'MB_STAIRCASE_DOWN_EAST', 'MB_DOWN_LEFT_STAIR_WARP': 'MB_STAIRCASE_DOWN_WEST',
})


def face(d):
    return {'movement_type': 'MOVEMENT_TYPE_FACE_' + d}


def place(m, objects, warps, signs=None, coords=None):
    """objects: script -> (x, y) or (x, y, changes); warps: a square for all,
    or one per warp; signs: script -> squares (every old sign of that script
    goes, one stands on each square; None or no squares drops them);
    coords: script -> squares, the same way."""
    for o in m['object_events']:
        spot = objects[o['script']]
        o['x'], o['y'] = spot[0], spot[1]
        o.update(spot[2] if len(spot) > 2 else {})
    if isinstance(warps, tuple):
        warps = [warps] * len(m['warp_events'])
    assert len(warps) == len(m['warp_events'])
    for w, at in zip(m['warp_events'], warps):
        w['x'], w['y'] = at
    for key, new, name in (('bg_events', signs or {}, lambda b: b.get('script') or b.get('item')),
                           ('coord_events', coords or {}, lambda c: c['script'])):
        left = {name(b) for b in m.get(key, [])} - set(new)
        assert not left, left
        out = []
        for what, squares in new.items():
            old = [b for b in m.get(key, []) if name(b) == what]
            assert old or not squares, what
            for x, y in squares or ():
                b = dict(old[0], x=x, y=y)
                if b.get('type') == 'sign':
                    b['player_facing_dir'] = ANY
                out.append(b)
        if key in m:
            m[key] = out


class Dense:
    """A FireRed reader whose secondary metatiles are numbered in the order
    the layouts show them, from 0x280. FireRed's own numbers are kept
    elsewhere, but Silph Co.'s go past the 0x380 where pc.build puts the
    primary metatiles a room uses."""

    def __init__(self, fr):
        self.fr, self.slot, self.back = fr, {}, {}

    def _number(self, v):
        n = v & 0x3FF
        if n < ff.NPM:
            return v
        if n not in self.slot:
            self.slot[n] = ff.NPM + len(self.slot)
            self.back[self.slot[n]] = n
        return (v & ~0x3FF) | self.slot[n]

    def layout(self, name):
        lay, grid, border = self.fr.layout(name)
        return lay, [[self._number(v) for v in row] for row in grid], [[self._number(v) for v in row] for row in border]

    def metatile(self, n):
        return self.fr.metatile(self.back.get(n, n))


# ---- FireRed ---------------------------------------------------------------------------
def mr_pokemon(m):
    # the Sea Cottage: the computer desk (4,5) (5,5) in the middle of the floor,
    # Mr. Pokémon left of it and Oak right of it, as in Crystal's room
    place(m, {'MrPokemonsHouse_MrPokemonScript': (3, 5), 'MrPokemonsHouse_ObjectEvent': (6, 5)}, (7, 9), {
        'MrPokemonsHouse_ForeignMagazines': [(14, 6), (14, 7)],    # the shelves on the right wall
        'MrPokemonsHouse_BrokenComputer': [(4, 5), (5, 5)],
        'MrPokemonsHouse_StrangeCoins': [(8, 3)],                  # the open crate along the back wall
    })


def research_center(m):
    place(m, {
        'RuinsOfAlphResearchCenterScientist1Script': (4, 2),       # at the desk on the back wall, beside its computer
        'RuinsOfAlphResearchCenterScientist2Script': (8, 3),       # walks about
        'RuinsOfAlphResearchCenterScientist3Script': (7, 7),       # at the table's computer, two squares up from the door
    }, (7, 9), {
        'RuinsOfAlphResearchCenterBookshelf': [(9, 1), (10, 1)],
        'RuinsOfAlphResearchCenterComputer': [(3, 1), (2, 4), (7, 4), (3, 6), (8, 6)],
        'RuinsOfAlphResearchCenterPrinter': [(1, 1)],              # the big machine in the corner
    })


TUNNEL_TOP, TUNNEL_BOTTOM = 15, 50      # rows 0..14 and 50..62 of FireRed's 63


def tunnel_layout(fr):
    lay, grid, border = fr.layout('UndergroundPath_NorthSouthTunnel')
    assert lay['height'] == 63 and grid[TUNNEL_TOP - 1] == grid[TUNNEL_BOTTOM]
    grid = grid[:TUNNEL_TOP] + grid[TUNNEL_BOTTOM:]
    return dict(lay, height=len(grid)), grid, border


def underground_path(m):
    # the stairs: (4,3) at the top, (3,60) at the bottom of FireRed's tunnel;
    # the hidden items as far from their stairs as in Crystal's
    place(m, {}, [(4, 3), (3, 60 - TUNNEL_BOTTOM + TUNNEL_TOP)], {'ITEM_FULL_RESTORE': [(4, 10)],
                                                               'ITEM_X_SPECIAL': [(1, 20)]})


def silph_layout(fr):
    lay, grid, border = fr.layout('SilphCo_1F')
    grid = [row[:] for row in grid]
    assert not grid[2][31] >> 10 & 3
    grid[2][31] |= SOLID                # the stairs up: nobody gets past the guard
    return lay, grid, border


def silph_co(m):
    place(m, {
        'SilphCoReceptionistScript': (5, 5, face('RIGHT')),        # on her stool behind the counter
        'SilphCo1F_SilphCoOfficerScript': (30, 2),                 # at the foot of the stairs
    }, (8, 20))


# ---- Emerald ---------------------------------------------------------------------------
def earls_academy(m):
    place(m, {
        'EarlsPokemonAcademy_AcademyEarl': (5, 3),                 # in front of the blackboard
        'EarlsPokemonAcademyYoungster1Script': (3, 6),             # at the desk with the notebook
        'EarlsPokemonAcademy_AcademyNotebook': (3, 5),             # on that desk (Emerald draws one there)
        'EarlsPokemonAcademyGameboyKid1Script': (5, 7),            # the two in the aisle
        'EarlsPokemonAcademyGameboyKid2Script': (6, 7),
        'EarlsPokemonAcademyYoungster2Script': (8, 8),             # at a desk on the right
    }, [(5, 10), (6, 10)], {
        'EarlsPokemonAcademy_AcademyBookshelf': None,
        'EarlsPokemonAcademy_AcademyBlackboard': [(4, 2), (6, 2), (7, 2)],     # (Earl stands below (5,2))
    })


def trainer_house(m):
    receptionist, opponent = m['object_events']
    receptionist.update(x=4, y=2, **face('LEFT'))      # beside the stairs (3,1): the player comes down onto (3,2)
    opponent.update(x=7, y=5)                           # on the carpet, facing left
    (w,) = m['warp_events']
    w['x'], w['y'] = 3, 1
    (c,) = m['coord_events']                            # the two squares that lead on from the stairs' foot
    m['coord_events'] = [dict(c, x=x, y=y) for x, y in ((2, 2), (3, 3))]


def power_plant(m):
    place(m, {
        'PowerPlantOfficerScript': (9, 8),                         # his post, beside the door
        'PowerPlantGymGuide1Script': (9, 4),
        'PowerPlantGymGuide2Script': (10, 6, face('UP')),          # at the first computer
        'PowerPlantOfficer2Script': (13, 2, face('DOWN')),         # in front of the way upstairs
        'PowerPlantGymGuide4Script': (4, 3),                       # walks left and right along the back
        'PowerPlantManager': (13, 6),                              # at the second computer
        'PowerPlant_Forest': (3, 7),                               # at the drawing table
    }, [(7, 9), (8, 9)], {'PowerPlantBookshelf': [(0, 1), (1, 1)]},
        {'PowerPlantGuardPhoneScript': [(7, 8), (8, 8)]})          # the two squares inside the door


#          tileset, reader, [(layout, map folder, mover, layout maker)]
ROOMS = [
    ('frlg_sea_cottage', ('fr', 'sea_cottage'), [('Route25_SeaCottage', 'Route30_MrPokemonsHouse', mr_pokemon, None)]),
    ('frlg_research_room', ('fr', 'lab'), [
        ('CinnabarIsland_PokemonLab_ResearchRoom', 'RuinsOfAlph_ResearchCenter', research_center, None)]),
    ('frlg_underground_path', ('fr', 'underground_path'), [
        ('UndergroundPath_NorthSouthTunnel', 'UndergroundPath', underground_path, tunnel_layout)]),
    ('frlg_silph_co', ('silph',), [('SilphCo_1F', 'SilphCo1F', silph_co, silph_layout)]),
    ('emerald_school', ('em', 'pokemon_school', 'building'), [
        ('RustboroCity_PokemonSchool', 'VioletCity_EarlsAcademy', earls_academy, None)]),
    ('emerald_events_house', ('em', 'mystery_events_house', 'building'), [
        ('SootopolisCity_MysteryEventsHouse_B1F', 'TrainerHouseB1F', trainer_house, None)]),
    ('emerald_space_center', ('em', 'facility', 'general'), [
        ('MossdeepCity_SpaceCenter_1F', 'PowerPlant', power_plant, None)]),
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
    after = 'EmeraldBattleTower'
    for name, source, rooms in ROOMS:
        def reader():
            if source[0] == 'fr':
                return ff.FireRed(a.firered, source[1])
            if source[0] == 'silph':
                return Dense(ds.Elevator(a.firered))        # (Silph Co.'s metatiles on the Condominiums' art)
            return ef.Emerald(a.emerald, source[1], source[2])
        fr = reader()
        made = {layout: make for layout, _, _, make in rooms if make}
        plain = argparse.Namespace(layout=fr.layout)
        fr.layout = lambda n, made=made, plain=plain: made[n](plain) if n in made else plain.layout(n)
        camel = ''.join(w.capitalize() for w in name.split('_'))
        for layout, _, _, _ in rooms:
            _, grid, border = fr.layout(layout)
            assert max(v & 0x3FF for row in grid + border for v in row) < pc.EXTRA, layout
        pc.build(repo, fr, ours, primary, name, camel, after,
                 [(layout, [folder], move) for layout, folder, move, _ in rooms], pack_tries=400,
                 tight=name == 'frlg_silph_co')      # (the usual packer merges 3 colours there)
        after = camel


if __name__ == '__main__':
    main()
