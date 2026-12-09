"""National Park (pokecrystal gfx/tilesets/park.png): FireRed outdoor art from
the General tileset (trees, grass, paving, pond, wooden fences)."""
from art import SMALL_TREE, G, E, A, over, toponly, above, keep, not_grass, shore_variants, unshade, _module

J = _module('johto')
PATH, GRASS, WATER = G(0x16E), G(0x001), G(0x12B)
# the paving Lilycove's urn stands on in Emerald's sheet
_LILY_PAVING = {(156, 164, 189), (172, 197, 230), (106, 131, 213)}

RULES = {
    0x284: PATH, 0x2C8: PATH,                                # paving
    0x287: GRASS, 0x2A7: GRASS, 0x2B0: GRASS, 0x2B5: GRASS,  # lawn
    0x2BA: GRASS, 0x2C1: GRASS,
    0x286: G(0x00D), 0x2A0: G(0x00D),                        # tall grass
    0x2A2: over(PATH, toponly(G(0x003))),                    # signs
    # wooden fences (joined up below: _fence)
    0x2A5: G(0x0E6), 0x29C: G(0x0E6),
    0x2A3: G(0x0E6), 0x29F: G(0x0E6), 0x2A6: G(0x0E6), 0x2A1: G(0x0E6), 0x2A4: G(0x0E6),
    0x29E: G(0x0E6), 0x29B: G(0x0E6), 0x29D: G(0x0E6),
    # benches: Emerald's Lilycove bench
    0x296: E('em_lilycove.png', 0x293), 0x297: E('em_lilycove.png', 0x295),
    0x298: PATH, 0x299: PATH,
    # the bins: Lilycove's white urn, lifted off Lilycove's paving onto the park's
    0x29A: over(PATH, keep(E('em_lilycove.png', 0x248), lambda c: c not in _LILY_PAVING)),
    # the statue by the benches: FireRed's (its upper half stands in front of
    # the fence behind it, see _fence)
    0x2C9: over(PATH, keep(G(0x169), not_grass)),
    # flower beds
    0x2A8: G(0x004), 0x2A9: G(0x004), 0x2AC: G(0x004), 0x2AE: G(0x004),
    0x2B6: G(0x004), 0x2B7: G(0x004), 0x2B8: G(0x004), 0x2B9: G(0x004),
    # the gates to Routes 35 and 36, seen from the park: FireRed's gate building
    # (the one on the east side is turned to face the path: _gate below)
    0x291: PATH, 0x292: PATH,
    0x2BB: G(0x044), 0x2BC: G(0x045), 0x2BF: G(0x046),
    0x2BD: G(0x04C), 0x2BE: G(0x04D), 0x2C0: G(0x04E),
    0x2C2: G(0x183), 0x2C3: G(0x184), 0x2C6: G(0x185),
    0x2C4: G(0x05C), 0x2C5: G(0x189), 0x2C7: G(0x05E),
    0x2CA: G(0x064), 0x2CB: G(0x191), 0x2CC: G(0x066),
}
VARIANTS = {}


# ---- the pond ---------------------------------------------------------------
# Crystal walls the pond in with a stone kerb that takes a whole square all
# the way round (nobody can surf here). Every one of those squares is water
# with FireRed's rock rim on the sides that meet the paving, corners and
# hollow corners included.
POND = {0x28B, 0x28C, 0x28D, 0x28E, 0x28F, 0x290, 0x293, 0x294, 0x295,
        0x2D0, 0x2D1, 0x2D2, 0x2D3, 0x2D4, 0x2D5, 0x2D6, 0x2D7}
# the rock in its middle (four squares, with open water to its left and
# right): FireRed's sea rock
ROCK = {0x2D8: G(0x110), 0x2CD: G(0x111), 0x2D9: G(0x118), 0x2CF: G(0x119)}
RULES.update({q: unshade(r) for q, r in ROCK.items()})
RULES[0x2CE] = WATER
_WET = POND | set(ROCK) | {0x2CE}
shore_variants(VARIANTS, RULES, POND, _WET)


# ---- fences -------------------------------------------------------------------
# FireRed's wooden posts, joined the way its white fences are (specs/kanto.py):
# rows of posts, and a column of them on one post of the pair where a row
# turns a corner.
FENCE = {0x29B, 0x29C, 0x29D, 0x29E, 0x29F, 0x2A1, 0x2A3, 0x2A4, 0x2A5, 0x2A6}
STATUE = 0x2C9
_PAVED = {0x284, 0x2C8, 0x291, 0x292, 0x298, 0x299}


