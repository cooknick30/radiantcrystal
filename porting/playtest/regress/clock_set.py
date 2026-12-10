"""The player can move the clock from the Pokegear's clock card.

The game's clock is the cartridge clock (the device's real time on an
emulator) minus an offset kept in the save, so fast forward does not move it;
this checks that too on VBA-M, whose clock is the host's. START on the clock
card lets the player set the weekday, hour and minute:

  * START enters the setting mode; LEFT/RIGHT pick the part, UP/DOWN change it
    and each wraps on its own; cards cannot be switched meanwhile; A, B or
    START leave the mode without leaving the Pokegear
  * the day count does not move (no day passes, daily events are untouched),
    and a Bug-Catching Contest keeps the minutes it had left
  * the new time is what the field sees, and it is still there after save,
    reset and Continue
  * on VBA-M: a few game-minutes of frames run at full speed move the clock
    by the real seconds that passed, not by the frames

    python3 porting/playtest/regress/clock_set.py
    EMU_HOST=hr VBAM_CORE=.deps/vbam/vbam_libretro.so python3 porting/playtest/regress/clock_set.py

Screenshots go to out/regress/<emu>/clock_set/.
"""
import sys, os, struct, time
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(HERE)); sys.path.insert(0, HERE)
from kanto import *
from midgame_saves import save_reset_continue

EMU = os.environ.get('EMU_HOST', 'mgba')
SHOTS = os.path.join(OUT, 'regress', EMU, 'clock_set')
os.makedirs(SHOTS, exist_ok=True)
PG_CARD, PG_CAN_SWITCH = 0x1A, 0x1B     # sPokegearStruct
bad = []


def check(what, ok, detail=''):
    print('%s %s %s' % ('ok  ' if ok else 'FAIL', what, detail), flush=True)
    if not ok:
        bad.append(what)


def clock(e):
    """(days, hours, minutes, seconds, weekday) as the game last read it."""
    return struct.unpack('<hbbbb', e.r(e.sym['gLocalTime'], 6))


def mins(t):
    return t[1] * 60 + t[2]


def near(t, hours, minutes, slack=2):
    """The clock keeps running while the test presses buttons."""
    d = (mins(t) - (hours * 60 + minutes)) % 1440
    return d <= slack


def setting(e):
    return not e.r8(e.sym['sPokegearStruct'] + PG_CAN_SWITCH)


def in_pokegear(e):
    return e.cb2() == e.sym['CB2_Pokegear']


