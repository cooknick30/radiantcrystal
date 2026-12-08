"""The Pokémon League on FireRed's floor plans, end to end: in from the Indigo
Plateau Center, each Elite Four room (the walk in, the entry shut behind, the
door ahead shut until its master is beaten, then open), Lance's corridor and
arena (the walk up to him from anywhere on the line, the battle, Mary and
Oak, the walk out behind Lance), the Hall of Fame up to the credits, and
save + Continue inside a shut room.
Screenshots go to out/regress/<emu>/league/.
Exit status 1 on any failure.

    python3 porting/playtest/regress/league.py
    EMU_HOST=hr VBAM_CORE=.deps/vbam/vbam_libretro.so python3 porting/playtest/regress/league.py
"""
import glob
import json
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(HERE))
from emu import *  # noqa: E402,F401
from enc import warp  # noqa: E402
from kanto import (objects, base, pos, map_name, goto, talk, talk_to, wait_idle, busy, script, flag, walk)  # noqa: E402
import endgame as EG  # noqa: E402

EMU = 'vbam' if os.environ.get('EMU_HOST') == 'hr' else 'mgba'
SHOTS = os.path.join(OUT, 'regress', EMU, 'league')
os.makedirs(SHOTS, exist_ok=True)
fails = []
ROOMS = [('MAP_WILLS_ROOM', 'FLAG_BEAT_ELITE_4_WILL', 'TRAINER_WILL'),
         ('MAP_KOGAS_ROOM', 'FLAG_BEAT_ELITE_4_KOGA', 'TRAINER_KOGA'),
         ('MAP_BRUNOS_ROOM', 'FLAG_BEAT_ELITE_4_BRUNO', 'TRAINER_BRUNO'),
         ('MAP_KARENS_ROOM', 'FLAG_BEAT_ELITE_4_KAREN', 'TRAINER_KAREN')]
MAPS = {}
for _f in sorted(glob.glob(ROMDIR + '/data/maps/*/map.json')):
    _m = json.load(open(_f))
    MAPS[_m['id']] = _m


def check(what, ok, got=''):
    print(('ok   ' if ok else 'FAIL ') + what + (' (%s)' % (got,) if got else ''), flush=True)
    if not ok:
        fails.append(what)


def where(e):
    return map_name(e), pos(e)


def shot(e, name):
    e.shot(os.path.join(SHOTS, name + '.png'))


def push(e, d, frames=30):
    e.f(frames, d)
    wait_idle(e, 900)
    e.f(20)


def heal(e):
    script(e, '\tspecial HealPlayerParty\n\treleaseall\n\tend\n')


