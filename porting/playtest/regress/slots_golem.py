"""Golem helps on the slot machine.

In Crystal the Golem that rolls in after two 7s line up pushes the last reel to
777 only when the machine was already set on sevens, and otherwise throws until
nothing lines up. Here he also lines up 777 on about one visit in two when the
machine was not set on sevens.

Plays the Goldenrod slot machine with real button presses. Whenever two 7s are
lined up before the last reel stops, the test picks Golem for the last reel (as
Slots_StopReel3 does on a roll of the dice) and checks that he throws, the reel
stops, the spin pays 300 coins or nothing, and the game asks to play again.
Golem must win every time the machine is set on sevens, and at least once in
twelve visits when it is not.

    python3 porting/playtest/regress/slots_golem.py
    EMU_HOST=hr VBAM_CORE=.deps/vbam/vbam_libretro.so python3 porting/playtest/regress/slots_golem.py
"""
import sys, os
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(HERE)); sys.path.insert(0, HERE)
from kanto import *

# struct CrystalSlotsState (include/crystal_slots_core.h)
REEL3_ACTION, MAIN, PHASE, BIAS, BET = 16, 36, 37, 38, 41
TWO_MATCH, TWO_SEVENS, MATCHED, UI, COINS, GOLEM = 42, 43, 44, 48, 54, 68
UI_BET = 1
NOT_DUE, DUE = 255, 0
bad = []


def check(what, ok, detail=''):
    print('%s %s %s' % ('ok  ' if ok else 'FAIL', what, detail), flush=True)
    if not ok:
        bad.append(what)


def core(e):
    return e.r32(e.sym['sCrystalSlotsClient'])


def wait(e, cond, maxf=3000, keys=()):
    for _ in range(maxf):
        if cond():
            return True
        e.f(1, *keys)
    return False


def spin(e, due, n):
    """One spin with Golem picked if two 7s line up. Returns None when they did
    not, else (won, throws)."""
    c = core(e)
    if not wait(e, lambda: e.r8(c + MAIN) == 1 and e.r8(c + UI) == UI_BET, 600):
        check('bet menu shown', False, 'main %d' % e.r8(c + MAIN)); return None
    before = e.r16(c + COINS)
    e.press('A', 2, 4)                                    # bet 3
    if not wait(e, lambda: e.r8(c + MAIN) == 3, 600):
        check('reels started', False); return None
    e.w8(c + BIAS, DUE)                                   # the machine aims the first two reels at 7s
    for stage in (5, 7):
        e.f(7 + n % 5)
        e.press('A', 2, 2)
        if not wait(e, lambda: e.r8(c + MAIN) == stage, 900):
            check('reel stopped (stage %d)' % stage, False); return None
    two = e.r8(c + TWO_MATCH) and e.r8(c + TWO_SEVENS)
    e.w8(c + BIAS, due)
    throws = 0
    if two:
        e.w8(c + REEL3_ACTION, 18)                        # REEL_ACTION_INIT_GOLEM
        e.w8(c + MAIN, 8)
        seen = False
        for _ in range(4000):
            e.f(1)
            a = e.r8(c + GOLEM)
            if a and not seen:
                throws = e.r8(c + GOLEM + 6) + 1          # the first throw is already counted off
                if n < 3:
                    e.f(40); e.shot(os.path.join(OUT, 'slots_golem_%d.png' % n))
            seen = seen or a
            if e.r8(c + MAIN) >= 12:
                break
    else:
        e.press('A', 2, 2)
    if not wait(e, lambda: e.r8(c + MAIN) == 17, 4000):
        check('spin %d finished' % n, False, 'main %d reel 3 action %d' % (e.r8(c + MAIN), e.r8(c + REEL3_ACTION)))
        return None
    matched = e.r8(c + MATCHED)
    after = e.r16(c + COINS)
    if due == DUE and matched == 0:
        e.w8(c + BIAS, NOT_DUE)                           # as after a paid 777; the test sets it each spin anyway
    e.press('A', 2, 10)                                   # "Play again?"
    wait(e, lambda: e.r8(c + PHASE) == 1, 300)
    e.press('A', 2, 4)                                    # YES
    if not two:
        return None
    won = matched == 0
    check('spin %d: Golem threw %d, %s' % (n, throws, '777' if won else 'no line'),
          throws >= 1 and matched in (0, 255) and after == before - 3 + (300 if won else 0),
          'matched %d coins %d -> %d' % (matched, before, after))
    return won, throws


def main():
    sav = os.path.join(OUT, 'slots_golem.sav')
    if os.path.exists(sav):
        os.remove(sav)
    e = Emu(save=sav)
    base(e)
    script(e, '\taddcoins 500\n\tadditem ITEM_COIN_CASE', 60)
    run_script(e, '\tsetvar VAR_0x8004, 0\n\tspecial Crystal_PlaySlotMachine\n\twaitstate')
    if not wait(e, lambda: core(e) != 0 and e.r8(core(e) + UI) == UI_BET, 1200):
        check('slot machine opened', False)
        sys.exit(1)
    check('slot machine opened', True)

    results = {NOT_DUE: [], DUE: []}
    n = 0
    for due, want in ((DUE, 2), (NOT_DUE, 12)):
        tries = 0
        while len(results[due]) < want and tries < 80 and not bad:
            r = spin(e, due, n)
            n += 1; tries += 1
            if r:
                results[due].append(r)
    wins = sum(1 for w, _ in results[NOT_DUE] if w)
    check('Golem came in %d times with sevens set' % len(results[DUE]), len(results[DUE]) == 2)
    check('Golem lined up 777 every time sevens were set', all(w for w, _ in results[DUE]))
    check('Golem came in %d times with sevens not set' % len(results[NOT_DUE]), len(results[NOT_DUE]) == 12)
    check('Golem lined up 777 on %d of those visits (at least one wanted)' % wins, wins >= 1)
    e.quit()
    print('FAILED: %s' % bad if bad else 'slots_golem: all ok')
    sys.exit(1 if bad else 0)


if __name__ == '__main__':
    main()