def main():
    e = Emu()
    base(e)
    pg = e.sym['sPokegearStruct']
    script(e, '\tgettime\n\tdotimebasedevents\n\treleaseall\n\tend\n')
    days0 = var(e, 'VAR_DAYS')
    check('day count follows the clock', days0 == clock(e)[0] & 0xFFFF, '%d, %s' % (days0, clock(e)))

    if EMU == 'hr':
        # Fast forward: 6 game-minutes of frames, as fast as the host runs them.
        script(e, '\tgettime\n\treleaseall\n\tend\n')
        a, t0 = clock(e), time.time()
        e.f(60 * 360)
        script(e, '\tgettime\n\treleaseall\n\tend\n')
        b, real = clock(e), time.time() - t0
        moved = ((b[0] - a[0]) * 86400 + (mins(b) - mins(a)) * 60 + b[3] - a[3])
        check('fast forward does not move the clock', abs(moved - real) <= 3 and real < 300,
              '360 s of frames in %.0f real s moved the clock %d s' % (real, moved))

    open_pokegear(e)
    check('Pokegear opens on the clock card', in_pokegear(e) and e.r8(pg + PG_CARD) == 0)
    e.shot(os.path.join(SHOTS, 'clock_card.png'))
    t = clock(e)

    e.press('START', 2, 20)
    check('START starts setting the clock', setting(e) and e.r8(pg + PG_CARD) == 0)
    e.shot(os.path.join(SHOTS, 'set_day.png'))

    # weekday: all the way round, then one on
    for i in range(7):
        e.press('UP', 2, 10)
    n = clock(e)
    check('seven days up is the same weekday', n[4] == t[4] and n[0] == t[0], '%s -> %s' % (t, n))
    e.press('UP', 2, 10)
    n = clock(e)
    check('UP moves the weekday on', n[4] == (t[4] + 1) % 7 and n[0] == t[0] and near(n, t[1], t[2]), '%s -> %s' % (t, n))
    e.press('DOWN', 2, 10); e.press('DOWN', 2, 10)
    n = clock(e)
    check('DOWN moves the weekday back', n[4] == (t[4] - 1) % 7 and n[0] == t[0], '%s -> %s' % (t, n))
    wantday = n[4]

    e.press('LEFT', 2, 10)
    check('LEFT at the first part stays', setting(e) and e.r8(pg + PG_CARD) == 0)
    e.press('RIGHT', 2, 10)
    e.shot(os.path.join(SHOTS, 'set_hour.png'))
    t = clock(e)
    up = (30 - t[1]) % 24 or 24            # ends on 6 o'clock, past midnight on the way
    for i in range(up):
        e.press('UP', 2, 10)
    n = clock(e)
    check('UP moves the hour and wraps at 24', n[1] == 6 and n[0] == t[0] and n[4] == wantday and near(n, 6, t[2]), '%s -> %s' % (t, n))
    for i in range(8):
        e.press('DOWN', 2, 10)
    n = clock(e)
    check('DOWN moves the hour back past midnight', n[1] == 22 and n[0] == t[0] and n[4] == wantday, '%s -> %s' % (t, n))

    e.press('RIGHT', 2, 10)
    e.shot(os.path.join(SHOTS, 'set_minute.png'))
    e.press('RIGHT', 2, 10)
    check('RIGHT at the last part stays', setting(e) and e.r8(pg + PG_CARD) == 0)
    t = clock(e)
    for i in range(t[2] + 3):
        e.press('DOWN', 2, 10)
    n = clock(e)
    check('DOWN moves the minute and wraps at 60', near(n, 22, 57, 1) and n[1] == 22 and n[0] == t[0] and n[4] == wantday, '%s -> %s' % (t, n))
    for i in range(8):
        e.press('UP', 2, 10)
    n = clock(e)
    check('UP moves the minute past the hour, hour kept', near(n, 22, 5, 1) and n[0] == t[0], '%s -> %s' % (t, n))

    # A contest that began 5 minutes ago still has 15 minutes after the clock moves.
    now = n[0] * 86400 + n[1] * 3600 + n[2] * 60 + n[3]
    e.w32(e.sym['gBugCatchingContestStartSeconds'], (now - 300) & 0xFFFFFFFF)
    e.press('LEFT', 2, 10)
    for i in range(5):
        e.press('UP', 2, 10)               # 22 -> 3 o'clock
    n = clock(e)
    now = n[0] * 86400 + n[1] * 3600 + n[2] * 60 + n[3]
    gone = (now - e.r32(e.sym['gBugCatchingContestStartSeconds'])) & 0xFFFFFFFF
    check('a Bug-Catching Contest keeps its minutes', 295 <= gone <= 330, '%d s gone' % gone)
    check('hour set to 3', n[1] == 3 and n[0] == t[0] and n[4] == wantday, str(n))

    e.press('SELECT', 2, 40)
    check('cards cannot be switched while setting', e.r8(pg + PG_CARD) == 0 and in_pokegear(e))
    e.press('B', 2, 20)
    check('B ends the setting, Pokegear stays open', not setting(e) and in_pokegear(e))
    e.shot(os.path.join(SHOTS, 'after.png'))
    e.press('START', 2, 20)
    e.press('A', 2, 20)
    check('A ends the setting too', not setting(e) and in_pokegear(e))
    sb2 = e.r32('gSaveBlock2Ptr')
    mode = e.r8(sb2 + 0x15) & 0x10
    e.press('A', 2, 20)
    check('A still switches 12/24 hours', e.r8(sb2 + 0x15) & 0x10 != mode)
    e.press('A', 2, 20)
    check('and back', e.r8(sb2 + 0x15) & 0x10 == mode)
    e.press('SELECT', 2, 60)
    check('SELECT switches cards again', e.r8(pg + PG_CARD) != 0, 'card %d' % e.r8(pg + PG_CARD))
    close_pokegear(e)
    wait_idle(e)
    check('back on the field', e.cb2() == e.sym['CB2_Overworld'])

    for d in ('UP', 'LEFT', 'DOWN', 'RIGHT'):
        step(e, d)
    script(e, '\tgettime\n\tdotimebasedevents\n\treleaseall\n\tend\n')
    f = clock(e)
    check('the field sees the new time', f[1] == 3 and f[4] == wantday and near(f, 3, n[2], 3), str(f))
    check('no day passed', var(e, 'VAR_DAYS') == days0 and f[0] == t[0], 'VAR_DAYS %d -> %d' % (days0, var(e, 'VAR_DAYS')))
    e.shot(os.path.join(SHOTS, 'field_night.png'))

    check('save, reset, Continue', save_reset_continue(e))
    script(e, '\tgettime\n\treleaseall\n\tend\n')
    s = clock(e)
    check('the set time is kept in the save', s[1] == 3 and s[4] == wantday and near(s, 3, n[2], 10) and s[0] == t[0], str(s))
    check('still no day passed', var(e, 'VAR_DAYS') == days0, str(var(e, 'VAR_DAYS')))
    open_pokegear(e)
    check('Pokegear opens after Continue', in_pokegear(e))
    e.shot(os.path.join(SHOTS, 'after_continue.png'))
    e.quit()

    print('\n%d failed' % len(bad) if bad else '\nall ok')
    return 1 if bad else 0


if __name__ == '__main__':
    sys.exit(main())
