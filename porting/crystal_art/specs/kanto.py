"""Kanto outdoor tileset (pokecrystal gfx/tilesets/kanto.png): FireRed art."""
from art import SMALL_TREE, G, A, over, roof, recolor, toponly, piece, _module, template_variants, F, dirt, DIRT_ART, dirt_chooser, sign_on_ground  # noqa: F401

J = _module('johto')
PATH, GRASS = dirt(), G(0x001)     # FireRed route dirt

RULES = {
    # ground
    0x295: GRASS, 0x28F: GRASS,             # grass (hop down)
    0x291: PATH, 0x2A9: PATH, 0x282: PATH, 0x281: PATH, 0x280: PATH, 0x308: PATH,
    0x296: G(0x00D),                        # tall grass
    0x302: G(0x004), 0x301: G(0x004),       # flowers
    0x2E5: F('frlg_saffron_city.png', 0x2E9),
    # water
    0x2A6: G(0x12B), 0x2AD: G(0x123), 0x2AE: G(0x12A), 0x2B0: G(0x12C),
    # plateau and cliffs
    0x28C: G(0x071), 0x2BC: G(0x070),      # rock, and its left side (rock lies to the right of it)
    0x28E: G(0x079), 0x2BE: G(0x072), 0x2BF: G(0x07A), 0x2D1: G(0x069),
    # a hollow's top-left corner (rock above and to the left, the face running right)
    0x2C4: G(0x0B2),
    0x290: G(0x087), 0x2AA: over(PATH, J.LIP_DOWN),   # ledges
    # posts and fences
    0x2A5: G(0x0E7),                        # grey bollards (see _fence)
    0x2AB: G(0x0DE),                        # wooden posts
    # trees
    0x29D: SMALL_TREE,
}


def _forest(cell):
    """Kanto's forest blocks repeat one tree quadrant; use x/y parity for the
    FireRed forest pieces."""
    T = 0x29D
    side = 'L' if cell.x % 2 == 0 else 'R'
    partner = cell.at(1 if side == 'L' else -1, 0) == T
    up = cell.at(0, -1) == T or cell.outside(0, -1)
    down = cell.at(0, 1) == T or cell.outside(0, 1)
    if not partner or (not up and not down):
        return 'single'
    if not up:
        return 'top' + side
    if not down:
        return 'bottom' + side
    return ('upper' if cell.y % 2 == 1 else 'lower') + side


VARIANTS = {
    0x29D: (J.forest({0x29D}, set()), J.FOREST_ART),
    0x295: J.GRASS_TUFTS,
}


# ---- grey bollards: FireRed's grey fence ------------------------------------
# Crystal stands one round bollard on every square of a row, a column or a
# whole block. FireRed's fence has posts along a row only; a column is a thin
# rail at the square's left or right, joined to the rows by corner pieces. So
# a bollard takes its piece from the bollards around it: rows stay rows,
# columns become rails with their corners, and a block is fenced around its
# outline with plain ground inside (it stays a wall, as every bollard is).
BOLLARD = {0x2A5}


def _fence(cell):
    def b(dx, dy):
        return not cell.outside(dx, dy) and cell.at(dx, dy) in BOLLARD

    def wide(dy):               # bollards on both sides of the square dy below
        return b(-1, dy) and b(1, dy)
    n, s, e, w = b(0, -1), b(0, 1), b(1, 0), b(-1, 0)
    # a rail joins this square to the one above or below, unless both lie
    # inside a block's top or bottom edge
    up = n and not (wide(0) and wide(-1))
    down = s and not (wide(0) and wide(1))
    if not up and not down:
        return 'in' if n and s and e and w else None
    # the rail's side: the same down the whole column, set by where its rows
    # go off (a row to the right: rail on the left, the outer side)
    top = bottom = 0
    while b(0, top - 1):
        top -= 1
    while b(0, bottom + 1):
        bottom += 1
    rows = [top, bottom] + list(range(top + 1, bottom))
    # A column that runs on into the next map: each map sees only the six
    # rows of the other beside the join, so those twelve rows set the side
    # (nearest the join first), or the rail would jog at the join.
    join = next((dy for dy in range(top, bottom) if cell.own(0, dy) != cell.own(0, dy + 1)), None)
    if join is not None:
        rows = sorted(range(max(top, join - 5), min(bottom, join + 6) + 1), key=lambda dy: (abs(2 * (dy - join) - 1), dy))
    side = 'L'
    for dy in rows:
        if b(1, dy) != b(-1, dy):
            side = 'L' if b(1, dy) else 'R'
            break
    # FireRed's pieces stand the rail on one post of a pair. The pair's other
    # post belongs to the row going off on its side; with no row there, the
    # piece with the rail's post alone (a row leaving the far way still joins
    # it), so no post is left standing past the corner.
    paired = w if side == 'R' else e
    if up and down:
        # a row that ends at the column: the rail runs through a pair of posts
        # there, so the row joins it (not where two columns stand side by side)
        tee = (e and not b(1, -1) and not b(1, 1)) or (w and not b(-1, -1) and not b(-1, 1))
        return ('tee' + ('' if paired else 'end') if tee else 'rail') + side
    return ('top' if down else 'bottom') + ('' if paired else 'end') + side


VARIANTS[0x2A5] = (_fence, {
    'in': GRASS,
    'railL': G(0x0F4), 'railR': G(0x0F5),
    'teeL': over(G(0x0EC), toponly(G(0x0FC))), 'teeR': over(G(0x0ED), toponly(G(0x0FD))),
    'teeendL': over(G(0x0EF), toponly(G(0x0F7))), 'teeendR': over(G(0x0EE), toponly(G(0x0F6))),
    'topL': G(0x0EC), 'topR': G(0x0ED), 'topendL': G(0x0EF), 'topendR': G(0x0EE),
    'bottomL': G(0x0FC), 'bottomR': G(0x0FD), 'bottomendL': G(0x0F7), 'bottomendR': G(0x0F6),
})