def settle(e, frames=1200):
    """Let a scene that walks the player finish."""
    last, still = None, 0
    for _ in range(frames // 10):
        e.f(10)
        now = (where(e), busy(e))
        still = still + 1 if now == last and not busy(e) else 0
        last = now
        if still >= 6:
            return


def elite(e, mapc, beat, save=False):
    name = MAPS[mapc]['name']
    settle(e)
    check('%s: walked in to (6,8)' % name, where(e) == (mapc, (6, 8)) and not busy(e), where(e))
    shot(e, name + '_in')
    goto(e, 6, 10)
    push(e, 'DOWN')
    check('%s: the entry is shut behind' % name, where(e) == (mapc, (6, 10)), where(e))
    goto(e, 6, 3)
    push(e, 'UP')
    check('%s: the door ahead is shut' % name, where(e) == (mapc, (6, 3)), where(e))
    if save:
        goto(e, 4, 7)
        ok = EG.save_and_continue(e)
        check('%s: save + continue inside' % name, ok and where(e) == (mapc, (4, 7)), where(e))
        goto(e, 6, 10)
        push(e, 'DOWN')
        goto(e, 6, 3)
        push(e, 'UP')
        check('%s: after continue: still shut in' % name, where(e) == (mapc, (6, 3)), where(e))
    heal(e)
    texts = talk_to(e, 1)
    check('%s: the battle is won' % name, flag(e, beat) and any('<BATTLE outcome=1>' in t for t in texts) and not busy(e),
          texts[:1])
    shot(e, name + '_open')
    goto(e, 6, 3)
    for _ in range(3):
        push(e, 'UP')
        if map_name(e) != mapc:
            break
    want = MAPS[mapc]['warp_events'][-1]['dest_map']
    check('%s: the open door leads to %s' % (name, want), map_name(e) == want, where(e))


def lance(e):
    C = 'MAP_LANCES_ROOM'
    settle(e, 3000)
    check('Lance: walked through the corridor into the arena', where(e) == (C, (6, 11)) and not busy(e), where(e))
    shot(e, 'lance_in')
    goto(e, 6, 13)
    push(e, 'DOWN')
    check('Lance: the arena\'s door is shut behind', where(e) == (C, (6, 13)), where(e))
    state = OUT + '/league_lance_%s.ss' % EMU
    heal(e)
    e.ss(state)
    for x in (1, 4, 5, 6, 9, 11):       # the line, from each side and the middle
        e.ls(state); e.f(2)
        goto(e, x, 11) if x not in (1, 11) else goto(e, x, 13)
        if x in (1, 11):
            walk(e, 'UP', 2, stop_on_script=False)
        walk(e, 'UP', 1, stop_on_script=False)
        for _ in range(200):
            e.f(4)
            if pos(e) == (5, 8) and e.r8(e.sym['gStringVar4']) != 0xFF:
                break
        e.f(30)
        check('Lance: crossing the line at x=%d walks the player to his side' % x, where(e) == (C, (5, 8)) and busy(e),
              where(e))
    seen = []

    def log(line):
        who = {o[0]: o[1:3] for o in objects(e)}
        seen.append((line.strip()[:40], pos(e), map_name(e), who))
    texts = talk(e, press=False, log=log, maxf=60 * 60 * 6)
    shot(e, 'lance_after')
    check('Lance: the battle is won', flag(e, 'FLAG_BEAT_CHAMPION_LANCE') and any('<BATTLE outcome=1>' in t for t in texts))
    arena = [s for s in seen if s[2] == C]
    hall = [s for s in seen if s[2] == 'MAP_HALL_OF_FAME']
    # the last lines in the arena: Oak below the player, Mary on his left, Lance above him
    late = [s for s in arena if 2 in s[3] and 3 in s[3]]
    check('Lance: Mary and Oak come in', bool(late), [s[0] for s in arena][-6:])
    if late:
        who = late[-1][3]
        check('Lance: Oak below the player, Mary beside him', who.get(3) == (5, 9) and who.get(2) in ((4, 8), (4, 9), (4, 7), (6, 7)),
              (late[-1][1], who))
    check('Hall of Fame: reached behind Lance', bool(hall), [s[0] for s in seen][-4:])
    if hall:
        who = hall[0][3]
        check('Hall of Fame: Lance beside the player in front of the machine', hall[0][1] == (5, 5) and who.get(1) == (6, 5),
              (hall[0][1], who))
    credits = {e.sym[n] for n in ('CB2_StartCreditsSequence', 'CB2_RunCreditsSequence', 'CB2_CrystalCredits') if n in e.sym}
    # (talk() may have pressed on through the credits and Continue: then the player is home)
    got = map_name(e).startswith('MAP_NEW_BARK_TOWN')
    for i in range(0 if got else 900):
        if e.cb2() in credits:
            got = True
            break
        if map_name(e) == 'MAP_HALL_OF_FAME' and i == 5:
            shot(e, 'hall_of_fame')
        e.press('A', 2, 8) if busy(e) or e.cb2() != e.sym['CB2_Overworld'] else e.f(10)
    if not got:
        shot(e, 'no_credits')
        print('     cb2', [n for n, v in e.sym.items() if v & ~1 == e.cb2() & ~1][:3], where(e))
    check('Hall of Fame: the record leads into the credits', got)


def main():
    e = Emu(save=OUT + '/league_save.sav')
    base(e)
    body = ''.join('\tcleartrainerflag %s\n\tclearflag %s\n' % (t, f) for _, f, t in ROOMS)
    body += ('\tcleartrainerflag TRAINER_CHAMPION_LANCE\n\tclearflag FLAG_BEAT_CHAMPION_LANCE\n'
             '\tsetflag FLAG_LANCES_ROOM_OAK_AND_MARY\n\tsetvar VAR_SCENE_HALL_OF_FAME, SCENE_HALLOFFAME_ENTER\n')
    script(e, body + '\treleaseall\n\tend\n')
    first = MAPS['MAP_WILLS_ROOM']['warp_events'][0]
    door = MAPS[first['dest_map']]['warp_events'][int(first['dest_warp_id'])]
    warp(e, first['dest_map'], door['x'], door['y'] + 1)
    push(e, 'UP')
    check('in from the Indigo Plateau Center', map_name(e) == 'MAP_WILLS_ROOM', where(e))
    for i, (mapc, beat, _) in enumerate(ROOMS):
        elite(e, mapc, beat, save=i == 1)
    lance(e)
    e.quit()
    print('%d failures' % len(fails))
    sys.exit(1 if fails else 0)


if __name__ == '__main__':
    main()
