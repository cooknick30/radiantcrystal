"""Game Corners, cafés, Vermilion Gym, Safari Zone office (pokecrystal
gfx/tilesets/game_corner.png): FireRed Game Corner art."""
from art import FR

GC = FR('frlg_game_corner.png')
RULES = {
    0x281: GC(0x291), 0x286: GC(0x2AB), 0x288: GC(0x2B3),    # floor, stools
    0x28A: GC(0x2B8), 0x289: GC(0x2B9),                      # slot machines
    0x28F: GC(0x2A8), 0x290: GC(0x2A9),
    0x282: GC(0x287), 0x2AA: GC(0x289),                      # walls
    0x28D: GC(0x2A5),                                        # prize counter
    0x293: GC(0x2D1),                                        # exit mat
    0x29A: GC(0x2D6), 0x299: GC(0x2D6),                      # plants
}
