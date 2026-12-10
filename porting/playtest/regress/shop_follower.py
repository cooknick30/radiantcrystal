"""Shopping with a Pokémon following (Nick's report, Dec 10: choosing BUY in
Cherrygrove Mart left the screen black for a player who had one out).

The buy menu draws the room beside its list from copies of the people in it.
The following Pokémon has no entry in the object palette table, and the search
for its palette never ended. For every Mart on FireRed's plan, with a
follower out: BUY opens, the screen is not black, the follower is in the
picture in its own colours, one item is bought, the menu closes and the
follower still walks behind. Also: the buy menu without a follower is drawn as
before, a follower hidden on the player's square is left out of the picture,
and SELL and a save + Continue work with it out.
Screenshots go to out/regress/<emu>/shop_follower/.
Exit status 1 on any failure.

    python3 porting/playtest/regress/shop_follower.py [MAP_X ...]
    EMU_HOST=hr VBAM_CORE=.deps/vbam/vbam_libretro.so python3 porting/playtest/regress/shop_follower.py
"""
import os
import sys

from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(HERE))
sys.path.insert(0, HERE)
from emu import *  # noqa: E402,F401
from enc import warp  # noqa: E402
from kanto import base, pos, map_name, goto, face, wait_idle, busy  # noqa: E402
import follower as F  # noqa: E402
import mart as M  # noqa: E402
import endgame as EG  # noqa: E402

EMU = 'vbam' if os.environ.get('EMU_HOST') == 'hr' else 'mgba'
SHOTS = os.path.join(OUT, 'regress', EMU, 'shop_follower')
os.makedirs(SHOTS, exist_ok=True)
fails = []
PANE = (0, 40, 80, 104)     # the room beside the list


def check(what, ok, got=''):
    print(('ok   ' if ok else 'FAIL ') + what + (' (%s)' % (got,) if got else ''), flush=True)
    if not ok:
        fails.append(what)


def grab(e, name):
    p = os.path.join(SHOTS, name + '.png')
    e.shot(p)
    return Image.open(p).convert('RGB')


def colours(im, box=None):
    im = im.crop(box) if box else im
    return {c for _, c in im.getcolors(im.width * im.height)}


def enter(e, outside, dx, dy):
    warp(e, outside, dx, dy + 1)
    M.push(e, 'UP')


