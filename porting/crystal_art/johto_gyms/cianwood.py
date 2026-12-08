"""Cianwood Gym: Chuck's dojo, drawn with Emerald's Dewford Gym (Brawly's, the Fighting gym).

Crystal's room, square for square: a hall cut into chambers by low walls with
two-square gaps, three boulders to push out of the way, Chuck at the top.
Dewford's room is the one fighting dojo of the two games that is built from
inner walls: a brown raised mass with a pale rim round it, the rim's north
side lying on the floor square above it (walked on, the rim drawn over the
feet), a striped face on its south side. Its outer wall is one column of that
mass at the edge of the map (rim on both sides, the black outside), so
Crystal's own outer columns are the walls here and the room keeps its width;
the top wall is Dewford's three rows (rim, face, the water channel at its
foot), Crystal's top row being the channel.

Crystal's inner walls are one square thick, and Dewford's water channel needs
a second row, so the inner walls here are the mass's last row alone (rim,
face, the shadow on the floor below): every metatile is Dewford's own, joined
the way Dewford joins them, but its inner walls always have the channel too.
Their layer type is 'covered' (Dewford's is 'normal'): in Dewford nobody
stands right below that row, here they do, and their head must not go behind
it.

Dewford has no rocks. The rocks that never move (Crystal's two at each end of
the row of boulders) and the pedestals beside Chuck are Dewford's cabinets,
which stand beside Brawly the same way; Brawly's emblem is on the wall behind
Chuck.
"""
MAP = 'CianwoodGym'
LABEL = 'CianwoodGym'
TILESET = 'johto_gym_cianwood'
SOURCES = {'D': ('emerald', 'dewford_gym')}
CRYSTAL = (10, 18)
OFFSET = (0, 2)

# Two rows of wall, then Crystal's room:
#   # the raised mass (walls)   . floor   g the water channel at the foot of the top wall
#   C, c a cabinet (top, foot)  E, F the emblem   T, t a statue (top, foot)   M the mat at the door
ROWS = [
    '##########',
    '##########',
    '#ggCEFCgg#',
    '#..c..c..#',
    '#........#',
    '#...##...#',
    '#........#',
    '####..####',
    '#.C...C..#',
    '#.c...c..#',
    '##......##',
    '#........#',
    '####..####',
    '#........#',
    '#........#',
    '####..####',
    '#..T..T..#',
    '#..t..t..#',
    '##......##',
    '####MM####',
]

# Crystal leaves the corners of its bottom row open; its own walls cut them off from the room.
DIFFERENT = {
    (0, 17): 'outside the room: walled off by (0,16), (1,16) and (2,17)',
    (1, 17): 'outside the room: walled off by (0,16), (1,16) and (2,17)',
    (8, 17): 'outside the room: walled off by (8,16), (9,16) and (7,17)',
    (9, 17): 'outside the room: walled off by (8,16), (9,16) and (7,17)',
}

# The mass above its last row, by its rim: (west side, east side).
#   'rim' all the way down   'turn' the same, turning outwards at the foot into the rim
#   on the floor square beside it   'join' from where the last row of the mass beside it has its rim
MASS = {
    (None, None): 0x208, ('rim', None): 0x20F, (None, 'rim'): 0x20C,
    (None, 'join'): 0x204, ('join', None): 0x207, ('turn', 'join'): 0x20E,
    (None, 'turn'): 0x214, ('turn', None): 0x217, ('join', 'rim'): 0x220,
    ('rim', 'join'): 0x221, ('turn', 'rim'): 0x230, ('rim', 'turn'): 0x231,
    ('rim', 'rim'): 0x228,      # (0x229, the same picture, in the map's west column)
}
# Floor by the shadow of what stands north and west of it: top and left, top, top from a
# slant, left, left from a slant, the top left quarter, none
FLOOR = {'TL': 0x201, 'T': 0x202, 'Td': 0x20B, 'L': 0x209, 'Ld': 0x20A, 'Q': 0x203, '': 0x210}
# Floor with the rim of the mass south of it: the rim goes on both ways, starts here, ends here
RIM = {
    'both': {'TL': 0x222, 'T': 0x222, 'Td': 0x206, 'L': 0x212, 'Ld': 0x223, 'Q': 0x212, '': 0x21A},
    'starts': {'TL': 0x211, 'T': 0x211, 'Td': 0x205, 'L': 0x218, 'Ld': 0x218, 'Q': 0x218, '': 0x216},
    'ends': {'TL': 0x213, 'T': 0x213, 'Td': 0x213, 'L': 0x21B, 'Ld': 0x20D, 'Q': 0x21B, '': 0x215},
}
THINGS = {'g': 0x224, 'c': 0x236, 'E': 0x243, 'F': 0x244, 't': 0x227}
# Chuck's boulder goes up the wall behind him and lands on the cabinet east of him, Crystal's
# (6, 0) (CianwoodGymMovement_ChuckChucksBoulder). The emblem is drawn under people in Dewford;
# so are, here, the cabinet's top and the wall above it (squares of ROWS).
UNDER_THE_BOULDER = {(6, 1), (6, 2)}


