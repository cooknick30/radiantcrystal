"""Blackthorn Gym 1F: Clair's walkways over the lava, drawn as Lance's hall
(FireRed) with Emerald's lava (see blackthorn.py for what comes from where).

Crystal's room, square for square: the lava is solid, the three boulders
pushed down the holes of 2F land in it and become stepping stones (the map's
ON_LOAD script sets them: script_tiles), two ladders go up.
"""
from johto_gyms import blackthorn as B

MAP = 'BlackthornGym1F'
LABEL = 'BlackthornGym1F'
TILESET = 'johto_gym_blackthorn_1f'
SOURCES = B.SOURCES
CRYSTAL = B.CRYSTAL
OFFSET = B.OFFSET

# Crystal's room below its row of wall:
#   ~ lava   o lava with bubbles   _ floor   H a ladder up
#   T, t a statue (top, foot)   L a statue's top over the lava   M the mat at the door
# (Crystal's one-square dragon heads beside Clair are FireRed's statues, two squares
# tall: the foot stands on Crystal's square, the top rises over the lava behind it)
CRYSTAL_ROWS = [
    '~~~~L~L~~~',
    '~o~_t_t_~_',
    '~~~_____~_',
    'o~~_____o_',
    '~~~~o~~~~_',
    '____~~__~_',
    '_H__o~__~_',
    '____~___o_',
    '__~~~__H~~',
    '__~o~___~o',
    '__~~~~o~~~',
    '__~~______',
    '__o~______',
    '___T__T___',
    '___t__t___',
    '__________',
    '____MM____',
]
# the boulders fallen from 2F, (x, y) in Crystal, in the script's order
# (FLAG_BOULDER_IN_BLACKTHORN_GYM_1, _2, _3): each lies under its hole of 2F
STONES = [(8, 3), (2, 5), (8, 7)]


def square(S, x, y):
    """Crystal's square (x, y), y from 1 (the row below the wall)."""
    line = CRYSTAL_ROWS[y - 1]
    c = line[x]
    at = lambda dx, dy: (CRYSTAL_ROWS[y - 1 + dy][x + dx]
                         if 0 <= x + dx < 10 and 0 <= y - 1 + dy < len(CRYSTAL_ROWS) else '')
    if c in '~o':
        return S(B.BUBBLES if c == 'o' else B.LAVA, solid=True)
    if c == 'T':
        return S('P240', solid=True)
    if c == 'L':
        return S([B.LAVA, 'P240^'], solid=True)
    if c == 't':
        return S('P249', solid=True)
    if c == 'M':
        return S('E%03X' % (0x006 + (at(-1, 0) == 'M')), 'MB_SOUTH_ARROW_WARP')
    # FireRed's statues throw a shadow on the floor beside and below them
    art = ('P33F' if at(-1, 0) == 't' else 'P319' if at(0, -1) == 't' else
           'P318' if at(-1, -1) == 't' else B.floor(x))
    if c == 'H':
        return S([art, B.LADDER_UP], 'MB_LADDER')
    return S(art)


def room(S):
    rows = B.wall(S, 10)
    for y in range(1, 18):
        rows.append([square(S, x, y) for x in range(10)])
    return rows, B.border(S)


def script_tiles(S):
    """The 12 setmetatile lines of BlackthornGym1FBouldersCallback: a 2x2 block
    for each fallen boulder (Crystal's changeblock), of which one square changes:
    the lava the boulder lies in, now walked over. The other three are set to
    what they are already."""
    out = []
    for sx, sy in STONES:
        for x, y in ((sx, sy - 1), (sx + 1, sy - 1), (sx, sy), (sx + 1, sy)):
            out.append((x, y, S([B.LAVA, B.STONE]) if (x, y) == (sx, sy) else square(S, x, y)))
    return out
