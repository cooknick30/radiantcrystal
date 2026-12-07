"""Ordinary houses (pokecrystal gfx/tilesets/house.png): FireRed house art
(gTileset_Building + GenericBuilding1)."""
from art import FR, room_variants
from interior import Wall, unshade_like

_H = FR('frlg_generic_building_1.png')

# Crystal's back wall is one square tall: FireRed's wall, window, picture,
# notice, bookcase and sink squeezed into one square (interior.Wall) so they
# show whole under the moulding instead of cut off at the room's top edge
_W = Wall(_H, 0x09B, 0x0A3)
CUSTOM = {
    0xF10: _W.plain(),
    0xF11: _W.obj(0x0AC, 0x0B4, standing=True), 0xF12: _W.obj(0x0AD, 0x0B5, standing=True),
    0xF13: _W.obj(0x0B9, 0x0C1),                 # small painting
    0xF14: _W.obj(0x09B, 0x0A6),                 # notice
    0xF15: _W.obj(0x161, 0x169),                 # window
    0xF16: _W.obj(0x0D8, 0x0E0, standing=True),  # sink
}


def H(n):
    if n in CUSTOM:
        return CUSTOM[n]
    # no FireRed wall shadow on the planks (it only shows in patches here)
    return unshade_like(_H(n), _H(0x111), _H(0x109)) if n < 0x280 else _H(n)


RULES, VARIANTS = {}, {}

BASE = {
    0x281: 0x109,                                            # plank floor
    0x285: 0xF10, 0x2A2: 0xF10, 0x29E: 0x28F, 0x29F: 0x297,               # back wall
    0x28A: 0xF15,                                            # window
    0x292: 0xF13, 0x2B3: 0xF14,                              # pictures, notices
    0x286: 0xF11, 0x287: 0xF12, 0x288: 0x11C, 0x289: 0x11D,  # bookcase
    0x2A3: 0x288,                                            # TV
    0x2A0: 0xF16, 0x2A1: 0x148,                              # sink
    0x293: 0x28F, 0x294: 0x297,                              # PC
    0x282: 0x126, 0x2B0: 0x126, 0x2B1: 0x127,                # chairs
    0x283: 0x128, 0x284: 0x129, 0x290: 0x130, 0x291: 0x131,  # table
    0x28B: 0x156, 0x28C: 0x15E,                              # potted plant
    0x28F: 0x147,                                            # exit mat
    0x29C: 0x01D,                                            # rug
}

# the house shared by 50 maps
room_variants(RULES, VARIANTS, BASE, 'house', '''
286 287 2A2 292 285 28A 285 2A0
288 289 2A3 281 281 281 281 2A1
281 281 281 281 281 281 281 281
281 281 282 283 284 282 281 281
281 281 282 290 291 282 281 281
281 281 281 281 281 281 281 281
28B 281 281 281 281 281 281 28B
28C 281 28F 28F 281 281 281 28C
''', '''
F11 F12 F10 F13 F10 F15 F10 F16
11C 11D 288 . . . . 148
. . . . . . . .
. . 126 128 129 127 . .
. . 126 130 131 127 . .
. . . . . . . .
156 . . . . . . 156
15E . 147 147 . . . 15E
''', H)


# the top row of the room ends in FireRed's wall moulding (art.ceiling)
from art import ceiling  # noqa: E402
ceiling(VARIANTS, RULES, H(0xF10), 4)
