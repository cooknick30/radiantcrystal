"""The player's house, Elm's house, Copycat's house (pokecrystal
gfx/tilesets/players_house.png): FireRed art from Red's house
(gTileset_Building + GenericBuilding1)."""
from art import FR, room_variants
from interior import Wall, floor_from, narrow, plain_parquet, squeeze

_H = FR('frlg_generic_building_1.png')

# Crystal's back wall is one square tall: FireRed's wall and what stands or
# hangs on it squeezed into one square (interior.Wall), so the windows,
# fridge, sink and bookcases show whole under the moulding
_W = Wall(_H, 0x020, 0x028)
CUSTOM = {
    0xF20: _W.plain(),
    0xF21: _W.obj(0x020, 0x031, standing=True), 0xF22: _W.obj(0x020, 0x032, standing=True),  # sink, stove
    0xF23: _W.obj(0x02D, 0x035, standing=True),                                              # fridge
    0xF24: _W.obj(0x021, 0x029), 0xF25: _W.obj(0x022, 0x02A),                                # window
    0xF28: narrow(_W.obj(0x021, 0x029), _W.obj(0x022, 0x02A)),                               # one-square window
    0xF26: _W.obj(0x0AC, 0x0B4, standing=True), 0xF27: _W.obj(0x0AD, 0x0B5, standing=True),  # bookcase
    # Crystal's stairs take one square, with floor below: FireRed's
    # two-square staircase: its steps, under the moulding (art.ceiling)
    0xF29: plain_parquet(_H)(0x017),
}
# parquet without FireRed's grey nail dots or wall shading (interior.py)
_P = plain_parquet(_H)


def H(n):
    return CUSTOM.get(n) or _P(n)


# the end of the kitchen partition (a wall square in Crystal): a potted plant
CUSTOM[0xF2A] = squeeze(H, 0x04F, 0x05F)


RULES, VARIANTS = {}, {}

WALLS = [0x282, 0x284, 0x287, 0x288, 0x295, 0x298, 0x281, 0x2A0, 0x2A2, 0x2A3]
# FireRed's furniture as Red's house draws it, rug-less tables included
_RUG = {(106, 197, 106), (230, 213, 123)}
for n in (0x04B, 0x04C, 0x04D, 0x04E, 0x054, 0x055):
    CUSTOM[0xF000 | n] = floor_from(_H(n), H(0x001), _RUG)
for n in (0x020, 0x021, 0x022, 0x02D, 0x02B, 0x02C, 0x287, 0x28A, 0x03E, 0x05A, 0x006,
          0x016, 0x017, 0x01E, 0x01F, 0x026, 0x027, 0x009, 0x033, 0x034, 0x03B, 0x03C):
    CUSTOM[0xE000 | n] = _H(n)       # as FireRed draws it (H takes floor shading off)
BASE = {
    0x283: 0x001, 0x291: 0x001, 0x293: 0x001, 0x294: 0x001,  # parquet floor
    0x2A7: 0x001, 0x2A9: 0x001,
    0x282: 0x028, 0x2A0: 0x028, 0x295: 0x035,                # wall (lower half), fridge
    0x281: 0xF2B,                                            # window (lower half)
    0x287: 0x031, 0x288: 0x032, 0x289: 0x039, 0x28A: 0x03A,  # sink and stove
    0x297: 0x03D,                                            # fridge
    0x284: 0xE28A, 0x29A: 0xE03E, 0x285: 0xE03E,             # TV on its stand
    0x29C: 0x288,
    0x296: 0x030, 0x29E: 0x038, 0x29B: 0xE05A,               # dresser, side table
    0x28B: 0xF04B,                                           # chair
    0x28C: 0xF04C, 0x28D: 0xF04D, 0x290: 0xF054, 0x292: 0xF055,   # table
    0x2AB: 0xF054, 0x2AC: 0xF055, 0x2AD: 0xF054, 0x2AE: 0xF055,
    0x286: 0x013,                                            # exit mat
    0x28E: 0xE016, 0x28F: 0xE006,                            # stairs up, stairs down
    0x298: 0x28F, 0x299: 0x297,                              # PC
    0x2A2: 0xE033, 0x2A3: 0xE034, 0x2A4: 0xE03B, 0x2A5: 0xE03C,   # bookcase
}
WALLS = [0x282, 0x284, 0x287, 0x288, 0x295, 0x298, 0x281, 0x2A0, 0x2A2, 0x2A3, 0x28E, 0x28F]

