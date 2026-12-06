"""Crystal cave tileset (Union Cave, Mt. Mortar, Whirl Islands...): FireRed Mt. Moon art.

Crystal's caves are rooms cut into a raised rock mass; FireRed's Mt. Moon
ridges give the rock, its faces and edges.
"""
from art import F, G, over, piece

C = 'frlg_cave.png'


def M(n):
    return F(C, n)


RULES = {
    0x281: M(0x281),     # floor
    0x286: M(0x291),     # rock mass
    0x28C: M(0x299), 0x28F: M(0x299), 0x290: M(0x299), 0x28D: M(0x299),   # wall faces above the floor
    0x284: M(0x289), 0x283: M(0x289), 0x287: M(0x289), 0x294: M(0x289),   # rock rising below the floor
    0x288: M(0x292), 0x293: M(0x290),                                     # rock on the left / right
    0x285: M(0x290),
    0x295: M(0x282),     # boulder
    0x292: M(0x286),     # cave mouth
    0x291: M(0x284),     # stairs
    0x289: M(0x28E), 0x28A: M(0x28F), 0x296: M(0x28E), 0x297: M(0x28F),   # ladders
    0x28E: G(0x12B), 0x29A: G(0x123), 0x299: G(0x12A), 0x298: G(0x12C),
    0x2AF: G(0x120), 0x2AE: G(0x121),
    0x280: M(0x291),
    0x29C: M(0x290), 0x29D: M(0x292), 0x28B: M(0x298),                     # rock columns
    0x29E: M(0x2A5), 0x29F: M(0x2A6), 0x2A0: M(0x2B5), 0x2A1: M(0x2B6),     # big boulder
    0x29B: G(0x12F),                                                       # waterfall
    0x2B0: M(0x286),                                                       # pit
}
_LIP = (0, 9, 16, 16)
_FLOOR = M(0x281)
RULES.update({
    0x2A8: _FLOOR, 0x2AD: _FLOOR, 0x2AC: _FLOOR,
    0x2A7: over(_FLOOR, piece(G(0x087), _LIP, at=(0, 9))),
    0x2A4: over(_FLOOR, piece(G(0x087), _LIP, at=(0, 0), rotate=-90)),
    0x2AA: over(_FLOOR, piece(G(0x087), _LIP, at=(9, 0), rotate=90)),
})
