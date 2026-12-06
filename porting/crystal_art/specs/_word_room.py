"""Shared rules for the four Ruins of Alph word rooms: FireRed Tanoby Ruins
sand, walls and glyph friezes around Crystal's Unown letter tiles, which
spell the puzzle words and stay as they are."""
import os
import sys
from art import FR

T = FR('frlg_tanoby_ruins.png')


def build(name):
    sys.path.insert(0, os.path.join(os.path.dirname(__file__), '..', '..', 'crystal_port'))
    from crystal import Crystal
    import art
    c = Crystal(os.environ.get('POKECRYSTAL', os.path.join(os.path.dirname(__file__), '..', '..', '..', '..', 'pokecrystal')))
    rules = {}
    for i, (tiles, col) in enumerate(art.quad_keys(c, name)):
        q = i + 0x280
        if tiles == (0x02, 0x03, 0x03, 0x02):
            rules[q] = T(0x288)                  # sand floor
        elif set(tiles) <= {0x0A, 0x0B}:
            rules[q] = T(0x2AC)                  # side walls
        elif tiles[:2] == (0x08, 0x09):
            rules[q] = T(0x2AF)                  # corners
        elif col == 'WALL' and tiles[:2] == (0x06, 0x06):
            rules[q] = T(0x287)                  # glyph friezes
    return rules
