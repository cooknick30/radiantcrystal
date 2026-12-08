"""The last small rooms on FireRed's rooms (small_rooms.py): the Seafoam Gym,
the two port passages, the PokéCom Center's admin room.

- Seafoam Gym: in from Route 20 onto the exit square; exactly Crystal's
  squares can be walked on; Blaine (beaten, the Volcano Badge) and the guide
  who turns up afterwards; save + continue; out.
- each port passage: in by the city's door, the person beside it, down the
  room's stairs into the corridor, out to the port by the far stairs and back,
  up again to the room, out by the door; save + continue in both parts;
  neither part shows on the other's screen.
- admin room (not reachable in Crystal outside Japan, nor here: entered by a
  warp): the three scientists, the three computers (every square of them),
  save + continue, out by the mat.
Screenshots go to out/regress/<emu>/small_rooms/. Exit status 1 on any failure.

    python3 porting/playtest/regress/small_rooms.py [seafoam] [olivine] [vermilion] [admin]
    EMU_HOST=hr VBAM_CORE=.deps/vbam/vbam_libretro.so python3 porting/playtest/regress/small_rooms.py
"""
import os
import sys

from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(HERE))
sys.path.insert(0, HERE)
from emu import *  # noqa: E402,F401
from enc import warp  # noqa: E402
from kanto import (base, pos, map_name, goto, talk, talk_to, busy, script, flag, face, wait_idle, path_to,  # noqa: E402
                   _passable, templates)
import endgame as EG  # noqa: E402
import lab as L  # noqa: E402
import town as T  # noqa: E402
from lab import check, where, MAPS, push  # noqa: E402

SHOTS = os.path.join(OUT, 'regress', L.EMU, 'small_rooms')
os.makedirs(SHOTS, exist_ok=True)
GYM, ADMIN = 'MAP_SEAFOAM_GYM', 'MAP_GOLDENROD_CITY_POKECOM_CENTER_ADMIN_ROOM'
OLIVINE, VERMILION = 'MAP_OLIVINE_PORT_PASSAGE', 'MAP_VERMILION_PORT_PASSAGE'
# Crystal's gym (maps/SeafoamGym.blk), one square right and down
GYM_FLOOR = {(x + 1, y + 1) for y, row in enumerate(['..........', '.########.', '.###..###.', '.##....##.',
                                                    '.#.....##.', '.##.....#.']) if 0 < y
             for x, c in enumerate(row) if 0 < x < 9 and c == '.'}


def run(e, body):
    script(e, body + '\treleaseall\n\tend\n')


def through(e, mapc, n):
    """Into mapc by the far side of its warp n, whichever way that is walked."""
    w = MAPS[mapc]['warp_events'][n]
    there = MAPS[w['dest_map']]['warp_events'][int(w['dest_warp_id'])]
    for d in ('UP', 'DOWN', 'LEFT', 'RIGHT'):
        dx, dy = L.DIRS[d]
        warp(e, w['dest_map'], there['x'] - dx, there['y'] - dy)
        e.f(30)
        if pos(e) != (there['x'] - dx, there['y'] - dy):
            continue
        push(e, d)
        if map_name(e) == mapc:
            wait_idle(e)
            e.f(40)
            return d
    return None


def save_here(e, name, mapc, at):
    goto(e, *at)
    ok = EG.save_and_continue(e)
    check('%s: save + continue at %s' % (name, at), ok and where(e) == (mapc, at), where(e))


def seafoam(e):
    run(e, '\tclearflag FLAG_ENGINE_VOLCANOBADGE\n\tclearflag FLAG_BEAT_BLAINE\n\tsetflag FLAG_SEAFOAM_GYM_GYM_GUIDE\n\tcleartrainerflag TRAINER_BLAINE\n')
    d = through(e, GYM, 0)
    check('Seafoam Gym: in from Route 20, onto the exit square', where(e) == (GYM, (6, 6)) and not busy(e), (d, where(e)))
    e.shot(os.path.join(SHOTS, 'SeafoamGym.png'))
    ok = _passable(e)
    open_ = {(x, y) for x in range(12) for y in range(9) if ok(x, y)}
    reach = {sq for sq in open_ if sq == pos(e) or path_to(e, *sq) is not None}
    blaine = set(v[:2] for v in templates(e).values())
    check('Seafoam Gym: the squares to walk on are Crystal\'s', open_ | blaine == GYM_FLOOR and reach | blaine == GYM_FLOOR,
          sorted((open_ | blaine) ^ GYM_FLOOR))
    texts = talk_to(e, 1)
    check('Seafoam Gym: Blaine is beaten and hands over the Volcano Badge', '<BATTLE outcome=1>' in texts and
          flag(e, 'FLAG_ENGINE_VOLCANOBADGE') and not busy(e), [t for t in texts if 'BATTLE' in t])
    warp(e, GYM, 5, 5)
    e.f(40)
    check('Seafoam Gym: the guide is there afterwards, beside the exit', templates(e).get(2, (0, 0))[:2] == (7, 6) and
          not flag(e, 'FLAG_SEAFOAM_GYM_GYM_GUIDE'), templates(e))
    e.shot(os.path.join(SHOTS, 'SeafoamGym_after.png'))
    T.people(e, GYM)
    save_here(e, 'Seafoam Gym', GYM, (4, 5))
    goto(e, 6, 6)
    push(e, 'DOWN')
    check('Seafoam Gym: the exit leads out to Route 20', map_name(e) == 'MAP_ROUTE_20', where(e))


