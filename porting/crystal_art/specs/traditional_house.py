"""Traditional Johto houses (pokecrystal gfx/tilesets/traditional_house.png):
FireRed house art over GBA-style tatami (art/tatami.png)."""
from art import FR, A, below_wall

H = FR('frlg_generic_building_1.png')
RULES, VARIANTS = {}, {}

BASE = {
    0x281: 0x0A3, 0x282: 0x0A3,                              # back wall
    0x283: 0x111, 0x28B: 0x109, 0x28A: 0x111, 0x2AC: 0x111,  # wood floor, step
    0x28C: 0x147,                                            # exit mat
    0x28F: 0x128, 0x292: 0x129, 0x291: 0x130, 0x293: 0x131,  # low table
    0x290: 0x126,                                            # cushion
    0x29B: 0x0B4, 0x29C: 0x0B5, 0x29D: 0x11C, 0x29E: 0x11D,  # cabinets
    0x2A9: 0x178, 0x2AA: 0x0A3, 0x2AB: 0x030,                # scroll, chest
    0x284: 0x073, 0x285: 0x074, 0x286: 0x07B, 0x287: 0x07C,  # souvenir shelves
}
for q, a in BASE.items():
    RULES[q] = H(a)
RULES[0x288] = A('tatami.png', 0, 0)
RULES[0x289] = A('tatami.png', 1, 0)
RULES[0x297] = RULES[0x289]
RULES[0x295] = RULES[0x288]

# ---- leftovers: tatami with edges, Kurt's workshop, shelves, stairs ---------
for _i, _q in enumerate((0x2B8, 0x29A, 0x299, 0x28D, 0x294, 0x28E, 0x2B7, 0x2B6,
                         0x2B9, 0x2B4, 0x2B3)):
    RULES[_q] = A('tatami.png', _q & 1, 0)
RULES.update({
    0x2B5: H(0x11C),
    0x2A8: H(0x0A3), 0x2AF: H(0x0A3), 0x2B1: H(0x0A3), 0x2B2: H(0x0A3), 0x2BA: H(0x0A3),
    0x2B0: H(0x0B4), 0x2A3: H(0x0B4), 0x296: H(0x073),
    0x2AE: H(0x07B), 0x2AD: H(0x07C),
    0x2A7: H(0x111), 0x2A6: H(0x111),
    0x2A5: FR('frlg_building.png')(0x017),
    0x2A1: H(0x128), 0x2A0: H(0x129), 0x29F: H(0x130), 0x298: H(0x131),
})

# ---- Route 39 Barn and the Wise Trio's room: a wooden stable --------------
# Both use Crystal's wood floor, plank wall and rail fence (0x2A8); FireRed's
# teal house wall and parquet made them read as an empty house.
from art import G  # noqa: E402
from interior import tone, boxes  # noqa: E402

_STRAW = G(0x0D9)
_PLANKS = tone(FR('frlg_ss_anne.png')(0x299), (56, 32, 16), (176, 120, 64))
_BARN_WALL = boxes(_PLANKS, [(0, 14, 15, 15, (40, 24, 8))])
_DK, _MD, _LT = (88, 56, 24), (152, 104, 48), (208, 160, 96)
_FENCE = boxes(_STRAW, [
    (0, 4, 15, 4, _LT), (0, 5, 15, 6, _MD), (0, 7, 15, 7, _DK),          # upper rail
    (0, 10, 15, 10, _LT), (0, 11, 15, 12, _MD), (0, 13, 15, 13, _DK),    # lower rail
    (2, 2, 4, 14, _MD), (2, 2, 4, 2, _LT), (2, 14, 4, 14, _DK), (5, 3, 5, 14, _DK),
    (10, 2, 12, 14, _MD), (10, 2, 12, 2, _LT), (10, 14, 12, 14, _DK), (13, 3, 13, 14, _DK),
])
RULES[0x2A8] = _FENCE


def _stable(cell):
    return 'barn' if any(0x2A8 in row for row in cell.grid) else None


VARIANTS[0x281] = (_stable, {'barn': _BARN_WALL})
VARIANTS[0x283] = (_stable, {'barn': _STRAW})
VARIANTS[0x28B] = (_stable, {'barn': _STRAW})
VARIANTS[0x2A6] = (_stable, {'barn': H(0x147)})               # side exit
VARIANTS[0x2A7] = (_stable, {'barn': H(0x147)})

