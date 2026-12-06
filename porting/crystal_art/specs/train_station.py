"""Magnet Train stations, Fighting Dojo, Celadon and Viridian Gyms (pokecrystal
gfx/tilesets/train_station.png): FireRed gatehouse, dojo and Celadon Gym art."""
from art import FR, A, over

G2 = FR('frlg_generic_building_2.png')
C = FR('frlg_celadon_gym.png')
P = FR('frlg_pewter_gym.png')
RULES = {
    0x282: G2(0x281), 0x2A9: G2(0x284),                      # station floor
    0x28A: G2(0x28F),                                        # station wall
    0x2A4: P(0x2C0),                                         # wood floor
    0x2A2: C(0x281), 0x2A3: over(C(0x281), A('cut_tree.png', 0, 0)),  # gym lawn, hedges
    0x28C: C(0x2B6), 0x287: C(0x2B6),                        # flower beds
    0x288: G2(0x2C6),                                        # exit mat
}
