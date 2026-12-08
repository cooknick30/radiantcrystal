"""The Seafoam Gym (Blaine's cave on the Seafoam Islands) in the art of
FireRed's Seafoam Islands (its 1F: secondary seafoam_islands on the General
primary).

The floor plan is Crystal's square for square. Crystal's room is a ring of
cave wall with boulders inside it; here FireRed's cave wall stands round the
room (one more square on every side: OFFSET), FireRed's boulders and ice
spires stand where Crystal's boulders do, and the way out is FireRed's lit
gap in the lower wall, under Crystal's exit square.
"""
MAP = 'SeafoamGym'
LABEL = 'SeafoamGym'
TILESET = 'frlg_seafoam_gym'
SOURCES = {'C': ('firered', 'seafoam_islands', 'general')}
CRYSTAL = (10, 8)
OFFSET = (1, 1)
SAME_PLAN = True

# Crystal's room, one square in from its edge (x 1..8, y 1..5): . floor,
# o p boulders, ^ and | an ice spire (two squares high), x the exit square
PLAN = [
    'op^oop^o',
    'po|..o|p',
    'oo....po',
    'p.....op',
    'po..x..o',
]
ROCK = {'o': 0x282, 'p': 0x283, '^': 0x29F, '|': 0x2A7}
FLOOR, EXIT = 0x281, 0x287
PEBBLES = {(3, 2): 0x2D5, (4, 2): 0x2D6, (3, 3): 0x2DD, (4, 3): 0x2DE}     # (x, y) in PLAN: one patch of FireRed's pebbles
SNOW = 0x291                                    # the white round the cave
# Crystal draws the rock round the room as open ground nobody can reach
# (and the ledge row under the wall); here it is cave wall and snow
DIFFERENT = {(x, y): 'outside the room' for x in range(10) for y in range(8) if x in (0, 9) or y in (0, 6, 7)}


def room(S, fr):
    c = fr('C')

    def wall(n):
        return c.cell(S, n | 0x3400)       # (solid squares keep height 3, as the converted rooms do)

    def floor(n, **kw):
        return c.cell(S, n | 0x3000, **kw)
    w = len(PLAN[0])
    snow = wall(SNOW)
    rows = [[snow] * (w + 4)]
    rows.append([snow, wall(0x29B)] + [wall(0x299)] * w + [wall(0x29C), snow])
    for y, line in enumerate(PLAN):
        row = [snow, wall(0x292)]
        for x, ch in enumerate(line):
            if ch in ROCK:
                row.append(wall(ROCK[ch]))
            elif ch == 'x':
                row.append(floor(EXIT))
            else:
                row.append(floor(PEBBLES.get((x, y), FLOOR)))
        rows.append(row + [wall(0x290), snow])
    bottom = [wall(0x289)] * w
    x = PLAN[-1].index('x')
    bottom[x - 1:x + 2] = [wall(0x2C8), wall(0x2C9), wall(0x2CA)]       # the lit way out
    rows.append([snow, wall(0x355)] + bottom + [wall(0x356), snow])
    rows.append([snow] * (w + 4))
    return rows, [[snow, snow], [snow, snow]]
