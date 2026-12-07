"""Celadon Mansion (pokecrystal gfx/tilesets/mansion.png): FireRed Celadon
Condominiums art (gTileset_Building + CeladonCondominiums), roof included."""
from art import FR, room_variants

M = FR('frlg_condominiums.png')


def _bar(face=False, cap=False):
    """The one-square partition between the room and the hall, drawn like
    FireRed's partitions: the void of the wall's top between two white trims
    (FireRed's are two squares thick with 8-pixel trims; here they are 4
    pixels so the void still shows). Its north end (cap) closes against the
    back wall; its south end shows the trim turning the corner above the
    wall's face (0x291)."""
    O, W, G, V = (82, 82, 106, 255), (255, 255, 255, 255), (180, 180, 164, 255), (56, 56, 56, 255)
    row = [O, W, W, W, G] + [V] * 6 + [G, W, W, W, O]

    def f(ctx):
        from PIL import Image
        out = Image.new('RGBA', (16, 16))
        p = out.load()
        for y in range(16):
            for x in range(16):
                p[x, y] = row[x]
        if face:
            for y, c in ((2, O), (3, W), (4, W), (5, W), (6, G)):
                for x in range(1, 15):
                    p[x, y] = c
            out.paste(M(0x291)(ctx)[0].convert('RGBA').crop((0, 7, 16, 16)), (0, 7))
        return out, None
    return f


RULES, VARIANTS = {}, {}
RULES.update({0x28B: _bar(cap=True), 0x289: _bar(), 0x288: _bar(), 0x28A: _bar(face=True)})   # partition

BASE = {
    0x282: 0x281, 0x283: 0x281,                              # room and hallway carpet
    0x284: 0x291, 0x286: 0x291, 0x287: 0x2F9,                # walls, window
    0x285: 0x017, 0x29C: 0x006,                              # stairs up, down
    0x29D: 0x2E4,                                            # door
    0x28C: 0x2E9,                                            # exit mat
    0x28D: 0x2ED, 0x28F: 0x2F5,                              # bookshelf
    0x28E: 0x293, 0x290: 0x2B5,                              # phone, cabinet
    0x295: 0x2D1,                                            # plant
    0x291: 0x2CD, 0x292: 0x2CF, 0x293: 0x2DD, 0x294: 0x2DF,  # table
    0x296: 0x296, 0x297: 0x297, 0x298: 0x29E, 0x299: 0x29F,  # computer desks
    0x29A: 0x099, 0x29B: 0x2B5,                              # boxes
    0x281: 0x328,                                            # sky around the roof
    0x29F: 0x306, 0x2A4: 0x306, 0x2B6: 0x322, 0x29E: 0x321,  # roof
    0x2A5: 0x337, 0x2A6: 0x33F, 0x2A0: 0x33C, 0x2A1: 0x33E,
}

# the stair houses are three squares wide in Crystal, FireRed's two: a
# potted plant on the roof fills the third (it was an invisible wall)
from art import over  # noqa: E402
from interior import key_out  # noqa: E402
_PLANT = over(M(0x307), key_out(M(0x2D1), [(65, 98, 156), (90, 123, 180)]))


def _roof_make(n):
    return _PLANT if n == 0xF50 else M(n)


room_variants(RULES, VARIANTS, BASE, 'roof', '''
2A8 2AA 2AE 2A7 2A7 2A8 2AA 2AB
2A9 2AC 2AF 29F 29F 2A9 2AC 2AD
29E 29F 29F 29F 2A4 2A5 29F 2B6
29E 291 2B5 292 2A4 2A5 29F 2B6
29E 2B0 2B2 2B3 2A4 2A5 29F 2B6
29E 2B1 29D 2B4 2A4 2A5 29F 2B6
29E 29F 29F 29F 2A4 2A5 29F 2B6
2A0 2A1 2A1 2A1 2A1 2A6 29F 2B6
29E 29F 29F 29F 29F 29F 29F 2B6
2A0 2A1 2A1 2A1 2A1 2A1 2A1 2B7
''', '''
319 30C 30D 320 320 320 30C 30D
F50 314 315 307 307 F50 314 315
321 306 306 306 306 337 306 322
321 31D 31E 31F 306 337 306 322
321 330 331 333 306 337 306 322
321 338 339 33B 306 337 306 322
321 306 306 306 306 337 306 322
33C 33E 33D 33E 33D 33F 306 322
321 30F 30F 30F 30F 30F 306 322
329 320 320 320 320 320 320 32A
''', _roof_make)

# shelves come in pairs
def _pair(cell):
    return 'right' if cell.at(-1, 0) in (0x28D, 0x28F) else None

VARIANTS[0x28D] = (_pair, {'right': M(0x2EE)})
VARIANTS[0x28F] = (_pair, {'right': M(0x2F6)})
