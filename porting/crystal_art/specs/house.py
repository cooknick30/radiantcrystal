"""Ordinary houses (pokecrystal gfx/tilesets/house.png): FireRed house art
(gTileset_Building + GenericBuilding1)."""
from art import FR, room_variants
from interior import Wall, unshade_like

_H = FR('frlg_generic_building_1.png')

# Crystal's back wall is one square tall: FireRed's wall, window, picture,
# notice, bookcase and sink squeezed into one square (interior.Wall) so they
# show whole under the moulding instead of cut off at the room's top edge
_W = Wall(_H, 0x09B, 0x0A3)
CUSTOM = {
    0xF10: _W.plain(),
    0xF11: _W.obj(0x0AC, 0x0B4, standing=True), 0xF12: _W.obj(0x0AD, 0x0B5, standing=True),
    0xF13: _W.obj(0x0B9, 0x0C1),                 # small painting
    0xF14: _W.obj(0x09B, 0x0A6),                 # notice
    0xF15: _W.obj(0x161, 0x169),                 # window
    0xF16: _W.obj(0x0D8, 0x0E0, standing=True),  # sink
}


def H(n):
    if n in CUSTOM:
        return CUSTOM[n]
    # no FireRed wall shadow on the planks (it only shows in patches here)
    return unshade_like(_H(n), _H(0x111), _H(0x109)) if n < 0x280 else _H(n)


RULES, VARIANTS = {}, {}

# Crystal's back wall is one square tall, FireRed's two: the frame around the
# room (art.ceiling_row) holds the wall's upper half above the map, so the top
# row shows the lower half with what stands or hangs on it, whole
for n in (0x09B, 0x0A3, 0x0A6, 0x0AC, 0x0AD, 0x0B4, 0x0B5, 0x0B9, 0x0C1, 0x161, 0x169, 0x0D8, 0x0D9,
          0x0E0, 0x0E1, 0x148, 0x149, 0x111, 0x0AA, 0x035, 0x11A, 0x287, 0x28F, 0x297, 0x155, 0x15D):
    CUSTOM[0xE000 | n] = _H(n)          # as FireRed draws it, wall shadow included
BASE = {
    0x281: 0x109,                                            # plank floor
    0x285: 0xE0A3, 0x2A2: 0xE0A3,                            # back wall (lower half)
    0x28A: 0xE169,                                           # window
    0x292: 0xE0C1, 0x2B3: 0xE0A6,                            # painting, notice
    0x286: 0xE0B4, 0x287: 0xE0B5, 0x288: 0x11C, 0x289: 0x11D,  # bookcase
    0x2A3: 0x288,                                            # TV
    0x2A0: 0xE035, 0x2A1: 0xE11A,                            # FireRed's fridge (one square wide)
    0x29E: 0xE28F, 0x29F: 0xE297, 0x293: 0xE28F, 0x294: 0xE297,  # PC
    0x282: 0x126, 0x2B0: 0x126, 0x2B1: 0x127,                # chairs
    0x283: 0x128, 0x284: 0x129, 0x290: 0x130, 0x291: 0x131,  # table
    0x28B: 0x156, 0x28C: 0x15E,                              # potted plant
    0x28F: 0x147,                                            # exit mat
    0x29C: 0x01D,                                            # rug
    0x2B2: 0x12C, 0x2B9: 0x12C, 0x2BA: 0x12C,                # Soul House cushions, Flower Shop mat: FireRed's blue rug
}
WALL_ROW = [0x285, 0x2A2, 0x28A, 0x292, 0x2B3, 0x286, 0x287, 0x2A0, 0x29E, 0x293]

# FireRed's door mat, two squares wide (interior.straddle), its edge below
from interior import floor_from, straddle, void_black  # noqa: E402
CUSTOM.update({0xF20: straddle(H(0x13F), H(0x147)), 0xF21: straddle(H(0x147), H(0x14F)),
               0xF30: floor_from(_H(0x288), _H(0x111), [(172, 197, 180)]),   # TV below the wall
               0xF22: void_black(straddle(H(0x01A), H(0x01B))), 0xF23: void_black(straddle(H(0x01B), H(0x01C)))})

