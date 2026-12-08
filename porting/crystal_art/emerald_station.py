#!/usr/bin/env python3
"""Both Magnet Train stations on Emerald's Cable Car station.

FireRed has no station. Emerald's Cable Car station is Crystal's Magnet Train
station in small: a hall with benches and a vending machine, an attendant in
the one passage up to the platform, the track along the back wall. Crystal's
two stations use it (emerald_floors.py, tileset
data/tilesets/secondary/emerald_station), four squares wider so that the train
fits: the back wall, the railings and the hall repeat their own squares.

Emerald's cable car is a sprite; the Magnet Train is part of the room, as in
Crystal. Its art is the train this game already draws (the squares of
data/tilesets/secondary/crystal_train_station_in, which stays in the repo for
that), laid over Emerald's track and the strip of platform behind it: every
pixel of the train's squares that is not Crystal's bare track.

The officer stands in the passage like Emerald's attendant (and like Crystal's
officer in his gate), the train's door is the square above the passage's top.
Crystal's passenger goes in by one door and comes out of another; here both
are that one square, so an arriving passenger finds the officer waiting beside
it (the stations' scripts set him there, as Emerald's do with its attendant).

Crystal's people and doors move into the matching spots, once (a layout that
already has the new width is left alone). Warp numbers stay Crystal's.

rebuild.py leaves these layouts alone. Run this after changing anything here:

    python3 porting/crystal_art/emerald_station.py --emerald ../pokeemerald
    rm -f build/*/data/maps.o build/*/data/tilesets.o && make
"""
import argparse
import os
import sys

from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import gba  # noqa: E402
import frlg_floors as ff  # noqa: E402
import frlg_pokecenter as pc  # noqa: E402
import emerald_floors as ef  # noqa: E402

TILESET = 'emerald_station'
CAMEL = 'EmeraldStation'
EMERALD_LAYOUT = 'CableCarStation'      # 13x12
W, H = 17, 12
MIDDLE = 8                              # the passage's column (Emerald's 6)
PASSAGE_TOP = (MIDDLE, 4)               # where a passenger steps out of the train
DOOR = (MIDDLE, 3)                      # the train's door
OFFICER = (MIDDLE, 6)                   # Emerald's attendant
MAT = ((MIDDLE, 11), (MIDDLE + 1, 11))

# the train: this game's own squares, top row and bottom row, and the bare track beside them
TRAIN_TILESET = 'crystal_train_station_in'
TRAIN = ((0x291, 0x292, 0x295, 0x296, 0x295, 0x295, 0x299, 0x295, 0x29B, 0x29C),
         (0x293, 0x294, 0x297, 0x298, 0x2A1, 0x2A1, 0x29A, 0x297, 0x29D, 0x29E))
TRACK = (0x29F, 0x2A0)
TRAIN_DOOR = 7                          # its second door stops at the passage
TRAIN_X, TRAIN_Y = MIDDLE - TRAIN_DOOR, 2

# Emerald behaviours -> this game's
BEHAVIOURS = {
    'MB_NORMAL': 'MB_NORMAL', 'MB_COUNTER': 'MB_COUNTER', 'MB_SOUTH_ARROW_WARP': 'MB_SOUTH_ARROW_WARP',
    'MB_TRASH_CAN': 'MB_NORMAL',        # (Crystal's stations have no bin to look into)
    'MB_NON_ANIMATED_DOOR': 'MB_NON_ANIMATED_DOOR',
}


