"""Celadon Mansion (FireRed's floor plans) end to end: in by the front and
back doors, every staircase both ways, the roof room, everyone and every sign
talked to, then save + Continue on 3F. Screenshots of each floor go to
out/regress/<emu>/celadon_mansion/. Exit status 1 on any failure.

    python3 porting/playtest/regress/celadon_mansion.py
    EMU_HOST=hr VBAM_CORE=.deps/vbam/vbam_libretro.so python3 porting/playtest/regress/celadon_mansion.py
"""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(HERE))
from emu import *  # noqa: E402,F401
from enc import warp  # noqa: E402
from kanto import objects, base, pos, map_name, goto, walk, face, talk, talk_to, templates, wait_idle  # noqa: E402
import endgame as EG  # noqa: E402

EMU = 'vbam' if os.environ.get('EMU_HOST') == 'hr' else 'mgba'
SHOTS = os.path.join(OUT, 'regress', EMU, 'celadon_mansion')
os.makedirs(SHOTS, exist_ok=True)
fails = []


def check(what, ok, got=''):
    print(('ok   ' if ok else 'FAIL ') + what + (' (%s)' % (got,) if got else ''), flush=True)
    if not ok:
        fails.append(what)


def where(e):
    return map_name(e).replace('MAP_', ''), pos(e)


def shot(e, name):
    e.shot(os.path.join(SHOTS, name + '.png'))


def push(e, d, frames=40):
    """Hold a direction (onto a staircase or through a door) and wait for the warp."""
    e.f(frames, d)
    wait_idle(e, 900)
    e.f(30)


def stairs(e, at, d, to_map, to_pos):
    goto(e, *at)
    start = where(e)[0]
    push(e, d)
    m, p = where(e)
    check('%s %s %s -> %s %s' % (start, at, d, to_map, to_pos), m == to_map and p == to_pos, (m, p))


def sign(e, stand, d, name):
    goto(e, *stand)
    face(e, d)
    texts = talk(e)
    check('read %s from %s' % (name, stand), bool(texts), texts[:1])


def people(e, label):
    for lid in sorted(templates(e)):
        texts = []
        for _ in range(4):      # one that walks about may step away as we turn to him
            texts = talk_to(e, lid)
            if texts:
                break
            print('     retry object %d: player %s, objects %s' % (lid, pos(e), objects(e)))
        check('%s: talk to object %d' % (label, lid), bool(texts), texts[:1])


def main():
    e = Emu(save=OUT + '/mansion_save.sav')
    base(e)

    # front door
    warp(e, 'MAP_CELADON_CITY', 16, 10)
    push(e, 'UP')
    check('front door -> 1F mat', where(e) == ('CELADON_MANSION_1F', (12, 18)), where(e))
    shot(e, '1F_front')
    walk(e, 'DOWN')
    e.f(60); wait_idle(e)
    check('1F mat -> Celadon front', where(e)[0] == 'CELADON_CITY', where(e))

    # back door
    warp(e, 'MAP_CELADON_MANSION_1F', 2, 2)
    push(e, 'UP')
    m, p = where(e)
    check('1F back door -> Celadon', m == 'CELADON_CITY', (m, p))
    warp(e, 'MAP_CELADON_CITY', 16, 2)
    push(e, 'DOWN')
    check('Celadon back door -> 1F back door', where(e)[0] == 'CELADON_MANSION_1F', where(e))
    shot(e, '1F_back')

    # 1F people and signs
    warp(e, 'MAP_CELADON_MANSION_1F', 12, 17)
    people(e, '1F')
    sign(e, (7, 13), 'UP', 'suite sign')
    shot(e, '1F_suite')

    # the front half: the right-hand staircases, 1F to the roof and back
    S = 'CELADON_MANSION_'
    stairs(e, (12, 2), 'RIGHT', S + '2F', (12, 2))      # 1F up
    shot(e, '2F_right')
    stairs(e, (11, 2), 'LEFT', S + '3F', (11, 2))       # 2F up
    shot(e, '3F_right')
    stairs(e, (12, 2), 'RIGHT', S + 'ROOF', (10, 2))    # 3F up
    shot(e, 'Roof_right')
    people(e, 'roof')
    sign(e, (8, 4), 'LEFT', 'graffiti')
    stairs(e, (10, 2), 'RIGHT', S + '3F', (12, 2))      # roof down
    people(e, '3F')
    sign(e, (7, 13), 'UP', 'dev room sign')
    sign(e, (5, 10), 'UP', 'drawing')
    sign(e, (1, 10), 'UP', 'game program')
    sign(e, (1, 13), 'UP', 'game program 2')
    sign(e, (2, 7), 'UP', 'reference material')
    shot(e, '3F_room')
    stairs(e, (11, 2), 'LEFT', S + '2F', (11, 2))       # 3F down
    people(e, '2F')
    sign(e, (7, 13), 'UP', 'meeting room sign')
    sign(e, (3, 8), 'DOWN', 'computer')
    sign(e, (5, 7), 'UP', 'bookshelf')
    shot(e, '2F_room')
    stairs(e, (12, 2), 'RIGHT', S + '1F', (12, 2))      # 2F down

    # the back half (as in Crystal, only the back door reaches it): the
    # left-hand staircases and the roof room
    warp(e, 'MAP_CELADON_CITY', 16, 2)
    push(e, 'DOWN')
    stairs(e, (4, 2), 'RIGHT', S + '2F', (4, 2))        # 1F up
    shot(e, '2F_left')
    stairs(e, (2, 2), 'LEFT', S + '3F', (2, 2))         # 2F up
    shot(e, '3F_left')
    stairs(e, (4, 2), 'RIGHT', S + 'ROOF', (4, 2))      # 3F up
    shot(e, 'Roof_left')
    goto(e, 2, 13)
    push(e, 'UP')
    check('roof -> roof room', where(e) == (S + 'ROOF_HOUSE', (4, 7)) or where(e) == (S + 'ROOF_HOUSE', (4, 6)), where(e))
    shot(e, 'RoofHouse')
    people(e, 'roof room')
    goto(e, 4, 7)
    push(e, 'DOWN')
    check('roof room -> roof', where(e)[0] == S + 'ROOF' and where(e)[1] in ((2, 12), (2, 13)), where(e))
    shot(e, 'Roof_door')
    stairs(e, (4, 2), 'RIGHT', S + '3F', (4, 2))        # roof down
    stairs(e, (2, 2), 'LEFT', S + '2F', (2, 2))         # 3F down
    stairs(e, (4, 2), 'RIGHT', S + '1F', (4, 2))        # 2F down
    goto(e, 2, 2)
    push(e, 'UP')
    check('1F back door -> Celadon again', where(e)[0] == 'CELADON_CITY', where(e))

    # save + Continue on 3F
    S = 'CELADON_MANSION_'
    warp(e, 'MAP_CELADON_MANSION_3F', 9, 8)
    shot(e, '3F_before_save')
    ok = EG.save_and_continue(e)
    check('save + continue on 3F', ok and where(e)[0] == S + '3F', where(e))
    shot(e, '3F_after_continue')
    stairs(e, (11, 2), 'LEFT', S + '2F', (11, 2))
    shot(e, '2F_after_continue')

    e.quit()
    print('%d failures' % len(fails))
    sys.exit(1 if fails else 0)


if __name__ == '__main__':
    main()