# the house shared by 50 maps, laid out like FireRed's: the table on its rug,
# the parquet shaded along the wall and the left-hand side
room_variants(RULES, VARIANTS, BASE, 'house', '''
286 287 2A2 292 285 28A 285 2A0
288 289 2A3 281 281 281 281 2A1
281 281 281 281 281 281 281 281
281 281 282 283 284 282 281 281
281 281 282 290 291 282 281 281
281 281 281 281 281 281 281 281
28B 281 281 281 281 281 281 28B
28C 281 28F 28F 281 281 281 28C
''', '''
. . . . . . . .
. . F30 E111 E111 E111 E111 .
E111 123 124 124 124 124 125 .
E111 12B 126 128 129 127 12D .
E111 12B 126 130 131 127 12D .
E111 133 134 134 134 134 135 .
156 . . . . . . E155
15E . F20 F21 . . . E15D
''', H)

from art import BOTTOM, _chain, below_wall, ceiling_row  # noqa: E402
ceiling_row(VARIANTS, H(0xE09B), {
    0x28A: H(0xE161), 0x292: H(0xE0B9), 0x286: H(0xE0AC), 0x287: H(0xE0AD),
    0x2A0: H(0xE0AA), 0x29E: H(0xE287), 0x293: H(0xE287),
}, keep=(0x280, 0x28E))   # 28E: the Day Care's void columns
below_wall(VARIANTS, [0x281], WALL_ROW, H(0xE111))


def _mat(cell):
    if cell.at(1, 0) == 0x28F and not cell.outside(1, 0):
        return 'mat_l'
    if cell.at(-1, 0) == 0x28F and not cell.outside(-1, 0):
        return 'mat_r'
    return None


_ch, _names = _chain(VARIANTS, 0x28F)
_ch.choosers.insert(0, _mat)
_names.update({'mat_l': H(0xF20), 'mat_r': H(0xF21)})


def _door(cell):
    if cell.at(0, -1) != 0x28F:
        return None
    return 'door_l' if cell.at(1, -1) == 0x28F else 'door_r' if cell.at(-1, -1) == 0x28F else None


_ch, _names = _chain(VARIANTS, BOTTOM)
_ch.choosers.append(_door)
_names.update({'door_l': H(0xF22), 'door_r': H(0xF23)})

# ---- the last squares that kept Crystal's tiles -----------------------------
# The big table of the Trainer House, the Fan Club and the Warden's home (four
# squares each way, Crystal's has a statue in the middle), the Trainer House
# desk and counter, the Flower Shop's counter: FireRed's table stretched from
# its own corners. Flower boxes: Emerald's flower shop crate.
from art import E, flat, piece  # noqa: E402


def _fill(rule, box):
    """A square filled with copies of box cut from rule."""
    w, h = box[2] - box[0], box[3] - box[1]
    return flat(rule, *[piece(rule, box, (x, y)) for y in range(0, 16, h) for x in range(0, 16, w)])


def _halves(top, bottom):
    """Top half of one square over the bottom half of another: a table one square deep."""
    return flat(top, piece(bottom, (0, 8, 16, 16), (0, 8)))


_TL, _TR, _BL, _BR = H(0x128), H(0x129), H(0x130), H(0x131)
_CRATE = E('em_pretty_petal_flower_shop.png', 0x236)
RULES.update({
    0x2A4: _fill(_TL, (8, 0, 16, 16)), 0x2A9: _fill(_BL, (8, 0, 16, 16)),     # table: far and near edge
    0x2AA: _fill(_TL, (0, 8, 16, 16)), 0x2AB: _fill(_TR, (0, 8, 16, 16)),     # left and right edge
    0x2A5: _fill(_TL, (8, 8, 16, 16)), 0x2A6: _fill(_TL, (8, 8, 16, 16)),     # the top
    0x2A7: _fill(_TL, (8, 8, 16, 16)), 0x2A8: _fill(_TL, (8, 8, 16, 16)),
    0x29B: _TL, 0x29D: _BL,                                                   # Trainer House desk
    0x2AD: _halves(_TL, _BL), 0x2AE: _TR,                                     # its counter
    0x2AF: flat(_fill(_TL, (0, 8, 16, 16)), piece(_fill(_TR, (0, 8, 16, 16)), (8, 0, 16, 16), (8, 0))),
    0x2B7: _halves(_TL, _BL), 0x2B8: _halves(_TR, _BR),                       # Flower Shop counter
    0x2B4: _CRATE, 0x2B5: _CRATE, 0x2B6: _CRATE,                              # flower boxes
    0x28D: H(0x11C),                                                          # Mr. Fuji's bookcase foot
})