def open_buy(e, frames=600):
    """Talk to the clerk over the counter and choose BUY. True once the list is up."""
    e.press('A'); e.f(40)
    for _ in range(30):
        e.press('A', 2, 30)
        if e.cb2() != e.sym['CB2_Overworld']:
            break
    for _ in range(frames // 10):
        if e.cb2() == e.sym['CB2_BuyMenu']:
            break
        e.f(10)
    e.f(90)
    return e.cb2() == e.sym['CB2_BuyMenu']


def close_shop(e):
    for _ in range(30):
        e.press('B', 2, 30)
        if e.cb2() == e.sym['CB2_Overworld'] and not busy(e):
            break
    wait_idle(e)
    return e.cb2() == e.sym['CB2_Overworld'] and not busy(e)


def money(e):
    sb1 = e.r32('gSaveBlock1Ptr')
    return e.r32(sb1 + 0x490) ^ e.r32(e.r32('gSaveBlock2Ptr') + 0xAC)


def visit(e, mapc, name, outside, dx, dy, detail=False):
    # the same view without a follower, for comparison
    F.script(e, '\tsetvar VAR_FOLLOWER_STATE, 0\n', frames=10)
    enter(e, outside, dx, dy)
    goto(e, *M.FRONT); face(e, 'LEFT'); e.f(20)
    plain_ok = open_buy(e)
    plain = grab(e, name + '_plain')
    close_shop(e)
    check('%s: BUY opens without a follower' % name, plain_ok and len(colours(plain)) > 20, len(colours(plain)))

    enter(e, outside, dx, dy)
    F.set_follower(e, 0)
    e.f(30)
    goto(e, *M.FRONT); face(e, 'LEFT'); e.f(30)
    f = F.follower(e)
    check('%s: follower beside the player at the counter' % name, f is not None and not f[2] and F.behind(e), f)
    room = grab(e, name + '_room')
    opened = open_buy(e)
    shop = grab(e, name + '_buy')
    check('%s: BUY opens with a follower out' % name, opened, e.name(e.cb2()))
    check('%s: the screen is not black' % name, len(colours(shop)) > 20, len(colours(shop)))
    pane = colours(shop, PANE)
    check('%s: the follower is in the picture' % name, shop.crop(PANE).tobytes() != plain.crop(PANE).tobytes())
    check('%s: the picture uses the room\'s own colours' % name, pane <= colours(room), sorted(pane - colours(room))[:4])
    if detail:
        had = money(e)
        e.press('A', 2, 40); e.press('A', 2, 40); e.press('A', 2, 60); e.press('A', 2, 60)
        e.f(60)
        grab(e, name + '_bought')
        check('%s: an item is bought' % name, money(e) < had and e.cb2() == e.sym['CB2_BuyMenu'], (had, money(e)))
    check('%s: the menu closes, player free' % name, close_shop(e) and (map_name(e), pos(e)) == (mapc, M.FRONT),
          (map_name(e), pos(e)))
    goto(e, 6, 5); e.f(30)
    check('%s: the follower still walks behind' % name, F.behind(e), F.follower(e))
    goto(e, *M.MAT)
    M.push(e, 'DOWN')
    check('%s: back outside' % name, map_name(e) == outside, map_name(e))


def hidden(e, mapc, name, outside, dx, dy):
    """Right after a warp the follower waits hidden on the player's square:
    choose BUY from a clerk-less script there. It must not be drawn."""
    enter(e, outside, dx, dy)
    F.set_follower(e, 0)
    e.f(30)
    enter(e, outside, dx, dy)
    f = F.follower(e)
    check('hidden: follower waits on the player\'s square', f is not None and f[2] and (f[0], f[1]) == pos(e), f)
    run_script(e, '\tlock\n\tmessage gText_HowMayIHelpYou\n\twaitmessage\n\tpokemart Items\n\treleaseall\n\tend\n'
                  '\t.align 2\nItems:\n\t.2byte ITEM_POTION\n\t.2byte ITEM_NONE\n')
    e.f(60)
    opened = open_buy(e)
    with_f = grab(e, 'hidden_buy')
    close_shop(e)
    check('hidden: BUY opens', opened and len(colours(with_f)) > 20, e.name(e.cb2()))
    F.script(e, '\tsetvar VAR_FOLLOWER_STATE, 0\n', frames=10)
    enter(e, outside, dx, dy)
    run_script(e, '\tlock\n\tmessage gText_HowMayIHelpYou\n\twaitmessage\n\tpokemart Items\n\treleaseall\n\tend\n'
                  '\t.align 2\nItems:\n\t.2byte ITEM_POTION\n\t.2byte ITEM_NONE\n')
    e.f(60)
    open_buy(e)
    without = grab(e, 'hidden_plain')
    close_shop(e)
    check('hidden: a hidden follower is not in the picture',
          with_f.crop(PANE).tobytes() == without.crop(PANE).tobytes())


def sell_and_save(e, mapc, name, outside, dx, dy):
    enter(e, outside, dx, dy)
    F.set_follower(e, 0)
    e.f(30)
    goto(e, *M.FRONT); face(e, 'LEFT'); e.f(30)
    e.press('A'); e.f(90)
    e.press('DOWN', 2, 30); e.press('A', 2, 30)
    for _ in range(40):
        if e.cb2() == e.sym['CB2_BagMenuRun']:
            break
        e.f(10)
    e.f(90)
    bag = grab(e, 'sell')
    check('sell: the bag opens with a follower out', e.cb2() == e.sym['CB2_BagMenuRun'] and len(colours(bag)) > 20,
          e.name(e.cb2()))
    e.press('B', 2, 200)
    check('sell: back at the counter', close_shop(e) and (map_name(e), pos(e)) == (mapc, M.FRONT), (map_name(e), pos(e)))
    goto(e, 6, 5); e.f(30)
    ok = EG.save_and_continue(e)
    e.f(60)
    check('save + Continue in the Mart with a follower', ok and (map_name(e), pos(e)) == (mapc, (6, 5)), (map_name(e), pos(e)))
    goto(e, *M.FRONT); face(e, 'LEFT'); e.f(30)
    opened = open_buy(e)
    after = grab(e, 'after_continue')
    check('after Continue: BUY opens with the follower', opened and len(colours(after)) > 20, e.name(e.cb2()))
    close_shop(e)


def main():
    only = set(sys.argv[1:])
    e = Emu(save=OUT + '/shop_follower.sav')
    base(e)
    todo, _ = M.marts()
    check('13 Marts on FireRed\'s plan', len(todo) == 13, len(todo))
    first = next(t for t in todo if t[0] == 'MAP_CHERRYGROVE_CITY_MART')
    for t in todo:
        if only and t[0] not in only:
            continue
        visit(e, *t, detail=t is first)
    if not only:
        hidden(e, *first)
        sell_and_save(e, *first)
    e.quit()
    print('%d failures' % len(fails))
    sys.exit(1 if fails else 0)


if __name__ == '__main__':
    main()
