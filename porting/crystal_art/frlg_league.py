#!/usr/bin/env python3
"""The Pokémon League's rooms on FireRed's own floor plans.

Crystal's four Elite Four rooms are one 10x18 room with a different floor
beside the path; its Champion's room is a long hall of statues; its Hall of
Fame a short corridor. FireRed's League has a room for each: three square
arenas (ice, rock, ghost), Lance's dragon hall behind a corridor of statues,
and the Hall of Fame. As with the gyms (frlg_gym.py), each of Crystal's rooms
uses FireRed's layout square for square on a tileset built from FireRed's own
metatiles, FireRed's numbers kept:

- Will: Lorelei's room; Bruno: Bruno's room; Koga: Agatha's room
- Karen: Agatha's room again in the dark of Crystal's own (its purples turned
  to night colours). FireRed has three such rooms and Crystal four.
- Lance: Lance's room
- the Hall of Fame: FireRed's
(tilesets frlg_league_<name>, one a room, and frlg_hall_of_fame)

The doors work as FireRed's do, with FireRed's metatiles (METATILE_FrlgLeague_*
in include/constants/metatile_labels.h): the entry shuts behind the player,
the door ahead opens when the room's master is beaten. The scenes (the walk
in, the walk up to Lance, Mary and Oak, the walk to the machine) are redrawn
by hand in each map's scripts.

rebuild.py leaves these layouts alone. Run this after changing anything here:

    python3 porting/crystal_art/frlg_league.py --firered ../pokefirered
    rm -f build/*/data/maps.o build/*/data/tilesets.o && make
"""
import argparse
import colorsys
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import gba  # noqa: E402
import frlg_floors as ff  # noqa: E402
import frlg_pokecenter as pc  # noqa: E402

# FireRed behaviours -> this game's
BEHAVIOURS = {
    'MB_NORMAL': 'MB_NORMAL',
    'MB_CAVE_DOOR': 'MB_NON_ANIMATED_DOOR',     # the open door to the next room
    'MB_ICE': 'MB_NORMAL',                      # the Hall of Fame's polished floor: nobody slides in Crystal's
}
# set by the rooms' scripts, shown by no layout: the open door (top, middle),
# the shut entry (3x2), the floor in front of Lance's shut entry
DOOR_OPEN = [0x28E, 0x296]
ENTRY_SHUT = [0x29D, 0x29E, 0x29F, 0x2A5, 0x2A6, 0x2A7]
LANCE_FLOOR = [0x311]


# ---- the Elite Four ----------------------------------------------------------------
# Crystal: in by the mat (4,17) (5,17), four steps up, the way back shuts; the
# master at (5,7); the door ahead (4,2) (5,2).
# FireRed: in at (6,12), the master at (6,5), the door ahead (6,2).
def elite(m):
    (master,) = m['object_events']
    assert (master['x'], master['y']) == (5, 7)
    master['x'], master['y'] = 6, 5
    for w in m['warp_events']:
        assert w['y'] in (17, 2)
        w['x'], w['y'] = 6, (12 if w['y'] == 17 else 2)
    assert not m.get('coord_events') and not m.get('bg_events')


# ---- Lance -----------------------------------------------------------------------
# Crystal: in at the bottom of the hall, the walk up between the statues,
# Lance at the top (5,3) with the door to the Hall of Fame behind him; the
# player is walked to his left side from the line (4,5) (5,5).
# FireRed: in at (23,13), round the corridor of statues, into the arena by its
# door (6,14..15), Lance at (6,8), the door behind him (6,5). The line is the
# arena's row 10, which the way to Lance crosses wherever the player walks.
def lance(m):
    for o in m['object_events']:
        if o['script'] == 'LancesRoomLanceScript':
            o['x'], o['y'] = 6, 8
        else:                           # Mary and Oak come in by the arena's door
            assert (o['x'], o['y']) == (4, 7)
            o['x'], o['y'] = 6, 13
    for w in m['warp_events']:
        assert w['y'] in (23, 1)
        w['x'], w['y'] = (23, 13) if w['y'] == 23 else (6, 5)
    first = m['coord_events'][0]
    m['coord_events'] = [dict(first, x=x, y=10, script='LancesRoom_Script_ApproachLance') for x in range(1, 12)]
    assert not m.get('bg_events')


# ---- the Hall of Fame --------------------------------------------------------------
# FireRed: in at (5,12), the walk up to the machine, the player at (5,4).
def hall_of_fame(m):
    (guide,) = m['object_events']
    guide['x'], guide['y'] = 5, 11          # Lance, one step ahead of the player
    for w in m['warp_events']:
        w['x'], w['y'] = 5, 12
    assert not m.get('coord_events') and not m.get('bg_events')


# ---- Karen's dark ------------------------------------------------------------------
class Night:
    """FireRed's tileset with its purples (Agatha's room) turned to the dark
    blue-greys of Karen's room in Crystal."""

    def __init__(self, fr):
        self.fr = fr
        self.layout = fr.layout
        self.seen = {}

    def colour(self, rgba):
        r, g, b, a = rgba
        h, s, v = colorsys.rgb_to_hsv(r / 255, g / 255, b / 255)
        if not a or s < 0.12 or not 0.66 <= h <= 0.95:
            return rgba
        h, s, v = 0.64, s * 0.55, v * 0.42 + 0.06
        r, g, b = colorsys.hsv_to_rgb(h, s, v)
        return tuple(int(round(c * 31)) * 255 // 31 for c in (r, g, b)) + (a,)

    def paint(self, img):
        if img is None:
            return None
        img = img.copy()
        px = img.load()
        for y in range(img.height):
            for x in range(img.width):
                c = px[x, y]
                if c not in self.seen:
                    self.seen[c] = self.colour(c)
                px[x, y] = self.seen[c]
        return img

    def metatile(self, n):
        (bottom, top), name, layer = self.fr.metatile(n)
        return (self.paint(bottom), self.paint(top)), name, layer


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
    # a tileset for each room: FireRed's League tileset holds more colours than
    # one of this game's can (it swaps palettes room by room)
    after = 'FrlgGymViridian'
    for name, layout, folder, move, also, night in (
            ('will', 'PokemonLeague_LoreleisRoom', 'WillsRoom', elite, DOOR_OPEN + ENTRY_SHUT, False),
            ('koga', 'PokemonLeague_AgathasRoom', 'KogasRoom', elite, DOOR_OPEN + ENTRY_SHUT, False),
            ('bruno', 'PokemonLeague_BrunosRoom', 'BrunosRoom', elite, DOOR_OPEN + ENTRY_SHUT, False),
            ('karen', 'PokemonLeague_AgathasRoom', 'KarensRoom', elite, DOOR_OPEN + ENTRY_SHUT, True),
            ('lance', 'PokemonLeague_LancesRoom', 'LancesRoom', lance, DOOR_OPEN + ENTRY_SHUT + LANCE_FLOOR, False)):
        fr = ff.FireRed(a.firered, 'pokemon_league')
        camel = 'FrlgLeague' + name.capitalize()
        pc.build(repo, Night(fr) if night else fr, ours, primary, 'frlg_league_' + name, camel, after,
                 [(layout, [folder], move)], also=also)
        after = camel
    pc.build(repo, ff.FireRed(a.firered, 'hall_of_fame'), ours, primary, 'frlg_hall_of_fame', 'FrlgHallOfFame',
             after, [('PokemonLeague_HallOfFame', ['HallOfFame'], hall_of_fame)])


if __name__ == '__main__':
    main()
