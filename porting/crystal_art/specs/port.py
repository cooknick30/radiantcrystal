"""Cerulean Gym and the port interiors (pokecrystal gfx/tilesets/port.png):
FireRed Cerulean Gym art."""
from art import FR, G

CG = FR('frlg_cerulean_gym.png')
RULES = {
    0x283: G(0x12B), 0x285: G(0x12B), 0x2B0: G(0x12B),       # water (animated)
    0x286: CG(0x2B2), 0x284: CG(0x2B2),                      # walkways
    0x2AA: CG(0x281), 0x288: CG(0x281),                      # tiled floor
    0x281: CG(0x28E),                                        # wall
    0x2AB: CG(0x2D0), 0x2AC: CG(0x2D2),                      # statue
}
