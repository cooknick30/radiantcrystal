"""Pokémon Center interiors (pokecrystal gfx/tilesets/pokecenter.png): FireRed
Pokémon Center art (gTileset_Building + PokemonCenter)."""
from art import A, FR, room_variants
from interior import fit_under, floor_from, key_out, object_on_wall, paint, rows_from, squeeze

PC = FR('frlg_pokemon_center.png')

# FireRed's counter is a U with a raised wing at each end; Crystal's room has
# the healing machine against the left wall and no room for wings, so the
# counter becomes a plain run with its own end caps, and the floor along the
# back wall loses FireRed's shading (it read as mismatched squares).
_O, _C, _D = (82, 82, 106), (255, 131, 115), (205, 82, 65)   # outline, top, front edge
_SHADE = {(230, 222, 156), (197, 180, 139), (213, 205, 156)}
_FLOOR = PC(0x281)
CUSTOM = {
    # machine foot: the counter top ends at the wall
    0xF01: paint(PC(0x2B2), {(0, y): _O for y in range(13, 16)}),
    # counter's left end (FireRed's 0x2B9 base, no wing above it)
    0xF02: paint(rows_from(PC(0x2B9), PC(0x2BC), range(0, 6)), {(0, y): _O for y in range(0, 7)}),
    # floor behind the nurse with the counter's back edge
    0xF03: floor_from(PC(0x290), _FLOOR, _SHADE, range(12)),
    # floor by the right end of the counter, then the counter's right end
    0xF04: paint(rows_from(_FLOOR, PC(0x2B4), range(12, 16)),
                 {**{(14, y): _D for y in range(13, 16)}, **{(15, y): _O for y in range(12, 16)}}),
    0xF05: paint(rows_from(PC(0x2BD), PC(0x2BC), range(0, 6)),
                 {**{(14, y): _D for y in range(0, 6)}, **{(15, y): _O for y in range(0, 6)}}),
    0xF06: floor_from(PC(0x295), _FLOOR, _SHADE),             # PC foot, plain floor
}
# Crystal's back wall is one square tall, FireRed's two. The top CAP rows of
# the top row are FireRed's moulding and orange trim (art.ceiling, below);
# what hangs or stands on the wall fits in the rows under it.
CAP_ROWS = (0, 1, 5, 6, 7)
CAP = len(CAP_ROWS)
_WALL = PC(0x28C)
# the TV over the nurse, cut from FireRed's two-square art. The healing
# animation's monitor sprite flashes over it and is cut the same way
# (field_effect.c FldEff_PokecenterHeal, tools/fit_monitor.py).
TV_BOX = (3, 9, 28, 24)
for _k in (0, 1):
    CUSTOM[0xF07 + _k] = object_on_wall(_WALL, PC(0x286), PC(0x287), PC(0x28E), PC(0x28F),
                                        TV_BOX, CAP, _k)
    # the map poster
    CUSTOM[0xF0A + _k] = object_on_wall(_WALL, PC(0x296), PC(0x297), PC(0x29E), PC(0x29F),
                                        (4, 12, 27, 24), CAP, _k)
# the PC's monitor on the back wall, its foot on the floor below
CUSTOM[0xF09] = fit_under(PC(0x062), _WALL, CAP)
_WALLC = [(246, 238, 164), (230, 139, 98), (131, 131, 139)]


def P(n):
    return CUSTOM.get(n) or PC(n)


def _plant(ctx):
    """FireRed's potted plant (0x28D leaves over 0x294 pot) in one floor
    square: the leaves keyed off their wall and squeezed onto the floor."""
    from PIL import Image
    leaves, _ = key_out(PC(0x28D), _WALLC)(ctx)
    pot, pt = PC(0x294)(ctx)
    pot = pot.convert('RGBA').copy()
    if pt is not None:
        pot.alpha_composite(pt.convert('RGBA'))
    col = Image.new('RGBA', (16, 32))
    col.paste(leaves.convert('RGBA'), (0, 0))
    col.paste(pot, (0, 16))
    fb, _ = _FLOOR(ctx)
    out = fb.convert('RGBA').copy()
    from interior import _sample
    top = Image.new('RGBA', (16, 16))
    # leaves (0x28D) sampled into the top nine rows, the pot (0x294's top
    # seven rows) whole below them
    for k, r in enumerate(_sample(list(range(1, 16)), 9, 3, 3) + list(range(16, 23))):
        top.paste(col.crop((0, r, 16, r + 1)), (0, k))
    out.alpha_composite(top)
    return out, None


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

# the 1F room shared by 21 Centers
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
2AA 2AB F07 F08 28C 2AC F0A F0B 28C F09
F01 2B3 F0C F03 F03 2B4 281 281 281 F06
F02 2BC 2BC 298 2BC F05 281 281 281 281
281 281 281 281 281 281 281 281 281 281
281 281 281 281 281 281 281 281 281 281
281 281 281 281 281 281 281 2F5 2FD 281
281 281 281 281 281 281 281 281 281 281
2D8 281 281 2C3 2C3 281 281 2F5 2FD 281
''', P)


# the top row of the room carries a thin band of FireRed's moulding and
# orange trim (CAP_ROWS of its upper wall, 0x284) over whatever is there
from art import ceiling  # noqa: E402
ceiling(VARIANTS, RULES, PC(0x284), CAP, rows=CAP_ROWS)