def _fence(cell):
    def b(dx, dy):
        return not cell.outside(dx, dy) and cell.at(dx, dy) in FENCE

    def wide(dy):
        return b(-1, dy) and b(1, dy)
    n, s, e, w = b(0, -1), b(0, 1), b(1, 0), b(-1, 0)
    up = n and not (wide(0) and wide(-1))
    down = s and not (wide(0) and wide(1))
    if not up and not down:
        return 'statue' if not cell.outside(0, 1) and cell.at(0, 1) == STATUE else None
    top = bottom = 0
    while b(0, top - 1):
        top -= 1
    while b(0, bottom + 1):
        bottom += 1
    for dy in [top, bottom] + list(range(top + 1, bottom)):
        if b(1, dy) != b(-1, dy):
            side = 'L' if b(1, dy) else 'R'
            break
    else:
        # a column no row goes off: its posts stand along the paving
        def paved(dx):
            return any(not cell.outside(dx, dy) and cell.at(dx, dy) in _PAVED for dy in range(top, bottom + 1))
        side = 'L' if paved(-1) and not paved(1) else 'R'
    paired = w if side == 'R' else e
    if up and down:
        tee = (e and not b(1, -1) and not b(1, 1)) or (w and not b(-1, -1) and not b(-1, 1))
        return ('tee' + ('' if paired else 'end') if tee else 'rail') + side
    return ('top' if down else 'bottom') + ('' if paired else 'end') + side


_FENCE_ART = {
    'railL': G(0x0F0), 'railR': G(0x0F1),
    'teeL': over(G(0x0E8), toponly(G(0x0F8))), 'teeR': over(G(0x0E9), toponly(G(0x0F9))),
    'teeendL': over(G(0x0EB), toponly(G(0x0F3))), 'teeendR': over(G(0x0EA), toponly(G(0x0F2))),
    'topL': G(0x0E8), 'topR': G(0x0E9), 'topendL': G(0x0EB), 'topendR': G(0x0EA),
    'bottomL': G(0x0F8), 'bottomR': G(0x0F9), 'bottomendL': G(0x0F3), 'bottomendR': G(0x0F2),
    'statue': above(over(G(0x0E6), keep(G(0x161), not_grass))),
}
for _q in FENCE:
    VARIANTS[_q] = (_fence, _FENCE_ART)


# ---- the east gate --------------------------------------------------------------
# Both gates are Crystal's one building, six squares by six. The south gate is
# walked into from above; the east gate from its left side, off the mat on the
# path (0x292). That one is FireRed's gate house for a road running east-west
# (Routes 7 and 16): a wall of windows with no door in it, and a doorway in
# its left wall beside the two squares of mat (_doorway).
MAT_SIDE = 0x292
_GATE_QUADS = {0x2BB, 0x2BC, 0x2BF, 0x2BD, 0x2BE, 0x2C0, 0x2C2, 0x2C3, 0x2C6,
               0x2C4, 0x2C5, 0x2C7, 0x2CA, 0x2CB, 0x2CC}
_W = 'frlg_gate_windows.png'          # make_johto_art.gate_windows
_SIDE_GATE = [[G(0x044), G(0x045), G(0x046)],
              [G(0x04C), G(0x04D), G(0x04E)],
              [G(0x183), G(0x184), G(0x185)],
              [A(_W, 0, 0), A(_W, 1, 0), A(_W, 2, 0)],
              [G(0x05C), G(0x05D), G(0x05E)],
              [G(0x064), G(0x065), G(0x066)]]


def _gate(cell):
    """'side<row><left, middle or right>' for a square of a gate that is
    entered from its left side."""
    x = y = 0
    while x > -6 and not cell.outside(x - 1, 0) and cell.at(x - 1, 0) in _GATE_QUADS:
        x -= 1
    while y > -6 and not cell.outside(x, y - 1) and cell.at(x, y - 1) in _GATE_QUADS:
        y -= 1
    if -x > 5 or -y > 5 or cell.outside(x - 1, y + 4) or cell.at(x - 1, y + 4) != MAT_SIDE:
        return None
    return 'side%d%d' % (-y, 0 if x == 0 else 2 if x == -5 else 1)


