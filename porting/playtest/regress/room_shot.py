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


def size(mapc):
    for f in glob.glob(ROMDIR + '/data/maps/*/map.json'):
        m = json.load(open(f))
        if m['id'] == mapc:
            lay = next(l for l in json.load(open(ROMDIR + '/data/layouts/layouts.json'))['layouts']
                       if l and l['id'] == m['layout'])
            return lay['width'], lay['height']
    raise KeyError(mapc)


def room(e, mapc, pad=0):
    """The screen shows 15x10 squares with the player on column 7, row 5."""
    w, h = size(mapc)
    out = Image.new('RGB', ((w + 2 * pad) * 16, (h + 2 * pad) * 16))
    for cy in range(5 - pad, h + pad + 5, 10):
        for cx in range(7 - pad, w + pad + 7, 15):
            warp(e, mapc, cx, cy)
            hide_player(e)
            e.f(4)
            out.paste(_screen(e), ((cx - 7 + pad) * 16, (cy - 5 + pad) * 16))
            hide_player(e, False)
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
