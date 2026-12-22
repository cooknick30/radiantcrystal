"""Draws graphics/trainer_card/badge_pages.png: the region names for the
trainer card's two badge pages, in the card's own small lettering (the white
"BADGES" over the badge row), each between two arrows for LEFT and RIGHT.

Six squares for Johto, then six for Kanto. Colour 1 is the badge palette's
white; the rest is see-through.

    python3 porting/qol/badge_page_names.py
"""
import os
from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
OUT = os.path.join(HERE, '..', '..', 'graphics', 'trainer_card', 'badge_pages.png')
SRC = os.path.join(HERE, '..', '..', 'graphics', 'trainer_card', 'badges_johto.png')

GLYPHS = {
    'A': ['####', '##.#', '##.#', '####', '##.#'],
    'H': ['##.#', '##.#', '####', '##.#', '##.#'],
    'J': ['..##', '..##', '..##', '#.##', '####'],
    'K': ['##.#', '##.#', '###.', '##.#', '##.#'],
    'N': ['###.', '##.#', '##.#', '##.#', '##.#'],
    'O': ['####', '##.#', '##.#', '##.#', '####'],
    'T': ['####', '.##.', '.##.', '.##.', '.##.'],
    '<': ['..#', '.##', '###', '.##', '..#'],
    '>': ['#..', '##.', '###', '##.', '#..'],
    ' ': ['.', '.', '.', '.', '.'],
}
WIDTH, TOP, LEFT = 48, 2, 5     # the letters sit on the same rows as "BADGES"


def draw(im, x0, text):
    x = x0 + LEFT
    for ch in text:
        g = GLYPHS[ch]
        for y, row in enumerate(g):
            for i, c in enumerate(row):
                if c == '#':
                    im.putpixel((x + i, TOP + y), 1)
        x += len(g[0]) + 1
    assert x - 1 <= x0 + WIDTH, text


def main():
    im = Image.new('P', (2 * WIDTH, 8), 0)
    im.putpalette(Image.open(SRC).getpalette()[:48])
    draw(im, 0, '< JOHTO >')
    draw(im, WIDTH, '< KANTO >')
    im.save(OUT, bits=4)


main()
