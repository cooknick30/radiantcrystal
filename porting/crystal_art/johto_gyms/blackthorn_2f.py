"""Blackthorn Gym 2F: the floor above Clair's lava, where the boulders are
pushed down the holes. The same hall as 1F (see blackthorn.py): Lance's wall
and floor, Mt. Ember's rocks for Crystal's blocks in the way, its hole in the
floor and its ladder down.
"""
from johto_gyms import blackthorn as B

MAP = 'BlackthornGym2F'
LABEL = 'BlackthornGym2F'
TILESET = 'johto_gym_blackthorn_2f'
SOURCES = B.SOURCES
CRYSTAL = B.CRYSTAL
OFFSET = B.OFFSET

# Crystal's room below its row of wall:
#   _ floor   # a block in the way   O a hole (a boulder falls to 1F)   H a ladder down
CRYSTAL_ROWS = [
    '__________',
    '##__#_#___',
    '____#_#_O_',
    '____#_####',
    '__O_#_____',
    '____#_##__',
    '_H__#___O_',
    '__###___#_',
    '____#__H#_',
    '__#_##_#__',
    '__#____#__',
    '__#_##___#',
    '__#______#',
    '__#____#_#',
    '__#____#_#',
    '__#__#___#',
    '__#__#___#',
]


def room(S):
    rows = B.wall(S, 10)
    for y, line in enumerate(CRYSTAL_ROWS):
        row = []
        for x, c in enumerate(line):
            art = B.floor(x, under_wall=y == 0)
            if c == '#':
                row.append(S([art, B.ROCK], solid=True))
            elif c == 'O':
                row.append(S(B.HOLE, 'MB_CRACKED_FLOOR_HOLE'))
            elif c == 'H':
                row.append(S(B.LADDER_DOWN, 'MB_LADDER'))
            else:
                row.append(S(art))
        rows.append(row)
    return rows, B.border(S)
