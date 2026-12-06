"""Olivine Lighthouse and the Fast Ship (pokecrystal gfx/tilesets/lighthouse.png):
Emerald Battle Pyramid stonework turned lighthouse grey, and S.S. Tidal cabins."""
from art import E

PY = 'em_battle_pyramid.png'
SHIP = 'em_inside_ship.png'


def grey(rule, k=1.0):
    """Sandstone -> blue-grey lighthouse stone, keeping the shading (k darkens)."""
    def f(ctx):
        b, t = rule(ctx)
        b = b.copy()
        px = b.load()
        for y in range(16):
            for x in range(16):
                r, g, bl, a = px[x, y]
                v = int((r * 3 + g * 5 + bl * 2) // 10 * k)
                px[x, y] = (int(v * 0.82), int(v * 0.86), min(255, int(v * 0.96) + 8), a)
        return b, t
    return f


TOP, FACE, FLOOR = grey(E(PY, 0x239)), grey(E(PY, 0x249), 0.85), grey(E(PY, 0x262), 0.62)
WALLS = (0x2A6, 0x299, 0x2A1, 0x29C, 0x29D, 0x2A8, 0x2A9, 0x2AE, 0x2AF)
RULES = {q: TOP for q in WALLS}
RULES.update({
    0x2C1: FACE,                                             # wall face above the floor
    0x29B: FLOOR, 0x2A4: FLOOR, 0x2AC: FLOOR, 0x2AD: FLOOR,  # stone floor
    # Fast Ship
    0x28A: E(SHIP, 0x212), 0x286: E(SHIP, 0x212), 0x28D: E(SHIP, 0x212),
    0x287: E(SHIP, 0x221), 0x288: E(SHIP, 0x221), 0x289: E(SHIP, 0x221),
})


def _face(cell):
    below = cell.at(0, 1)
    return 'face' if not cell.outside(0, 1) and below not in WALLS and below != 0x280 and below != 0x2C1 else None


VARIANTS = {q: (_face, {'face': FACE}) for q in WALLS}
