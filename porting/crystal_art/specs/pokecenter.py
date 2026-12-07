"""Pokémon Center interiors (pokecrystal gfx/tilesets/pokecenter.png): FireRed
Pokémon Center art (gTileset_Building + PokemonCenter)."""
from art import A, FR, room_variants

PC = FR('frlg_pokemon_center.png')
RULES, VARIANTS = {}, {}

# Crystal's stairs are one square; FireRed's escalator is 2x3, so use a
# one-square cut of it (make_johto_art.pc_stairs)
RULES[0x29A] = RULES[0x29C] = A('pc_stairs.png', 0, 0)

# Crystal quadrant -> FireRed metatile, used wherever no room template matches
BASE = {
    0x281: 0x2AA, 0x282: 0x2AB, 0x283: 0x2B2, 0x284: 0x2B3,  # healing machine
    0x285: 0x2CB, 0x287: 0x2CD,                              # monitor / shelf
    0x286: 0x28C, 0x289: 0x28C, 0x294: 0x28C, 0x2A9: 0x28C,  # back wall
    0x28A: 0x2B4,                                            # counter gadget
    0x28B: 0x281, 0x288: 0x2B7,                              # floor, floor by counters
    0x28C: 0x2E9, 0x28E: 0x2E9, 0x28D: 0x298, 0x28F: 0x2BD,  # counter
    0x290: 0x062, 0x291: 0x295, 0x2AD: 0x062,                # PC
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
2AA 2AB 28E 28F 2AC 2AD 29E 29F 28D 062
2B2 2B3 290 290 2B4 2B5 281 281 281 295
2B9 2BC 2BC 298 2BC 2BD 281 281 281 281
2B7 2B7 2B7 2B7 2B7 2BF 281 281 281 281
281 281 281 281 281 281 281 281 281 281
281 281 281 281 281 281 281 2F5 2FD 281
281 281 281 281 281 281 281 281 281 281
2D8 281 281 2C3 2C3 281 281 2F5 2FD 281
''', PC)


# Crystal's back wall is one square tall, FireRed's two: the top row of the
# room also gets the top of FireRed's wall (its white moulding, 0x284), so
# the wall doesn't end in a hard cut against the black above the room. The
# healing machine reaches up to the moulding and keeps its full height.
def _capped(rule):
    def f(ctx):
        b, t = rule(ctx)
        b = b.copy()
        cap, _ = PC(0x284)(ctx)
        b.paste(cap.crop((0, 0, 16, 4)), (0, 0))
        if t is not None:
            t = t.copy()
            t.paste((0, 0, 0, 0), (0, 0, 16, 4))
        return b, t
    return f


_TOP = (0x285, 0x286, 0x289, 0x290)
for _q in _TOP:
    RULES[_q] = _capped(RULES[_q])
for _q, (_c, _names) in VARIANTS.items():
    for _n in list(_names):
        if _n.startswith('center_') and _n.endswith('_0') and _q in _TOP:
            _names[_n] = _capped(_names[_n])
