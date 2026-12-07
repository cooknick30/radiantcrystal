"""Pokémon Center interiors (pokecrystal gfx/tilesets/pokecenter.png): FireRed
Pokémon Center art (gTileset_Building + PokemonCenter)."""
from art import A, FR, room_variants
from interior import floor_from, paint, rows_from

PC = FR('frlg_pokemon_center.png')

# FireRed's counter is a U with a raised wing at each end; Crystal's room has
# the healing machine against the left wall and no room for wings, so the
# counter becomes a plain run with its own end caps.
_O, _C, _D = (82, 82, 106), (255, 131, 115), (205, 82, 65)   # outline, top, front edge
_SHADE = {(230, 222, 156), (197, 180, 139), (213, 205, 156)}
_FLOOR = PC(0x281)
CUSTOM = {
    # machine foot: the counter top ends at the wall
    0xF01: paint(PC(0x2B2), {(0, y): _O for y in range(13, 16)}),
    # counter's left end (FireRed's 0x2B9 base, no wing above it)
    0xF02: paint(rows_from(PC(0x2B9), PC(0x2BC), range(0, 6)), {(0, y): _O for y in range(0, 7)}),
    # floor by the right end of the counter, then the counter's right end
    0xF04: paint(rows_from(_FLOOR, PC(0x2B4), range(12, 16)),
                 {**{(14, y): _D for y in range(13, 16)}, **{(15, y): _O for y in range(12, 16)}}),
    0xF05: paint(rows_from(PC(0x2BD), PC(0x2BC), range(0, 6)),
                 {**{(14, y): _D for y in range(0, 6)}, **{(15, y): _O for y in range(0, 6)}}),
    0xF06: floor_from(PC(0x295), _FLOOR, _SHADE),             # PC foot, plain floor
}


def P(n):
    return CUSTOM.get(n) or PC(n)


# The room has more colours than six palettes hold, and the closest ones,
# merged first, are the floor's own three (each floor square a lighter fill in
# a darker ring) and its two shadow shades: merged, the squares come out
# hollow. So the floor's colours are kept, whatever stands on the floor goes
# on the top layer over a plain floor square (its tiles then need none of the
# floor's colours), and the packing tries harder before it merges anything.
KEEP_COLORS = [(246, 246, 205), (238, 238, 172), (230, 222, 156), (197, 180, 139), (213, 205, 156)]
LIFT_OVER = _FLOOR
PACK_SEARCH = 400


# FireRed's raised counter wing with its vase of flowers, as beside
# FireRed's healing machine
CUSTOM[0xF0C] = PC(0x2B1)
RULES, VARIANTS = {}, {}

# Crystal's stairs are one square; FireRed's escalator is 2x3, so use a
# one-square cut of it (make_johto_art.pc_stairs)
RULES[0x29A] = RULES[0x29C] = A('pc_stairs.png', 0, 0)

# Crystal quadrant -> FireRed metatile, used wherever no room template matches
BASE = {
    0x281: 0x2AA, 0x282: 0x2AB, 0x283: 0x2B2, 0x284: 0x2B3,  # healing machine
    0x285: 0x28C, 0x287: 0xF0C,                              # shelf: wall, counter wing
    0x286: 0x28C, 0x289: 0x28C, 0x294: 0x28C, 0x2A9: 0x28C,  # back wall
    0x28A: 0x2B4,                                            # counter gadget
    0x28B: 0x281, 0x288: 0x281,                              # floor, floor by counters
    0x28C: 0x2E9, 0x28E: 0x2E9, 0x28D: 0x298, 0x28F: 0x2BD,  # counter
    0x290: 0x062, 0x291: 0xF06, 0x2AD: 0x062,                # PC
    0x292: 0x2DF, 0x293: 0x2DF, 0x296: 0x2DF, 0x297: 0x2E7,  # pillars
    0x295: 0x2DE,                                            # link room doors
    0x298: 0x2EF, 0x299: 0x2F8, 0x2A5: 0x303,                # link counters
    0x2A6: 0x2F5,                                            # seats
    0x29A: 0x2D8, 0x29C: 0x2D8,                              # stairs
    0x29B: 0x2C3,                                            # exit mat
    0x2A7: 0x2D6, 0x2A8: 0x2DE,                              # Indigo doorway
    0x2AA: 0x073, 0x2AB: 0x07B,                              # Indigo shelves
    0x29D: 0x28C, 0x29E: 0x2FE, 0x2A1: 0x28C,                # Time Capsule
    0x29F: 0x2B7, 0x2A0: 0x365, 0x2A2: 0x2B7,
}

