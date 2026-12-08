"""Olivine Gym: Jasmine's hall, drawn with Emerald's Rustboro Gym (Roxanne's stone room).

Crystal's room is a walk up the middle between two heaps of boulders: from
the door past the two statues, through two waists, to the chamber where
Jasmine stands under the back wall. Rustboro's raised blocks stand where
Crystal's boulders do, square for square, on Rustboro's stone floor, and its
back wall (with the stepped ends it has in Rustboro) is Crystal's two rows of
wall. Rustboro has no walls at its sides, the room ends where the map does,
so nothing is added round Crystal's room: OFFSET is (0, 0) and no event moves.

The blocks are Rustboro's own kit, put together the way its room does it:
  a block's square shows its top (220-225, 21C, 21D) while the square south
    of it is block too, and its front (228-22A: the near rim and the face)
    where floor follows. A block is half a square high, so one row of it
    between two floors (Crystal's row 9) is a front alone, as in Rustboro;
  the floor square north of a block shows the block's far rim over the floor
    (218-21A and their shaded kin; a person there stands behind the rim, as
    in Rustboro: those metatiles keep their layer type);
  light falls from the upper left: the floor east of, south of and
    south-east of a block, the wall or a statue's foot is Rustboro's shaded
    floor (202-204, 216, 22F, 237).
Rustboro has no metatile for three pairs of shade and rim that this plan
needs, nor for a statue's top on shaded floor: those four squares are the
shaded floor with the rim's (the statue top's) own top layer over it ('R219^',
see johto_gym.draw).

Roxanne's dais is not here: it is five squares wide with three to stand on,
and Jasmine's chamber is four squares of floor between blocks.
"""
MAP = 'OlivineGym'
LABEL = 'OlivineGym'
TILESET = 'johto_gym_olivine'
SOURCES = {'R': ('emerald', 'rustboro_gym')}
CRYSTAL = (10, 16)
OFFSET = (0, 0)

# Crystal's room:
#   W the back wall   P its end, one row nearer (Rustboro's 205/20D/215 and 207/20F/217)
#   # a block   . floor   ^ floor under the back wall (no way north from it)
#   T, t a statue (top, foot)   M the mat at the door
CRYSTAL_ROWS = [
    'PWWWWWWWWP',
    'PWWWWWWWWP',
    'P##^^^^##P',
    '###....###',
    '###....###',
    '####..####',
    '####..####',
    '###....###',
    '##......##',
    '####..####',
    '###....###',
    '###....###',
    '##.T..T.##',
    '##.t..t.##',
    '#........#',
    '#...MM...#',
]
W, H = CRYSTAL

FLOOR = 0x201
# a block's top by what is west and east of it:
#   o more of the block   e the block's edge
#   t its edge down to the far rim of a lower part that begins beside it
#   f its edge beside the front of a part that ends there
TOPS = {'oo': 0x221, 'eo': 0x220, 'oe': 0x222, 'ee': 0x223, 'ot': 0x224, 'to': 0x225,
        'fo': 0x21D, 'of': 0x21C, 'te': 0x231}
# a block's front, and the far rim on the floor north of a block, by its two ends: c an end, o it goes on
FRONTS = {'oo': 0x229, 'co': 0x228, 'oc': 0x22A, 'cc': 0x22B}
RIMS = {'co': 0x218, 'oo': 0x219, 'oc': 0x21A}
# Rustboro's metatiles of a rim on shaded floor
SHADED_RIMS = {
    (0x203, 'co'): 0x22C, (0x203, 'oo'): 0x22D, (0x203, 'oc'): 0x22E, (0x203, 'cc'): 0x230,
    (0x237, 'co'): 0x232, (0x237, 'oc'): 0x233, (0x204, 'oo'): 0x234, (0x216, 'oc'): 0x235,
}


def at(x, y):
    """What Crystal has at a square. The blocks go on past the sides and the foot of the room."""
    return CRYSTAL_ROWS[min(max(y, 0), H - 1)][min(max(x, 0), W - 1)]


def block(x, y):
    return at(x, y) == '#'


def shade(x, y):
    """Rustboro's floor at a square: what stands north, west and north-west of it shades it."""
    n, w, nw = (at(i, j) in '#WPt' for i, j in ((x, y - 1), (x - 1, y), (x - 1, y - 1)))
    if n:
        return 0x202 if w else 0x203 if nw else 0x237
    if w:
        return 0x216 if nw else 0x22F
    return 0x204 if nw else FLOOR


def floor(x, y, on=None):
    """A floor square's art: the (shaded) floor, the far rim of a block south of it, a statue's top."""
    P = lambda n: 'R%03X' % n
    f = shade(x, y)
    if block(x, y + 1):
        ends = ''.join('o' if block(x + d, y + 1) or block(x + d, y) else 'c' for d in (-1, 1))
        if f == FLOOR:
            return P(RIMS[ends])
        if (f, ends) in SHADED_RIMS:
            return P(SHADED_RIMS[(f, ends)])
        on = RIMS[ends]
    if on is None:
        return P(f)
    return P(on) if f == FLOOR else [P(f), P(on) + '^']


def block_art(x, y):
    if not block(x, y + 1):                              # floor follows: the front
        return FRONTS[''.join('o' if block(x + d, y) else 'c' for d in (-1, 1))]
    side = ''
    for d in (-1, 1):
        if block(x + d, y):
            side += 'o' if block(x + d, y + 1) else 'f'
        else:
            side += 't' if block(x + d, y + 1) and at(x + d, y) != 'P' else 'e'
    return TOPS[side]


def room(S):
    P = lambda n: 'R%03X' % n
    rows = []
    for y, line in enumerate(CRYSTAL_ROWS):
        row = []
        for x, c in enumerate(line):
            if c == 'P':
                row.append(S(P(((0x205, 0x20D, 0x215), (0x207, 0x20F, 0x217))[x > 0][y]), solid=True))
            elif c == 'W':
                row.append(S(P((0x206, 0x20E)[y]), solid=True))
            elif c == '#':
                row.append(S(P(block_art(x, y)), solid=True))
            elif c == 'T':
                row.append(S(floor(x, y, on=0x21E), solid=True))
            elif c == 't':
                row.append(S(P(0x226), solid=True))
            elif c == 'M':
                row.append(S(P(0x006 + (line[x - 1] == 'M')), 'MB_SOUTH_ARROW_WARP'))
            else:
                row.append(S(floor(x, y), 'MB_IMPASSABLE_NORTH' if c == '^' else 'MB_NORMAL'))
        rows.append(row)
    void = S(P(0x001), solid=True)                       # Rustboro's border: nothing
    return rows, [[void, void], [void, void]]
