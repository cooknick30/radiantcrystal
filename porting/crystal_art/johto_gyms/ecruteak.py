"""Ecruteak Gym: Morty's unseen floor, drawn with FireRed's Pokémon Tower.

Crystal's room, square for square: the floor Morty stands on, the pit in the
middle with the path across it, the floor at the door with the two statues.
Crystal draws pit and path with one and the same black tile (blocks $37-$39
of its tower tileset are sixteen times tile $01), so the path cannot be seen
at all; here both are the Tower's black (281), the nothing its floors end at.

The walls are the Tower's: the white rail with the purple wall under it along
the top, the rail alone down both sides (28A/28B), ending as on the Tower's
floors in a corner and a piece of wall (288/290 over 2A0) where the room
widens at the door. Crystal's pillars beside the pit are a row of graves, the
two things at the back wall two more (7F has them there), the statues are
FireRed's gym statues (its Building primary's 240/248, which every gym there
stands on its own floor: their top layer alone, on the Tower's) and the mat
is the Tower's with its middle twice, for Crystal's two squares.
"""
MAP = 'EcruteakGym'
LABEL = 'EcruteakGym'
TILESET = 'johto_gym_ecruteak'
SOURCES = {'F': ('firered', 'pokemon_tower')}
CRYSTAL = (10, 18)
OFFSET = (0, 1)

# Crystal's room below its row of wall:
#   _ floor   # pit (the player falls)   + the path over it, drawn like the pit
#   | Crystal's pillar beside the pit   o the floor outside the pillars (cannot be reached: rail here)
#   g a thing at the back wall   T, t a statue (top, foot)   M the mat at the door   x wall
CRYSTAL_ROWS = [
    'x__g__g__x',
    'x________x',
    'x________x',
    'x|###++#|x',
    'o|++#+++|o',
    'o|####+#|o',
    'o|+++++#|o',
    'o|#+####|o',
    'o|#+++++|o',
    'o|#+##+#|o',
    'o|#++++#|o',
    'o|####+#|o',
    'x|+++++#|x',
    '___T__T___',
    '___t__t___',
    '__________',
    '____MM____',
]

# the two columns Crystal leaves open outside its pillars: no way leads there
DIFFERENT = {(x, y): 'outside the pillars beside the pit: cannot be reached, the side wall here'
             for x in (0, 9) for y in range(5, 13)}
# Crystal marks (6,4) as pit but has no warp on it, so nothing happens to a player who
# steps there; in this engine a pit square without a warp drops him out of the gym.
DIFFERENT[(6, 4)] = 'a pit without a warp in Crystal: nothing happens there, so it is plain (unseen) floor'


def room(S):
    wall = lambda n: S('F%03X' % n, solid=True)
    black = wall(0x281)
    floor = lambda n=0x282: S('F%03X' % n)
    last = len(CRYSTAL_ROWS) - 1
    rows = [
        [wall(0x28C)] + [wall(0x298)] * 8 + [wall(0x28D)],
        [wall(0x28A)] + [wall(0x2A0)] * 8 + [wall(0x28B)],
    ]
    for y, line in enumerate(CRYSTAL_ROWS):
        def at(dx, dy):
            return CRYSTAL_ROWS[y + dy][x + dx] if 0 <= y + dy <= last and 0 <= x + dx < 10 else ' '
        row = []
        for x, c in enumerate(line):
            if c in 'xo':
                # the rail runs down the side and ends, as in the Tower, in a corner and a piece of wall
                below = [CRYSTAL_ROWS[k][x] for k in range(y + 1, min(y + 3, last + 1))]
                if below[0] == '_':
                    row.append(wall(0x2A0))
                elif below[1] == '_':
                    row.append(wall(0x288 if x == 0 else 0x290))
                else:
                    row.append(wall(0x28A if x == 0 else 0x28B))
            elif c == '|':
                row.append(wall(0x293 if x == 1 else 0x291))        # a grave (in the wall's shadow on the left)
            elif c == 'g':
                row.append(wall(0x2D8))                             # a grave under the back wall
            elif c == '#':
                row.append(S('F281', 'MB_CRACKED_FLOOR_HOLE'))
            elif c == '+':
                row.append(S('F281'))
            elif c == 'T':
                row.append(S(['F282', 'F240^'], solid=True, layer=1))
            elif c == 't':
                row.append(S(['F282', 'F248^'], solid=True, layer=1))
            elif c == 'M':
                row.append(S('F286', 'MB_SOUTH_ARROW_WARP'))
            else:
                # the Tower's shadows: under a wall or a statue's foot, right of them (and down the
                # left edge of the floor, as on its 1F), and the corner where the two meet or end
                dark_up = y == 0 or at(0, -1) in 'xt'
                dark_left = at(-1, 0) in 'xt' or (x == 0 and y > 13)
                if at(1, 0) == 'M':
                    row.append(floor(0x2B4))
                elif at(-1, 0) == 'M':
                    row.append(floor(0x287))
                elif dark_up and dark_left:
                    row.append(floor(0x292))
                elif dark_up:
                    row.append(floor(0x284))
                elif dark_left:
                    row.append(floor(0x285))
                elif at(-1, -1) == 't' or (x, y) == (1, 13):
                    row.append(floor(0x28E))
                else:
                    row.append(floor())
        rows.append(row)
    # the mat lies over the edge of the floor, as the Tower's (and every FireRed gym's) does
    under_mat = {3: 0x01A, 4: 0x01B, 5: 0x01B, 6: 0x01C}
    rows.append([wall(under_mat.get(x, 0x281)) for x in range(10)])
    return rows, [[black, black], [black, black]]