# ---- buildings: the Johto house kit, roofs in each town's Crystal colors ------
H = J.H
RULES.update({
    # four-row buildings (two roof rows, two wall rows)
    0x297: roof(A(H, 0, 0)), 0x298: roof(A(H, 1, 0)), 0x29B: roof(A(H, 2, 0)),
    0x299: roof(A(H, 3, 0)), 0x29A: roof(A(H, 4, 0)), 0x29C: roof(A(H, 5, 0)),
    0x29E: A(H, 0, 1), 0x29F: A(H, 7, 1), 0x2A3: A(H, 6, 1),
    0x2A0: A(H, 0, 2), 0x288: A(H, 1, 2), 0x286: A(H, 2, 2), 0x2A4: A(H, 3, 2),
    # two-row houses (one roof row, one wall row)
    0x283: roof(A(H, 6, 0)), 0x284: roof(A(H, 7, 0)), 0x287: roof(A(H, 8, 0)),
    0x285: A(H, 0, 2), 0x289: A(H, 3, 2), 0x2C9: A(H, 1, 2),
    0x293: A(H, 4, 1), 0x294: A(H, 2, 1),
})
template_variants(VARIANTS, [[0x2B1, 0x2B2, 0x2B2, 0x2B5],
                             [0x2B3, 0x2B4, 0x2B4, 0x2B6],
                             [0x2F6, 0x2F9, 0x2CC, 0x2FB],
                             [0x2CD, 0x286, None, 0x2FF]],
                  {'mart': (0x300, 0), 'pc': (0x2FE, 4)}, 'johto_mart_center.png')


# ---- leftovers: big buildings, streets, bridges, water edges, ledges ----------
from art import F  # noqa: E402

SAF = 'frlg_saffron_city.png'
LAV = 'frlg_lavender_town.png'


def S(n):
    return F(SAF, n)


RULES.update({
    # big grey-roofed buildings -> FireRed Saffron buildings
    0x2B1: S(0x295), 0x2B2: S(0x296), 0x2B5: S(0x297),
    0x2B3: S(0x2A5), 0x2B4: S(0x2A6), 0x2B6: S(0x2A7),
    0x2CB: S(0x298), 0x2F6: S(0x298),
    0x2CC: S(0x299), 0x2F7: S(0x299), 0x2CF: S(0x29A), 0x2F9: S(0x29A),
    0x2F8: S(0x29B), 0x2D0: S(0x29B),
    0x2FA: S(0x29C), 0x2FB: S(0x29C),
    0x2CD: S(0x2A0), 0x2CE: S(0x2A1), 0x2FF: S(0x2A4),
    # street curbs and the Cycling Road edges
    0x2B7: PATH, 0x2B8: PATH, 0x2B9: PATH, 0x2BA: PATH, 0x2BB: PATH,
    0x2C0: PATH, 0x2C1: PATH, 0x2C2: PATH, 0x2DA: PATH, 0x2DB: PATH,
    0x2EF: PATH, 0x2F0: PATH,
    # signs, caves, Cut trees
    0x292: over(PATH, toponly(G(0x003))),
    0x28D: G(0x0A9),
    0x2CA: over(GRASS, A('cut_tree.png', 0, 0)),
    # water edges
    0x307: G(0x123), 0x2AC: G(0x12B), 0x2AF: G(0x12B), 0x2C5: G(0x12B), 0x2C6: G(0x12B),
    # ledges on grass and cliff corners
    0x2C7: G(0x087), 0x2C8: G(0x087),
    0x2E7: GRASS, 0x2E8: GRASS, 0x2EA: GRASS, 0x2EC: GRASS,
    # Crystal draws these lips on the far side of the square the player hops
    # over (2E6 left of a hop-left square, 2E9 right of a hop-right one)
    0x2E6: over(GRASS, J.LIP_LEFT), 0x2E9: over(GRASS, J.LIP_RIGHT),
    0x2EB: over(GRASS, J.LIP_LEFT, J.LIP_DOWN), 0x2ED: over(GRASS, J.LIP_RIGHT, J.LIP_DOWN),
    0x2D9: G(0x068), 0x2D2: G(0x06A),      # a rock's top corners, left and right
    0x2C3: G(0x0B3),                       # a hollow's top-right corner
    0x2BD: G(0x078),                       # a rock's bottom-left corner (0x2BF: bottom-right)
})

RULES.update({
    0x28A: PATH, 0x2A7: PATH, 0x2A8: PATH,                  # entrance mats
    0x2EE: over(PATH, J.LIP_DOWN),
    0x2DE: PATH, 0x2DF: PATH, 0x2F1: PATH, 0x2F2: PATH,     # curb corners
})

# ---- gyms: FireRed's gym front (art/frlg_gym.png, cut from Pewter City) --------
from art import room_variants, gym_front, halves  # noqa: E402

