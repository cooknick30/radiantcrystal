"""Radio Towers (pokecrystal gfx/tilesets/radio_tower.png): FireRed Silph Co.
office art (gTileset_Building + SilphCo, art/frlg_silph_co.png), squeezed
into Crystal's one-square walls, desks and counters (office.py)."""
from art import FR, _chain, hflip, over, piece
from interior import paint
from interior import Wall
from office import cols, stack, refloor

S = FR('frlg_silph_co.png')
W = Wall(S, 0x330, 0x338, top=(0, 1, 2, 5))
FLOOR, SHADE = S(0x334), S(0x335)
STUDIO = S(0x281)                         # olive slat floor (studio rooms)
TOP, BODY, BOT = range(12, 16), range(0, 6), range(0, 6)


def desk(top, body, bottom):
    """A white Silph desk one square deep: its back edge, top, front edge."""
    return stack((S(top), TOP), (S(body), BODY), (S(bottom), BOT))


def on_studio(rule):
    return refloor(refloor(rule, FLOOR, STUDIO), SHADE, STUDIO)


DESK_L, DESK_M, DESK_R = desk(0x378, 0x2B8, 0x380), desk(0x379, 0x2B9, 0x381), desk(0x37A, 0x2BA, 0x382)
DESK_PAPER = desk(0x379, 0x398, 0x381)
MONITOR = piece(S(0x374), (6, 0, 16, 12), (3, 0))       # the counter's computer
RADIO = piece(S(0x3F7), (0, 0, 16, 12), (0, 0))

_O = (82, 82, 106)
CORNER = stack((S(0x370), range(6)), (S(0x36C), range(6, 16)))          # counter turning down
LEG_END = paint(stack((S(0x36C), range(6)), (S(0x371), range(6, 16))),
                {**{(0, y): _O for y in range(6, 16)}, **{(15, y): _O for y in range(6, 16)}})
LEG_TOP = paint(S(0x36C), {(x, 0): _O for x in range(16)})

RULES = {
    # floors, walls
    0x281: FLOOR, 0x2A1: STUDIO, 0x2A4: STUDIO,
    0x282: W.plain(), 0x2A9: STUDIO,                     # 0x2A9 is the studio wing's floor
    0x2AF: W.plain(), 0x2B0: W.plain(),
    0x295: W.plain(), 0x296: W.plain(),
    0x283: W.obj(0x35D, 0x365),                          # notice board -> picture
    0x284: S(0x351), 0x292: S(0x353),                    # stairs up, down
    0x288: S(0x3AB),                                     # exit mat
    # potted plants: on the back wall, and on the floor
    0x290: W.obj(0x330, 0x34F), 0x291: S(0x355),
    0x2B5: S(0x34D), 0x2B6: S(0x355), 0x2AA: S(0x34D),
    # stools and chairs
    0x28B: S(0x312), 0x29A: S(0x312), 0x297: S(0x312), 0x2C1: S(0x312), 0x2B1: S(0x312),
    # reception counters (1F): Silph Co.'s yellow counter
    0x285: CORNER, 0x286: S(0x371), 0x2B3: over(S(0x371), MONITOR), 0x2B4: S(0x371),
    0x2A0: hflip(CORNER), 0x2BF: S(0x371), 0x2C0: hflip(S(0x370)),
    0x28C: S(0x36C), 0x28D: LEG_END, 0x2B2: S(0x36C),
    0x2A7: LEG_TOP, 0x2A8: over(hflip(S(0x372)), MONITOR), 0x2AC: hflip(S(0x370)),
    # desks with a radio set (3F/4F offices)
    0x293: DESK_L, 0x294: over(DESK_R, MONITOR), 0x289: DESK_L, 0x28A: over(DESK_R, MONITOR),
    # file cabinets
    0x2C2: S(0x395), 0x2C3: S(0x395), 0x2C4: S(0x392), 0x2C5: S(0x392),
    # tall machines against the back wall
    0x298: W.obj(0x37D, 0x385), 0x299: S(0x37E), 0x28E: W.obj(0x37D, 0x385), 0x28F: S(0x37E),
    # studios: glass wall, console, the presenters' desk, chairs, partitions
    0x29B: S(0x38D), 0x2BD: S(0x38C), 0x2BE: STUDIO,
    0x2A2: on_studio(S(0x3F7)),
    0x2A3: on_studio(S(0x378)), 0x2BA: on_studio(S(0x37A)),
    0x2A5: S(0x2B8), 0x2BB: S(0x2BA),
    0x2B8: stack((S(0x397), range(10)), (on_studio(S(0x380)), range(6))),   # the desk's front edge
    0x2B9: STUDIO, 0x2BC: STUDIO,                        # floor in front of it
    0x2B7: on_studio(S(0x312)),
    0x2AB: cols((FLOOR, range(12)), (S(0x294), range(4))),
    0x2C6: cols((STUDIO, range(12)), (S(0x294), range(4))),
}
VARIANTS = {}


# the two-square exit mat: Silph Co.'s mat ends
_ch, _names = _chain(VARIANTS, 0x288)
_ch.choosers.append(lambda cell: 'l' if cell.at(1, 0) == 0x288 and not cell.outside(1, 0) else 'r')
_names['l'] = cols((S(0x3AA), range(0, 8)), (S(0x3AB), range(0, 8)))
_names['r'] = cols((S(0x3AB), range(8, 16)), (S(0x3AC), range(8, 16)))

# the desk's right column ends one row lower than the 0x2BB above it
_ch, _names = _chain(VARIANTS, 0x2BB)
_ch.choosers.append(lambda cell: 'front' if cell.at(0, 1) == 0x2BC else None)
_names['front'] = stack((S(0x2BA), range(10)), (on_studio(S(0x382)), range(6)))
