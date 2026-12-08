#!/usr/bin/env python3
"""The last small rooms on FireRed's rooms: the Seafoam Gym, the two port
passages and the PokéCom Center's admin room.

Each room is a module in small_rooms/ with the interface johto_gym.py reads
(MAP, TILESET, SOURCES, CRYSTAL, OFFSET, room, events), and johto_gym.build
makes its tileset and layout. What differs from the gyms: room(S, fr) also
gets fr(letter), a reader of the FireRed tileset behind that letter, so a room
can be FireRed's own layout square for square:

    fr('A').rows(S, 'UndergroundPath_Entrance')   every square of that layout
    fr('A').cell(S, 0x281)                       one metatile as a square

A FireRed square keeps its art, layer type, collision and height; its
behaviour goes through BEHAVIOURS (things that only print a line in FireRed
are plain here: Crystal's lines come from the map's own signs).

rebuild.py leaves these layouts alone. Run this after changing anything here
or in small_rooms/:

    python3 -I porting/crystal_art/small_rooms.py --firered ../pokefirered [--crystal ../pokecrystal] [room ...]
    rm -f build/*/data/maps.o build/*/data/tilesets.o && make

With --crystal, a module with SAME_PLAN is compared with Crystal's room square
for square (johto_gym.same_as_crystal). The checkouts are read as data only.
"""
import argparse
import importlib
import os
import sys
import types

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import gba  # noqa: E402
import frlg_floors as ff  # noqa: E402
import johto_gym as jg  # noqa: E402

ROOMS = ['seafoam_gym', 'olivine_port_passage', 'vermilion_port_passage', 'pokecom_admin']
AFTER = 'JohtoGymBlackthorn2f'       # data/tilesets/*.inc: these tilesets follow the gyms'

# FireRed behaviours -> this game's
BEHAVIOURS = dict(ff.STAIRS)
BEHAVIOURS.update({b: b for b in ff.SAME})
BEHAVIOURS.update({
    'MB_COUNTER': 'MB_COUNTER',
    'MB_CAVE': 'MB_NORMAL',             # Crystal's gym floor is plain floor
    # these only print a line in FireRed
    'MB_PC': 'MB_NORMAL', 'MB_COMPUTER': 'MB_NORMAL', 'MB_CUP': 'MB_NORMAL', 'MB_PORTHOLE': 'MB_NORMAL',
    'MB_POWER_PLANT_MACHINE': 'MB_NORMAL', 'MB_BLINKING_LIGHTS': 'MB_NORMAL',
})


class Reader:
    """FireRed's layouts and metatiles as johto_gym squares of source `letter`."""

    def __init__(self, letter, fr):
        self.letter, self.fr = letter, fr

    def cell(self, S, v, **change):
        """The square for a layout value (metatile number, collision, height)."""
        beh = self.fr.metatile(v & 0x3FF)[1]
        if beh not in BEHAVIOURS:
            raise SystemExit('FireRed metatile %03X: no behaviour here for %s' % (v & 0x3FF, beh))
        beh = BEHAVIOURS[beh]
        solid, elev = bool(v & 0xC00), v >> 12
        if beh == 'MB_NON_ANIMATED_DOOR':       # FireRed's doors are solid; here the player walks into them
            solid, elev = False, 3
        sq = S('%s%03X' % (self.letter, v & 0x3FF), beh, solid, elev)
        return sq._replace(**change) if change else sq

    def grid(self, name):
        return self.fr.layout(name)[1]

    def rows(self, S, name):
        return [[self.cell(S, v) for v in row] for row in self.grid(name)]


def build(a, name, ours, primary, after):
    mod = importlib.import_module('small_rooms.' + name)
    readers = {}

    def fr(letter):
        if letter not in readers:
            game, secondary, *pri = mod.SOURCES[letter]
            assert game == 'firered'
            r = ff.FireRed(a.firered, secondary)
            if pri:
                r.pri = ff.FRTileset(os.path.join(a.firered, 'data/tilesets/primary', pri[0]))
            readers[letter] = Reader(letter, r)
        return readers[letter]
    gym = types.SimpleNamespace(**{k: v for k, v in vars(mod).items() if not k.startswith('_')})
    gym.room = lambda S: mod.room(S, fr)
    b = argparse.Namespace(**vars(a))
    if not getattr(mod, 'SAME_PLAN', False):
        b.crystal = None
    return jg.build(a.repo, b, gym, ours, primary, after)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--firered', default='../pokefirered')
    ap.add_argument('--emerald', default='../pokeemerald')
    ap.add_argument('--crystal', default=None)
    ap.add_argument('--repo', default='.')
    ap.add_argument('rooms', nargs='*')
    a = ap.parse_args()
    ours = ff.consts(os.path.join(a.repo, 'include/constants/metatile_behaviors.h'))
    primary = gba.Primary(os.path.join(a.repo, 'data/tilesets/primary/general'))
    after, placed = AFTER, {}
    for name in ROOMS:
        mod = importlib.import_module('small_rooms.' + name)
        camel = ''.join(w.capitalize() for w in mod.TILESET.split('_'))
        if camel not in placed:         # (the two passages share one tileset)
            placed[camel], after = after, camel
        if not a.rooms or name in a.rooms:
            build(a, name, ours, primary, placed[camel])


if __name__ == '__main__':
    main()
