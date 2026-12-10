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
# and the League's are frozen in rebuild.py, so these touch only that map).
# Drawn like the Goldenrod Underground they open from (gate.py): FireRed's
# gatehouse floor and wall, the room's void above the wall, blue carpet in the
# two stair rooms. The shutters are FireRed's Mansion gate.
from art import below_wall  # noqa: E402
from art import _chain  # noqa: E402
from interior import floor_from  # noqa: E402
_GRASS = [(65, 230, 189), (49, 189, 172), (41, 156, 156)]
_G2 = FR('frlg_generic_building_2.png')
_FLOOR, _SHADE, _WALL, _RUG = _G2(0x281), _G2(0x284), _G2(0x28F), _G2(0x12C)


def _void(ctx):
    return Image.new('RGBA', (16, 16), (56, 56, 56, 255)), None


def _drawn(rule, pixels):
    """rule with rows of text painted on it: one letter per pixel from the
    palette below, '.' keeps the art."""
    pal = {'k': (65, 65, 82), 'g': (139, 139, 148), 'w': (222, 222, 230), 'r': (213, 74, 65),
           'y': (238, 205, 90), 'd': (41, 41, 49)}

    def f(ctx):
        b, t = rule(ctx)
        b = b.copy()
        px = b.load()
        for y, row in enumerate(pixels):
            for x, c in enumerate(row):
                if c != '.':
                    px[x, y] = pal[c] + (255,)
        return b, t
    return f


_SWITCH = _drawn(_WALL, [
    '................',
    '................',
    '....kkkkkkkk....',
    '....kwwwwwwk....',
    '....kwggggwk....',
    '....kwgrrgwk....',
    '....kwgrrgwk....',
    '....kwggggwk....',
    '....kwgyygwk....',
    '....kwwwwwwk....',
    '....kkkkkkkk....',
])
_DOOR = _drawn(_WALL, ['kkkkkkkkkkkkkkkk'] + ['kddddddddddddddk'] * 15)
RULES.update({
    0x287: _FLOOR, 0x291: _SHADE,                            # floor, floor at the door
    0x290: _WALL, 0x28E: _void, 0x28F: _void,                # wall, nothing above it
    0x2B4: _SWITCH, 0x2B7: _DOOR,                            # switches, the way to the warehouse
    0x2B9: FR('frlg_pokemon_mansion.png')(0x2F9),            # the shutters the switches open
    0x289: V(0x2A0), 0x2B8: V(0x2A0),                        # stone posts
    0x2A8: _G2(0x2B3), 0x2A9: _G2(0x2B3),                    # stairs
    0x283: _RUG,                                             # stair rooms: carpet
    0x285: floor_from(C(0x2B6), _RUG, _GRASS),               # flowers on the carpet
    0x286: over(_RUG, A('cut_tree.png', 0, 0)),              # potted trees
})
below_wall(VARIANTS, [0x287], [0x290, 0x2B4, 0x2B9], _SHADE)


def _no_room_below(cell):
    """Crystal draws a wall strip along the bottom of the rooms too; FireRed
    shows a wall only behind a room."""
    return 'void' if cell.outside(0, 1) or cell.at(0, 1) in (0x280, 0x28E, 0x28F) else None


_ch, _names = _chain(VARIANTS, 0x290)
_ch.choosers.append(_no_room_below)
_names['void'] = _void
