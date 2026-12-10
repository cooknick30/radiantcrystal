"""Johto gyms and the Elite Four rooms (pokecrystal gfx/tilesets/elite_four_room.png):
FireRed gym and Pokémon League art."""
from PIL import Image
from art import FR, G, A, over, room_variants

V = FR('frlg_viridian_gym.png')
C = FR('frlg_celadon_gym.png')
L = FR('frlg_pokemon_league.png')
RULES, VARIANTS = {}, {}


def lava(rule):
    """FireRed's pond water turned to lava (FireRed has none indoors)."""
    def f(ctx):
        b, t = rule(ctx)
        b = b.copy()
        px = b.load()
        lights = [sum(px[x, y][:3]) for y in range(16) for x in range(16)]
        lo, hi = min(lights), max(lights)
        for y in range(16):
            for x in range(16):
                r, g, bl, a = px[x, y]
                k = (r + g + bl - lo) / max(1, hi - lo)          # 0 dark .. 1 bright
                px[x, y] = (int(176 + 79 * k), int(40 + 170 * k * k), int(16 + 80 * k * k * k), a)
        return b, t
    return f


LAVA = lava(G(0x12B))
RULES.update({
    0x287: V(0x281), 0x291: V(0x282),                        # gym floor, floor under the wall
    0x290: V(0x299), 0x2A7: V(0x299),                        # back wall
    0x295: V(0x2A3),                                         # Violet's raised walkway edge
    0x298: V(0x2A1), 0x299: V(0x2A9),                        # gym statue
    0x284: FR('frlg_pokemon_center.png')(0x2C3),                                         # exit mat
    0x283: C(0x281),                                         # Goldenrod floor
    0x285: C(0x2B6), 0x286: over(C(0x281), A('cut_tree.png', 0, 0)),  # flowers, hedges
    0x28A: C(0x281), 0x28B: C(0x282), 0x28C: C(0x282), 0x28D: C(0x281),  # Azalea grass
    0x29E: C(0x2B6), 0x29F: C(0x2B7), 0x2A0: C(0x281), 0x2A1: C(0x282),
    0x28E: L(0x284), 0x28F: L(0x286),                        # Elite Four stone wall
    0x2AD: L(0x285), 0x2B3: L(0x2D1), 0x2B5: L(0x2D0),       # E4 wall foot, floors
    0x2A2: L(0x293),                                         # E4 door
    0x29A: L(0x352), 0x29B: L(0x35B),                        # pillars
    0x2A3: L(0x352), 0x2A4: L(0x352), 0x2A5: L(0x35B), 0x2A6: L(0x35B),
    0x2AF: L(0x2A8), 0x2B0: L(0x2A9), 0x289: L(0x341),       # Mahogany ice, snow, ice rocks
})
for q in (0x293, 0x294, 0x296, 0x297, 0x29C, 0x29D, 0x2AA, 0x2AB, 0x2AC, 0x2AE):
    RULES[q] = LAVA                                          # Blackthorn lava

# Mahogany's back wall uses the pillar's quadrant
room_variants(RULES, VARIANTS, {}, 'mahogany', '''
29B 29B 29B 29B 29B 29B 29B 29B 29B 29B
2A7 2A7 2A7 2A7 2A7 2A7 2A7 2A7 2A7 2A7
''', '''
291 291 291 291 291 291 291 291 291 291
. . . . . . . . . .
''', V)

# ---- leftovers: Violet Gym slabs, Blackthorn statue heads, E4 walls/floors --
RULES.setdefault(0x2B2, V(0x29A))                           # Violet Gym stone blocks (walls)
RULES.setdefault(0x2B1, V(0x2A1))
RULES.setdefault(0x2A8, L(0x293))                           # exit doors (warps)
RULES.setdefault(0x2A9, L(0x293))
RULES.setdefault(0x288, L(0x285))
RULES.setdefault(0x281, L(0x2D1))
RULES.setdefault(0x282, L(0x2D0))

# ---- Goldenrod Underground switch rooms (their own tileset copy; the gyms'
# and the League's are frozen in rebuild.py, so these touch only that map) ---
from art import flat, piece  # noqa: E402
from interior import floor_from  # noqa: E402
_SC = FR('frlg_silph_co.png')
_SAND = C(0x29E)
_GRASS = [(65, 230, 189), (49, 189, 172), (41, 156, 156)]
_STAIRS = flat(piece(_SC(0x352), (8, 0, 16, 16)), piece(_SC(0x353), (0, 0, 8, 16), (8, 0)))
RULES.update({
    0x283: _SAND,                                            # back rooms: sand floor for Crystal's carpet
    0x285: floor_from(C(0x2B6), _SAND, _GRASS),              # flowers on it
    0x286: over(_SAND, A('cut_tree.png', 0, 0)),             # potted trees
    0x289: V(0x2A0), 0x2B8: V(0x2A0),                        # stone blocks, partition posts
    0x2B9: FR('frlg_pokemon_mansion.png')(0x2F9),            # the shutters the switches open: FireRed's Mansion gate
    0x2A8: _STAIRS, 0x2A9: _STAIRS,                          # stairs to the Underground and the warehouse
})
