"""Pokécom Center (pokecrystal gfx/tilesets/pokecom_center.png): only the
admin office (the bottom-left room of its layout, the part a warp reaches)
is drawn, in FireRed Silph Co. office art like the Radio Towers. The rest of
the layout (Crystal's unused mobile Pokémon Center) is off camera."""
from art import FR, _chain, over, piece
from interior import paint
from office import cols, stack

S = FR('frlg_silph_co.png')
FLOOR = S(0x334)
MONITOR = piece(S(0x374), (6, 0, 16, 12), (3, 0))       # the counter's computer
_O = (82, 82, 106)
RULES = {
    0x281: FLOOR, 0x2DE: FLOOR, 0x2DC: FLOOR,
    # back wall: big windows, the counter running up to the wall
    0x2D0: S(0x38A), 0x2D1: S(0x38C), 0x2D3: S(0x38D), 0x2D2: S(0x364),
    0x2D7: paint(stack((S(0x36C), range(6)), (S(0x371), range(6, 16))),     # counter end
                 {**{(0, y): _O for y in range(6, 16)}, **{(15, y): _O for y in range(6, 16)}}),
    0x2D9: FLOOR,
    0x2D5: S(0x34D), 0x2D6: S(0x355),                        # potted plants
    # computer desks, a stool in front of each
    0x2D8: over(stack((S(0x378), range(12, 16)), (S(0x2B8), range(6)), (S(0x380), range(6))), MONITOR),
    0x2DB: over(stack((S(0x37A), range(12, 16)), (S(0x2BA), range(6)), (S(0x382), range(6))), MONITOR),
    0x2DA: S(0x312), 0x2DD: FLOOR,
    0x292: FR('frlg_silph_co.png')(0x008),                   # south edge
}
VARIANTS = {}
_ch, _names = _chain(VARIANTS, 0x2CC)
_ch.choosers.append(lambda cell: 'l' if cell.at(1, 0) == 0x2CC and not cell.outside(1, 0) else 'r')
_names['l'] = cols((S(0x3AA), range(0, 8)), (S(0x3AB), range(0, 8)))
_names['r'] = cols((S(0x3AB), range(8, 16)), (S(0x3AC), range(8, 16)))