def black(im, box):
    return max(hi for _, hi in im.crop(box).convert('RGB').getextrema()) < 16


def passage(e, mapc):
    name = MAPS[mapc]['name']
    m = MAPS[mapc]
    for o in m['object_events']:
        if o['flag'] != '0':
            run(e, '\tclearflag %s\n' % o['flag'])
    city = m['warp_events'][0]['dest_map']
    port = m['warp_events'][4]['dest_map']
    for n in (0, 1):
        d = through(e, mapc, n)
        check('%s: in by the city\'s door (warp %d): on the square under the door, free' % (name, n),
              where(e) == (mapc, (22, 2)) and not busy(e), (d, where(e)))
    e.shot(os.path.join(SHOTS, name + '_room.png'))
    T.people(e, mapc)
    # the room's screens never reach the corridor: the leftmost column a player can stand in
    goto(e, 17, 5)
    p = os.path.join(SHOTS, name + '_room_left.png')
    e.shot(p)
    check('%s: from the room\'s left edge nothing of the corridor shows' % name, black(Image.open(p), (0, 0, 96, 160)))
    save_here(e, name, mapc, (20, 7))
    goto(e, 24, 4)
    push(e, 'LEFT')
    e.f(40)
    check('%s: the room\'s stairs lead down to the top of the corridor' % name, map_name(e) == mapc and
          abs(pos(e)[0] - 4) + abs(pos(e)[1] - 3) <= 1 and not busy(e), where(e))
    e.shot(os.path.join(SHOTS, name + '_corridor_top.png'))
    goto(e, 6, 8)
    p = os.path.join(SHOTS, name + '_corridor_right.png')
    e.shot(p)
    check('%s: from the corridor\'s right edge nothing of the room shows' % name,
          black(Image.open(p), (144, 0, 240, 160)))
    save_here(e, name, mapc, (2, 10))
    goto(e, 4, 15)
    e.shot(os.path.join(SHOTS, name + '_corridor_bottom.png'))
    push(e, 'LEFT')
    e.f(40)
    check('%s: the far stairs lead up to %s' % (name, port), map_name(e) == port and not busy(e), where(e))
    e.shot(os.path.join(SHOTS, name + '_port.png'))
    d = through(e, mapc, 4)
    check('%s: back down from the port: beside the far stairs, free' % name, map_name(e) == mapc and
          abs(pos(e)[0] - 3) + abs(pos(e)[1] - 15) <= 1 and not busy(e), (d, where(e)))
    goto(e, 3, 3)
    push(e, 'RIGHT')
    e.f(40)
    check('%s: the corridor\'s top stairs lead up to the room' % name, map_name(e) == mapc and
          abs(pos(e)[0] - 23) + abs(pos(e)[1] - 4) <= 1 and not busy(e), where(e))
    goto(e, 22, 2)
    push(e, 'UP')
    e.f(40)
    check('%s: the door leads out to %s' % (name, city), map_name(e) == city and not busy(e), where(e))
    e.shot(os.path.join(SHOTS, name + '_city.png'))


def olivine(e):
    passage(e, OLIVINE)


def vermilion(e):
    passage(e, VERMILION)


def admin(e):
    # (as in Crystal outside Japan, no door of the Pokémon Center leads here: its
    # warp sits on a square nobody can step on. The room is entered by a warp.)
    check('admin room: the Pokémon Center has no way in, as in Crystal', through(e, ADMIN, 0) is None, where(e))
    warp(e, ADMIN, 7, 8)
    e.f(40)
    check('admin room: inside, free', where(e) == (ADMIN, (7, 8)) and not busy(e), where(e))
    e.shot(os.path.join(SHOTS, 'AdminRoom.png'))
    T.people(e, ADMIN)
    for b in MAPS[ADMIN]['bg_events']:
        x, y = b['x'], b['y']
        goto(e, x, y + 1)
        face(e, 'UP')
        if not b['script'].endswith('Computer3'):   # a menu: both entries, then QUIT
            texts = talk(e, choose=[0, 1, 2])
            ok = len(set(texts)) >= 3
        else:
            texts = talk(e)
            ok = bool(texts)
        check('admin room: read %s at (%d,%d) from below' % (b['script'], x, y), ok and not busy(e), texts[:1])
        e.f(20, 'UP')
        e.f(10)
        check('admin room: (%d,%d) is solid' % (x, y), where(e) == (ADMIN, (x, y + 1)), where(e))
    save_here(e, 'admin room', ADMIN, (10, 5))
    L.leave(e, ADMIN)


STEPS = [seafoam, olivine, vermilion, admin]


def main():
    e = Emu(save=OUT + '/small_rooms_save_%s.sav' % L.EMU)
    base(e)
    only = sys.argv[1:]
    for step in STEPS:
        if not only or step.__name__ in only:
            step(e)
    e.quit()
    print('%d failures' % len(L.fails))
    sys.exit(1 if L.fails else 0)


if __name__ == '__main__':
    main()
