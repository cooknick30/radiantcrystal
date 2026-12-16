"""Route 34 runs at full speed with Pokemon (and an egg) at the Day-Care.

The parents left at the Day-Care walk about in its yard. Their graphics were
rebuilt from the save data every time the object code asked for them, many
times a frame, and the game ran at a third of its speed while the yard was on
screen. This leaves a Ditto and a Pidgey there through the game's own deposit
routine, waits for an egg, and counts the turns of the main loop per frame
(the play time counter moves once a turn) standing and walking beside the yard:

  nothing at the Day-Care, both parents, an egg waiting, one parent taken back,
  after a menu, after save + reset + Continue

and checks the parents are still drawn: both yard objects on screen, each with
its own colours loaded, the same before and after a menu and a Continue.

    python3 porting/playtest/regress/daycare_yard_speed.py
    EMU_HOST=hr VBAM_CORE=.deps/vbam/vbam_libretro.so python3 porting/playtest/regress/daycare_yard_speed.py

Screenshots go to $PLAYTEST_OUT/daycare_yard_<what>.png.
"""
import sys, os
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(HERE)); sys.path.insert(0, HERE)
from kanto import *
from midgame_saves import save_reset_continue
import egg_shiny as es

FRAMES = 240
SPOT = (13, 16)                       # beside the yard fence, parents and the Day-Care Man in view
WALK = ('RIGHT', 'LEFT')              # along the fence and back; no trainer looks this way
YARD_GFX = (254, 255)                # OBJ_EVENT_GFX_VAR_E, _F: drawn as the two parents
bad = []
check = es.check
es.bad = bad


def turns(e, n=FRAMES, key=None):
    """Main loop turns in n frames."""
    a = e.r32('gSaveBlock2Ptr') + 0x12          # playTimeVBlanks: +1 each turn of the main loop
    last, c = e.r8(a), 0
    for _ in range(n):
        e.f(1, key) if key else e.f(1)
        v = e.r8(a)
        c += v != last
        last = v
    return c


def yard(e):
    return sorted(o[0] for o in objects(e) if o[0] in (8, 9) and o[3] in YARD_GFX)


def colours(e):
    """Sprite palette banks 10 and 11, as loaded (before the day/night tint)."""
    return bytes(e.r(e.sym['gPlttBufferPreDN'] + 2 * (0x100 + 10 * 16), 64))


def speed(e, what, want_yard):
    warp(e, 'MAP_ROUTE34', *SPOT); e.f(120)
    check('%s: yard shows %s' % (what, want_yard or 'nobody'), yard(e) == want_yard, str(objects(e)))
    e.shot(os.path.join(OUT, 'daycare_yard_%s%s.png' % (what.replace(' ', '_').replace(',', ''), SS_TAG)))
    return full_speed(e, what)


def full_speed(e, what):
    """Standing: every frame is a turn. Walking: as many turns as with an empty
    yard, give or take half a turn a step (a step costs a turn or two anywhere,
    and the parents gain Exp. on each one; neither is what this checks)."""
    global EMPTY_WALK
    still = turns(e)
    moving = sum(turns(e, FRAMES // 2, k) for k in WALK)
    e.f(30)
    check('%s: full speed standing' % what, still >= FRAMES - 2, '%d turns in %d frames' % (still, FRAMES))
    if EMPTY_WALK is None:
        EMPTY_WALK = moving
        check('%s: walks at the usual speed' % what, moving >= FRAMES * 9 // 10, '%d turns in %d frames' % (moving, FRAMES))
    else:
        check('%s: walks as fast as with an empty yard' % what, moving >= EMPTY_WALK - 8 and not busy(e),
              '%d turns in %d frames (empty yard %d)' % (moving, FRAMES, EMPTY_WALK))


EMPTY_WALK = None


def main():
    e = Emu()
    base(e)
    speed(e, 'nothing at the Day-Care', [])
    empty = colours(e)

    st = es.Stub(e)
    ditto = es.make_parent(st, 'SPECIES_DITTO', lambda m: True)
    pidgey = es.make_parent(st, 'SPECIES_PIDGEY', lambda m: m['iv'][2] != decode_mon(ditto)['iv'][2])
    script(e, '\tspecialvar VAR_RESULT, CrystalDaycareServicesReady')
    check('Day-Care takes the Ditto', es.deposit(e, ditto, 0))
    sb = e.r32('gSaveBlock1Ptr')
    off = bytes(e.r(sb, 0x3F00)).find(ditto[:80])
    st.daycare = sb + off
    check('Day-Care takes the Pidgey', es.deposit(e, pidgey, 1))
    e.w8(e.sym['gPlayerPartyCount'], 4)
    e.w(e.sym['gPlayerParty'] + 400, bytes(200))

    speed(e, 'both parents', [8, 9])
    both = colours(e)
    check('each parent has its own colours loaded', both[:32] != empty[:32] and both[32:] != empty[32:]
          and both[:32] != both[32:])

    st.reload()
    c = st.run(3, 60000)
    check('the Day-Care Man has an egg after walking', flag(e, 'FLAG_PENDING_DAYCARE_EGG'), '%d steps' % c[0])
    speed(e, 'egg waiting', [8, 9])
    warp(e, 'MAP_ROUTE34', *SPOT); e.f(120)
    check('the Day-Care Man stands outside', 7 in [o[0] for o in objects(e)], str(objects(e)))
    check('parents drawn in the same colours', colours(e) == both)

    # A menu and back: the field's objects are made again.
    warp(e, 'MAP_ROUTE34', *SPOT); e.f(120)
    run_script(e, '\tspecial ChoosePartyMon\n\twaitstate\n\treleaseall\n\tend\n')
    for _ in range(200):
        e.f(4)
        if e.cb2() != e.sym['CB2_Overworld']:
            break
    e.f(90)
    for _ in range(60):
        e.press('B', 2, 20)
        if not busy(e):
            break
    e.f(60)
    check('back from the party menu with the yard shown', not busy(e) and yard(e) == [8, 9], str(objects(e)))
    check('parents drawn in the same colours after the menu', colours(e) == both)
    full_speed(e, 'after a menu')

    warp(e, 'MAP_ROUTE34', *SPOT); e.f(120)
    check('save, reset, Continue beside the yard', save_reset_continue(e))
    check('yard shown after Continue', yard(e) == [8, 9], str(objects(e)))
    check('parents drawn in the same colours after Continue', colours(e) == both)
    e.shot(os.path.join(OUT, 'daycare_yard_after_continue%s.png' % SS_TAG))
    full_speed(e, 'after Continue')
    check('the egg is still waiting', flag(e, 'FLAG_PENDING_DAYCARE_EGG'))

    # The egg and one parent taken: only the other is in the yard, in its own colours.
    sb = e.r32('gSaveBlock1Ptr')
    script(e, '\tspecial GiveEggFromDaycare\n\tclearflag FLAG_PENDING_DAYCARE_EGG')
    check('took the egg', e.r8(e.sym['gPlayerPartyCount']) == 5)
    script(e, '\tsetvar VAR_0x8004, 0\n\tsetvar VAR_0x8006, 0\n\tspecialvar VAR_RESULT, TakePokemonFromDaycare', 60)
    check('took the Ditto back', e.r8(e.sym['gPlayerPartyCount']) == 6 and e.r32(sb + off) == 0)
    speed(e, 'one parent taken back', [9])
    check('the Pidgey keeps its colours', colours(e)[32:] == both[32:])

    print('FAILED: ' + ', '.join(bad) if bad else 'all OK')
    e.quit()
    sys.exit(1 if bad else 0)


if __name__ == '__main__':
    main()