class Ours:
    """A secondary tileset of this game, drawn."""

    def __init__(self, repo, secondary):
        p = os.path.join(repo, 'data/tilesets/primary/general')
        d = os.path.join(repo, 'data/tilesets/secondary', secondary)
        self.tiles = (Image.open(os.path.join(p, 'tiles.png')), Image.open(os.path.join(d, 'tiles.png')))
        self.pals = [gba.read_jasc(os.path.join(p if i < 7 else d, 'palettes', '%02d.pal' % i)) for i in range(13)]
        self.mt = ff.u(os.path.join(d, 'metatiles.bin'), 'H')

    def _tile(self, e):
        t, p = e & 0x3FF, e >> 12
        ts, ti = (self.tiles[0], t) if t < ff.NPT else (self.tiles[1], t - ff.NPT)
        w = ts.width // 8
        idx = list(ts.crop(((ti % w) * 8, (ti // w) * 8, (ti % w) * 8 + 8, (ti // w) * 8 + 8)).getdata())
        im = Image.new('RGBA', (8, 8))
        im.putdata([(0, 0, 0, 0) if c == 0 else tuple(self.pals[p][c]) + (255,) for c in idx])
        if e & 0x400:
            im = im.transpose(Image.FLIP_LEFT_RIGHT)
        if e & 0x800:
            im = im.transpose(Image.FLIP_TOP_BOTTOM)
        return im

    def metatile(self, n):
        ent = self.mt[(n - ff.NPM) * 8:(n - ff.NPM) * 8 + 8]
        im = Image.new('RGBA', (16, 16), (0, 0, 0, 255))
        for k in range(8):
            im.alpha_composite(self._tile(ent[k]), ((k % 2) * 8, (k % 4 // 2) * 8))
        return im


def over(ours, n, bare):
    """Square n without what the bare square shows too."""
    a, b = ours.metatile(n), ours.metatile(bare)
    out = Image.new('RGBA', (16, 16), (0, 0, 0, 0))
    out.putdata([p if p != q else (0, 0, 0, 0) for p, q in zip(a.getdata(), b.getdata())])
    return out


class Station(ef.Emerald):
    """Emerald's rooms plus squares made here (the train over Emerald's squares)."""

    def __init__(self, root, repo):
        ef.Emerald.__init__(self, root, 'facility', primary='general')
        self.ours = Ours(repo, TRAIN_TILESET)
        self.made = {}

    def train(self, under, row, k, door):
        """Emerald's square `under` with square k of the train's row on it."""
        key = ('train', under, row, k)
        if key not in self.slot:
            (bottom, top), _, _ = ef.Emerald.metatile(self, under)
            im = bottom.copy()
            if top:
                im.alpha_composite(top)
            im.alpha_composite(over(self.ours, TRAIN[row][k], TRACK[row]))
            self.made[self.number(key)] = ((im, None), 'MB_NON_ANIMATED_DOOR' if door else 'MB_NORMAL', 0)
        return self.slot[key]

    def metatile(self, n):
        return self.made[n] if n in self.made else ef.Emerald.metatile(self, n)


def column(x, y):
    """Emerald's column for ours: the room is four squares wider."""
    if y <= 2:                      # the back wall: pillar, wall, two windows, in fives about the middle
        return 6 + (x - MIDDLE + 2) % 5 - 2
    if y == 3:                      # the track
        return 0
    if y <= 7:                      # the railings either side of the passage (the sign, the bench, the machine)
        return x if x < 4 else 4 if x < 7 else x - 2 if x <= 9 else 8 if x < W - 1 else 12
    if y == 11 and x in (MAT[0][0], MAT[1][0]):
        return 6 + x - MIDDLE
    return 0 if x == 0 else 12 if x == W - 1 else 1     # the hall


def station(em, plain):
    lay, grid, border = plain(EMERALD_LAYOUT)
    assert (lay['width'], lay['height']) == (13, H)
    g = [[grid[y][column(x, y)] for x in range(W)] for y in range(H)]
    for row in (0, 1):
        for k in range(len(TRAIN[row])):
            x, y = TRAIN_X + k, TRAIN_Y + row
            door = (x, y) == DOOR
            # the train is solid; its door is stepped into by the stations' scripts only
            g[y][x] = (g[y][x] & 0xF000) | 0x400 | em.train(g[y][x] & 0x3FF, row, k, door)
    assert TRAIN[1][TRAIN_DOOR] == 0x297 and g[PASSAGE_TOP[1]][PASSAGE_TOP[0]] & 0xC00 == 0
    return {'width': W, 'height': H}, g, border


def face(d):
    return {'movement_type': 'MOVEMENT_TYPE_FACE_' + d}


def events(m):
    spots = {
        'GoldenrodMagnetTrainStationOfficerScript': OFFICER + (face('DOWN'),),
        'GoldenrodMagnetTrainStationGentlemanScript': (10, 9),          # wanders the hall
        'SaffronMagnetTrainStationOfficerScript': OFFICER + (face('DOWN'),),
        'SaffronMagnetTrainStationGymGuideScript': (11, 9),             # wanders the hall
        'SaffronMagnetTrainStationTeacherScript': (3, 9, face('RIGHT')),    # the two by the benches,
        'SaffronMagnetTrainStationLassScript': (3, 8, face('UP')),          # the lass above the teacher
    }
    for o in m['object_events']:
        spot = spots[o['script']]
        o['x'], o['y'] = spot[0], spot[1]
        o.update(spot[2] if len(spot) > 2 else {})
    # the mat's two squares, then both of the train's doors: the one square above the passage
    assert len(m['warp_events']) == 4
    for w, (x, y) in zip(m['warp_events'], MAT + (DOOR, DOOR)):
        w['x'], w['y'] = x, y
    # the arrival scene: on the passage's top square, when the other station's officer has sent the train off
    (e,) = m['coord_events']
    e.update(x=PASSAGE_TOP[0], y=PASSAGE_TOP[1], var_value=e['var_value'].replace(
        'ARRIVE_FROM_SAFFRON', 'ARRIVING').replace('ARRIVE_FROM_GOLDENROD', 'ARRIVING'))
    assert e['var_value'].endswith('_ARRIVING')
    assert not m.get('bg_events')


MAPS = ['GoldenrodCity_MagnetTrainStation', 'SaffronMagnetTrainStation']


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--emerald', default='../pokeemerald')
    ap.add_argument('--repo', default='.')
    a = ap.parse_args()
    repo = a.repo
    ours = ff.consts(os.path.join(repo, 'include/constants/metatile_behaviors.h'))
    primary = gba.Primary(os.path.join(repo, 'data/tilesets/primary/general'))
    em = Station(a.emerald, repo)
    plain = em.layout
    em.layout = lambda name: station(em, plain) if name == 'station' else plain(name)
    pc.ESCALATOR, pc.BEHAVIOURS = [], BEHAVIOURS
    pc.build(repo, em, ours, primary, TILESET, CAMEL, 'FrlgShip', [('station', MAPS, events)],
             pack_tries=400, tight=True)


if __name__ == '__main__':
    main()
