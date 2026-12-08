#!/usr/bin/env python3
"""The player's house on FireRed's own floor plans.

Crystal's house is a 10x8 kitchen and living room under an 8x6 bedroom.
FireRed's (PalletTown_PlayersHouse_1F, 13x10, and _2F, 12x9) is the same house
drawn larger: the kitchen along the back wall on the left, the TV beside it,
the table where Mom sits, the stairs in the top right corner, the mat at the
bottom; upstairs the PC and its desk, the bookshelf, the bed on the left, the
stairs on the right. As with the labs and gyms (frlg_lab.py, frlg_gym.py)
both floors use FireRed's layout square for square on tilesets built from
FireRed's own metatiles (data/tilesets/secondary/frlg_players_house and
frlg_players_room, FireRed's numbers kept), and Crystal's people, signs and
warps move into the matching spots, once (a layout that already has
FireRed's width is left alone). Warp numbers stay Crystal's.

Downstairs
- Crystal's stove, sink and fridge are FireRed's kitchen unit (sink on the
  left, worktop on the right) and the cabinet beside it; Mom cooks at them in
  the morning and at night as she does in Crystal, and sits at the table by
  day.
- Mom meets the player on the two squares he can step onto from the foot of
  the stairs (Crystal: the two squares beside the table); her walk is redrawn
  by hand in the map's scripts.

Upstairs
- The PC is FireRed's PC, the radio stands on the desk beside it (as it has
  since the room was first redrawn), the bookshelf is FireRed's.
- Crystal's decorations keep working. FireRed's bed is the Feathery Bed and
  its rug the bare floor's place for a carpet; FireRed's notice board by the
  stairs gives way to the poster. The other beds, the carpets, the posters and
  the plants are drawn here from FireRed's own pieces (numbers 0x300 and up,
  see ROOM below) and set by Crystal_SetUpRoomDecorations
  (src/crystal_decorations.c), which names the same numbers.
- The console is Crystal's decoration, so FireRed's own NES and controller
  leave the rug; a console stands in their place in front of FireRed's TV,
  the two dolls beside the TV's stand, the big doll right of the rug.

rebuild.py leaves these layouts alone. Run this after changing anything here:

    python3 porting/crystal_art/frlg_house.py --firered ../pokefirered
    python3 porting/crystal_art/rebuild.py      (once: the old rooms' wall frames go)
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

FR_SECONDARY = 'generic_building_1'
FR_1F = 'PalletTown_PlayersHouse_1F'
FR_2F = 'PalletTown_PlayersHouse_2F'

# FireRed behaviours -> this game's. What FireRed's engine says about a TV or
# a bookshelf by itself, Crystal's own signs say here.
BEHAVIOURS = {
    'MB_NORMAL': 'MB_NORMAL', 'MB_SOUTH_ARROW_WARP': 'MB_SOUTH_ARROW_WARP',
    'MB_UP_RIGHT_STAIR_WARP': 'MB_STAIRCASE_UP_EAST', 'MB_DOWN_LEFT_STAIR_WARP': 'MB_STAIRCASE_DOWN_WEST',
    'MB_IMPASSABLE_NORTH': 'MB_IMPASSABLE_NORTH', 'MB_IMPASSABLE_SOUTH': 'MB_IMPASSABLE_SOUTH',
    'MB_KITCHEN': 'MB_NORMAL', 'MB_CABINET': 'MB_NORMAL', 'MB_TELEVISION': 'MB_NORMAL', 'MB_WINDOW': 'MB_NORMAL',
    'MB_DRESSER': 'MB_NORMAL', 'MB_BOOKSHELF': 'MB_NORMAL', 'MB_SIGNPOST': 'MB_NORMAL',
}

# ---- the bedroom's decorations ------------------------------------------------
# FireRed metatiles the decorations are made of
FLOOR, FLOOR_SHADE, WALL_TOP, WALL = 0x001, 0x009, 0x020, 0x028
BED = [0x283, 0x284, 0x285, 0x28B, 0x28C, 0x28D, 0x293, 0x294, 0x295]     # 3x3, (1,4)..(3,6)
RUG = [0x043, 0x044, 0x046, 0x053, 0x045, 0x056, 0x05B, 0x05C, 0x05E,     # 3x3 pieces of the rug
       0x035, 0x28E]                                                      # the TV and its stand on it
RUG_FIELD = 0x045
NES = (6, 6)                    # FireRed's NES and its controller, below the TV's stand
TV_STAND = 0x28E                # its lower half is the top of the NES
PLANT = (0x047, 0x04F)          # top, pot
BUSH = (0x0CA, 0x0D2)
MAP_PICTURE_TOP, MAP_PICTURE = [0x09C, 0x09D], [0x0A4, 0x0A5]    # FireRed's wall map, two squares wide
BOARD = [0x096, 0x0A6]          # FireRed's notice board: (11,0) and (11,1)
POSTER_AT = (11, 1)             # the poster's lower square

# The numbers Crystal_SetUpRoomDecorations uses (FireRed's tileset stops at 0x297)
ROOM = {
    'floor': 0x300, 'floor_shade': 0x301, 'wall_top': 0x302, 'wall': 0x303,
    'bed': 0x310,           # + 9 * (0 pink, 1 polkadot, 2 Pikachu) + square (row * 3 + column)
    'carpet': 0x330,        # + 12 * (0 red, 1 blue, 2 yellow, 3 green) + piece of RUG
    'poster': 0x360,        # + 2 * (0 Town Map, 1 Pikachu, 2 Clefairy, 3 Jigglypuff): upper, lower square
    'plant': 0x368,         # + 2 * (0 Magna, 1 Tropic, 2 Jumbo): top, pot
}

# the bed's covers: FireRed's colours below the pillow (rows 24.. of its 48)
SHEET, SHEET_SHADE, FOLD, FOLD_SHADE = (255, 255, 255), (222, 230, 230), (164, 255, 180), (106, 197, 106)
BEDS = [
    # pink
    ({SHEET: (255, 213, 222), SHEET_SHADE: (238, 180, 197), FOLD: (255, 156, 180), FOLD_SHADE: (222, 115, 148)}, None),
    # polkadot: FireRed's white sheet, blue dots
    ({FOLD: (156, 213, 255), FOLD_SHADE: (82, 148, 197)},
     lambda x, y: (139, 180, 222) if y % 4 < 2 and (x + (y // 4 % 2) * 3) % 6 < 2 else None),
    # Pikachu: yellow with its two brown stripes
    ({SHEET: (255, 230, 90), SHEET_SHADE: (230, 197, 65), FOLD: (238, 164, 49), FOLD_SHADE: (197, 123, 41)},
     lambda x, y: (148, 98, 49) if y in (34, 35, 39, 40) else None),
]
RUG_GREEN, RUG_DOT = (106, 197, 106), (230, 213, 123)
CARPETS = [
    {RUG_GREEN: (213, 98, 90), RUG_DOT: (246, 205, 123)},      # red
    {RUG_GREEN: (98, 156, 222), RUG_DOT: (189, 222, 255)},     # blue
    {RUG_GREEN: (238, 205, 82), RUG_DOT: (255, 246, 189)},     # yellow
    {RUG_GREEN: (65, 164, 98), RUG_DOT: (164, 230, 123)},      # green (darker than FireRed's own rug)
]
# posters: the picture inside the frame of FireRed's wall map. One letter a pixel.
INK = {'.': (255, 255, 255), 'y': (255, 222, 65), 'k': (65, 65, 74), 'r': (230, 82, 65), 'p': (255, 172, 189),
       'q': (230, 123, 148), 'b': (148, 98, 49), 'g': (82, 148, 197), 'w': (255, 255, 255)}
POSTERS = [
    ['.k........k.',      # Pikachu
     '.yy......yy.',
     '..yyyyyyyy..',
     '..yyyyyyyy..',
     '.yykyyyykyy.',
     '.ryyykkyyyr.',
     '.ryyyyyyyyr.',
     '..yyyyyyyy..'],
    ['.b........b.',      # Clefairy
     '.pp..qq..pp.',
     '..pppqqppp..',
     '.pppppppppp.',
     '.ppkppppkpp.',
     '.pppppppppp.',
     '.ppppqqpppp.',
     '..pppppppp..'],
    ['....pqqp....',      # Jigglypuff
     '..pppqqppp..',
     '.pppppqpppp.',
     '.pgwppppgwp.',
     '.pggppppggp.',
     '.pppppppppp.',
     '.ppppqqpppp.',
     '..pppppppp..'],
]


def recolour(img, colours, where=None, pattern=None, at=(0, 0)):
    """A copy of an RGBA layer with some colours changed. where(x, y): which
    pixels (in the bed's own 48x48, `at` = this square's corner in it);
    pattern(x, y) -> a colour drawn over the sheet's pixels."""
    if img is None:
        return None
    out = img.copy()
    for y in range(16):
        for x in range(16):
            px = out.getpixel((x, y))
            if px[3] == 0 or (where and not where(at[0] + x, at[1] + y)):
                continue
            c = colours.get(px[:3], px[:3])
            if pattern and px[:3] in (SHEET, SHEET_SHADE):
                c = pattern(at[0] + x, at[1] + y) or c
            out.putpixel((x, y), tuple(c) + (255,))
    return out