# ---- Saffron's Fighting Dojo: FireRed's own dojo building -----------------------
# Crystal draws the Dojo as a second Gym, sign and all. FireRed gives it a
# building of its own (a low wooden hall with an open doorway and no GYM
# sign), six squares wide like Crystal's, so its art goes on Crystal's
# squares. Two things differ. FireRed's is five squares tall and Crystal's
# four: one of the two plain roof rows is left out. FireRed's doorway is in
# the fourth column and Crystal's door in the fifth: the doorway stays on
# Crystal's door square, with one more panel of the hall's plain wall on its
# left and the short wall on its right left out. Only Saffron has a Gym
# standing right against a six-wide one, so the template names the Gym's
# first column as well (and comes before 'gym', which would match too).
SAF = 'frlg_saffron_city.png'
_SAF_PAVING = {(189, 189, 139), (148, 148, 98), (213, 213, 164)}   # FireRed's Saffron paving


def _saf_right(n):
    """The right half of FireRed square n, twice over (its plain wall)."""
    i = n - 0x280
    return halves(A(SAF, i % 16, i // 16, dx=8), F(SAF, n))


def _dojo(n):
    if n >= 0x8000:                 # the Gym next door, as the gym8 template draws it
        return gym_front(n - 0x8000)
    kind, n = n >> 12, n & 0xFFF
    rule = _saf_right(n) if kind == 1 else halves(F(SAF, n), F(SAF, n + 0xF)) if kind == 2 else F(SAF, n)
    ridge = n in (0x330, 0x331, 0x31F, 0x332)

    def f(ctx):
        # what FireRed has behind the ridge (trees, a lamp post) and under
        # the walls (its paving) makes way for this map's own ground
        b, _ = rule(ctx)
        im = b.convert('RGBA').copy()
        px = im.load()
        for y in range(16):
            for x in range(16):
                if (ridge and y < _DOJO_RIDGE) or px[x, y][:3] in _SAF_PAVING:
                    px[x, y] = (0, 0, 0, 0)
        gb, gt = PATH(ctx)
        gb = gb.convert('RGBA').copy()
        if gt is not None:
            gb.alpha_composite(gt.convert('RGBA'))
        return gb, im
    return f


_DOJO_RIDGE = 9     # the roof's cap begins on this pixel row of FireRed's ridge squares
room_variants(RULES, VARIANTS, {}, 'dojo', '''
297 298 298 298 298 29B 297
299 29A 29A 29A 29A 29C 299
29E 29F 2A1 2A2 29F 2A3 29E
2A0 288 288 288 286 2A4 2A0
''', '''
330 331  31F  331 31F 332  8000
340 341  341  341 341 342  8020
335 132C 336  337 32B 232C 8030
33D 1334 33E  33F 333 2334 8040
''', _dojo)

# the six-wide gym block of Viridian, Pewter, Vermilion, Celadon, Fuchsia, Saffron
room_variants(RULES, VARIANTS, {0x2A1: 0x42, 0x2A2: 0x43}, 'gym', '''
297 298 298 298 298 29B
299 29A 29A 29A 29A 29C
29E 29F 2A1 2A2 29F 2A3
2A0 288 288 288 286 2A4
''', '''
00 01 1025 1052 03 1046
20 21 1225 1252 23 1246
30 31 1325 1352 33 1346
40 41 1425 1452 43 1446
''', gym_front)

# Cerulean's eight-wide gym
room_variants(RULES, VARIANTS, {}, 'gym8', '''
297 298 298 298 298 298 298 29B
299 29A 29A 29A 29A 29A 29A 29C
29E 29F 2A1 2A2 2A1 2A2 29F 2A3
2A0 288 288 288 288 288 286 2A4
''', '''
00 01 1025 05 05 1052 03 1046
20 21 1225 25 25 1252 23 1246
30 31 1325 35 35 1352 33 1346
40 41 1425 45 45 1452 43 1446
''', gym_front)

# ---- last GBC pieces: house fronts, Indigo brick, Pewter Museum roof, signs ----
MC = 'johto_mart_center.png'
RULES.update({
    0x2D3: A(H, 0, 1), 0x2D7: A(H, 6, 1),                  # eaves (Pallet, Route 25)
    0x2D4: A(H, 7, 1), 0x2D6: A(H, 7, 1),                  # windows
    0x2D5: A(H, 0, 2), 0x2D8: A(H, 3, 2),                  # lower walls
    0x2F3: A(H, 7, 1), 0x2F4: A(H, 2, 2), 0x2F5: A(H, 3, 2),   # gatehouse fronts
    0x2E3: S(0x29A), 0x2E4: S(0x299),                      # Indigo Plateau brick
    # Pewter Museum's second roof tier
    0x303: roof(A(H, 0, 0)), 0x2FC: roof(A(H, 1, 0)), 0x305: roof(A(H, 2, 0)),
    0x304: roof(A(H, 3, 0)), 0x2FD: roof(A(H, 4, 0)), 0x306: roof(A(H, 5, 0)),
    0x300: A(MC, 2, 3, dx=8, dy=-4), 0x2FE: A(MC, 6, 3, dx=9, dy=-4),   # MART / POKé signs
    0x2E1: G(0x0B3),                                       # ledge end on a cliff
})


# ---- the big buildings' roofs on grass and paths -----------------------------------
# FireRed's Saffron roof pieces carry Saffron's pale paving behind their top
# corners. That is right in the paved cities (0x2E5 around); a gate house on a
# route or a building in a grassy town showed a strip of paving behind its roof.
# There the paving becomes grass (and a path where ground_variants below finds one).
from art import reground, _chain, is_sheet_grass  # noqa: E402
_PAVING = {(222, 222, 205), (180, 180, 164), (205, 205, 189)}


def _stood_on(ground, rule, pred):
    """rule's art without the ground it carries (the pixels pred holds for) on
    the top layer, a General ground square under it. The ground square costs
    no palette room, and the art keeps to its own colours: drawn as one layer,
    roof and rock (or roof and grass) would have to share a palette."""
    def f(ctx):
        from PIL import Image
        b, t = rule(ctx)
        im = b.convert('RGBA').copy()
        if t is not None:
            im.alpha_composite(t.convert('RGBA'))
        px = im.load()
        for y in range(16):
            for x in range(16):
                if pred(px[x, y]):
                    px[x, y] = (0, 0, 0, 0)
        gb, gt = ground(ctx)
        gb = gb.convert('RGBA').copy()
        if gt is not None:
            gb.alpha_composite(gt.convert('RGBA'))
        return gb, im
    return f
_PAVED = {0x2E5}


def _paved(cell):
    near = any(not cell.outside(dx, dy) and cell.at(dx, dy) in _PAVED
               for dy in (-1, 0, 1) for dx in (-2, -1, 0, 1, 2))
    return 'paved' if near else None


for _q in (0x2B1, 0x2B2, 0x2B5):
    _c, _names = _chain(VARIANTS, _q)
    _c.choosers.append(_paved)
    _names['paved'] = RULES[_q]
    RULES[_q] = _stood_on(GRASS, RULES[_q], lambda c: tuple(c[:3]) in _PAVING)


# a house door in a big building's wall (Route 6's gate house): the wall beside
# it is the building's, not the house kit's blank panel
def _big_wall(cell):
    big = {0x2CD, 0x2CE, 0x2FF}
    return 'big' if cell.at(-1, 0) in big or cell.at(1, 0) in big else None


_c, _names = _chain(VARIANTS, 0x288)
_c.choosers.append(_big_wall)
_names['big'] = S(0x2A1)


# ---- dirt rims and signs on grass --------------------------------------------
GRASSY = {0x295, 0x28F, 0x296, 0x302, 0x301, 0x29D, 0x2CA, 0x2C7, 0x2C8,
          0x2E6, 0x2E7, 0x2E8, 0x2E9, 0x2EA, 0x2EB, 0x2EC, 0x2ED}
_KPATHS = {0x291, 0x2A9, 0x282, 0x281, 0x280, 0x308, 0x292}
for _p in (0x291, 0x2A9, 0x282, 0x281, 0x280, 0x308):
    VARIANTS[_p] = (dirt_chooser(GRASSY, _KPATHS), DIRT_ART)


VARIANTS[0x292] = sign_on_ground(GRASSY, _KPATHS, GRASS, toponly(G(0x003)))


# FireRed forest grammar (see johto.py): tips on the squares above forests
_KCANOPY = {0x295, 0x291, 0x296, 0x281, 0x282, 0x302, 0x308}   # what stands above Kanto forests
_KFOREST = {k: v for k, v in J.FOREST_ART.items() if k not in ('RLE', 'RRE')}   # metatile budget


_KTOPS = set(_KCANOPY)


def _kforest(cell, f=J.forest({0x29D}, _KCANOPY, tops=_KTOPS)):
    n = f(cell)
    return n[:2] if n and n[0] == 'R' else n


VARIANTS[0x29D] = (_kforest, _KFOREST)
_KTIP_WATER = set()      # the water that carries a tip (filled in below)
J.add_canopy(VARIANTS, RULES, _KCANOPY, {0x29D}, plain={0x291, 0x2A9, 0x282, 0x281, 0x280, 0x308}, tops=_KTOPS,
             water=_KTIP_WATER)


# ---- posts, cliffs and roof corners on the ground around them (see johto.py) ----
from art import is_sheet_grass, ground_variants, not_grass  # noqa: E402
_KDIRTY = {0x291, 0x2A9, 0x282, 0x281, 0x280, 0x308, 0x2B7, 0x2B8, 0x2B9, 0x2BA, 0x2BB, 0x2C0, 0x2C1,
           0x2C2, 0x2DA, 0x2DB, 0x2EF, 0x2F0, 0x28A, 0x2A7, 0x2A8, 0x2DE, 0x2DF, 0x2F1, 0x2F2, 0x292,
           0x2AA, 0x2EE}
# A rock's left side and top corners show the ground beside them; where more
# rock lies there (one height of a mountain against the next) they show rock.
_ROCKY = {0x28C, 0x2D1, 0x2BC, 0x2BE, 0x2D9, 0x2D2, 0x28E, 0x2C4, 0x2BF, 0x2C3, 0x2BD}


def _on_rock(*sides):
    def choose(cell):
        rock = all(not cell.outside(dx, dy) and cell.at(dx, dy) in _ROCKY for dx, dy in sides)
        return 'rock' if rock else None
    return choose


def _rock_under(rule):
    """The piece (FireRed draws it on the top layer) with rock under it."""
    def f(ctx):
        from PIL import Image
        _, t = rule(ctx)
        rb, rt = G(0x071)(ctx)
        rock = rb.convert('RGBA').copy()
        if rt is not None:
            rock = Image.alpha_composite(rock, rt.convert('RGBA'))
        return rock, t
    return f


for _q, _sides in ((0x2D9, ((0, -1), (-1, 0))), (0x2D2, ((0, -1), (1, 0))), (0x2BC, ((-1, 0),)),
                    (0x2D1, ((0, -1),))):
    assert _q not in VARIANTS
    VARIANTS[_q] = (_on_rock(*_sides), {'rock': _rock_under(RULES[_q])})
# The same for a rock's right side, its foot and its bottom corners, in the
# pieces FireRed draws for one height of a mountain against the next. Without
# them a wedge of grass or sand showed in the corners between two heights.
for _q, _sides, _art in ((0x2BE, ((1, 0),), 0x075), (0x28E, ((0, 1),), 0x07C),
                         (0x2BD, ((-1, 0),), 0x07B), (0x2BF, ((1, 0),), 0x07D)):
    assert _q not in VARIANTS
    VARIANTS[_q] = (_on_rock(*_sides), {'rock': G(_art)})

ground_variants(VARIANTS, RULES, {0x2AB, 0x2A5, 0x28E, 0x2BE, 0x2C4, 0x2BF, 0x2D1, 0x2D2, 0x2D9, 0x2C3, 0x2BD, 0x2BC},
                [('dirt', _KDIRTY, PATH)], pred=lambda c: not not_grass(c[:3]), grassy=GRASSY)
ground_variants(VARIANTS, RULES, {0x297, 0x29B, 0x283, 0x284, 0x287, 0x303, 0x305,
                                  # the Mart / Center (template variants): grass above the roof
                                  0x2B1, 0x2B2, 0x2B5, 0x2B3, 0x2B4, 0x2B6, 0x2F6, 0x2F9, 0x2CC,
                                  0x2FB, 0x2CD, 0x286, 0x2FF, 0x300, 0x2FE,
                                  0x298, 0x299, 0x29C, 0x29E, 0x2A0, 0x2A3, 0x2A4, 0x288},   # gym front
                [('dirt', _KDIRTY, PATH)], grass=GRASS, grassy=GRASSY, pred=is_sheet_grass)

# ---- roofs in front of a cliff (Fuchsia's Gym, houses and Center) -----------------
# A roof whose square above is rock stands in front of the cliff: its corners
# show the rock behind it, not a wedge of grass or path.
def _cliff_behind(old):
    def choose(cell):
        name = old(cell) if old else None
        if name in (None, 'dirt') and not cell.outside(0, -1) and cell.at(0, -1) in _ROCKY:
            return 'foot' if cell.at(0, -1) in _FOOT else 'cliff'
        return name
    return choose


_FOOT = {0x28E, 0x2C4, 0x2BF, 0x2C3, 0x2BD}      # a cliff's bottom row: its dark face


for _q in (0x283, 0x284, 0x287, 0x297, 0x298, 0x29B, 0x2B1, 0x2B2, 0x2B5):
    _old, _names = VARIANTS.get(_q, (None, {}))
    _names = dict(_names)
    _names['cliff'] = _stood_on(G(0x071), RULES[_q], is_sheet_grass)
    _names['foot'] = _stood_on(G(0x07C), RULES[_q], is_sheet_grass)
    VARIANTS[_q] = (_cliff_behind(_old), _names)


# ---- Pewter Museum: FireRed's own museum ----------------------------------------
# Crystal stacks two roofs on the main hall (0x297.. over 0x303..), which the
# house kit drew as one roof on top of another. FireRed's museum has the same
# shape (a hall six squares tall, a lower wing on its right), so its art goes
# on Crystal's squares: three of the hall's eleven columns and its porch left
# out (Crystal's museum has no door), the wing a column wider and level with
# the hall's top. FireRed stands it against trees; here their green is grass.
# (After ground_variants above: the museum's squares keep that grass.)
PEW = 'frlg_pewter_city.png'


def _museum(n):
    return _stood_on(GRASS, F(PEW, n), lambda c: c[1] > c[0] + 20 and c[1] > c[2] + 10)


room_variants(RULES, VARIANTS, {}, 'museum', '''
297 298 298 298 298 298 298 29B 2B1 2B2 2B2 2B2 2B2 2B5
299 29A 29A 29A 29A 29A 29A 29C 2B3 2B4 2B4 2B4 2B4 2B6
303 2FC 2FC 2FC 2FC 2FC 2FC 305 2CB 2CC 2F8 2CC 2F9 2FA
304 2FD 2FD 2FD 2FD 2FD 2FD 306 2CD 2CE 2CE 2CE 2CE 2FF
2CB 2CC 2F8 2CC 2F8 2CC 2F9 2FA  .   .   .   .   .   .
2CD 2CE 2CE 2CE 2CE 2CE 2CE 2FF  .   .   .   .   .   .
''', '''
280 281 282 281 282 281 282 286 28C 28B 28C 28B 28C 285
288 289 289 289 289 289 289 28E 291 291 291 291 291 28D
290 291 291 291 291 291 291 296 294 294 294 294 294 295
298 299 299 299 299 299 299 29E 29C 29B 29C 29B 29C 29D
2A0 2A1 2A1 2A1 2A5 2A5 2A5 2A6  .   .   .   .   .   .
2A8 2A9 2A9 2A9 2AD 2AD 2AD 2AE  .   .   .   .   .   .
''', _museum)


# A fence rail between grass and path: each side of the rail gets its own
# ground, so the line between the two runs under the rail and not beside it.
from art import Cell  # noqa: E402


def _rail_grounds():
    oc, oart = VARIANTS[0x2A5]

    def kind(cell, dx):
        """The ground of the square beside a rail: 'd' path, 'g' grass, None as here."""
        q = cell.at(dx, 0)
        c2 = Cell(cell.grid, cell.W, cell.H, cell.x + dx, cell.y)
        if q in BOLLARD:                # two rails side by side: path between them if either has it
            n = oc(c2)
            return 'd' if n and 'dirt' in n.split('|') else None
        if q in _KDIRTY:
            return 'd'
        if q in GRASSY:
            return 'g'
        v = VARIANTS.get(q)             # a brown bollard row on the path, say
        n = v[0](c2) if v else None
        return 'd' if n and 'dirt' in n.split('|') else None

    def choose(cell):
        name = oc(cell)
        piece = name.split('|')[0] if name else ''
        if piece[-1:] in ('L', 'R') and not cell.outside(-1, 0) and not cell.outside(1, 0):
            own = 'd' if 'dirt' in name.split('|') else 'g'
            kl, kr = kind(cell, -1) or own, kind(cell, 1) or own
            if kl != kr:
                return piece + '|' + kl + kr
        return name

    def split(piece, left, right):
        def f(ctx):
            b = left(ctx)[0].convert('RGBA').copy()
            x = 4 if piece[-1] == 'L' else 12       # under the rail
            b.paste(right(ctx)[0].convert('RGBA').crop((x, 0, 16, 16)), (x, 0))
            return b, oart[piece](ctx)[1]
        return f
    art = dict(oart)
    for piece in oart:
        if '|' not in piece and piece[-1] in 'LR':
            art[piece + '|gd'] = split(piece, GRASS, PATH)
            art[piece + '|dg'] = split(piece, PATH, GRASS)
    VARIANTS[0x2A5] = (choose, art)


_rail_grounds()

# Shores: every water square gets FireRed's rim on each side that meets land.
from art import shore_variants  # noqa: E402
_KWATER = {0x2A6, 0x2AC, 0x2AD, 0x2AE, 0x2AF, 0x2B0, 0x2C5, 0x2C6, 0x307}
shore_variants(VARIANTS, RULES, _KWATER, _KWATER | {0x28B})    # a pier is no shore


# ---- ledges: Johto's ledge kit (joined corners, rounded ends) -------------------
J.ledge_kit(VARIANTS, RULES,
            {0x2C7: 'H', 0x2E6: 'L', 0x2E9: 'R', 0x2EB: 'LD', 0x2ED: 'RD'},
            {q: GRASS for q in (0x2C7, 0x2E6, 0x2E9, 0x2EB, 0x2ED)})
# 0x2C8: the walkable ramp through a ledge (Silver Cave's Center): steps, as in Azalea
RULES[0x2C8] = J.ledge_steps(GRASS)


def _steps_ground(cell):
    """steps a path runs through stand on the path."""
    if all(not cell.outside(0, dy) and cell.at(0, dy) in _KPATHS for dy in (-1, 1)):
        return 'stpath'
    return None


VARIANTS[0x2C8] = (_steps_ground, {'stpath': J.ledge_steps(PATH)})

# The same pair on a path (Route 10, Route 9, Cerulean, Route 17): 0x2EE is the
# walk-through ramp, 0x2E1 the ledge's end beside it (a jump square). They were
# a piece of ledge and a cliff corner; now steps and a ledge end.
RULES[0x2EE] = J.ledge_steps(PATH)
RULES[0x2E1] = J.ledge_band('H', PATH)


def _on_grass(cell):
    """grass above and below (Route 28): the pair stands on grass there."""
    return all(not cell.outside(0, dy) and cell.at(0, dy) in GRASSY for dy in (-1, 1))


def _path_steps(cell):
    return 'stgrass' if _on_grass(cell) else None


def _path_ledge_end(cell):
    caps = ''.join(sd for sd, dx in (('w', -1), ('e', 1))
                   if not cell.outside(dx, 0) and cell.at(dx, 0) not in (0x2AA, 0x2E1, 0x290, 0x2C7))
    n = ('g' if _on_grass(cell) else '') + ('lg' + caps if caps else '')
    return n or None


VARIANTS[0x2EE] = (_path_steps, {'stgrass': J.ledge_steps(GRASS)})
_ch, _names = J._chain(VARIANTS, 0x2E1)
_ch.choosers.append(_path_ledge_end)
_names.update({g + ('lg' + c if c else ''): J.ledge_band('H', GRASS if g else PATH, c)
               for g in ('', 'g') for c in ('', 'w', 'e', 'we') if g or c})


# tree tops at the water's edge (see johto.py)
_KWET = _KWATER


def _kforest_w(cell, f=J.forest({0x29D}, _KCANOPY, water=_KWATER, tops=_KTOPS)):
    n = f(cell)
    return n[:2] if n and n[0] == 'R' else n


VARIANTS[0x29D] = (_kforest_w, _KFOREST)
J.water_tips(VARIANTS, RULES, _KWATER, _KWET, {0x29D}, _kforest_w)


# the Pokemon Center's roof top on the square above (see johto.py)
J.overhang(VARIANTS, RULES, [[0x2B1, 0x2B2, 0x2B2, 0x2B5],
                             [0x2B3, 0x2B4, 0x2B4, 0x2B6],
                             [0x2F6, 0x2F9, 0x2CC, 0x2FB],
                             [0x2CD, 0x286, None, 0x2FF]],
           {'mart': (0x300, 0), 'pc': (0x2FE, 4)}, 'pc', J.PC_ROOF_TOP)


_KTIP_WATER.update(_KWATER)
J.tips_over(VARIANTS, RULES, _KTOPS, {0x29D}, skip=set(_KWATER) | {0x292}, water=_KWATER,
            border_keep={0x2CA})       # (the cut tree)


# ---- FireRed's Mart and Center at their own size (art.footprint) ---------------
FOOTPRINT = dict(template=[[0x2B1, 0x2B2, 0x2B2, 0x2B5],
                           [0x2B3, 0x2B4, 0x2B4, 0x2B6],
                           [0x2F6, 0x2F9, 0x2CC, 0x2FB],
                           [0x2CD, 0x286, None, 0x2FF]], signs={'mart': 0x300, 'pc': 0x2FE},
                 sheet='frlg_mart_center.png', grass=GRASS, dirt=PATH, dirty=_KDIRTY, grassy=GRASSY,
                 # a tree a wing cuts in half: what is left of it becomes small trees
                 trees={0x29D}, bush=SMALL_TREE, grass_quad=0x295,
                 narrow='johto_mart_center.png',      # the four-square Center, for tight spots
                 # a wing that takes a one-square way pushes the fence beside that way out of it
                 fence=BOLLARD,
                 # what a wing may cover: ground, trees, a ledge's end, a bollard
                 allowed=(GRASSY | _KPATHS | _KDIRTY | {0x29D, 0x2AA, 0x290, 0x2A5}) - {0x292},
                 # as a last resort: a cliff, or the end of the building next door
                 relaxed=_ROCKY | {0x2B5, 0x2B6, 0x2FA, 0x2FB, 0x2FF, 0x2B1, 0x2B3, 0x2CB, 0x2CD, 0x2F6,
                                   0x287, 0x289})


# ---- bridges and piers (Crystal's brick planks, 0x28B) --------------------------
# Crystal lays one plank square everywhere. FireRed has two wooden kits, and
# each square takes its piece from the planks around it:
# - between bollards (Nugget Bridge, Routes 24/25 and Cerulean): Cerulean's
#   bridge. The bollards beside it become the bridge's own rails and posts.
# - on or beside water (Routes 12, 13, 25, the rafts of Routes 20/21, Celadon's
#   jetty): Lavender's pier. Planks lie across the way the pier runs, a square
#   deck is a plate, and the water square under a pier's lower edge shows its
#   posts. The walk up to Seafoam on Route 20 ends at the water too.
# Every square stays as open or as solid as Crystal has it.
from PIL import Image  # noqa: E402

PIER = 0x28B
CER = 'frlg_cerulean_city.png'
_PIER_WET = _KWATER | {PIER}
_PIER_SHADE = {(49, 98, 180), (65, 123, 189)}     # the water FireRed draws in a pier's gaps
_PIER_DARK = (123, 90, 24)


def _pier(cell, dx, dy):
    return cell.at(dx, dy) == PIER


def _pier_run(cell, dx, dy, x=0, y=0):
    """Plank squares in a row through (x, y), and what ends the row each way."""
    n, ends = 1, []
    for sgn in (-1, 1):
        k = 1
        while k < 24 and not cell.outside(x + sgn * k * dx, y + sgn * k * dy) and _pier(cell, x + sgn * k * dx, y + sgn * k * dy):
            n += 1
            k += 1
        ends.append(None if cell.outside(x + sgn * k * dx, y + sgn * k * dy) else cell.at(x + sgn * k * dx, y + sgn * k * dy))
    return n, ends


def _pier_kind(cell, x=0, y=0):
    """'bridge', or the pier's lie: 'NS', 'EW' or 'PL' (a square deck)."""
    if cell.outside(x, y) or not _pier(cell, x, y):
        return None
    h, hends = _pier_run(cell, 1, 0, x, y)
    v, vends = _pier_run(cell, 0, 1, x, y)
    # bollards along it, on both sides or with land on the other
    if any(e in BOLLARD for e in hends) and not any(e in _KWATER for e in hends):
        return 'bridge'
    if h != v:
        return 'EW' if h > v else 'NS'
    # as wide as long: it runs between the two sides where it meets land
    land = lambda ends: sum(e is not None and e not in _KWATER for e in ends)    # noqa: E731
    if land(vends) != land(hends):
        return 'NS' if land(vends) > land(hends) else 'EW'
    return 'PL'


def _pier_choose(cell):
    kind = _pier_kind(cell)
    near = {d: (cell.at(dx, dy), _pier_kind(cell, dx, dy))
            for d, (dx, dy) in (('n', (0, -1)), ('s', (0, 1)), ('w', (-1, 0)), ('e', (1, 0)))}
    if kind == 'bridge':
        col = ('L' if near['w'][1] != 'bridge' else '') + ('R' if near['e'][1] != 'bridge' else '')
        end = 'T' if near['n'][0] != PIER and not cell.outside(0, -1) else 'B' if near['s'][0] != PIER and not cell.outside(0, 1) else ''
        return 'bridge' + (col or 'M') + end
    # an edge where the planks stop, or (planks only) where another lie begins
    edge = ''.join(d for d in 'nswe' if near[d][0] != PIER or (kind != 'PL' and near[d][1] != kind))
    if kind == 'NS':
        edge = edge.replace('n', '').replace('s', '')      # its planks run on to the end
    if kind == 'EW':
        edge = ''.join(d for d in edge if d in 'ns' or near[d][0] in _KWATER)   # end caps over water only
    land = ''.join(d.upper() for d in edge if near[d][0] not in _PIER_WET)
    return '%s_%s_%s' % (kind, edge, land)


def _halves(a, b, upright):
    """a's left half beside b's right half (upright), or a's top over b's bottom."""
    out = a.copy()
    out.paste(b.crop((8, 0, 16, 16) if upright else (0, 8, 16, 16)), (8, 0) if upright else (0, 8))
    return out


def _pier_piece(kind, edge, land):
    def f(ctx):
        t = lambda n: F(LAV, n)(ctx)[0].convert('RGBA')    # noqa: E731
        n, s, w, e = ('n' in edge), ('s' in edge), ('w' in edge), ('e' in edge)

        def col(left, mid, right):
            return _halves(t(left), t(right), True) if w and e else t(left) if w else t(right) if e else t(mid)
        if kind == 'NS':
            im = col(0x2F3, 0x2F4, 0x2F5)
        else:
            a, b, c = (0x2FB, 0x2FC, 0x2FD) if kind == 'EW' else (0x2F0, 0x2F1, 0x2F2)
            top, bottom = col(a, b, c), col(a + 0x10 - (kind == 'EW') * 8, b + 0x10 - (kind == 'EW') * 8, c + 0x10 - (kind == 'EW') * 8)
            if n and s:
                im = _halves(top, bottom, False)
            elif n:
                im = top
            elif s:
                im = bottom
            else:                                   # the middle of a tall deck
                im = top.copy()
                im.paste(top.crop((0, 8, 16, 16)), (0, 0))
                im.paste(bottom.crop((0, 0, 16, 8)), (0, 8))
        # against land, no water shows along that edge
        p = im.load()
        for d in land.lower():
            for y in range(16):
                for x in range(16):
                    near = {'n': y < 3, 's': y > 12, 'w': x < 3, 'e': x > 12}[d]
                    if near and p[x, y][:3] in _PIER_SHADE:
                        p[x, y] = _PIER_DARK + (255,)
        return im, None
    return f


def _bridge_piece(col, end):
    def f(ctx):
        t = lambda n: F(CER, n)(ctx)[0].convert('RGBA')    # noqa: E731
        ids = {'': (0x2CE, 0x2E5, 0x2E6), 'T': (0x2C6, 0x2DD, 0x2DE), 'B': (0x2D6, 0x2ED, 0x2ED)}[end]
        if col == 'LR':
            return _halves(t(ids[0]), t(ids[2]), True), None
        return t(ids['LMR'.index(col)]), None
    return f


_PIER_ART = {}
for _col in ('L', 'M', 'R', 'LR'):
    for _end in ('', 'T', 'B'):
        _PIER_ART['bridge' + _col + _end] = _bridge_piece(_col, _end)
for _kind in ('NS', 'EW', 'PL'):
    for _m in range(16):
        _edge = ''.join(d for i, d in enumerate('nswe') if _m >> i & 1)
        for _l in range(16):
            if _l & ~_m:
                continue
            _land = ''.join(d.upper() for i, d in enumerate('nswe') if _l >> i & 1)
            _PIER_ART['%s_%s_%s' % (_kind, _edge, _land)] = _pier_piece(_kind, _edge, _land)

RULES[PIER] = F(LAV, 0x2F4)
VARIANTS[PIER] = (_pier_choose, _PIER_ART)


# the posts under a pier's lower edge, on the water square below it
def _posts(variants):
    def add(q):
        oc, oart = variants[q]

        def choose(cell):
            name = oc(cell)
            if cell.outside(0, -1) or _pier_kind(cell, 0, -1) not in ('NS', 'EW', 'PL'):
                return name
            side = ('L' if not _pier(cell, -1, -1) else '') + ('R' if not _pier(cell, 1, -1) else '')
            return 'posts%s|%s' % (side or 'M', name or '')

        def posted(side, rule):
            def f(ctx):
                b, t = rule(ctx)
                b = b.convert('RGBA').copy()
                tl = lambda n: F(LAV, n)(ctx)[0].convert('RGBA')    # noqa: E731
                post = {'L': tl(0x308), 'M': tl(0x309), 'R': tl(0x30A)}.get(side) or _halves(tl(0x308), tl(0x30A), True)
                p, s = b.load(), post.load()
                for y in range(8):
                    for x in range(16):
                        if y < 3 or s[x, y][:3] not in _PIER_UNDER:
                            p[x, y] = s[x, y]
                return b, t
            return f
        art = dict(oart)
        for side in ('L', 'M', 'R', 'LR'):
            art['posts%s|' % side] = posted(side, RULES[q])
            for n, r in oart.items():
                art['posts%s|%s' % (side, n)] = posted(side, r)
        variants[q] = (choose, art)
    for q in _KWATER:
        add(q)


_PIER_UNDER = {(74, 123, 222), (49, 98, 180), (74, 148, 222), (65, 123, 189)}    # water in the post pieces
_posts(VARIANTS)


# Nugget Bridge's rails: the bollards right beside a bridge's planks
def _bridge_rails():
    oc, oart = VARIANTS[0x2A5]

    def choose(cell):
        for side, dx in (('L', 1), ('R', -1)):
            if not cell.outside(dx, 0) and _pier_kind(cell, dx, 0) == 'bridge':
                out = cell.at(-dx, 0)
                ground = 'd' if out in _KDIRTY else 'g'      # grass too between the rail and a pond's rim
                # a post where the planks or the rail itself begin and end
                def stops(dy):
                    return not cell.outside(dx, dy) and not (_pier(cell, dx, dy) and cell.at(0, dy) in BOLLARD)
                end = 'T' if stops(-1) else 'B' if stops(1) else str(cell.y % 2)
                return 'bridge%s%s%s' % (side, end, ground)
        return oc(cell)

    def rail(side, end, ground):
        n = {'L': {'T': 0x2C5, 'B': 0x2D5, '0': 0x2EE, '1': 0x2CD}, 'R': {'T': 0x2C7, 'B': 0x2D7, '0': 0x2EF, '1': 0x2CF}}[side][end]
        rule = F(CER, n)
        return reground(rule, PATH if ground == 'd' else GRASS)     # FireRed's sheet grass is a shade off ours
    art = dict(oart)
    for side in 'LR':
        for end in 'TB01':
            for ground in 'gd':
                art['bridge%s%s%s' % (side, end, ground)] = rail(side, end, ground)
    VARIANTS[0x2A5] = (choose, art)


from art import reground  # noqa: E402
_bridge_rails()


# ---- locked doors --------------------------------------------------------------
# Kanto's small houses that Crystal draws with windows and no door (Fuchsia's
# and Cerulean's second houses, ...: art.locked_doors)
LOCKED_DOORS = (A(H, 2, 2), [(0x285, 0x2C9, 0x288, 0x289)])