def room(S):
    w, h = len(ROWS[0]), len(ROWS)

    def at(x, y):
        """What is at (x, y); ' ' is the outside."""
        return ROWS[y][x] if 0 <= x < w and 0 <= y < h else ' '

    def mass(x, y):
        return at(x, y) == '#'

    def last(x, y):
        """The mass's last row: its rim and face."""
        return mass(x, y) and not mass(x, y + 1)

    def side(x, y, d):
        if mass(x + d, y):
            return 'join' if last(x + d, y) else None
        return 'turn' if at(x + d, y) == '.' and mass(x + d, y + 1) else 'rim'

    def shadow(x, y):
        casts = lambda c: c in '#gCct'
        n, wst, nw = casts(at(x, y - 1)), casts(at(x - 1, y)), casts(at(x - 1, y - 1))
        return 'TL' if n and wst else ('T' if nw else 'Td') if n else ('L' if nw else 'Ld') if wst else 'Q' if nw else ''

    def square(x, y):
        c = at(x, y)
        if c == '#':
            if y == 0:
                n = 0x238 if x == 0 else 0x23A if x == w - 1 else 0x239
            elif last(x, y):
                below = at(x, y + 1)
                n = (0x23B if below == 'E' else 0x23C if below == 'F' else
                     0x21E if not mass(x - 1, y) else 0x21D if not mass(x + 1, y) else 0x21C)
                # somebody can stand right below it: his head goes in front of it
                if below == '.' or (x, y) in UNDER_THE_BOULDER:
                    return S('D%03X' % n, solid=True, layer=1)
            else:
                n = MASS[side(x, y, -1), side(x, y, 1)]
                if n == 0x228 and x == 0:
                    n = 0x229
            return S('D%03X' % n, solid=True)
        if c == '.':
            if not mass(x, y + 1):
                return S('D%03X' % FLOOR[shadow(x, y)])
            on_west = mass(x - 1, y) or mass(x - 1, y + 1)
            on_east = mass(x + 1, y) or mass(x + 1, y + 1)
            assert on_west or on_east, 'no rim for a mass one square wide at (%d, %d)' % (x, y + 1)
            return S('D%03X' % RIM['both' if on_west and on_east else 'ends' if on_west else 'starts'][shadow(x, y)])
        if c == 'M':
            return S('D%03X' % (0x006 + (at(x - 1, y) == 'M')), 'MB_SOUTH_ARROW_WARP')
        if c == 'C' and at(x, y - 1) == '#':
            # Dewford's cabinets have their top half in the water channel; these stand on the floor
            return S(['D%03X' % FLOOR[shadow(x, y)], 'D22E^'], solid=True)
        if c == 'C':
            return S('D22E', solid=True, layer=1 if (x, y) in UNDER_THE_BOULDER else None)
        if c == 'T':
            # Dewford's statues stand in the open; these are in the shadow of the wall behind them
            return S(['D%03X' % FLOOR[shadow(x, y)], 'D21F^'], solid=True)
        return S('D%03X' % THINGS[c], solid=True)

    void = S('D001', solid=True)
    return [[square(x, y) for x in range(w)] for y in range(h)], [[void, void], [void, void]]
