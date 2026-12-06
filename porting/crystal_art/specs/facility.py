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

# ---- machines, desks, shelves, sofas ----------------------------------------
RULES.update({
    0x283: LAB(0x2AE), 0x284: LAB(0x2B6), 0x288: LAB(0x2B6),      # wall machines
    0x28B: LAB(0x2A6), 0x28C: LAB(0x2B5),                         # desk clutter, camera
    0x28D: LAB(0x283), 0x28E: LAB(0x283), 0x291: LAB(0x283),      # shelves
    0x28F: LAB(0x293), 0x290: LAB(0x2CB),                         # plant, stand
    0x293: LAB(0x2B0), 0x294: LAB(0x2B1), 0x295: LAB(0x2B0), 0x296: LAB(0x2B1),   # tables
    0x2B2: LAB(0x2B0), 0x2B3: LAB(0x2B1),
    0x2A7: G2(0x2D6), 0x2A8: G2(0x2D7),                           # sofa
    0x2B7: LAB(0x2C2), 0x2B8: LAB(0x2B6),                         # computers
})