_GATE_ART = {'side%d%d' % (r, c): _SIDE_GATE[r][c] for r in range(6) for c in range(3)}
for _q in _GATE_QUADS:
    VARIANTS[_q] = (_gate, _GATE_ART)


def _doorway(rule, part):
    """The gate's left wall piece with an open doorway in it, seen from the
    side: a dark opening in a frame, two squares tall like the mat (part 0 its
    upper square, 1 its lower). FireRed's own porch for this door (General
    0x18D/0x138/0x140/0x148) read as broken pieces beside the wall."""
    FRAME, DARK, SHADE, SILL = (72, 72, 88), (40, 40, 56), (64, 64, 88), (160, 168, 184)

    def f(ctx):
        b, t = rule(ctx)
        im = b.convert('RGBA').copy()
        if t is not None:
            im.alpha_composite(t.convert('RGBA'))
        p = im.load()
        y0, y1 = (3, 16) if part == 0 else (0, 13)
        for y in range(y0, y1):
            for x in range(0, 8):
                edge = x in (0, 7) or (part == 0 and y == y0)
                p[x, y] = FRAME + (255,) if edge else (SHADE if x == 6 else DARK) + (255,)
        if part == 1:
            for x in range(0, 8):
                p[x, 12] = SILL + (255,)
        return im, None
    return f


_GATE_ART['side40'] = _doorway(G(0x05C), 0)
_GATE_ART['side50'] = _doorway(G(0x064), 1)


def _mat(part):
    """The door mat on the path in front of the doorway (Crystal has one
    there): a rug two squares tall, part 0 its upper square, 1 its lower."""
    EDGE, LIGHT, MID = (120, 72, 72), (222, 205, 131), (189, 164, 90)

    def f(ctx):
        b, t = PATH(ctx)
        im = b.convert('RGBA').copy()
        p = im.load()
        y0, y1 = (4, 16) if part == 0 else (0, 12)
        for y in range(y0, y1):
            for x in range(3, 16):
                edge = x == 3 or (part == 0 and y == y0) or (part == 1 and y == y1 - 1)
                p[x, y] = (EDGE if edge else MID if (x + (y if part else y + 16)) % 4 == 0 else LIGHT) + (255,)
        return im, None
    return f


def _mat_part(cell):
    if cell.outside(1, 0) or cell.at(1, 0) not in _GATE_QUADS:
        return None
    return 'mat1' if not cell.outside(0, -1) and cell.at(0, -1) == MAT_SIDE else 'mat0'


VARIANTS[MAT_SIDE] = (_mat_part, {'mat0': _mat(0), 'mat1': _mat(1)})


# ---- trees ------------------------------------------------------------------------
TREES = {0x280, 0x281, 0x282, 0x283}

for _q in TREES:
    RULES[_q] = SMALL_TREE
_SIDE = lambda cell: 'L' if cell.at(0, 0) in (0x280, 0x282) else 'R'  # noqa: E731
_PCANOPY = {0x284, 0x2C8, 0x287, 0x2A7, 0x2B0, 0x2B5, 0x2BA, 0x2C1, 0x286, 0x2A0}
TOPS = set(_PCANOPY)                  # what can carry a tree's tip: grows in tips_over()
VARIANTS.update({q: (J.forest(TREES, _PCANOPY, _SIDE, tops=TOPS), J.FOREST_ART) for q in TREES})
_TUFTS = J.GRASS_TUFTS
VARIANTS[0x287] = _TUFTS


J.add_canopy(VARIANTS, RULES, _PCANOPY, TREES, _SIDE, tops=TOPS)
# a tree under a fence or beside a gate has its tip in front of that, instead
# of a crown rounded off (not over the pond, a sign, a bench, a bin, the
# statue, a mat or the flowers; and the trees past the map's foot keep their
# tips off the south gate's doors)
J.tips_over(VARIANTS, RULES, TOPS, TREES, side_of=_SIDE, border_keep={0x2CA, 0x2CB, 0x2CC},
            skip=_WET | {0x2A2, 0x296, 0x297, 0x298, 0x299, 0x29A, 0x2C9, 0x291, 0x292,
                         0x2A8, 0x2A9, 0x2AC, 0x2AE, 0x2B6, 0x2B7, 0x2B8, 0x2B9})