# ---- the back wall: FireRed's house wall with the moulding (as house.py) ---
# Crystal's cabinets, wardrobe and radio stand on the wall row and the plank
# strip in front of it; they were drawn as teal wall blocks.
from art import ceiling  # noqa: E402
from interior import Wall, uncap  # noqa: E402

_W = Wall(H, 0x09B, 0x0A3, top=(0, 1, 2, 5))
_PLAIN = _W.plain()
_BOOK_L, _BOOK_R = _W.obj(0x0AC, 0x0B4, standing=True), _W.obj(0x0AD, 0x0B5, standing=True)
RULES.update({
    0x281: _PLAIN,
    0x29B: _BOOK_L, 0x29C: _BOOK_R, 0x2A9: _BOOK_R,          # cabinets / wardrobe
    0x29D: H(0x11C), 0x29E: H(0x11D), 0x2AA: H(0x11C), 0x2AB: H(0x11D),
    0x282: H(0x288),                                         # radio: FireRed's TV
    0x2A3: _BOOK_R,                                          # Kurt's wide cabinet
    0x29F: _W.obj(0x0B9, 0x0C1), 0x2A0: _W.obj(0x0B9, 0x0C1),   # pictures
})
VARIANTS[0x2A3] = (lambda cell: 'left' if cell.at(1, 0) == 0x2A3 else None, {'left': _BOOK_L})
VARIANTS[0x29E] = (lambda cell: 'left' if cell.at(1, 0) == 0x29E else None, {'left': H(0x11C)})
# the Dance Theater's stage: planks ending in a dark lip with posts
_LIP = [(0, 9, 15, 9, (232, 200, 144)), (0, 10, 15, 15, (88, 56, 32)), (0, 15, 15, 15, (56, 32, 16)),
        (1, 10, 2, 14, (160, 112, 64)), (9, 10, 10, 14, (160, 112, 64))]
RULES[0x2AF] = H(0x109)
RULES[0x2B1] = boxes(H(0x109), _LIP)
RULES[0x2B2] = boxes(H(0x109), _LIP[:1] + [(0, 10, 15, 12, (160, 112, 64)), (0, 13, 15, 15, (120, 80, 40))])
VARIANTS[0x29C] = (lambda cell: 'left' if cell.at(1, 0) == 0x2A9 else None, {'left': _BOOK_L})
ceiling(VARIANTS, RULES, _PLAIN, 4)
VARIANTS[0x281][1]['barn|ceil'] = _BARN_WALL

# ---- low wooden tables and counters (Kurt's tables and workbench, the
# Mahogany Mart and gift shop counter): Crystal draws them in its own art
# over several squares; they were left as tatami, which read as invisible
# walls. Drawn as one wooden slab with a front face where it ends.
_SLAB = {0x28D, 0x28E, 0x294, 0x2B3, 0x2B4, 0x2B5, 0x2B6, 0x2B7, 0x2B8, 0x2B9, 0x2BA, 0x299, 0x29A}
_TOP, _GRAIN, _EDGE, _FACE, _DARK = (216, 168, 104), (192, 144, 88), (104, 64, 32), (160, 104, 56), (72, 40, 16)


def _slab(n, s, w, e):
    rects = [(0, 0, 15, 15, _TOP), (0, 5, 15, 5, _GRAIN), (0, 11, 15, 11, _GRAIN)]
    if s:
        rects += [(0, 10, 15, 10, _EDGE), (0, 11, 15, 14, _FACE), (0, 15, 15, 15, _DARK)]
    if n:
        rects += [(0, 0, 15, 0, _EDGE)]
    if w:
        rects += [(0, 0, 0, 15, _EDGE)]
    if e:
        rects += [(15, 0, 15, 15, _EDGE)]
    return boxes(H(0x109), rects)


def _slab_edges(cell):
    bits = [int(cell.outside(dx, dy) or cell.at(dx, dy) not in _SLAB)
            for dx, dy in ((0, -1), (0, 1), (-1, 0), (1, 0))]
    return 'slab%d%d%d%d' % tuple(bits)


_SLAB_ART = {'slab%d%d%d%d' % (n, s, w, e): _slab(n, s, w, e)
             for n in (0, 1) for s in (0, 1) for w in (0, 1) for e in (0, 1)}
for _q in _SLAB:
    RULES[_q] = _slab(0, 0, 0, 0)
    VARIANTS[_q] = (_slab_edges, _SLAB_ART)
