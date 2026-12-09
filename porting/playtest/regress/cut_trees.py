"""Crystal's Cut trees, played in game. A Cut tree is a square of the map
(MB_CUT_TREE): every one of them is found in the converted maps, faced and
cut with A, and must leave ground the player can walk onto; leaving the map
puts the tree back, as in Crystal. In Ilex Forest also: no Cut without the
Hive Badge or the move, Cut from the party menu, and a save + Continue on
the square where the tree was. Pictures go to out/regress/<emu>/cut_trees/.
Exit status 1 on any failure.

    python3 porting/playtest/regress/cut_trees.py
    EMU_HOST=hr VBAM_CORE=.deps/vbam/vbam_libretro.so python3 porting/playtest/regress/cut_trees.py
"""
import glob
import json
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(HERE))
from emu import *  # noqa: E402,F401
from enc import warp, layout_info, player_pos  # noqa: E402
from kanto import pos, face, talk, wait_idle, busy, step  # noqa: E402
import endgame as EG  # noqa: E402

EMU = os.environ.get('EMU_HOST', 'h')
SHOTS = os.path.join(OUT, 'regress', 'mgba' if EMU == 'h' else 'vbam', 'cut_trees')
os.makedirs(SHOTS, exist_ok=True)
CUT_TREE = int(re.search(r'#define MB_CUT_TREE\s+(\w+)',
                         open(os.path.join(ROMDIR, 'include/constants/metatile_behaviors.h')).read()).group(1), 0)
fails = []
DIRS = {'UP': (0, -1), 'DOWN': (0, 1), 'LEFT': (-1, 0), 'RIGHT': (1, 0)}


def check(what, ok, got=''):
    print(('ok   ' if ok else 'FAIL ') + what + (' (%s)' % (got,) if got != '' else ''), flush=True)
    if not ok:
        fails.append(what)


def trees():
    """(map constant, x, y) of every CUT_TREE square the converter reported."""
    dirs = {os.path.basename(os.path.dirname(p)).replace('_', '').lower(): p
            for p in glob.glob(os.path.join(ROMDIR, 'data/maps/*/map.json'))}
    out = []
    for f in sorted(glob.glob(os.path.join(ROMDIR, 'porting/crystal_port/reports/*.md'))):
        pts = re.findall(r'CUT_TREE square at \((\d+),(\d+)\)', open(f).read())
        name = os.path.basename(f)[:-3].lower()
        if pts and name in dirs:
            mid = json.load(open(dirs[name]))['id']
            out += [(mid, int(x), int(y)) for x, y in pts]
    return out


def setup(e, cut=True, badge=True):
    e.time(1700000000)
    e.ls(OW_STATE)
    e.f(10)
    body = '\tgivemon SPECIES_SCYTHER, 20, ITEM_NONE\n\tsetflag FLAG_SYS_POKEMON_GET\n'
    # A Repel: a wild Pokemon met while turning in the grass beside a tree
    # (Ilex) would take the place of the tree's text.
    body += '\tsetvar VAR_REPEL_STEP_COUNT, 250\n'
    if cut:
        body += '\tsetmonmove 0, 0, MOVE_CUT\n'
    if badge:
        body += '\tsetflag FLAG_BADGE02_GET\n'
    run_script(e, body + '\treleaseall\n\tend\n')
    e.f(30)


def square(e, x, y):
    """(behaviour, solid) of map square (x, y) as the game holds it now."""
    _, _, B = layout_info(e)
    return B(x + 7, y + 7)


def stand_by(e, m, x, y, skip=()):
    """Warp onto a walkable square beside (x, y) and face it. Returns the direction."""
    for d, (dx, dy) in DIRS.items():
        if d in skip:
            continue
        warp(e, m, x - dx, y - dy)      # a warp onto a wall still lands: look first
        b, solid = square(e, x - dx, y - dy)
        if not solid and b == 0 and pos(e) == (x - dx, y - dy):
            face(e, d)
            return d
    return None


