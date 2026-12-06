"""Johto 'modern' outdoor tileset (Azalea, Goldenrod, Routes 34-35...).

Every quadrant drawn with the same Crystal tiles as the Johto tileset takes
the Johto art (INHERIT); RULES below cover what only this tileset has.
"""
import os
import sys

from art import G, A, F, over, roof, recolor, toponly, piece, _module  # noqa: F401

INHERIT = 'johto'
J = _module('johto')
H = J.H

# Goldenrod's yellow brick walls: the house kit's siding in yellow
YELLOW = {(205, 222, 238): (246, 230, 156), (172, 189, 205): (222, 197, 115),
          (148, 164, 180): (197, 164, 90), (246, 246, 255): (255, 246, 205)}


def Y(col, row):
    return recolor(A(H, col, row), YELLOW)


RULES = {
    0x280: G(0x16E), 0x289: G(0x16E), 0x28A: G(0x16E),   # plain paving
    0x288: F('frlg_saffron_city.png', 0x2E9),                   # pink sidewalk
    0x286: J.RULES[0x286], 0x287: J.RULES[0x287],         # trees (other middle tiles)
    # yellow brick walls
    0x299: Y(3, 1), 0x2C0: Y(7, 1),
    0x2B0: Y(0, 1), 0x2C4: Y(0, 1), 0x2B1: Y(6, 1), 0x2C5: Y(6, 1),
    0x29B: Y(1, 1), 0x29C: Y(2, 1), 0x29E: Y(4, 1), 0x29F: Y(5, 1),
    0x29D: Y(0, 2), 0x29A: Y(1, 2), 0x2A0: Y(3, 2),
}

# the forest pieces use the Johto choosers: tree quadrants share their ids
VARIANTS = {0x286: J.VARIANTS[0x286], 0x287: J.VARIANTS[0x287]}

RULES.update({
    0x295: G(0x16E), 0x297: G(0x16E), 0x298: G(0x16E),      # entrance mats
    0x30E: G(0x16E), 0x30F: G(0x16E), 0x310: G(0x16E),      # street edges
})

# Goldenrod Radio Tower: FireRed Saffron office-building art (as Silph Co.)
def _S(n):
    return F('frlg_saffron_city.png', n)


RULES.update({
    0x2BC: _S(0x295), 0x2BD: _S(0x297), 0x2C3: _S(0x295),   # roofs
    0x2BE: _S(0x298), 0x2BF: _S(0x29C), 0x2C2: _S(0x29A),   # walls and windows
    0x2C6: _S(0x2A0), 0x2C7: _S(0x2A1), 0x2CA: _S(0x2A1), 0x2CB: _S(0x2A4),
    0x2C8: _S(0x2A0), 0x2C9: A('johto_house.png', 2, 2), 0x2CC: _S(0x2A1), 0x2CD: _S(0x2A4),
})

# Goldenrod Gym: FireRed's gym front (art/frlg_gym.png), door on the left
from art import room_variants, gym_front  # noqa: E402

room_variants(RULES, VARIANTS, {}, 'gym', '''
2AA 2AB 2AB 2AB 2AB 2AE
2AC 2AD 2AD 2AD 2AD 2AF
2B3 2B4 2B5 2A9 2B6 2B7
2A3 2A4 2A7 2A4 2A4 2A6
''', '''
00 1052 03 04 05 06
20 1252 23 24 25 26
30 1352 33 34 35 36
40 1452 43 44 45 46
''', gym_front)