# FireRed's door mat and the floor's Poké Ball are three squares wide,
# Crystal's exit two: they sit half a square along (interior.straddle), the
# mat's middle 32 pixels on the exit's two squares
from interior import straddle  # noqa: E402
for k, (l, m, r) in enumerate(((0x289, 0x28A, 0x28B), (0x291, 0x292, 0x293), (0x299, 0x29A, 0x29B),
                               (0x2C2, 0x2C3, 0x2C4), (0x01A, 0x01B, 0x01C))):
    CUSTOM[0xF10 + 2 * k] = straddle(PC(l), PC(m))
    CUSTOM[0xF11 + 2 * k] = straddle(PC(m), PC(r))

# the Poké Ball whole: its outer halves on the squares beside those two
for k, (l, r) in enumerate(((0x289, 0x28B), (0x291, 0x293), (0x299, 0x29B))):
    CUSTOM[0xF20 + 2 * k] = straddle(_FLOOR, PC(l))
    CUSTOM[0xF21 + 2 * k] = straddle(PC(r), _FLOOR)

# the 1F room shared by 21 Centers, laid out like FireRed's: the machine
# behind the counter's left end, the TV over the nurse, the raised wing with
# its flowers at the counter's right end, the PC and map poster on the wall
room_variants(RULES, VARIANTS, BASE, 'center', '''
281 282 285 286 286 289 286 286 286 290
283 284 287 288 288 28A 288 288 288 291
28C 28C 28D 28C 28E 28F 28B 28B 28B 288
288 288 288 288 288 288 28B 28B 28B 28B
28B 28B 28B 28B 28B 28B 28B 28B 28B 28B
28B 28B 28B 28B 28B 28B 28B 2A6 2A6 28B
28B 28B 28B 28B 28B 28B 28B 28B 28B 28B
29C 28B 28B 29B 29B 28B 28B 2A6 2A6 28B
''', '''
2AA 2AB 28C 28E 28F 2AD 29E 29F 28C 062
F01 2B3 290 290 363 2B5 2C6 2C6 2C6 295
F02 2BC 2BC 298 2BC 2BD 2C5 281 281 281
2A3 2B7 2B7 2B7 2B7 2B7 2BF 281 281 281
281 281 F20 F10 F11 F21 281 281 281 281
2D1 281 F22 F12 F13 F23 281 2F5 2FD 281
2D9 281 F24 F14 F15 F25 281 281 281 281
2E1 281 281 F16 F17 281 281 2F5 2FD 281
''', P)


# Crystal's back wall is one square tall, FireRed's two: the frame around
# the room (art.ceiling_row) holds the wall's upper half above the map,
# FireRed's slanted side walls and the escalator's left half beside it, and
# the door frame under the mat. Under the slanted walls the frame columns
# are FireRed's outermost floor columns (the left wall's shadow; the right
# one's, two cushions and the cut corner), so the floor fills the room's
# whole outline as FireRed's does. Those squares are outside the map and
# cannot be stepped on. The healing animation's monitor sprite
# flashes over the TV across the top row and the ceiling row
# (field_effect.c FldEff_PokecenterHeal).
from interior import void_black  # noqa: E402
from art import ceiling_row  # noqa: E402
ceiling_row(VARIANTS, PC(0x284), {0x290: PC(0x285), 0x2AD: PC(0x285)}, rooms=[('center', '''
3FE 3FE 3FE 3FE 3FE 3FE 3FE 3FE 3FE 3FE 3FE 3FE
3FD 281 282 285 286 286 289 286 286 286 290 3FC
3FD 283 284 287 288 288 28A 288 288 288 291 3FC
3FD 28C 28C 28D 28C 28E 28F 28B 28B 28B 288 3FC
3FD 288 288 288 288 288 288 28B 28B 28B 28B 3FC
3FD 28B 28B 28B 28B 28B 28B 28B 28B 28B 28B 3FC
3FD 28B 28B 28B 28B 28B 28B 28B 2A6 2A6 28B 3FC
3FD 28B 28B 28B 28B 28B 28B 28B 28B 28B 28B 3FC
3FD 29C 28B 28B 29B 29B 28B 28B 2A6 2A6 28B 3FC
3FB 3FB 3FB 3FB 3FB 3FB 3FB 3FB 3FB 3FB 3FB 3FB
''', '''
2A0 284 284 284 286 287 284 296 297 284 285 2A6
2A8 . . . . . . . . . . 2AE
2B0 . . . . . . . . . . 2B6
2B8 . . . . . . . . . . 2BE
2B8 . . . . . . . . . . 281
2B8 . . . . . . . . . . 281
2D0 . . . . . . . . . . 2F5
2D8 . . . . . . . . . . 2FD
2E0 . . . . . . . . . . 2A2
. . . . F18 F19 . . . . . .
''')], make=lambda n: void_black(P(n)), keep=(0x280,))
