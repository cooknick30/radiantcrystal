"""Locked doors on the houses Crystal draws with a blank front
(porting/crystal_art/art.py locked_doors): every such door is a wall, checking
it from below says it is locked and leaves the player where they stood,
walking into it leads nowhere, a real door of the same town still leads
inside, and a save made in front of one continues there with the door still
locked. Screenshots go to out/regress/<emu>/locked_doors/.
Exit status 1 on any failure.

    python3 porting/playtest/regress/locked_doors.py [MAP_X ...]
    EMU_HOST=hr VBAM_CORE=.deps/vbam/vbam_libretro.so python3 porting/playtest/regress/locked_doors.py
    ... locked_doors.py save MAP_X SAVEFILE       (save below that map's first locked door; also on an older build)
    ... locked_doors.py continue MAP_X SAVEFILE   (Continue such a save: same place, locked door there)
"""
import glob
import json
import os
import re
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(HERE))
from emu import *  # noqa: E402,F401
from enc import warp  # noqa: E402
from kanto import base, pos, map_name, goto, wait_idle, talk, UNIX  # noqa: E402
import endgame as EG  # noqa: E402

REPO = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..'))   # (emu's * import has its own HERE)
EMU = 'vbam' if os.environ.get('EMU_HOST') == 'hr' else 'mgba'
SHOTS = os.path.join(OUT, 'regress', EMU, 'locked_doors')
os.makedirs(SHOTS, exist_ok=True)
fails = []
EXPECTED = 18           # doors the converter places (4 Ecruteak, 7 Goldenrod, 7 Kanto)
# a door that opens, per town with locked ones: (door square, map inside)
REAL = {
    'MAP_ECRUTEAK_CITY': ((13, 27), 'MAP_ECRUTEAK_ITEMFINDER_HOUSE'),
    'MAP_FUCHSIA_CITY': ((11, 27), 'MAP_BILLS_OLDER_SISTERS_HOUSE'),
}


def check(what, ok, got=''):
    print(('ok   ' if ok else 'FAIL ') + what + (' (%s)' % (got,) if got else ''), flush=True)
    if not ok:
        fails.append(what)


def doors():
    """{MAP_X: [(x, y), ...]} from the committed layouts: the squares drawn
    with a tileset's 'locked' variant."""
    layouts = {l['id']: l for l in json.load(open(os.path.join(REPO, 'data/layouts/layouts.json')))['layouts'] if l}
    out = {}
    for f in sorted(glob.glob(os.path.join(REPO, 'data/maps/*/map.json'))):
        m = json.load(open(f))
        lay = layouts.get(m.get('layout'))
        if not lay or not lay['secondary_tileset'].startswith('gTileset_Crystal'):
            continue
        name = re.sub(r'(?<=[a-z0-9])(?=[A-Z])', '_', lay['secondary_tileset'][len('gTileset_'):]).lower()
        vf = os.path.join(REPO, 'data/tilesets/secondary', re.sub(r'_g_(\d+)$', r'_g\1', name), 'variants.txt')
        if not os.path.exists(vf):
            continue
        locked = {int(ln.split()[0], 16) for ln in open(vf)
                  if not ln.startswith('#') and len(ln.split()) > 2 and 'locked' in ln.split()[2].split('|')}
        if not locked:
            continue
        d = open(os.path.join(REPO, lay['blockdata_filepath']), 'rb').read()
        w = lay['width']
        sq = [(i % w, i // w) for i in range(len(d) // 2) if struct.unpack_from('<H', d, 2 * i)[0] & 0x3FF in locked]
        if sq:
            out[m['id']] = sq
    return out


def solid(e, x, y):
    g = e.sym['gBackupMapLayout']
    w, p = e.r32(g), e.r32(g + 8)
    return bool(e.r16(p + ((y + 7) * w + x + 7) * 2) & 0xC00)


def push(e, d, frames=40):
    e.f(frames, d)
    wait_idle(e, 900)
    e.f(60)


def says_locked(e, m, x, y, tag):
    """Standing below door (x, y): bump into it, check it, stay put."""
    here = (m, (x, y + 1))
    check('%s: stands below the door' % tag, (map_name(e), pos(e)) == here, (map_name(e), pos(e)))
    push(e, 'UP')
    check('%s: walking into it leads nowhere' % tag, (map_name(e), pos(e)) == here, (map_name(e), pos(e)))
    texts = talk(e)
    said = ' '.join(texts).replace('\\n', ' ')
    check('%s: checking it says it is locked' % tag, "It's locked." in said, said[:60])
    check('%s: and the player is free again, same place' % tag, (map_name(e), pos(e)) == here, (map_name(e), pos(e)))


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


ALL = doors()
args = sys.argv[1:]
if args[:1] == ['save']:
    # works on a build without the doors too: MAP_X's first door square of THIS tree
    m, (x, y) = args[1], ALL[args[1]][0]
    e = Emu(save=args[2])
    base(e)
    e.time(UNIX + 3600 * 9)
    warp(e, m, x, y + 1)
    e.f(120)
    check('saved below the house', EG.save_and_continue(e))
elif args[:1] == ['continue']:
    m, (x, y) = args[1], ALL[args[1]][0]
    e = Emu(save=args[2])
    e.time(UNIX + 3600 * 9)
    check('an earlier save continues', continued(e))
    e.shot(os.path.join(SHOTS, 'continued_%s.png' % m))
    check('the door is a wall', solid(e, x, y))
    says_locked(e, m, x, y, 'continued ' + m)
    # the screen is the one a fresh visit shows (nothing stale kept from the save)
    e.f(30, 'DOWN'); wait_idle(e); e.f(30, 'UP'); wait_idle(e); e.f(60)
    e.shot(os.path.join(SHOTS, 'continued_%s_after_step.png' % m))
else:
    total = sum(len(v) for v in ALL.values())
    check('%d locked doors in the maps' % EXPECTED, total == EXPECTED, {k: len(v) for k, v in ALL.items()})
    for m in REAL:
        check('%s has locked doors' % m, m in ALL)
    e = Emu(save=os.path.join(OUT, 'locked_doors_%s.sav' % EMU))
    base(e)
    e.time(UNIX + 3600 * 9)
    for m in (args or sorted(ALL)):
        for n, (x, y) in enumerate(ALL[m]):
            tag = '%s (%d, %d)' % (m, x, y)
            warp(e, m, x, y + 1)
            e.f(120)
            check('%s: the door is a wall' % tag, solid(e, x, y))
            check('%s: its neighbours are walls' % tag, solid(e, x - 1, y) and solid(e, x + 1, y))
            e.shot(os.path.join(SHOTS, '%s_%d.png' % (m, n)))
            says_locked(e, m, x, y, tag)
        if m in REAL:
            (dx, dy), inside = REAL[m]
            goto(e, dx, dy + 1)
            push(e, 'UP')
            check('%s: a real door still leads inside' % m, map_name(e) == inside, map_name(e))
            push(e, 'DOWN')
            check('%s: and back out' % m, (map_name(e), pos(e)) == (m, (dx, dy + 1)), (map_name(e), pos(e)))
    if not args or 'MAP_ECRUTEAK_CITY' in args:
        m, (x, y) = 'MAP_ECRUTEAK_CITY', ALL['MAP_ECRUTEAK_CITY'][0]
        warp(e, m, x, y + 1)
        e.f(120)
        check('save below a locked door, Continue', EG.save_and_continue(e))
        e.shot(os.path.join(SHOTS, 'after_continue.png'))
        says_locked(e, m, x, y, 'after Continue')
e.quit()
print('%d failed' % len(fails))
sys.exit(1 if fails else 0)
