#!/usr/bin/env python3
"""Draws art/ilex_shrine.png: the Ilex Forest shrine, one square wide and two
tall (a small wooden shrine with a shingle roof and paper streamers on a stone
step). Drawn for this project; colours are the Johto shingle browns and the
house greys the forest tileset already carries.

    python3 porting/crystal_art/make_ilex_shrine.py
"""
import os
from PIL import Image

COLORS = {
    '.': (0, 0, 0, 0),
    'K': (49, 33, 33, 255),      # outline
    'R': (156, 115, 82, 255),    # shingle, light
    'm': (123, 82, 57, 255),     # shingle, middle
    'r': (90, 57, 41, 255),      # shingle, dark / shadowed wood
    'W': (213, 172, 123, 255),   # wood, light
    'w': (172, 131, 90, 255),    # wood, middle
    'H': (240, 240, 240, 255),   # paper streamers
    'S': (172, 189, 205, 255),   # stone, light
    's': (123, 123, 131, 255),   # stone, middle
    'd': (80, 80, 80, 255),      # stone, dark
    'g': (32, 65, 16, 255),      # shadow on the grass
}
ROWS = [
    # the shrine (solid square)
    '.......KK.......',
    '.....KKRRKK.....',
    '...KKRRRRmmKK...',
    '.KKRRRmRRRmmmKK.',
    'KRRRmRRRmRRmmmrK',
    'KKmmmmmmmmmmmrKK',
    '.KKKKKKKKKKKKKK.',
    '..KwHwHwwHwHrK..',
    '..KWHWHWWHWHrK..',
    '..KWKKKKKKKWrK..',
    '..KWKwwKwwKWrK..',
    '..KWKwrKwrKWrK..',
    '..KWKwwKwwKWrK..',
    '.KKKKKKKKKKKKKK.',
    '.KSSSSSSSSSSsdK.',
    '.KKKKKKKKKKKKKK.',
    # the stone step in front of it (walked on)
    '..gggggggggggg..',
    '................',
    '..dddddddddddd..',
    '.dSSSSSSSSSSSSd.',
    '.dSSSSSSsSSSSsd.',
    '.dSSSSSSsSSSSsd.',
    '.dSssssssssssSd.',
    '.dSSSsSSSSSSSsd.',
    '.dSSSsSSSSSSSsd.',
    '.dSSSsSSSSSSSsd.',
    '.dSssssssssssSd.',
    '.dSSSSSSSsSSSsd.',
    '.dSSSSSSSsSSSsd.',
    '.dssssssssssssd.',
    '..dddddddddddd..',
    '................',
]


def draw():
    im = Image.new('RGBA', (16, 32))
    for y, row in enumerate(ROWS):
        assert len(row) == 16, (y, row)
        for x, c in enumerate(row):
            im.putpixel((x, y), COLORS[c])
    return im


if __name__ == '__main__':
    out = os.path.join(os.path.dirname(os.path.abspath(__file__)), 'art', 'ilex_shrine.png')
    draw().save(out)
    print(out)
