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
    0x2A5: 0x2E0, 0x2A6: 0x2E2, 0x2A7: 0x2F0, 0x2A8: 0x2F2,  # desk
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

# ---- Dragon Shrine: FireRed's Pokémon League (Lance's) orange walls with
# lamps and blue plank floor; it was left in Crystal's own art
from interior import boxes  # noqa: E402
_PL = FR('frlg_pokemon_league.png')
_FLOOR = _PL(0x2B1)
_M1, _M2, _M3 = (232, 216, 176), (200, 176, 128), (120, 96, 64)


def _mat(corner):
    """A pale round prayer mat, 2x2 squares; corner is TL, TR, BL or BR."""
    r = []
    for y in range(16):
        # rounded outline: inset 4..0 px over the first rows of the mat
        inset = max(0, 4 - y) if corner[0] == 'T' else max(0, y - 11)
        x0, x1 = (2 + inset, 15) if corner[1] == 'L' else (0, 13 - inset)
        r.append((x0, y if corner[0] == 'B' or y >= 2 else 2, x1, y, _M1))
    edge = [(r[0][0], 2, r[0][2], 2, _M3)] if corner[0] == 'T' else [(r[-1][0], 13, r[-1][2], 13, _M3)]
    body = [(x0, y0, x1, y1, c) for x0, y0, x1, y1, c in r if (corner[0] == 'T' and y1 >= 2) or (corner[0] == 'B' and y1 <= 13)]
    return boxes(_FLOOR, body + edge)


RULES.update({
    0x2B5: _FLOOR, 0x2D2: _FLOOR, 0x2D3: _FLOOR,
    0x2CE: _mat('TL'), 0x2CF: _mat('TR'), 0x2D0: _mat('BL'), 0x2D1: _mat('BR'),
})
for _q in (0x2A9, 0x2AA, 0x2C2, 0x2C3, 0x2B1, 0x2B2):
    RULES[_q] = _PL(0x284)
RULES[0x2BE], RULES[0x2BF] = _PL(0x285), _PL(0x287)          # lamps
for _q in (0x2AB, 0x2AC, 0x2C0, 0x2C1, 0x2C4, 0x2C5, 0x2B3, 0x2B4):
    RULES[_q] = _PL(0x29E)
for _q in range(0x2B6, 0x2BE):
    RULES[_q] = _PL(0x29F)                                   # side walls
for _q in range(0x2C6, 0x2CE):
    RULES[_q] = _PL(0x29F)
for _q in (0x2C4, 0x2C5, 0x2C8, 0x2C9, 0x2CC, 0x2CD):
    RULES[_q] = _FLOOR                                       # walkable squares beside the walls
