"""Goldenrod Underground, the port passages, the Underground Path and Saffron
Gym (pokecrystal gfx/tilesets/underground.png): FireRed Saffron Gym art."""
from art import FR

SG = FR('frlg_saffron_gym.png')
RULES = {
    0x281: SG(0x281), 0x287: SG(0x281), 0x2A9: SG(0x281),    # floor panels
    0x288: SG(0x28C),                                        # partition (vertical)
    0x285: SG(0x28B), 0x28C: SG(0x28B), 0x28B: SG(0x28B),    # partition (horizontal)
    0x28F: SG(0x28B), 0x290: SG(0x28B), 0x2A7: SG(0x28B),
    0x28A: SG(0x284),                                        # corner posts
    0x28E: SG(0x293),                                        # warp panels
}
