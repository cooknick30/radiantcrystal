"""Mahogany Gym: Pryce's ice, drawn with Emerald's Sootopolis Gym (Juan's ice floor).

Crystal's room, square for square: the ice the player slides on, the single
floor squares he stops on, the blocks of ice in the way, the floor at the
door with the two statues. Emerald's two-square walls go round it.
"""
MAP = 'MahoganyGym'
LABEL = 'MahoganyGym'
TILESET = 'johto_gym_mahogany'
SOURCES = {'S': ('emerald', 'sootopolis_gym')}
CRYSTAL = (10, 18)
OFFSET = (2, 0)

# Crystal's room below its two rows of wall:
#   . ice   o a floor square in the ice   # a block of ice   _ floor
#   T, t a statue (top, foot)   M the mat at the door
CRYSTAL_ROWS = [
    'o.....o.#.',
    '........#.',
    '.#.o.o....',
    '.#....o...',
    '.#........',
    '.#..o....o',
    'o.......#.',
    '........#.',
    '.#o..o...o',
    '.#.....o..',
    '.#......#.',
    '.#.o..o.#.',
    '.#_T__T_#.',
    '.#_t__t_#.',
    'o.______.o',
    '..__MM__..',
]


def room(S):
    wall = lambda n: S('S%03X' % n, solid=True)
    void = wall(0x208)
    rows = [
        [wall(0x258), wall(0x259)] + [wall(0x24A)] * 10 + [wall(0x260), wall(0x262)],
        [wall(0x244), wall(0x245)] + [wall(0x252)] * 10 + [wall(0x240), wall(0x241)],
    ]
    for y, line in enumerate(CRYSTAL_ROWS):
        under_wall = y == 0
        row = [wall(0x244), wall(0x24D)]
        for x, c in enumerate(line):
            if c == '.':
                row.append(S('S215' if under_wall else 'S20D', 'MB_ICE'))
            elif c == '#':
                row.append(S('S216' if under_wall else 'S203', solid=True))
            elif c in 'o_':
                # Emerald's statues throw a shadow on the floor beside and below them
                left = line[x - 1] if x else ''
                up = CRYSTAL_ROWS[y - 1][x] if y else ''
                upleft = CRYSTAL_ROWS[y - 1][x - 1] if x and y else ''
                shadow = 0x24F if left == 't' else 0x257 if up == 't' else 0x25F if upleft == 't' else 0x23E
                row.append(S('S247' if under_wall else 'S%03X' % shadow))
            elif c == 'T':
                row.append(S('S217', solid=True))
            elif c == 't':
                row.append(S('S21F', solid=True))
            elif c == 'M':
                row.append(S('S%03X' % (0x006 + (line[x - 1] == 'M')), 'MB_SOUTH_ARROW_WARP'))
        rows.append(row + [wall(0x248), wall(0x241)])
    return rows, [[void, void], [void, void]]
