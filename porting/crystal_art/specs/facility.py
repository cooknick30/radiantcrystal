"""Mr. Pokémon's house, the Ruins research center, Silph Co., Power Plant,
Trainer House (pokecrystal gfx/tilesets/facility.png): FireRed lab art."""
from art import FR

LAB = FR('frlg_lab.png')
G2 = FR('frlg_generic_building_2.png')
RULES = {
    0x282: LAB(0x289), 0x2A4: LAB(0x289), 0x2B4: LAB(0x289),  # floors
    0x281: LAB(0x069),                                       # back wall
    0x28A: LAB(0x073), 0x289: LAB(0x283),                    # bookshelves
    0x2A1: G2(0x2F1),                                        # potted plant
    0x292: LAB(0x291),                                       # exit mat
    0x297: LAB(0x075),                                       # PC
}