class House(ff.FireRed):
    """FireRed's house tileset with the bedroom's decorations as extra metatiles."""

    def __init__(self, root):
        super().__init__(root, FR_SECONDARY)
        v = self.virtual = {}

        def base(n):
            (b, t), name, lt = self.firered(n)
            return b, t, name, lt

        def put(n, bottom, top, name, lt):
            assert n not in v and ff.NPM + len(self.sec.attr) <= n < ff.NPM + pc.FR_SECONDARY_METATILES, hex(n)
            v[n] = ((bottom, top), name, lt)
        for key, n in (('floor', FLOOR), ('floor_shade', FLOOR_SHADE), ('wall_top', WALL_TOP), ('wall', WALL)):
            put(ROOM[key], *base(n))
        for k, (colours, pattern) in enumerate(BEDS):
            for i, n in enumerate(BED):
                b, t, name, lt = base(n)
                at = ((i % 3) * 16, (i // 3) * 16)
                b, t = (recolour(l, colours, lambda x, y: y >= 24, pattern, at) for l in (b, t))
                put(ROOM['bed'] + 9 * k + i, b, t, name, lt)
        for k, colours in enumerate(CARPETS):
            for i, n in enumerate(RUG):
                b, t, name, lt = base(n)
                put(ROOM['carpet'] + 12 * k + i, recolour(b, colours), recolour(t, colours), name, lt)
        # posters: FireRed's notice board (its frame over the two wall
        # squares, a 12x8 sheet inside) with a picture on the sheet. The Town
        # Map's is the middle of FireRed's two-square wall map.
        tops = [base(n)[1] for n in BOARD + MAP_PICTURE_TOP + MAP_PICTURE]
        board = Image.new('RGBA', (16, 32), (0, 0, 0, 0))
        board.paste(tops[0], (0, 0)); board.paste(tops[1], (0, 16))
        wide = Image.new('RGBA', (32, 32), (0, 0, 0, 0))
        for i, t in enumerate(tops[2:]):
            wide.paste(t, ((i % 2) * 16, (i // 2) * 16))
        sx, sy = 2, 14                      # the sheet's corner in the board
        town_map = wide.crop((10, 14, 22, 22))
        pictures = [town_map]
        for rows in POSTERS:
            im = Image.new('RGBA', (12, 8))
            im.putdata([INK[ch] + (255,) for row in rows for ch in row])
            pictures.append(im)
        for k, im in enumerate(pictures):
            both = board.copy()
            both.paste(im, (sx, sy))
            put(ROOM['poster'] + 2 * k, base(WALL_TOP)[0], both.crop((0, 0, 16, 16)), 'MB_NORMAL', 1)
            put(ROOM['poster'] + 2 * k + 1, base(WALL)[0], both.crop((0, 16, 16, 32)), 'MB_NORMAL', 1)
        # plants: FireRed's potted palm (as downstairs); its bushier plant;
        # the palm with a fuller crown
        floor = base(FLOOR)[0]
        palm_top, palm_pot = base(PLANT[0]), base(PLANT[1])
        bush_top, bush_pot = base(BUSH[0])[1], base(BUSH[1])[1]
        crown = Image.new('RGBA', (16, 16), (0, 0, 0, 0))
        for dx, dy in ((-4, 2), (4, 2), (0, -2), (0, 0)):
            crown.alpha_composite(palm_top[1], (max(dx, 0), max(dy, 0)),
                                  (max(-dx, 0), max(-dy, 0), 16 - max(dx, 0), 16 - max(dy, 0)))
        for k, (top, pot) in enumerate(((bush_top, bush_pot), (palm_top[1], palm_pot[1]), (crown, palm_pot[1]))):
            put(ROOM['plant'] + 2 * k, floor, top, 'MB_NORMAL', palm_top[3])
            put(ROOM['plant'] + 2 * k + 1, floor, pot, 'MB_NORMAL', palm_pot[3])

    def firered(self, n):
        """FireRed's metatile; the TV's stand without the top of the NES below it."""
        (b, t), name, lt = super().metatile(n)
        if n == TV_STAND:
            t.paste((0, 0, 0, 0), (0, 8, 16, 16))
        return (b, t), name, lt

    def metatile(self, n):
        if n in self.virtual:
            (b, t), name, lt = self.virtual[n]
            return (b.copy(), t.copy() if t else None), name, lt
        return self.firered(n)

    def layout(self, name):
        lay, g, b = super().layout(name)
        if name == FR_2F:
            g = [r[:] for r in g]
            # FireRed's NES and its controller: the rug (the console is a decoration)
            x, y = NES
            g[y][x] = RUG_FIELD | (3 << 12)
            # FireRed's notice board: the wall, with the Town Map on it
            x, y = POSTER_AT
            assert [g[y - 1][x] & 0x3FF, g[y][x] & 0x3FF] == BOARD
            g[y - 1][x] = (g[y - 1][x] & 0xFC00) | ROOM['poster']
            g[y][x] = (g[y][x] & 0xFC00) | (ROOM['poster'] + 1)
        return lay, g, b


# ---- where Crystal's squares went ---------------------------------------------
def signs(m, where):
    out = []
    for script, squares, facing in where:
        old = [b for b in m['bg_events'] if b.get('script') == script]
        assert old, script
        out += [dict(old[0], x=x, y=y, player_facing_dir=facing or 'BG_EVENT_PLAYER_FACING_ANY') for x, y in squares]
    assert {b.get('script') for b in m['bg_events']} == {s for s, _, _ in where}
    m['bg_events'] = out


def downstairs(m):
    # Mom before the Pokégear, in the morning, by day, at night; the neighbour
    spots = [(8, 4), (3, 2), (8, 4), (2, 2), (5, 4)]
    assert len(m['object_events']) == len(spots)
    for o, (x, y) in zip(m['object_events'], spots):
        o['x'], o['y'] = x, y
    for w, (x, y) in zip(m['warp_events'], [(4, 8), (4, 8), (10, 2)]):
        w['x'], w['y'] = x, y
    # the two squares the player can step onto from the foot of the stairs
    for e in m['coord_events']:
        e['x'], e['y'] = (9, 2) if e['script'] == 'PlayersHouse1F_MeetMomLeftScript' else (10, 3)
    assert len(m['coord_events']) == 2
    signs(m, [('PlayersHouse1FSinkScript', [(1, 1)], None), ('PlayersHouse1FStoveScript', [(2, 1)], None),
              ('PlayersHouse1FFridgeScript', [(3, 1), (4, 1)], None), ('PlayersHouse1FTVScript', [(6, 1)], None)])


def upstairs(m):
    spots = {
        'PlayersHouse2F_PlayersHouseGameConsoleScript': (6, 6),     # in front of FireRed's TV, where its NES was
        'PlayersHouse2F_PlayersHouseDoll1Script': (5, 5),           # left and right of the TV's stand
        'PlayersHouse2F_PlayersHouseDoll2Script': (7, 5),
        'PlayersHouse2F_PlayersHouseBigDollScript': (9, 6),         # bottom left of its 2x2
    }
    for o in m['object_events']:
        o['x'], o['y'] = spots[o['script']]
    for w in m['warp_events']:
        w['x'], w['y'] = 10, 2
    signs(m, [('PlayersHouse2F_PlayersHouseBigDollScript', [(10, 6)], None),
              ('PlayersHouse2F_PlayersHousePCScript', [(1, 1)], 'BG_EVENT_PLAYER_FACING_NORTH'),
              ('PlayersHouse2F_PlayersHouseRadioScript', [(2, 1)], None),
              ('PlayersHouse2F_PlayersHouseBookshelfScript', [(4, 1), (5, 1)], None),
              ('PlayersHouse2F_PlayersHousePosterScript', [POSTER_AT], None)])


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--firered', default='../pokefirered')
    ap.add_argument('--repo', default='.')
    a = ap.parse_args()
    repo = a.repo
    ours = ff.consts(os.path.join(repo, 'include/constants/metatile_behaviors.h'))
    primary = gba.Primary(os.path.join(repo, 'data/tilesets/primary/general'))
    fr = House(a.firered)
    # pc.build draws the Centers' escalator frames and knows the Centers' behaviours
    pc.ESCALATOR, pc.BEHAVIOURS = [], BEHAVIOURS
    pc.build(repo, fr, ours, primary, 'frlg_players_house', 'FrlgPlayersHouse', 'FrlgSafariOffice',
             [(FR_1F, ['NewBarkTown_PlayersHouse_1F'], downstairs)], pack_tries=400)
    pc.build(repo, fr, ours, primary, 'frlg_players_room', 'FrlgPlayersRoom', 'FrlgPlayersHouse',
             [(FR_2F, ['NewBarkTown_PlayersHouse_2F'], upstairs)], also=sorted(fr.virtual), pack_tries=400, tight=True)
    # the rooms as they were drew FireRed's wall around Crystal's room (the
    # frame engine): FireRed's own room has its walls inside it. rebuild.py
    # writes src/data/layout_frames.h without them.
    for name in ('NewBarkTown_PlayersHouse_1F', 'NewBarkTown_PlayersHouse_2F'):
        frame = os.path.join(repo, 'data/layouts', name, 'frame.bin')
        if os.path.exists(frame):
            os.remove(frame)


if __name__ == '__main__':
    main()
