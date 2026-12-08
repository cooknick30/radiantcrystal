"""A whole room as the running game draws it: in-game screens with the player
hidden, stitched into one picture of the layout (people included).

    python3 porting/playtest/regress/room_shot.py MAP_MAHOGANY_GYM [MAP_X ...]
    ROM_DIR=../main PLAYTEST_OUT=/tmp/before python3 .../room_shot.py MAP_X     (another build)

Writes out/regress/<emu>/rooms/<MAP>.png; room(e, mapc) returns the picture.
With pad=N the picture also shows N squares of what lies round the map (the
border, as on screen).
"""
import glob
import json
import os
import sys

from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(HERE))
from emu import *  # noqa: E402,F401
from enc import warp  # noqa: E402

EMU = 'vbam' if os.environ.get('EMU_HOST') == 'hr' else 'mgba'


def _screen(e):
    tmp = os.path.join(OUT, '_room%d.png' % os.getpid())
    e.shot(tmp)
    im = Image.open(tmp).convert('RGB')
    os.remove(tmp)
    return im


def hide_player(e, on=True):
    a = e.sym['gObjectEvents'] + 0x24 * e.r8(e.sym['gPlayerAvatar'] + 5) + 1
    b = e.r8(a)
    e.w8(a, (b | 0x20) if on else (b & ~0x20))


def info(mapc):
    """(width, height, squares the picture's player must not stand on: warps and triggers)."""
    for f in glob.glob(ROMDIR + '/data/maps/*/map.json'):
        m = json.load(open(f))
        if m['id'] == mapc:
            lay = next(l for l in json.load(open(ROMDIR + '/data/layouts/layouts.json'))['layouts']
                       if l and l['id'] == m['layout'])
            avoid = {(v['x'], v['y']) for key in ('warp_events', 'coord_events') for v in m.get(key, [])}
            return lay['width'], lay['height'], avoid
    raise KeyError(mapc)


def room(e, mapc, pad=0):
    """The screen shows 15x10 squares with the player on column 7, row 5.
    Screens overlap where a stop has to move off a pit or a trigger."""
    w, h, avoid = info(mapc)
    out = Image.new('RGB', ((w + 2 * pad) * 16, (h + 2 * pad) * 16))
    y0 = -pad
    while y0 < h + pad:
        cy = y0 + 5
        x0 = -pad
        while x0 < w + pad:
            cx = x0 + 7
            # the nearest stop up and to the left that still shows (x0, y0) and is safe to stand on
            cx, cy2 = min(((x, y) for y in range(cy, cy - 10, -1) for x in range(cx, cx - 15, -1)
                           if (x, y) not in avoid), key=lambda s: (cx - s[0]) + (cy - s[1]) * 15)
            warp(e, mapc, cx, cy2)
            hide_player(e)
            e.f(4)
            out.paste(_screen(e), ((cx - 7 + pad) * 16, (cy2 - 5 + pad) * 16))
            hide_player(e, False)
            x0 = cx + 8
        y0 = cy + 5
    return out


if __name__ == '__main__':
    from kanto import base
    e = Emu(save=OUT + '/room_shot.sav')
    base(e)
    d = os.path.join(OUT, 'regress', EMU, 'rooms')
    os.makedirs(d, exist_ok=True)
    for mapc in sys.argv[1:]:
        room(e, mapc, pad=1).save(os.path.join(d, mapc + '.png'))
        print(os.path.join(d, mapc + '.png'))
    e.quit()