# FireRed's staircase runs two squares down from the wall: the steps go on
# over the floor below Crystal's one-square stairs, and the parquet in the
# wall's shadow is FireRed's darker one
from art import _chain, below_wall  # noqa: E402


def _stair_foot(cell):
    if cell.outside(0, -1):
        return None
    if cell.at(0, -1) == 0x28E:
        return 'steps'
    if not cell.outside(0, -2) and cell.at(0, -2) == 0x28E:
        return 'landing'
    return None


_ch, _names = _chain(VARIANTS, 0x283)
_ch.choosers.append(_stair_foot)
_names.update({'steps': H(0xE01E), 'landing': H(0xE026)})
below_wall(VARIANTS, [0x283], WALLS, H(0xE009))
BASE[0x2A6], BASE[0x2A8] = 0x28C, 0x294       # bed

# the player's 1F, framed (art.ceiling_row): FireRed's two-square back wall,
# the ceiling row above the map holding its upper half, the stairs two squares
# wide into the right-hand frame column like FireRed's, and FireRed's darker
# parquet in the shadow of the wall
from interior import void_black  # noqa: E402
from art import ceiling_row, hflip  # noqa: E402
CUSTOM[0xF2B] = narrow(H(0x029), H(0x02A))
CUSTOM[0xF2C] = narrow(H(0x021), H(0x022))
CUSTOM[0xF40] = hflip(_H(0x032))      # Crystal's stove is left of its sink
CUSTOM[0xF41] = hflip(_H(0x031))
CUSTOM[0xF42] = hflip(_H(0x03A))
CUSTOM[0xF43] = hflip(_H(0x039))
CUSTOM[0xF44] = _H(0x009)             # parquet in the wall's shadow
CUSTOM[0xF45] = _H(0x01E)             # stairs, as FireRed draws them (with the
CUSTOM[0xF46] = _H(0x01F)             # shading H takes off other floor squares)
CUSTOM[0xF47] = _H(0x026)
CUSTOM[0xF48] = _H(0x027)
CUSTOM[0xF49] = _H(0x016)
CUSTOM[0xF4A] = _H(0x017)
CUSTOM[0xF4B] = _H(0x01D)
CUSTOM[0xF4C] = _H(0x025)
for k, n in enumerate((0x020, 0x021, 0x022, 0x02D)):     # the wall as FireRed draws it
    CUSTOM[0xF50 + k] = _H(n)
