"""Blackthorn Gym (Clair): what its two floors share. Not a gym module itself
(blackthorn_1f and blackthorn_2f are, and import this).

In Crystal the gym is drawn with the Elite Four's tileset, Lance's: the same
orange wall with its lamps, the same floor, the same dragon statues. FireRed
has that room (PokemonLeague_LancesRoom, secondary pokemon_league), so the
gym is Lance's hall: his wall of three rows, his floor with the darker row
under the wall and the darker column at the left edge, the gym statues with
their shadows, black beyond the floor's edge (FireRed draws no side walls).

What Lance's room has not got comes from where the two games keep it:
- lava: Emerald's own (Mt. Chimney and Magma Hideout, secondary lavaridge):
  the plain square and the square with bubbles, scattered as the Hideout's
  pool does. Neither game has lava indoors.
- rocks, ladders, the hole a boulder falls down: FireRed's Mt. Ember (the
  volcano's cave, secondary mt_ember), where boulders are pushed too. Its
  rocks and ladders are drawn on the top layer over the cave's floor, so
  'M2A7^' (the top layer alone) stands them on Lance's floor, or in the lava.
- the mat at the door: Emerald's (Building primary 006, 007), two squares.
"""
SOURCES = {
    'P': ('firered', 'pokemon_league'),
    'M': ('firered', 'mt_ember'),
    'E': ('emerald', 'lavaridge'),
}
CRYSTAL = (10, 18)
OFFSET = (0, 2)         # Lance's wall is three rows; Crystal's one row of wall is its lowest

FLOOR, DARK = 'P310', 'P311'
LAVA, BUBBLES = 'E2BD', 'E333'
ROCK = 'M2A7^'          # the pointed rock: 2F's barriers
STONE = 'M282^'         # the round one: a boulder fallen in the lava
LADDER_UP = 'M297^'
LADDER_DOWN = 'M2AF'
HOLE = 'M286'


def wall(S, width):
    """Lance's wall: the pale top, the panels, the panels' foot with the lamps."""
    return [
        [S('P283', solid=True)] * width,
        [S('P%03X' % (0x284 + 2 * (x % 2)), solid=True) for x in range(width)],
        [S('P%03X' % (0x285 + 2 * (x % 2)), solid=True) for x in range(width)],
    ]


def floor(x, under_wall=False):
    """Lance's floor: darker under the wall and in the column at the left edge."""
    return DARK if under_wall or x == 0 else FLOOR


def border(S):
    void = S('P008', solid=True)
    return [[void, void], [void, void]]