def cut_all(e):
    todo = trees()
    check('the converter reports Cut trees', len(todo) >= 40, len(todo))
    for m, x, y in todo:
        name = '%s (%d,%d)' % (m[4:].lower(), x, y)
        tried = []
        while True:     # (someone walking by can step in the way: come from another side)
            setup(e)
            d = stand_by(e, m, x, y, tried)
            if not d:
                break
            tried.append(d)
            tree = square(e, x, y)
            for _ in range(2):      # (Mom phones on Route 31: the first A takes her call)
                t = talk(e, answers=[True])
                wait_idle(e)
                e.f(40)
                b, solid = square(e, x, y)
                if (b, solid) == (0, 0):
                    break
            if (b, solid) == (0, 0):
                break
        if not d:
            check(name + ': cut from a square beside it', False, tried)
            continue
        check(name + ': is a Cut tree', tree == (CUT_TREE, 1), tree)
        check(name + ': cut down, ground left', (b, solid) == (0, 0) and any('CUT' in s for s in t), (b, solid, t[-1:]))
        step(e, d)
        check(name + ': the player walks onto it', pos(e) == (x, y), pos(e))
        dx, dy = DIRS[d]
        warp(e, m, x - dx, y - dy)
        check(name + ': back after leaving', square(e, x, y) == (CUT_TREE, 1), square(e, x, y))


def ilex(e):
    M, X, Y = 'MAP_ILEX_FOREST', 8, 25
    for label, kw in (('without the Hive Badge', dict(badge=False)), ('without the move', dict(cut=False))):
        setup(e, **kw)
        stand_by(e, M, X, Y)
        t = talk(e)
        check('Ilex, %s: the tree only says it can be cut' % label,
              square(e, X, Y) == (CUT_TREE, 1) and any('CUT' in s for s in t) and not any('used' in s for s in t), t)
    # from the party menu
    setup(e)
    stand_by(e, M, X, Y)
    e.shot(os.path.join(SHOTS, 'ilex_1_tree.png'))
    e.press('START', 2, 40)
    for _ in range(6):                  # the cursor starts on the first entry: find POKéMON
        if e.cb2() != e.sym['CB2_Overworld']:
            break
        e.press('A', 2, 90)
        if e.cb2() == e.sym['CB2_Overworld']:
            e.press('B', 2, 30)
            e.press('START', 2, 30)
            e.press('DOWN', 2, 20)
    e.f(60)
    e.press('A', 2, 40)                 # the Pokémon: its menu
    e.shot(os.path.join(SHOTS, 'ilex_2_party_menu.png'))
    for _ in range(4):                  # SUMMARY, then the field move below it
        e.press('DOWN', 2, 12)
        e.press('A', 2, 30)
        if e.cb2() == e.sym['CB2_Overworld'] or square(e, X, Y)[1] == 0:
            break
        e.press('B', 2, 40)
        e.press('A', 2, 40)
    for i in range(600):
        e.f(1)
        if i == 150:
            e.shot(os.path.join(SHOTS, 'ilex_3_cutting.png'))
        if square(e, X, Y)[1] == 0:
            e.f(12)
            e.shot(os.path.join(SHOTS, 'ilex_4_leaves.png'))
            break
    wait_idle(e)
    e.f(60)
    check('Ilex: Cut from the party menu clears the tree', square(e, X, Y) == (0, 0), square(e, X, Y))
    e.shot(os.path.join(SHOTS, 'ilex_5_cut.png'))
    # Save standing where the tree was, reset, Continue. The game draws the
    # map as built on Continue, so the tree is back (as in Crystal, where it
    # grows back on any reload); the player must be able to step off it.
    step(e, 'UP')
    check('Ilex: the player stands where the tree was', pos(e) == (X, Y), pos(e))
    ok = EG.save_and_continue(e)
    e.f(60)
    check('Ilex: save and Continue on the tree\'s square', ok and pos(e) == (X, Y), pos(e))
    e.shot(os.path.join(SHOTS, 'ilex_6_continued.png'))
    step(e, 'UP')
    check('Ilex: the way north is open', pos(e) == (X, Y - 1), pos(e))
    check('Ilex: the tree is back once the player is off it', square(e, X, Y) == (CUT_TREE, 1), square(e, X, Y))
    face(e, 'DOWN')
    talk(e, answers=[True])
    wait_idle(e)
    e.f(40)
    check('Ilex: and can be cut again from the north', square(e, X, Y) == (0, 0), square(e, X, Y))


if __name__ == '__main__':
    e = Emu(save=os.path.join(OUT, 'cut_trees%s.sav' % SS_TAG))
    for scene in sys.argv[1:] or ['ilex', 'all']:
        {'ilex': ilex, 'all': cut_all}[scene](e)
    e.quit()
    print('%d failed' % len(fails))
    sys.exit(1 if fails else 0)