# FireRed's door mat, two squares wide, and its edge below the map
from interior import straddle  # noqa: E402
CUSTOM[0xF55] = straddle(H(0x012), H(0x013))
CUSTOM[0xF56] = straddle(H(0x013), H(0x014))
CUSTOM[0xF57] = straddle(_H(0x01A), _H(0x01B))
CUSTOM[0xF58] = straddle(_H(0x01B), _H(0x01C))
# the TV on its stand, centred across the two blocked squares under the wall
_TV = floor_from(_H(0x288), _H(0x009), [(172, 197, 180)])
CUSTOM[0xF5B] = straddle(_H(0x009), _TV)
CUSTOM[0xF5C] = straddle(_TV, _H(0x009))
room_variants(RULES, VARIANTS, BASE, 'home', '''
287 288 295 296 284 282 282 282 282 28E
289 28A 297 296 29A 29B 283 283 283 283
283 283 283 29E 283 283 283 283 283 283
283 283 283 282 28B 28C 28D 28B 283 283
283 283 283 283 28B 290 292 28B 283 283
283 283 283 283 283 291 293 283 283 283
283 283 283 283 283 283 283 283 283 283
283 283 283 283 283 283 286 286 283 283
''', '''
F40 F41 035 030 028 028 029 02A 028 F49
F42 F43 03D 038 F5B F5C F44 F44 F4B F45
F44 . . 047 . . . . F4C F47
F44 . . 04F F04B F04C F04D F04E . .
F44 . . . F04B F054 F055 F04E . .
F44 . . . . . . . . .
F44 . . . . . . . . .
F44 . . . . . F55 F56 . .
''', H)
ceiling_row(VARIANTS, H(0xE020), {
    0x295: H(0xE02D),                       # fridge
    0x281: H(0xF2C),                        # one-square window
    0x2A2: H(0xE02B), 0x2A3: H(0xE02C),     # bookcase
    0x298: H(0xE287),                       # PC
}, rooms=[('home', '''
3FE 3FE 3FE 3FE 3FE 3FE 3FE 3FE 3FE 3FE 3FE 3FE
3FD 287 288 295 296 284 282 282 282 282 28E 3FC
3FD 289 28A 297 296 29A 29B 283 283 283 283 3FC
3FD 283 283 283 29E 283 283 283 283 283 283 3FC
3FD 283 283 283 282 28B 28C 28D 28B 283 283 3FC
3FD 283 283 283 283 28B 290 292 28B 283 283 3FC
3FD 283 283 283 283 283 291 293 283 283 283 3FC
3FD 283 283 283 283 283 283 283 283 283 283 3FC
3FD 283 283 283 283 283 283 286 286 283 283 3FC
3FB 3FB 3FB 3FB 3FB 3FB 3FB 3FB 3FB 3FB 3FB 3FB
''', '''
. F50 F50 F53 F50 F50 F50 F51 F52 F50 F50 F50
. . . . . . . . . . . F4A
. . . . . . . . . . . F46
. . . . . . . . . . . F48
. . . . . . . . . . . .
. . . . . . . . . . . .
. . . . . . . . . . . .
. . . . . . . . . . . .
. . . . . . . . . . . .
. . . . . . . F57 F58 . . .
''')], make=lambda n: void_black(H(n)), keep=(0x280,))


# every room on these tiles: FireRed's door mat two squares wide with its
# edge in the frame below it, and a staircase at the right-hand wall two
# squares wide into the frame like the player's
from art import BOTTOM, CEIL, SIDE_R  # noqa: E402
from interior import straddle as _st  # noqa: E402
CUSTOM[0xF59] = void_black(CUSTOM[0xF57])
CUSTOM[0xF5A] = void_black(CUSTOM[0xF58])


def _mat(cell):
    if cell.at(1, 0) == 0x286 and not cell.outside(1, 0):
        return 'mat_l'
    if cell.at(-1, 0) == 0x286 and not cell.outside(-1, 0):
        return 'mat_r'
    return None


_ch, _names = _chain(VARIANTS, 0x286)
_ch.choosers.append(_mat)
_names.update({'mat_l': H(0xF55), 'mat_r': H(0xF56)})


def _door(cell):
    if cell.at(0, -1) != 0x286:
        return None
    return 'door_l' if cell.at(1, -1) == 0x286 else 'door_r' if cell.at(-1, -1) == 0x286 else None


_ch, _names = _chain(VARIANTS, BOTTOM)
_ch.choosers.append(_door)
_names.update({'door_l': H(0xF59), 'door_r': H(0xF5A)})


def _stairs_side(cell):
    for dy, name in ((0, 'st_top'), (-1, 'st_mid'), (-2, 'st_foot')):
        if cell.at(-1, dy) == 0x28E and cell.at(0, dy - 1) in (CEIL, SIDE_R):
            return name
    return None


_ch, _names = _chain(VARIANTS, SIDE_R)
_ch.choosers.append(_stairs_side)
_names.update({'st_top': H(0xE017), 'st_mid': H(0xE01F), 'st_foot': H(0xE027)})


def _stairs_corner(cell):
    return 'plain' if cell.at(0, 1) == SIDE_R and cell.at(-1, 1) == 0x28E else None


VARIANTS[CEIL][0].choosers.append(_stairs_corner)
