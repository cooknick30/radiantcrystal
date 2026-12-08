"""The port passages of Olivine and Vermilion (what the two modules share).

Crystal's passage is one map with two parts: a small room under the city's
door, with stairs down, and a long corridor that comes up at the port. Both
are FireRed's own rooms here, square for square, side by side in one layout
(far enough apart that neither shows on the other's screen):

- the corridor: FireRed's Underground Path, its north-south tunnel (secondary
  underground_path): the top nine rows and the bottom nine of its 63, stairs
  at both ends as in Crystal.
- the room: FireRed's Underground Path entrance (secondary generic_building_2)
  with its stairs down and its two counters. Crystal comes in through the
  back wall, so the room has the door of FireRed's Saffron gates in its back
  wall (same tileset) and floor where FireRed's mat was.

Crystal's two-square door is FireRed's one door square (both warps on it).
"""
TILESET = 'frlg_port_passage'
SOURCES = {'A': ('firered', 'generic_building_2'), 'U': ('firered', 'underground_path')}
CRYSTAL = (20, 18)
OFFSET = (0, 0)

TUNNEL_TOP, TUNNEL_BOTTOM = 9, 54       # rows 0..8 and 54..62 of FireRed's 63
ROOM_X = 16                             # the room's left edge in the layout
DOOR = (ROOM_X + 6, 1)
ROOM_STAIRS = (ROOM_X + 7, 4)
TOP_STAIRS = (4, 3)
BOTTOM_STAIRS = (3, 60 - TUNNEL_BOTTOM + TUNNEL_TOP)
PERSON = (ROOM_X + 9, 2)                # right of the door, as in Crystal, clear of the way to the stairs
VOID = 0x008 | 0x400


def room(S, fr):
    a, u = fr('A'), fr('U')
    tunnel = u.grid('UndergroundPath_NorthSouthTunnel')
    assert len(tunnel) == 63 and tunnel[TUNNEL_TOP - 1] == tunnel[TUNNEL_BOTTOM]
    tunnel = tunnel[:TUNNEL_TOP] + tunnel[TUNNEL_BOTTOM:]
    hall = [row[:] for row in a.grid('UndergroundPath_Entrance')]
    gate = a.grid('SaffronCity_NorthSouthEntrance')
    # the gate's door (its frame, the door square) in the back wall
    for y in (0, 1):
        hall[y][5:8] = gate[y][3:6]
    assert a.fr.metatile(hall[1][6] & 0x3FF)[1] == 'MB_CAVE_DOOR'
    # floor where the mat was: the squares beside it
    assert a.fr.metatile(hall[8][6] & 0x3FF)[1] == 'MB_SOUTH_ARROW_WARP'
    for y in (8, 9):                    # (row 9: the door frame under the mat)
        hall[y][5:8] = [hall[y][4]] * 3
    void = a.cell(S, VOID)
    h = len(tunnel)
    rows = []
    for y in range(h):
        row = [u.cell(S, v) for v in tunnel[y]] + [void] * (ROOM_X - len(tunnel[0]))
        row += [a.cell(S, v) for v in hall[y]] if y < len(hall) else [void] * len(hall[0])
        rows.append(row)
    assert rows[DOOR[1]][DOOR[0]].beh == 'MB_NON_ANIMATED_DOOR'
    assert rows[ROOM_STAIRS[1]][ROOM_STAIRS[0]].beh == 'MB_STAIRCASE_DOWN_WEST'
    assert rows[TOP_STAIRS[1]][TOP_STAIRS[0]].beh == 'MB_STAIRCASE_UP_EAST'
    assert rows[BOTTOM_STAIRS[1]][BOTTOM_STAIRS[0]].beh == 'MB_STAIRCASE_UP_WEST'
    return rows, [[void, void], [void, void]]


def events(m):
    (o,) = m['object_events']
    assert (o['x'], o['y']) == (17, 1)
    o['x'], o['y'] = PERSON
    place = {(15, 0): DOOR, (16, 0): DOOR, (15, 4): ROOM_STAIRS, (3, 2): TOP_STAIRS, (3, 14): BOTTOM_STAIRS}
    for w in m['warp_events']:
        w['x'], w['y'] = place[(w['x'], w['y'])]
    assert not m.get('coord_events') and not m.get('bg_events')
