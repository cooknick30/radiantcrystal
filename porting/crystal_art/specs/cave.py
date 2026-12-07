"""Crystal cave tileset (Union Cave, Mt. Mortar, Whirl Islands...): FireRed cave art.

Crystal builds its caves from three kinds of ground: the dark lower floor,
a light raised floor, and one-square chains of rock studs between them. The
light ground is both the walkable raised floor (items and trainers stand on
it, ladders lead onto it) and the solid rock that fills the map around the
rooms. Drawn square for square, the studs read as thin brown lines.

FireRed's Victory Road has the same three things: floor, raised floor with a
rim and a cliff face under it, and rock with height. So every square is drawn
from what it is part of, worked out over the whole map:

- light ground that can be walked to (from the floor, a ladder, stairs, a
  cave mouth or the water) is RAISED floor; the rest is ROCK;
- a stud square belongs to the raised floor it rings (its cliff), to the
  rock next to it (the rock's edge), or, between two floors, is a low ridge;
- rock and raised floor are drawn as FireRed's 3x3 pieces (rounded top edge,
  flat top, rock face where they drop to the floor), each square picked from
  what is lower around it;
- ledges get a short rock step, water gets FireRed's pond rims, boulders
  stand on the floor, the exit mat sits in a gap of the rock.

Collision is untouched: only the art of each square changes.
"""
from art import F, G, flat
from cave_autotile import CaveTiler, arch

C = 'frlg_cave.png'


def M(n):
    return F(C, n)


# Crystal collision of each cave quadrant (pokecrystal data/tilesets/cave_collision.asm,
# in the order convert_maps gives the quadrants metatile ids)
COLL = dict(zip(range(0x280, 0x2B1), (
    'WALL FLOOR TALL_GRASS WALL UP_WALL WALL FLOOR WALL WALL LADDER LADDER WALL WALL WALL WATER WALL '
    'WALL FLOOR CAVE WARP_CARPET_DOWN WALL WALL LADDER LADDER WATER WATER WATER WATERFALL WALL WALL WALL WALL '
    'WALL WALL WATER WATER WALL HOP_DOWN_LEFT WALL WALL HOP_DOWN HOP_DOWN_RIGHT WALL WALL HOP_LEFT HOP_RIGHT '
    'WATER WATER PIT').split()))

FLOOR = 0x281
PLATEAU = 0x286
BOULDER = 0x295
BIG = (0x29E, 0x29F, 0x2A0, 0x2A1)          # 2x2 boulder: top left, top right, bottom left, bottom right
EXIT_MAT = 0x294                            # the yellow mat in the wall at a cave exit
MOUTH = 0x292                               # dark cave mouth in a rock face
VOID = 0x280
LADDERS = {0x289, 0x28A, 0x296, 0x297}
EXITS = {0x292, 0x293, 0x2B0}
# squares that stand on whatever ground is around them: on a raised floor they
# count as raised, so its rim and cliff go round them, not round each one
ON_GROUND = LADDERS | {0x291, 0x2B0, BOULDER, *BIG}
STUDS = {q for q, c in COLL.items() if c in ('WALL', 'UP_WALL')} - {BOULDER, VOID, *BIG}

# ---- plain squares (scripts that set a metatile, and anything the map pass leaves) ----
RULES = {
    FLOOR: M(0x281),
    0x293: M(0x281),                         # floor at a cave exit (the warp square)
    0x2A5: M(0x281), 0x2A8: M(0x281), 0x2A9: M(0x281), 0x2AC: M(0x281), 0x2AD: M(0x281),   # hop squares
    PLATEAU: M(0x291),
    BOULDER: M(0x282),
    BIG[0]: M(0x29F), BIG[1]: M(0x29F), BIG[2]: M(0x2A7), BIG[3]: M(0x2A7),
    0x291: M(0x284),                         # stairs
    EXIT_MAT: M(0x2C9),
    0x289: M(0x31B), 0x28A: M(0x31B), 0x296: M(0x31B), 0x297: M(0x31B),   # ladders
    0x29B: G(0x12F),                         # waterfall
    0x2B0: M(0x286),                         # pit
}
for _q in STUDS:
    RULES[_q] = M(0x291)

RULES[MOUTH] = flat(M(0x299), arch)

TILER = CaveTiler(M, COLL, light={PLATEAU}, raised=True, exits=EXITS, on_ground=ON_GROUND,
                  exit_mat=EXIT_MAT, mouth=MOUTH, void=VOID, studs=STUDS)
ART = TILER.art
analyse, choose = TILER.analyse, TILER.choose
VARIANTS = TILER.variants()
