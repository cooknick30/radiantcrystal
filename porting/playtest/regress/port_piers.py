"""The piers of Olivine Port and Vermilion Port (wooden piles and planks drawn
in specs/port.py): every square with a pile is a wall, every plank and floor
square is open, the map in memory has the walls of the layout file, the deck
can be walked from end to end and up to the stairs, the piles stop the player,
a save made on the deck continues there, and the mat in Olivine City
leads into the port passage.
Screenshots go to out/regress/<emu>/port_piers/.
Exit status 1 on any failure.

    python3 porting/playtest/regress/port_piers.py
    EMU_HOST=hr VBAM_CORE=.deps/vbam/vbam_libretro.so python3 porting/playtest/regress/port_piers.py
    ... port_piers.py continue SAVEFILE     (Continue a save made on Olivine's deck, e.g. by an older build)
"""
import os
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(HERE))
from emu import *  # noqa: E402,F401
from enc import warp  # noqa: E402
from kanto import base, pos, map_name, goto, wait_idle, UNIX  # noqa: E402
import endgame as EG  # noqa: E402

REPO = os.path.dirname(os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))))
EMU = 'vbam' if os.environ.get('EMU_HOST') == 'hr' else 'mgba'
SHOTS = os.path.join(OUT, 'regress', EMU, 'port_piers')
os.makedirs(SHOTS, exist_ok=True)
fails = []
W, H = 20, 36
POST, WALKS = 0x281, {0x284, 0x286, 0x288, 0x28C}
# map, layout folder, deck's west end, east end, the square below the stairs
PORTS = (('MAP_OLIVINE_PORT', 'OlivinePort', (2, 14), (15, 15), (10, 8)),
         ('MAP_VERMILION_PORT', 'VermilionPort', (6, 10), (15, 11), (8, 6)))
SAVE_AT = (14, 14)


def check(what, ok, got=''):
    print(('ok   ' if ok else 'FAIL ') + what + (' (%s)' % (got,) if got else ''), flush=True)
    if not ok:
        fails.append(what)


def push(e, d, frames=40):
    e.f(frames, d)
    wait_idle(e, 900)
    e.f(30)


def solid(e, x, y):
    g = e.sym['gBackupMapLayout']
    w, p = e.r32(g), e.r32(g + 8)
    return bool(e.r16(p + ((y + 7) * w + x + 7) * 2) & 0xC00)


def layout(folder):
    """The layout file's squares as (Crystal quadrant, wall bit)."""
    quad = {}
    for line in open(os.path.join(REPO, 'data/tilesets/secondary/crystal_port_out_g15/variants.txt')):
        if not line.startswith('#'):
            a, b = line.split()[:2]
            quad[int(a, 16)] = int(b, 16)
    g = open(os.path.join(REPO, 'data/layouts', folder, 'map.bin'), 'rb').read()
    cells = struct.unpack('<%dH' % (W * H), g)
    return [(quad.get(v & 0x3FF), bool(v & 0xC00)) for v in cells]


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


def deck(e, name, west, east, stairs, tag=''):
    goto(e, *west)
    check('%s: walks to the deck\'s west end' % name, pos(e) == west, pos(e))
    e.shot(os.path.join(SHOTS, '%s_west%s.png' % (name, tag)))
    push(e, 'LEFT')
    check('%s: the pile west of the deck stops the player' % name, pos(e) == west, pos(e))
    goto(e, *east)
    check('%s: walks to the deck\'s east end' % name, pos(e) == east, pos(e))
    e.shot(os.path.join(SHOTS, '%s_east%s.png' % (name, tag)))
    push(e, 'RIGHT')
    check('%s: the pile east of the deck stops the player' % name, pos(e) == east, pos(e))
    goto(e, *stairs)
    check('%s: walks up to the stairs' % name, pos(e) == stairs, pos(e))
    e.shot(os.path.join(SHOTS, '%s_stairs%s.png' % (name, tag)))
    push(e, 'LEFT')
    check('%s: the pile beside the stone floor stops the player' % name, pos(e) == stairs, pos(e))


if len(sys.argv) > 2 and sys.argv[1] == 'continue':
    e = Emu(save=sys.argv[2])
    e.time(UNIX + 3600 * 9)
    check('an earlier save continues', continued(e))
    check('on Olivine\'s deck', (map_name(e), pos(e)) == ('MAP_OLIVINE_PORT', SAVE_AT), (map_name(e), pos(e)))
    e.shot(os.path.join(SHOTS, 'continued.png'))
    deck(e, 'OlivinePort', *PORTS[0][2:], tag='_continued')
else:
    e = Emu(save=os.path.join(OUT, 'port_piers_%s.sav' % EMU))
    base(e)
    e.time(UNIX + 3600 * 9)
    for mapc, folder, west, east, stairs in PORTS:
        warp(e, mapc, east[0] - 2, east[1])
        e.f(120)
        cells = layout(folder)
        live = [solid(e, i % W, i // W) for i in range(W * H)]
        check('%s: the walls in memory are the layout file\'s' % folder,
              live == [w for _, w in cells], sum(a != w for a, (_, w) in zip(live, cells)))
        posts = [i for i, (q, _) in enumerate(cells) if q == POST]
        walks = [i for i, (q, _) in enumerate(cells) if q in WALKS]
        check('%s: every pile is a wall' % folder, posts and all(live[i] for i in posts),
              '%d piles, %d open' % (len(posts), sum(not live[i] for i in posts)))
        check('%s: every plank and floor square is open' % folder, walks and not any(live[i] for i in walks),
              '%d squares, %d walls' % (len(walks), sum(live[i] for i in walks)))
        deck(e, folder, west, east, stairs)
    # the mat in Olivine City above the port building is the way in
    warp(e, 'MAP_OLIVINE_CITY', 19, 25)
    e.f(120)
    check('Olivine City: the fence posts beside the mat are walls, the mat is open',
          (solid(e, 18, 27), solid(e, 19, 27), solid(e, 20, 27), solid(e, 21, 27)) == (True, False, False, True))
    goto(e, 19, 26)
    e.shot(os.path.join(SHOTS, 'olivine_city_mat.png'))
    push(e, 'DOWN')
    push(e, 'DOWN')
    check('Olivine City: walking down over the mat leads into the port passage',
          map_name(e) == 'MAP_OLIVINE_PORT_PASSAGE', map_name(e))
    warp(e, 'MAP_OLIVINE_PORT', *SAVE_AT)
    e.f(120)
    check('save on Olivine\'s deck, Continue', EG.save_and_continue(e))
    check('still on the deck', (map_name(e), pos(e)) == ('MAP_OLIVINE_PORT', SAVE_AT), (map_name(e), pos(e)))
    e.shot(os.path.join(SHOTS, 'after_continue.png'))
    deck(e, 'OlivinePort', *PORTS[0][2:], tag='_after_continue')
e.quit()
print('%d failed' % len(fails))
sys.exit(1 if fails else 0)
