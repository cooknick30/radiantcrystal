"""Sprout Tower, Burned Tower, Tin Tower, and the Ecruteak/Cianwood/Pewter gyms
(pokecrystal gfx/tilesets/tower.png): FireRed dojo art (gTileset_Building + PewterGym)."""
from art import FR

B = FR('frlg_building.png')

P = FR('frlg_pewter_gym.png')
RULES = {
    0x281: P(0x2C0),                                         # wood floor
    0x284: P(0x2D5), 0x285: P(0x2C9), 0x286: P(0x2CD),       # posts and partition walls
    0x294: P(0x2CF), 0x29B: P(0x2E4),                        # scrolls, vases
    0x28F: P(0x2D6), 0x290: P(0x2DE),                        # gym statue
    0x299: P(0x2E1), 0x29A: P(0x2E1),                        # exit mat
    0x2B0: P(0x2C8), 0x2B1: P(0x2C8),                        # Ecruteak's hidden path: pit and floor look alike
    0x29F: P(0x2CD),                                         # pillars
    0x2A1: P(0x2E1), 0x2A2: P(0x2E1),                        # up mats
    0x287: P(0x2C9), 0x288: P(0x2C9), 0x289: P(0x2C9), 0x28A: P(0x2C9),  # outer walls
    0x282: B(0x017), 0x283: B(0x016),                        # stairs
}
