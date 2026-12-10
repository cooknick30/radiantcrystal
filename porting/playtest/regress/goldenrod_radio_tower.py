"""Goldenrod's Radio Tower from outside (FireRed's four-wide Saffron office with
the mast behind its roof, on Crystal's squares): the wing is drawn from the
whole-building template, every square of the tower is a wall but for Crystal's
door square, the door leads into the lobby and back out, and a save made in
front of the door continues there.
Screenshots go to out/regress/<emu>/goldenrod_radio_tower/.
Exit status 1 on any failure.

    python3 porting/playtest/regress/goldenrod_radio_tower.py
    EMU_HOST=hr VBAM_CORE=.deps/vbam/vbam_libretro.so python3 porting/playtest/regress/goldenrod_radio_tower.py
    ... goldenrod_radio_tower.py continue SAVEFILE   (Continue a save made in front of the door, e.g. by an older build)
"""
import json
import os
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.abspath(os.path.join(HERE, '..', '..', '..'))
sys.path.insert(0, os.path.dirname(HERE))
from emu import *  # noqa: E402,F401
from enc import warp  # noqa: E402
from kanto import base, pos, map_name, goto, wait_idle, UNIX  # noqa: E402
import endgame as EG  # noqa: E402

EMU = 'vbam' if os.environ.get('EMU_HOST') == 'hr' else 'mgba'
SHOTS = os.path.join(OUT, 'regress', EMU, 'goldenrod_radio_tower')
os.makedirs(SHOTS, exist_ok=True)
fails = []
MAST = [(x, y) for y in range(4, 10) for x in (4, 5)]
WING = [(x, y) for y in range(10, 16) for x in range(4, 8)]
DOOR = (5, 15)
DAY, NIGHT = UNIX - UNIX % 86400 + 3600 * 12, UNIX - UNIX % 86400 + 3600 * 22


def check(what, ok, got=''):
    print(('ok   ' if ok else 'FAIL ') + what + (' (%s)' % (got,) if got else ''), flush=True)
    if not ok:
        fails.append(what)


def drawn_as_one_building():
    """Every square of the wing takes its art from the 'radio_tower' template."""
    lay = next(l for l in json.load(open(os.path.join(REPO, 'data/layouts/layouts.json')))['layouts']
               if l and l['name'] == 'GoldenrodCity_Layout')
    ts = lay['secondary_tileset'][len('gTileset_'):]
    snake = ''.join('_' + c.lower() if c.isupper() or (c.isdigit() and not p.isdigit()) else c
                    for p, c in zip(' ' + ts, ts)).lstrip('_')
    d = os.path.join(REPO, 'data/tilesets/secondary')
    folder = next(f for f in sorted(os.listdir(d)) if f.replace('_', '') == snake.replace('_', ''))
    names = {}
    for line in open(os.path.join(d, folder, 'variants.txt')):
        p = line.split()
        if len(p) >= 3 and not line.startswith('#'):
            names[int(p[0], 16)] = p[2]
    grid = open(os.path.join(REPO, lay['blockdata_filepath']), 'rb').read()
    # the roof rows and the two door rows have art no other square of the
    # tower has; the window rows between them share squares with each other
    got = {}
    for x, y in WING:
        if y in (12, 13):
            continue
        (v,) = struct.unpack_from('<H', grid, (y * lay['width'] + x) * 2)
        got[(x, y)] = names.get(v & 0x3FF, '?')
    bad = {p: n for p, n in got.items() if n != 'radio_tower_%d_%d' % (p[0] - 4, p[1] - 4)}
    check('the wing is drawn from the whole-building template', not bad, bad)


def push(e, d, frames=40):
    e.f(frames, d)
    wait_idle(e, 900)
    e.f(60)


def solid(e, x, y):
    """Is map square (x, y) a wall in the map as loaded?"""
    g = e.sym['gBackupMapLayout']
    w, p = e.r32(g), e.r32(g + 8)
    return bool(e.r16(p + ((y + 7) * w + x + 7) * 2) & 0xC00)


def enter(e, name):
    goto(e, DOOR[0], DOOR[1] + 1)
    check('%s: stands below the door' % name, pos(e) == (DOOR[0], DOOR[1] + 1), pos(e))
    e.shot(os.path.join(SHOTS, name + '_outside.png'))
    push(e, 'UP')
    check('%s: the door leads into the lobby' % name, map_name(e) == 'MAP_RADIO_TOWER_1F', map_name(e))
    e.shot(os.path.join(SHOTS, name + '_inside.png'))
    push(e, 'DOWN')
    check('%s: and back out below the door' % name,
          (map_name(e), pos(e)) == ('MAP_GOLDENROD_CITY', (DOOR[0], DOOR[1] + 1)), (map_name(e), pos(e)))


def continued(e):
    seen = set()
    for i in range(400):
        e.f(20)
        seen.add(e.cb2())
        if e.cb2() == e.sym['CB2_Overworld'] and e.sym['CB2_MainMenu'] in seen:
            e.f(120)
            return True
        e.press('A' if i % 4 else 'START')
    return False


def pictures(e, tag):
    """The wing from the street and the mast from the square north of it."""
    for name, (x, y) in (('wing', (6, 17)), ('mast', (6, 9))):
        warp(e, 'MAP_GOLDENROD_CITY', x, y)
        e.f(120)
        e.shot(os.path.join(SHOTS, '%s_%s.png' % (name, tag)))


if len(sys.argv) > 2 and sys.argv[1] == 'continue':
    e = Emu(save=sys.argv[2])
    e.time(DAY)
    check('an earlier save continues', continued(e))
    check('in front of the Radio Tower', (map_name(e), pos(e)) == ('MAP_GOLDENROD_CITY', (DOOR[0], DOOR[1] + 1)),
          (map_name(e), pos(e)))
    e.shot(os.path.join(SHOTS, 'continued.png'))
    enter(e, 'continued')
else:
    drawn_as_one_building()
    e = Emu(save=os.path.join(OUT, 'goldenrod_radio_tower_%s.sav' % EMU))
    base(e)
    for tag, t in (('night', NIGHT), ('day', DAY)):
        e.time(t)
        pictures(e, tag)
    warp(e, 'MAP_GOLDENROD_CITY', DOOR[0], DOOR[1] + 2)
    e.f(120)
    walls = [p for p in MAST + WING if solid(e, *p)]
    check('the tower is walls but for the door', sorted(set(MAST + WING) - set(walls)) == [DOOR],
          sorted(set(MAST + WING) - set(walls)))
    check('the street in front of it is open', not any(solid(e, x, 16) for x in range(5, 8)))
    enter(e, 'door')
    goto(e, DOOR[0], DOOR[1] + 1)
    check('save in front of the Radio Tower, Continue', EG.save_and_continue(e))
    e.shot(os.path.join(SHOTS, 'after_continue.png'))
    enter(e, 'after_continue')
e.quit()
print('%d failed' % len(fails))
sys.exit(1 if fails else 0)
