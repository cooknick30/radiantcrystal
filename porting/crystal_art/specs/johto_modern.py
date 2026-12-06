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
