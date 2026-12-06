"""The player's bedroom (pokecrystal gfx/tilesets/players_room.png): FireRed
art from Red's room (gTileset_Building + GenericBuilding1)."""
from art import FR, room_variants, below_wall

H = FR('frlg_generic_building_1.png')
RULES, VARIANTS = {}, {}

BASE = {
    0x286: 0x001, 0x28B: 0x001, 0x28C: 0x001,                # parquet floor
    0x282: 0x028, 0x281: 0x028, 0x287: 0x033, 0x288: 0x034,  # wall, shelf top
    0x283: 0x297, 0x284: 0x038, 0x289: 0x03B, 0x28A: 0x03C,  # PC, radio, shelf
    0x285: 0x016,                                            # stairs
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
028 028 28F 030 033 034 028 016
009 009 297 038 03B 03C 009 017
. . . . . . . .
. . . . . . . .
. . . . 28C 290 . .
. . . . 294 . . .
''', H)
