"""The player's bedroom (pokecrystal gfx/tilesets/players_room.png): FireRed
art from Red's room (gTileset_Building + GenericBuilding1)."""
from art import FR, room_variants
from interior import Wall, plain_parquet

_H = FR('frlg_generic_building_1.png')
_P = plain_parquet(_H)   # no grey dots or wall shading
# the one-square back wall with the PC, dresser and shelf squeezed into it
# whole (interior.Wall)
_W = Wall(_H, 0x020, 0x028)
CUSTOM = {
    0xF30: _W.plain(),
    0xF31: _W.obj(0x287, 0x28F, standing=True),                                              # PC
    0xF32: _W.obj(0x020, 0x030, standing=True),                                              # dresser
    0xF33: _W.obj(0x02B, 0x033, standing=True), 0xF34: _W.obj(0x02C, 0x034, standing=True),  # shelf
    0xF35: _P(0x017),                                                                        # stairs (one square)
}


def H(n):
    return CUSTOM.get(n) or _P(n)
RULES, VARIANTS = {}, {}

BASE = {
    0x286: 0x001, 0x28B: 0x001, 0x28C: 0x001,                # parquet floor
    0x282: 0x028, 0x281: 0x028, 0x287: 0x033, 0x288: 0x034,  # wall, shelf (lower halves)
    0x283: 0x297, 0x284: 0x038, 0x289: 0x03B, 0x28A: 0x03C,  # PC, radio, shelf
    0x285: 0x006,                                            # stairs down
    0x28D: 0x28C, 0x28E: 0x290,                              # bed, console
}

room_variants(RULES, VARIANTS, BASE, 'bedroom', '''
282 282 281 282 287 288 282 285
286 286 283 284 289 28A 286 286
286 286 28B 28C 286 286 286 286
286 286 286 286 286 286 286 286
286 286 286 286 28D 28E 286 286
286 286 286 286 28B 28C 286 286
''', '''
028 028 28F 030 033 034 028 006
009 009 297 038 03B 03C 009 .
. . . . . . . .
. . . . . . . .
. . . . 28C 290 . .
. . . . 294 . . .
''', H)


# Crystal's back wall is one square tall, FireRed's two: the top row shows
# the lower half of FireRed's wall and what stands against it, and the game
# draws the upper half in the ceiling row above the map (art.ceiling_row)
from art import ceiling_row  # noqa: E402
ceiling_row(VARIANTS, H(0x020), {0x287: H(0x02B), 0x288: H(0x02C)}, rooms=[('bedroom', '''
3FE 3FE 3FE 3FE 3FE 3FE 3FE 3FE
282 282 281 282 287 288 282 285
''', '''
020 020 287 020 02B 02C 020 020
. . . . . . . .
''')], make=H)
