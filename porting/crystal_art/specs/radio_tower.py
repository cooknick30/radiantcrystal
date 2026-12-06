"""Radio Towers (pokecrystal gfx/tilesets/radio_tower.png): FireRed office art
(gTileset_Building + GenericBuilding2)."""
from art import FR

G2 = FR('frlg_generic_building_2.png')
B = FR('frlg_building.png')
PC = FR('frlg_pokemon_center.png')
RULES = {
    0x281: G2(0x281), 0x2A1: G2(0x284), 0x2A4: G2(0x281),    # floors
    0x2A9: G2(0x28F), 0x282: G2(0x28F),                      # walls
    0x291: G2(0x2EA), 0x290: G2(0x2F1),                      # plants
    0x28B: PC(0x2F5),                                        # stools
    0x288: G2(0x2C6),                                        # exit mat
    0x28F: B(0x073), 0x28E: B(0x07B),                        # shelves
}
