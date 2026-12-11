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

# ---- crates, statues, stairs, plants, mats, the Rocket Base office ----------
from art import flat, piece, hflip  # noqa: E402
B = FR('frlg_saffron_gym.png')          # ids below 0x280: FireRed's building primary
SC = FR('frlg_silph_co.png')
LAB = FR('frlg_lab.png')
from interior import floor_from  # noqa: E402
_TEAL = {(106, 156, 164), (131, 189, 197), (172, 222, 230)}
_LABFLOOR = {(205, 205, 213), (164, 164, 172), (238, 238, 246)}


def _ON(rule, colors, rows=range(16)):
    """rule with its FireRed floor (colors) swapped for the Saffron Gym panel."""
    return floor_from(rule, SG(0x281), colors, rows)


_STAIRS = flat(piece(SC(0x352), (8, 0, 16, 16)), piece(SC(0x353), (0, 0, 8, 16), (8, 0)))
RULES.update({
    0x28D: B(0x099),                                         # crates: FR cardboard box
    0x284: _ON(B(0x240), {(255, 0, 255)}), 0x29E: _ON(B(0x240), {(255, 0, 255)}),   # statues
    0x286: _ON(B(0x248), {(255, 0, 255)}),                   # statue base (its corners are see-through)
    0x283: _STAIRS, 0x282: hflip(_STAIRS),                   # stairs down, up
    0x298: _ON(SC(0x34E), _TEAL), 0x299: _ON(SC(0x355), _TEAL),   # big potted plant (FR Silph)
    0x292: LAB(0x291), 0x293: LAB(0x291),                    # exit mats
    0x29A: LAB(0x2A6), 0x29B: LAB(0x2A7),                    # Rocket office machines
    0x29C: _ON(LAB(0x2B5), _LABFLOOR, range(8, 16)), 0x29D: _ON(LAB(0x2B6), _LABFLOOR, range(8, 16)),
    0x2A8: SC(0x392),                                        # drawers
})
