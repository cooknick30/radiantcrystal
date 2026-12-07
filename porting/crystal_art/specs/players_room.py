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

# the bedroom laid out like Red's: FireRed's two-square back wall (its
# upper half in the frame's ceiling row, art.ceiling_row), the PC on its desk
# with the chair, the desk the radio stands on, the TV the console plugs
# into, a one-square bookcase and the poster, all full height; the stairs
# down open in the corner with their rail in the frame beside them
from art import ceiling_row, halves, hflip  # noqa: E402
from interior import void_black  # noqa: E402
CUSTOM.update({
    0xF60: _H(0x020), 0xF61: _H(0x287), 0xF62: _H(0x096), 0xF63: _H(0x015),
    0xF64: halves(_H(0x02B), _H(0x02C)), 0xF65: halves(_H(0x033), _H(0x034)),
    0xF66: halves(_H(0x03B), _H(0x03C)),
    0xF67: _H(0x009),                      # parquet in the wall's shadow
    0xF68: _H(0x006), 0xF69: hflip(_H(0x005)), 0xF6A: hflip(_H(0x00D)),
    0xF6B: _H(0x28A), 0xF6C: _H(0x03E),
})
room_variants(RULES, VARIANTS, BASE, 'bedroom', '''
282 282 281 282 287 288 282 285
286 286 283 284 289 28A 286 286
286 286 28B 28C 286 286 286 286
286 286 286 286 286 286 286 286
286 286 286 286 28D 28E 286 286
286 286 286 286 28B 28C 286 286
''', '''
028 028 28F 086 F6B F65 0A6 F68
F67 F67 297 05A F6C F66 F67 F67
. . . . . . . .
. . . . . . . .
. . . . 28C 290 . .
. . . . 294 . . .
''', H)
ceiling_row(VARIANTS, H(0xF60), {}, rooms=[('bedroom', '''
3FE 3FE 3FE 3FE 3FE 3FE 3FE 3FE 3FE 3FE
3FD 282 282 281 282 287 288 282 285 3FC
3FD 286 286 283 284 289 28A 286 286 3FC
3FD 286 286 28B 28C 286 286 286 286 3FC
3FD 286 286 286 286 286 286 286 286 3FC
3FD 286 286 286 286 28D 28E 286 286 3FC
3FD 286 286 286 286 28B 28C 286 286 3FC
3FB 3FB 3FB 3FB 3FB 3FB 3FB 3FB 3FB 3FB
''', '''
. F60 F60 F61 F60 F60 F64 F62 F60 .
. . . . . . . . . .
. . . . . . . . . .
. . . . . . . . . .
. . . . . . . . . .
. . . . . . . . . .
. . . . . . . . . .
. . . . . . . . . .
''')], make=lambda n: void_black(H(n)))
