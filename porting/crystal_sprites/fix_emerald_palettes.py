#!/usr/bin/env python3
"""Recolour Emerald-made overworld sprites for this port's NPC palettes.

The port's four NPC palettes (graphics/object_events/palettes/00-03.pal) are
FireRed/LeafGreen's npc_blue/pink/green/white, which the Crystal characters and
the FRLG imports are drawn for. Sprites that came straight from pokeemerald are
indexed for Emerald's npc_1-4 palettes, whose colours sit at different indices,
so in game they came out with the wrong colours (a pink Pikachu, a blonde Lass,
a grey-haired Pokefan F...).

For each sprite below this script picks the FRLG palette given in PICKS and
re-indexes the PNG so every Emerald colour lands on the closest FRLG colour.
Shade ramps (indices 5-7, 8-10, 11-13) are moved as a whole so shading stays
intact. It then points every graphics info that uses the picture at that
palette (tag and slot).

The PNG's embedded palette is used as the "true" Emerald colours, so run it once
on the original files; afterwards the embedded palette is the FRLG one and a
rerun does nothing.

Run from the repo root:  python3 porting/crystal_sprites/fix_emerald_palettes.py
"""
import collections, os, re
from PIL import Image

PICS = 'graphics/object_events/pics/'
PALS = 'graphics/object_events/palettes/%02d.pal'
INFO = 'src/data/object_events/object_event_graphics_info.h'
GFX = 'src/data/object_events/object_event_graphics.h'
TABLES = 'src/data/object_events/object_event_pic_tables.h'

# picture -> FRLG NPC palette (0 blue, 1 pink, 2 green, 3 white).
# Chosen by eye from the closest match to the Emerald colours.
PICKS = {
    'people/lass.png': 0,
    'people/pokefan_f.png': 0,
    'people/link_receptionist.png': 2,
    'dolls/clefairy_doll.png': 1,
    'pokemon/pikachu.png': 0,
    'pokemon/mew.png': 1,
    'people/ninja_boy.png': 1,
    'people/reporter_f.png': 0,
    'people/reporter_m.png': 1,
    'people/rich_boy.png': 3,
    'people/scott.png': 0,
    'people/contest_judge.png': 2,
    'people/frontier_brains/brandon.png': 3,
    'people/running_triathlete_f.png': 0,
    'people/running_triathlete_m.png': 1,
    'people/cycling_triathlete_f.png': 1,
    'people/cycling_triathlete_m.png': 2,
    'misc/fossil.png': 3,
}

RAMPS = [(5, 6, 7), (8, 9, 10), (11, 12, 13)]
TARGET_RAMPS = RAMPS + [(1, 2, 3), (2, 3, 4), (14, 12, 13), (11, 12, 15), (12, 13, 15), (14, 13, 15)]


def readpal(n):
    lines = open(PALS % n).read().split('\n')
    return [tuple(map(int, lines[3 + i].split())) for i in range(16)]


def lab(c):
    def lin(u):
        u /= 255
        return ((u + 0.055) / 1.055) ** 2.4 if u > 0.04045 else u / 12.92
    r, g, b = map(lin, c)
    x = (0.4124 * r + 0.3576 * g + 0.1805 * b) / 0.9505
    y = 0.2126 * r + 0.7152 * g + 0.0722 * b
    z = (0.0193 * r + 0.1192 * g + 0.9505 * b) / 1.089
    f = lambda t: t ** (1 / 3) if t > 0.008856 else 7.787 * t + 16 / 116
    return 116 * f(y) - 16, 500 * (f(x) - f(y)), 200 * (f(y) - f(z))


def dist(a, b):
    # hue/chroma count double, so a red dress stays red rather than going brown
    A, B = lab(a), lab(b)
    return ((A[0] - B[0]) ** 2 + 4 * (A[1] - B[1]) ** 2 + 4 * (A[2] - B[2]) ** 2) ** 0.5


def remap(own, target, counts):
    nearest = lambda i: min(range(1, 16), key=lambda j: dist(own[i], target[j]))
    m = {0: 0}
    for i in (1, 2, 3, 4, 14, 15):
        if i in counts:
            m[i] = i if dist(own[i], target[i]) <= 12 else nearest(i)
    for ramp in RAMPS:
        used = [i for i in ramp if i in counts]
        if not used:
            continue
        opts = []
        for t in TARGET_RAMPS:
            mm = {i: t[ramp.index(i)] for i in used}
            opts.append((sum(counts[i] * dist(own[i], target[mm[i]]) for i in used), mm))
        free = {i: nearest(i) for i in used}
        opts.append((1.15 * sum(counts[i] * dist(own[i], target[free[i]]) for i in used), free))
        m.update(min(opts, key=lambda o: o[0])[1])
    for i in counts:
        m.setdefault(i, nearest(i))
    return m


def recolour(path, pal):
    im = Image.open(path)
    assert im.mode == 'P', path
    target = readpal(pal)
    flat = [c for t in target for c in t]
    if im.getpalette()[:48] == flat:
        return False
    own = [tuple(im.getpalette()[i * 3:i * 3 + 3]) for i in range(16)]
    counts = collections.Counter(im.tobytes())
    counts.pop(0, None)
    m = remap(own, target, counts)
    out = Image.frombytes('P', im.size, bytes(m[v] for v in im.tobytes()))
    out.putpalette(flat)
    out.save(path, transparency=0)
    return True


def retag(pics):
    gfx = open(GFX).read()
    tables = open(TABLES).read()
    info = open(INFO).read()
    for png, pal in pics.items():
        sym = re.search(r'(gObjectEventPic_\w+)\[\] = INCBIN_U(?:32|16)\("' + re.escape(PICS + png.replace('.png', '.4bpp')), gfx).group(1)
        for t in re.finditer(r'(gObjectEventPicTable_\w+)\[\] = \{(.*?)\};', tables, re.S):
            if not re.search(r'\b' + sym + r'\b', t.group(2)):
                continue
            def fix(mm):
                f = mm.group(2).split(', ')
                if 2 <= int(f[6]) <= 5:  # only the shared NPC slots
                    f[1] = 'OBJ_EVENT_PAL_TAG_%d' % pal
                    f[6] = str(pal + 2)
                return mm.group(1) + ', '.join(f) + mm.group(3)
            info = re.sub(r'(= \{)([^}]*\b' + t.group(1) + r'\b[^}]*)(\};)', fix, info)
    open(INFO, 'w').write(info)


def main():
    changed = [p for p, pal in PICKS.items() if recolour(PICS + p, pal)]
    retag(PICKS)
    print('recoloured %d sprites' % len(changed))


if __name__ == '__main__':
    main()
