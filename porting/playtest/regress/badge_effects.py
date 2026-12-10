"""What the Storm and Mineral Badges do in battle, as in Crystal (and as every
walkthrough says): the Mineral Badge raises Defense, the Storm Badge boosts Fighting moves and
makes traded Pokémon obey up to level 70.

The badge flags are numbered in the order the gyms are met (Storm 5, Mineral
6); Crystal's own badge bits have Mineral before Storm, and Emerald's battle
code has its own order again, so these two are the ones that can go wrong.

One wild battle is saved at the action menu and replayed with different
badges. A replay from the same state draws the same random numbers, so any
difference in damage is the badge.

    python3 porting/playtest/regress/badge_effects.py
    EMU_HOST=hr VBAM_CORE=.deps/vbam/vbam_libretro.so python3 porting/playtest/regress/badge_effects.py
"""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(HERE))
from emu import *  # noqa: E402,F401
from battle import F_ACTION, F_MOVE  # noqa: E402
from kanto import const, _flag_addr  # noqa: E402
import field_moves as FM  # noqa: E402

fails = []
STORM, MINERAL = 'FLAG_BADGE05_GET', 'FLAG_BADGE06_GET'
STATE = OUT + '/badge_effects.ss'


def check(what, ok, got=''):
    print(('ok   ' if ok else 'FAIL ') + what + (' (%s)' % (got,) if got != '' else ''), flush=True)
    if not ok:
        fails.append(what)


def setflag(e, f, on):
    a, b = _flag_addr(e, f)
    v = e.r8(a)
    e.w8(a, v | 1 << b if on else v & ~(1 << b))


def ctl(e):
    return e.r32(e.sym['gBattlerControllerFuncs']) & ~1


def hp(e, battler):
    return e.r16(e.sym['gBattleMons'] + 0x58 * battler + 0x28)


SEEN = []


PIN = [None]


def fr(e, n, *keys):
    """Advance n frames. While PIN holds a seed the RNG is put back on it every frame, so
    every roll of the turn is the same in each replay however the frames fall (VBA-M does
    not replay a saved state frame for frame)."""
    if PIN[0] is None:
        e.f(n, *keys)
        return
    for _ in range(n):
        e.w32('gRngValue', PIN[0])
        e.f(1, *keys)


