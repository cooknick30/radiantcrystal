"""Labs (pokecrystal gfx/tilesets/lab.png: Elm's lab, Earl's academy, Dragon
Shrine, Fuchsia Gym): FireRed art from Oak's lab (gTileset_Building + Lab)."""
from art import FR, room_variants

L = FR('frlg_lab.png')
RULES, VARIANTS = {}, {}

BASE = {
    0x281: 0x289, 0x292: 0x289, 0x29C: 0x289, 0x2B5: 0x289,  # floors
    0x28F: 0x285, 0x290: 0x286, 0x291: 0x286, 0x295: 0x289,  # desk fronts
    0x28A: 0x069, 0x2A4: 0x069,                              # wall
    0x28D: 0x0A0, 0x28E: 0x098,                              # windows
    0x283: 0x073, 0x284: 0x283,                              # shelves (paired below)
    0x298: 0x073,
    0x29D: 0x2A3, 0x29E: 0x2A4, 0x29F: 0x2B3, 0x2A0: 0x2B4,  # healing machine
    0x28B: 0x075, 0x28C: 0x076,                              # PC and printer
    0x286: 0x2A8, 0x287: 0x2A9, 0x288: 0x2AA,                # table with the starters
    0x289: 0x29F,                                            # gadget
    0x2A5: 0x085, 0x2A6: 0x086, 0x2A7: 0x285, 0x2A8: 0x286,  # desk
    0x282: 0x291,                                            # exit mat
}


def _pairs(top, bottom):
    """Crystal repeats one 16px shelf; FireRed's shelves are 32px wide."""
    def choose(cell):
        n = 0
        while cell.at(-n - 1, 0) == cell.at(0, 0) and cell.x - n - 1 >= 0:
            n += 1
        return 'R' if n % 2 else None
    VARIANTS[top] = (choose, {'R': L(0x074)})
    VARIANTS[bottom] = (choose, {'R': L(0x284)})


_pairs(0x283, 0x284)

# Elm's lab: the starters' table is 3 wide; give it its lower half
room_variants(RULES, VARIANTS, BASE, 'elm', '''
286 287 288
28F 290 291
''', '''
2A8 2A9 2AA
2B0 2B1 2B2
''', L)
# (no shaded floor under the walls: it showed as dark patches across the
# Fuchsia Gym maze and under lab walls)

# ---- Earl's academy: FireRed's Pokémon school desks and blackboard ----------
_S = FR('frlg_school.png')
RULES.update({
    0x29A: _S(0x288), 0x29B: _S(0x288),                      # pupils desks
    0x293: _S(0x28B), 0x294: _S(0x28C), 0x296: _S(0x28C),   # blackboard
    0x297: L(0x069),                                         # wall
    0x299: _S(0x299),                                        # teacher's desk
})


# the top row of the room ends in FireRed's wall moulding (art.ceiling)
from art import ceiling  # noqa: E402
ceiling(VARIANTS, RULES, L(0x069), 5)
