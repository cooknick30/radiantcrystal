#!/usr/bin/env python3
"""fruit_trees.py: pick every Crystal fruit tree and check it looks picked.

For each of the 30 trees: walk up, talk, get the fruit, check the tree's sprite
switched to the bare tree, and that talking again finds nothing. On one tree it
also checks the picked look survives leaving and coming back, save -> soft
reset -> Continue, and that the fruit (and its look) returns the next day.

    python3 porting/playtest/regress/fruit_trees.py [MAP_... ...]
    EMU_HOST=hr VBAM_CORE=.deps/vbam/vbam_libretro.so python3 porting/playtest/regress/fruit_trees.py

Exits non-zero on any failure; screenshots of failures go to
$PLAYTEST_OUT/fruit_tree_<map>_<n>.png.
"""
import os, sys, struct
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(HERE))
sys.path.insert(0, HERE)
from kanto import *
from kanto import _passable
import mapdata as MD
import endgame as EG

SPRITE_SIZE = 0x48   # this tree adds tileTag/paletteTag in front of oam
FAILS = []


def trees():
    M = MD.maps()
    out = []
    for mid in sorted(M):
        for i, o in enumerate(M[mid]['object_events']):
            if o.get('graphics_id') == 'OBJ_EVENT_GFX_FRUIT_TREE':
                out.append((mid, o['x'], o['y'], o['script']))
    return out


def tree_sprite(e, x, y):
    """'full', 'empty' or None (no tree object at x, y)."""
    for i in range(16):
        o = e.r(e.sym['gObjectEvents'] + 0x24 * i, 0x24)
        ox, oy = struct.unpack('<hh', o[0x10:0x14])
        if o[0] & 1 and (ox - 7, oy - 7) == (x, y):
            images = e.r32(e.sym['gSprites'] + SPRITE_SIZE * o[4] + 0x10)
            if images == e.sym['gObjectEventPicTable_CrystalFruitTreeEmpty']:
                return 'empty'
            if images == e.sym['gObjectEventPicTable_CrystalFruitTree']:
                return 'full'
            return 'other %x' % images
    return None


def lid_at(e, x, y):
    for lid, (tx, ty, _, _) in templates(e).items():
        if (tx, ty) == (x, y):
            return lid
    return None


def check(e, cond, what, tag):
    print('  [%s] %s' % ('ok' if cond else 'FAIL', what), flush=True)
    if not cond:
        FAILS.append(what)
        e.shot(os.path.join(OUT, 'fruit_tree_%s.png' % tag))
    return cond


def arrive(e, mid, x, y):
    for dx, dy in ((0, 1), (-1, 0), (1, 0), (0, -1), (0, 2), (-2, 0), (2, 0)):
        warp(e, mid, x + dx, y + dy)
        e.f(20)
        if busy(e):
            talk(e, press=False)
        ok = _passable(e)
        if ok(*pos(e)) and path_to(e, x, y, adjacent=True) is not None:
            return True
    return False


def pick(e, mid, x, y, tag):
    lid = lid_at(e, x, y)
    if not check(e, lid is not None, '%s tree at %d,%d exists' % (mid, x, y), tag):
        return False
    if not check(e, tree_sprite(e, x, y) == 'full', '%s tree shows fruit before picking (%s)' % (mid, tree_sprite(e, x, y)), tag):
        return False
    texts = ' '.join(talk_to(e, lid))
    if not check(e, 'Obtained' in texts, '%s tree gives fruit: %s' % (mid, texts[-60:]), tag):
        return False
    e.f(10)
    check(e, tree_sprite(e, x, y) == 'empty', '%s tree looks picked (%s)' % (mid, tree_sprite(e, x, y)), tag)
    texts = ' '.join(talk_to(e, lid))
    check(e, 'Obtained' not in texts and 'nothing' in texts.lower(), '%s tree is empty when asked again: %s' % (mid, texts[-60:]), tag)
    return True


def main(only):
    e = Emu(save=os.path.join(OUT, 'fruit_trees.sav'))
    base(e)
    # fill nothing: base's bag has room. Start each tree from the same state.
    start = os.path.join(OUT, 'fruit_trees_base%s.ss' % SS_TAG)
    e.ss(start)
    all_trees = trees()
    for n, (mid, x, y, scr) in enumerate(all_trees):
        if only and mid not in only:
            continue
        e.ls(start); e.f(5)
        tag = '%s_%d' % (mid, n)
        print('%s (%d,%d) %s' % (mid, x, y, scr), flush=True)
        try:
            if not check(e, arrive(e, mid, x, y), '%s can reach the tree' % mid, tag):
                continue
            pick(e, mid, x, y, tag)
        except Exception as ex:
            check(e, False, '%s: %r' % (mid, ex), tag)

    if not only or 'MAP_ROUTE29' in only:
        print('== Route 29 tree: leave and return, save and Continue, next day', flush=True)
        e.ls(start); e.f(5)
        mid, x, y = 'MAP_ROUTE29', 12, 2
        tag = 'route29_persist'
        arrive(e, mid, x, y)
        if pick(e, mid, x, y, tag):
            warp(e, 'MAP_CHERRYGROVE_CITY', 10, 10)
            arrive(e, mid, x, y)
            check(e, tree_sprite(e, x, y) == 'empty', 'still picked after leaving and coming back (%s)' % tree_sprite(e, x, y), tag)
            EG.save_and_continue(e)
            check(e, tree_sprite(e, x, y) == 'empty', 'still picked after save and Continue (%s)' % tree_sprite(e, x, y), tag)
            arrive(e, mid, x, y)
            # the next day: move the game clock on a day (local time = RTC - offset,
            # so this works on emulators that don't let us set the RTC)
            off = e.r32('gSaveBlock2Ptr') + 0x98          # localTimeOffset.days
            e.w16(off, (e.r16(off) - 1) & 0xFFFF)
            run_script(e, '\tcallnative DoTimeBasedEvents\n\tend\n')
            e.f(10)
            check(e, tree_sprite(e, x, y) == 'full', 'fruit grows back the next day (%s)' % tree_sprite(e, x, y), tag)
            texts = ' '.join(talk_to(e, lid_at(e, x, y)))
            check(e, 'Obtained' in texts, 'the regrown fruit can be picked: %s' % texts[-60:], tag)
            check(e, tree_sprite(e, x, y) == 'empty', 'picked again looks picked (%s)' % tree_sprite(e, x, y), tag)

    e.quit()
    print('%s: %d checks failed' % ('FAIL' if FAILS else 'PASS', len(FAILS)))
    for f in FAILS:
        print('  ' + f)
    return not FAILS


if __name__ == '__main__':
    sys.exit(0 if main(sys.argv[1:]) else 1)