def to_menu(e, maxf=60 * 60):
    """Run until the action menu is up (or the battle is over). Battle messages go to SEEN."""
    ds = e.sym['gDisplayedStringBattle']
    for _ in range(maxf // 4):
        fr(e, 4)
        t = decode(e.r(ds, 120))
        if t.strip() and (not SEEN or SEEN[-1] != t):
            SEEN.append(t)
        if ctl(e) == F_ACTION:
            fr(e, 8)
            return True
        if e.cb2() == e.sym['CB2_Overworld'] and not e.r32('gBattleTypeFlags'):
            return False
        if ctl(e) != F_MOVE:
            fr(e, 2, 'A')
    return False


def crit():
    return any('critical' in t.lower() for t in SEEN)


def start(e, species, level, moves, enemy, enemy_level, traded=False, extra=''):
    """A wild battle at the action menu: our one Pokémon with `moves`, the foe knowing only Tackle."""
    FM.setup(e, moves, badges=[], species=species, level=level, extra=extra)
    if traded:                                   # someone else's Pokémon: our own ID changes after it was made
        sb2 = e.r32(e.sym['gSaveBlock2Ptr'])
        e.w8(sb2 + 0x0A, e.r8(sb2 + 0x0A) ^ 0x55)
    run_script(e, '\tsetwildbattle %s, %d, ITEM_NONE\n\tdowildbattle\n\treleaseall\n\tend\n' % (enemy, enemy_level))
    for _ in range(600):
        e.f(4)
        if ctl(e) == F_ACTION:
            break
        e.f(2, 'A')
    foe = e.sym['gBattleMons'] + 0x58
    for i in range(4):
        e.w16(foe + 0x0C + 2 * i, const('MOVE_TACKLE'))
        e.w8(foe + 0x24 + i, 35)
    e.f(8)
    return ctl(e) == F_ACTION


def turn(e, slot, badges):
    """Reload the saved menu, wear `badges`, use move `slot`. Returns (foe HP lost, our HP lost)."""
    e.ls(STATE)
    e.f(2)
    for f in (STORM, MINERAL):
        setflag(e, f, f in badges)
    foe0, me0 = hp(e, 1), hp(e, 0)
    e.w8('gActionSelectionCursor', 0)
    e.press('A')
    for _ in range(200):
        e.f(2)
        if ctl(e) == F_MOVE:
            break
    e.w8('gMoveSelectionCursor', slot)
    fr(e, 2, 'A')
    fr(e, 8)
    del SEEN[:]
    to_menu(e)
    return foe0 - hp(e, 1), me0 - hp(e, 0), crit()


def saved_turns(e, slot, need, want=5):
    """Play the same turn plain, with the Mineral Badge and with the Storm Badge, on `want`
    RNG seeds where the move lands and nobody scores a critical hit."""
    e.ss(STATE)
    out = []
    try:
        for k in range(24):
            PIN[0] = 0x1234567 + 0x9E3779B1 * k & 0xFFFFFFFF
            r = turn(e, slot, ())
            if need(r) and not r[2]:
                others = [turn(e, slot, (b,)) for b in (MINERAL, STORM)]
                if not any(o[2] for o in others):
                    out.append([r] + others)
                    if len(out) == want:
                        break
    finally:
        PIN[0] = None
        e.ls(STATE)
        e.f(2)
    return out


def compare(name, e, slot, i, boosted, same, lo, hi):
    """The median over the seeds decides: now and then a lagged frame moves one damage roll."""
    got = saved_turns(e, slot, lambda r: r[i] >= 16)
    if len(got) < 3:
        check(name + ': enough turns without a miss or a critical hit', False, got)
        return
    col = {'plain': 0, 'Mineral': 1, 'Storm': 2}
    ratio = sorted(g[col[boosted]][i] / g[0][i] for g in got)[len(got) // 2]
    still = sum(g[col[same]][i] == g[0][i] for g in got)
    check(name, lo <= ratio <= hi and still * 2 > len(got),
          '%s/plain %.3f, %s unchanged in %d of %d; %s' % (
              boosted, ratio, same, still, len(got),
              ' '.join('%d/%d/%d' % (g[0][i], g[1][i], g[2][i]) for g in got)))


def boosts(e):
    ok = start(e, 'SPECIES_MACHAMP', 40, ['MOVE_KARATE_CHOP', 'MOVE_SPLASH', 'MOVE_SUBMISSION'], 'SPECIES_SNORLAX', 60)
    check('a wild battle reaches the menu', ok)
    e.w16(e.sym['gBattleMons'] + 0x58 + 0x2E, 0)   # wild Snorlax may hold Leftovers: no healing between hits
    # Both Pokémon roll their own stats (nature, IVs), and at this size of hit the
    # whole-number steps of the boost (a Defense of 92 gains 11, not 11.5) and of the
    # damage moved the ratio from run to run, once past the limit below. The same
    # stats every run: Attack and Defense of ours, then of the foe.
    for battler, (attack, defense) in enumerate(((112, 80), (136, 88))):
        e.w16(e.sym['gBattleMons'] + 0x58 * battler + 0x02, attack)
        e.w16(e.sym['gBattleMons'] + 0x58 * battler + 0x04, defense)
    # Each side is measured on its own turn (we Splash while Tackle is measured); numbers
    # are plain/Mineral/Storm.
    compare('Mineral Badge raises Defense: the same Tackle hurts less', e, 1, 1, 'Mineral', 'Storm', 0.84, 0.93)
    compare('Storm Badge boosts Fighting moves by an eighth', e, 0, 0, 'Storm', 'Mineral', 1.06, 1.16)
    # Submission is not on Crystal's rebuilt damage path; the boost must reach it all the same.
    compare('Storm Badge boosts Submission too', e, 2, 0, 'Storm', 'Mineral', 1.06, 1.16)


def obedience(e):
    """A traded level 60 Pokémon with four badges: the Storm Badge is the one that makes it listen."""
    ok = start(e, 'SPECIES_STARMIE', 60, ['MOVE_SWIFT'], 'SPECIES_SNORLAX', 60, traded=True,
               extra=''.join('\tsetflag FLAG_BADGE0%d_GET\n' % b for b in (1, 2, 3, 4)))
    check('a wild battle with a traded Pokémon reaches the menu', ok)
    obeyed = {STORM: 0, MINERAL: 0}
    tries = 10
    for k in range(tries):
        e.ss(STATE)
        for badge in (STORM, MINERAL):
            obeyed[badge] += turn(e, 0, (badge,))[0] > 0
        e.ls(STATE)
        e.f(5 + 2 * k)
    check('with the Storm Badge a traded Lv.60 Pokémon always obeys (level 70)', obeyed[STORM] == tries, obeyed[STORM])
    check('with the Mineral Badge instead it still disobeys (level 50)', obeyed[MINERAL] < tries, obeyed[MINERAL])


def main():
    which = sys.argv[1:]
    e = Emu(save=OUT + '/badge_effects.sav')
    for scene in (boosts, obedience):
        if which and scene.__name__ not in which:
            continue
        print('== ' + scene.__name__, flush=True)
        try:
            scene(e)
        except Exception as ex:            # noqa: BLE001
            check('%s ran to its end' % scene.__name__, False, repr(ex))
    print('%d failed' % len(fails))
    sys.exit(1 if fails else 0)


if __name__ == '__main__':
    main()
