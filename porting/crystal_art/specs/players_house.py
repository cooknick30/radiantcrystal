"""The player's house, Elm's house, Copycat's house (pokecrystal
gfx/tilesets/players_house.png): FireRed art from Red's house
(gTileset_Building + GenericBuilding1)."""
from art import FR, room_variants
from interior import Wall, narrow, plain_parquet, squeeze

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
BASE = {
    0x283: 0x001, 0x291: 0x001, 0x293: 0x001, 0x294: 0x001,  # parquet floor
    0x2A7: 0x001, 0x2A9: 0x001,
    0x282: 0x028, 0x284: 0x028, 0x295: 0x035, 0x2A0: 0x028,  # wall (lower half), fridge
    0x281: 0xF2B,                                            # window (lower half)
    0x287: 0x031, 0x288: 0x032, 0x289: 0x039, 0x28A: 0x03A,  # sink and stove
    0x297: 0x03D,                                            # fridge
    0x285: 0x288, 0x29A: 0x288, 0x29C: 0x288,                # TV
    0x296: 0x030, 0x29E: 0x038, 0x29B: 0x03E,                # dresser, cabinet
    0x28B: 0x04B,                                            # chair
    0x28C: 0x04C, 0x28D: 0x04D, 0x290: 0x054, 0x292: 0x055,  # table
    0x2AB: 0x04C, 0x2AC: 0x04D, 0x2AD: 0x054, 0x2AE: 0x055,
    0x286: 0x013,                                            # exit mat
    0x28E: 0x01F, 0x28F: 0x01F,                              # stairs (lower half)
    0x298: 0x28F, 0x299: 0x297,                              # PC
    0x2A2: 0x0B4, 0x2A3: 0x0B5, 0x2A4: 0x11C, 0x2A5: 0x11D,  # bookcases (lower half)
}

# the player's 1F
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
031 032 035 028 028 028 029 02A 028 01F
039 03A 03D 030 288 . . . . .
. . . 038 . . . . . .
. . . F2A 04B 04C 04D 04E . .
. . . . 04B 054 055 04E . .
. . . . . . . . . .
. . . . . . . . . .
. . . . . . 013 013 . .
''', H)


# Crystal's back wall is one square tall, FireRed's two: the top row shows
# the lower half of FireRed's wall and what stands against it, and the game
# draws the upper half in the ceiling row above the map (art.ceiling_row)
CUSTOM[0xF2B] = narrow(H(0x029), H(0x02A))
CUSTOM[0xF2C] = narrow(H(0x021), H(0x022))
from art import ceiling_row  # noqa: E402
ceiling_row(VARIANTS, H(0x020), {
    0x295: H(0x02D),                    # fridge
    0x281: H(0xF2C),                    # one-square window
    0x2A2: H(0x0AC), 0x2A3: H(0x0AD),   # bookcase
    0x28E: H(0x017), 0x28F: H(0x017),   # stairs
}, rooms=[('home', '''
3FE 3FE 3FE 3FE 3FE 3FE 3FE 3FE 3FE 3FE
287 288 295 296 284 282 282 282 282 28E
''', '''
020 020 02D 020 020 020 021 022 020 017
. . . . . . . . . .
''')], make=H)
