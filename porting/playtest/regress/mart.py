"""Poké Marts on FireRed's floor plan, end to end: every Mart entered by its
town's door and left by the mat, the clerk's shop opened over the counter (the
room beside the buy menu keeps its colours), everyone else talked to, a shelf
read, the mat's side squares stay inside, the counter is solid, then save +
Continue in one Mart.
Screenshots go to out/regress/<emu>/mart/.
Exit status 1 on any failure.

    python3 porting/playtest/regress/mart.py
    EMU_HOST=hr VBAM_CORE=.deps/vbam/vbam_libretro.so python3 porting/playtest/regress/mart.py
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
from kanto import objects, base, pos, map_name, goto, face, talk, talk_to, templates, wait_idle, busy  # noqa: E402
import endgame as EG  # noqa: E402

EMU = 'vbam' if os.environ.get('EMU_HOST') == 'hr' else 'mgba'
SHOTS = os.path.join(OUT, 'regress', EMU, 'mart')
os.makedirs(SHOTS, exist_ok=True)
fails = []

MAT = (4, 7)            # FireRed's mat: the middle square leaves
CLERK = (2, 3)
FRONT = (4, 3)          # where the player stands to buy, over the counter (3,3)


def check(what, ok, got=''):
    print(('ok   ' if ok else 'FAIL ') + what + (' (%s)' % (got,) if got else ''), flush=True)
    if not ok:
        fails.append(what)


def where(e):
    return map_name(e), pos(e)


def shot(e, name):
    e.shot(os.path.join(SHOTS, name + '.png'))


def push(e, d, frames=40):
    e.f(frames, d)
    wait_idle(e, 900)
    e.f(30)


def marts():
    """[(map constant, map folder, outside map constant, door x, door y)] of the FireRed-plan Marts."""
    lays = json.load(open(ROMDIR + '/data/layouts/layouts.json'))['layouts']
    ids = {l['id'] for l in lays if l and l.get('secondary_tileset') == 'gTileset_FrlgMart'}
    maps = {}
    for f in sorted(glob.glob(ROMDIR + '/data/maps/*/map.json')):
        m = json.load(open(f))
        if m.get('layout') in ids:
            maps[m['id']] = m['name']
    out = []
    for f in sorted(glob.glob(ROMDIR + '/data/maps/*/map.json')):
        m = json.load(open(f))
        for w in m.get('warp_events', []):
            if w['dest_map'] in maps and m['id'] not in maps:
                out.append((w['dest_map'], maps.pop(w['dest_map']), m['id'], w['x'], w['y']))
    return out, maps


def shop(e, name, tag):
    """Buy menu over the counter; the room beside the list keeps its colours."""
    goto(e, *FRONT)
    face(e, 'LEFT')
    e.f(20)
    shot(e, tag + '_room')
    e.press('A'); e.f(40)
    opened = False
    for _ in range(30):
        e.press('A', 2, 30)
        if e.cb2() != e.sym['CB2_Overworld']:
            opened = True
            break
    e.f(90)
    shot(e, tag + '_shop')
    room = set(Image.open(os.path.join(SHOTS, tag + '_room.png')).convert('RGB').getdata())
    pane = set(Image.open(os.path.join(SHOTS, tag + '_shop.png')).convert('RGB').crop((0, 40, 80, 104)).getdata())
    for _ in range(30):
        e.press('B', 2, 30)
        if e.cb2() == e.sym['CB2_Overworld'] and not busy(e):
            break
    wait_idle(e)
    check('%s: clerk sells over the counter' % name, opened and where(e)[1] == FRONT and not busy(e),
          (opened, where(e)))
    check('%s: the room beside the shop\'s list keeps its colours' % name, pane <= room, sorted(pane - room)[:4])


def others(e, name):
    shown = {o[0]: o[1:3] for o in objects(e)}
    for lid in sorted(templates(e)):
        if lid not in shown or shown[lid] == CLERK:
            continue
        texts = []
        for _ in range(4):
            try:
                texts = talk_to(e, lid)
            except RuntimeError as err:
                print('     ' + str(err))
            if texts:
                break
        check('%s: talk to object %d at %s' % (name, lid, shown[lid]), bool(texts), texts[:1])


def main():
    e = Emu(save=OUT + '/mart_save.sav')
    base(e)
    todo, missing = marts()
    check('every Mart has an outside door', not missing, sorted(missing.values()))
    check('13 Marts on FireRed\'s plan', len(todo) == 13, len(todo))

    for mapc, name, outside, dx, dy in todo:
        warp(e, outside, dx, dy + 1)
        push(e, 'UP')
        check('%s: door -> mat' % name, where(e) == (mapc, MAT), where(e))
        tm = {lid: t[:2] for lid, t in templates(e).items()}
        check('%s: clerk behind the counter' % name, CLERK in tm.values(), tm)
        shot(e, name + '_in')
        shop(e, name, name)
        others(e, name)
        goto(e, *MAT)
        push(e, 'DOWN')
        check('%s: mat -> %s' % (name, outside), where(e) == (outside, (dx, dy + 1)), where(e))

    # one Mart in detail
    C = 'MAP_VIRIDIAN_MART'
    out = next(t for t in todo if t[0] == C)
    warp(e, out[2], out[3], out[4] + 1)
    push(e, 'UP')
    for x in (3, 5):
        goto(e, x, 7)
        e.f(40, 'DOWN'); e.f(40)
        check('mat side square (%d,7) stays inside' % x, where(e) == (C, (x, 7)), where(e))
    for y in (2, 3, 4):     # the counter's upright, from the shop floor
        goto(e, 4, y)
        e.f(30, 'LEFT'); e.f(10)
        check('counter square (3,%d) is solid' % y, where(e) == (C, (4, y)), where(e))
    goto(e, 2, 5)
    e.f(30, 'UP'); e.f(10)
    check('counter square (2,4) is solid', where(e) == (C, (2, 5)), where(e))
    # a shelf: Crystal's Marts' line
    goto(e, 9, 4)
    face(e, 'LEFT')
    texts = talk(e)
    check('shelf reads', any('merchandise' in t.lower() for t in texts) and not busy(e), texts[:1])
    goto(e, 6, 5)
    ok = EG.save_and_continue(e)
    check('save + continue', ok and where(e) == (C, (6, 5)), where(e))
    shot(e, 'after_continue')
    shop(e, 'after continue', 'continue')
    goto(e, *MAT)
    push(e, 'DOWN')
    check('mat -> Viridian', where(e) == (out[2], (out[3], out[4] + 1)), where(e))

    e.quit()
    print('%d failures' % len(fails))
    sys.exit(1 if fails else 0)


if __name__ == '__main__':
    main()
