"""The Battle Tower on Emerald's rooms (emerald_battle_tower.py).

Lobby: in by the door onto the mat, every bystander, the rules board (read,
and solid), save + continue, out by the mat.
A challenge at L:100 (the far battle room): the receptionist leads the player
to the door behind her, the elevator, the corridor, the far door (drawn
open); in the room the player, the opponent and the receptionist stand where
the room's scenes put them; one win, the session is saved and ended (the game
resets), CONTINUE picks the challenge up at the lobby's receptionist, a second
win, the challenge is given up: back in front of the receptionist.
A challenge at L:10 (the near battle room), all seven wins: the prize, back
in front of the receptionist.
(The opponents are weakened in memory: what is tested is the rooms.)
Screenshots go to out/regress/<emu>/battle_tower/.
Exit status 1 on any failure.

    python3 porting/playtest/regress/battle_tower.py
    EMU_HOST=hr VBAM_CORE=.deps/vbam/vbam_libretro.so python3 porting/playtest/regress/battle_tower.py
"""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(HERE))
sys.path.insert(0, HERE)
from emu import *  # noqa: E402,F401
from kanto import (objects, base, pos, map_name, goto, talk_to, busy, script, face, tasks, yesno_open, multichoice_open,
                   BATTLE_CB2, has_item)  # noqa: E402
from battle import run_battle, best_move  # noqa: E402
import endgame as EG  # noqa: E402
import lab as L  # noqa: E402
from lab import check, where, MAPS, enter, leave  # noqa: E402

SHOTS = os.path.join(OUT, 'regress', L.EMU, 'battle_tower')
os.makedirs(SHOTS, exist_ok=True)
LOBBY, LIFT, HALL, ROOM = ('MAP_BATTLE_TOWER_1F', 'MAP_BATTLE_TOWER_ELEVATOR', 'MAP_BATTLE_TOWER_HALLWAY',
                           'MAP_BATTLE_TOWER_BATTLE_ROOM')
DESK = (6, 6)           # in front of the receptionist
NEAR, FAR = 12, 15      # the corridor's two battle room doors


def weak(e, turn):
    """Pick a move as usual; first the opponent is left with 1 HP, no
    strength and no type that a move would not touch, and the player's
    Pokémon is healed and made the faster one."""
    mons = e.sym['gBattleMons']
    e.w16(mons + 0x58 + 0x28, 1)
    e.w16(mons + 0x58 + 0x21, 0)        # TYPE_NORMAL, twice
    e.w16(mons + 0x58 + 0x02, 1)        # no Attack, no Sp. Atk
    e.w16(mons + 0x58 + 0x08, 1)
    e.w16(mons + 0x06, 999)             # and the player's moves first
    e.w16(mons + 0x28, e.r16(mons + 0x2C))
    return best_move(e, turn)


class Seen:
    """Where the player and the people stood, frame by frame."""

    def __init__(self):
        self.at = []

    def look(self, e):
        if e.cb2() != e.sym['CB2_Overworld']:
            return
        now = (map_name(e), pos(e), frozenset((o[0], o[1], o[2]) for o in objects(e) if o[0] != 0xFF))
        if not self.at or self.at[-1] != now:
            self.at.append(now)

    def has(self, mapc, player, **people):
        """Was the player on this square of the map, with these people (local id -> square) on theirs?"""
        want = {(int(k[1:]), x, y) for k, (x, y) in people.items()}
        return any(m == mapc and p == player and want <= who for m, p, who in self.at)

    def maps(self):
        out = []
        for m, _, _ in self.at:
            if not out or out[-1] != m:
                out.append(m)
        return out


def drive(e, seen, answers, level=None, maxf=60 * 60 * 12, shots=None, choices=()):
    """Follow the scripts from here: yes/no boxes take `answers` in turn, the
    first menu entry is chosen (or the entries `choices` name in turn, from
    0), the level list takes `level` (1..10), battles are won. Returns the
    texts, when the player is free again or right after the last answer is
    given."""
    answers = list(answers)
    choices = list(choices)
    texts, last, fr, idle, asked = [], None, 0, 0, None
    sv4 = e.sym['gStringVar4']
    level_task = e.sym['Task_BattleTowerLevelMenu'] & ~1
    shots = dict(shots or {})
    while fr < maxf:
        seen.look(e)
        s = decode(e.r(sv4, 400))
        if s != last:
            last, asked = s, None
            if s.strip():
                texts.append(s)
        for name, when in list(shots.items()):
            if when(e):
                e.shot(os.path.join(SHOTS, name + '.png'))
                del shots[name]
        if e.cb2() in BATTLE_CB2(e):
            out = run_battle(e, movepick=weak, log=print if os.environ.get('BT_LOG') else (lambda *_: None))
            texts.append('<BATTLE outcome=%s>' % out)
            if out is None:
                raise RuntimeError('battle did not finish')
            continue
        if yesno_open(e) and last.startswith('Would you like to hear about'):
            e.f(10)             # (asked once only: not one of the answers)
            e.press('DOWN', 2, 6)
            e.press('A', 2, 10)
            fr += 20
            continue
        if yesno_open(e):
            if not answers:
                raise RuntimeError('a yes/no box nobody expected: %r' % texts[-1:])
            a = answers.pop(0)
            e.f(10)
            if not a:
                e.press('DOWN', 2, 6)
            e.press('A', 2, 10)
            fr += 20
            if not answers:
                return texts
            continue
        if multichoice_open(e):
            e.f(10)
            for _ in range(choices.pop(0) if choices else 0):
                e.press('DOWN', 2, 6)
            e.press('A', 2, 10)
            fr += 20
            continue
        if level_task in tasks(e):
            e.f(10)
            for _ in range(10):
                e.press('UP', 2, 6)
            for _ in range(level - 1):
                e.press('DOWN', 2, 6)
            e.shot(os.path.join(SHOTS, 'level_%d.png' % level))
            e.press('A', 2, 10)
            asked = last
            continue
        if last.startswith('What level') and asked != last:
            e.f(4)          # the level list is about to open: no A that would take its first line
            fr += 4
            continue
        if not busy(e):
            idle += 1
            if idle > 12:
                break
            e.f(4)
        else:
            idle = 0
            e.f(4, 'A') if fr % 16 == 0 else e.f(4)
        fr += 4
    return texts


def party(e, mons):
    pp = e.sym['gPlayerParty']
    for i in range(6):
        e.w(pp + 100 * i, bytes(100))
    e.w8(e.sym['gPlayerPartyCount'], 0)
    script(e, ''.join('\tgivemon %s, %d, ITEM_NONE\n' % m for m in mons) + '\treleaseall\n\tend\n')


def metatile(e, x, y):
    """The metatile drawn on a square of the map as it stands now."""
    w = e.r32(e.sym['gBackupMapLayout'])
    return e.r16(e.r32(e.sym['gBackupMapLayout'] + 8) + 2 * ((y + 7) * w + x + 7)) & 0x3FF


def lobby(e):
    enter(e, LOBBY)
    w = MAPS[LOBBY]['warp_events'][0]
    check('lobby: in by the door, onto the mat', where(e) == (LOBBY, (w['x'], w['y'])) and not busy(e), where(e))
    e.shot(os.path.join(SHOTS, 'lobby.png'))
    for lid, o in enumerate(MAPS[LOBBY]['object_events'], 1):
        if lid == 1:
            continue
        texts = []
        for _ in range(8):          # (somebody who walks about can step away as the player turns to him)
            try:
                texts = talk_to(e, lid)
            except RuntimeError:
                pass
            if texts:
                break
            e.f(30)
        check('lobby: walk to object %d (%s) and talk' % (lid, o['script']), bool(texts) and not busy(e), texts[:1])
    L.signs(e, LOBBY)
    goto(e, 20, 7)
    ok = EG.save_and_continue(e)
    check('lobby: save + continue', ok and where(e) == (LOBBY, (20, 7)), where(e))
    for x, y in ((10, 2), (14, 2), (18, 2)):       # the three passages nobody stands in: their doors stay shut
        goto(e, x, y)
        L.push(e, 'UP')
        check('lobby: the door above (%d,%d) is shut' % (x, y), where(e) == (LOBBY, (x, y)), where(e))
    leave(e, LOBBY)
    enter(e, LOBBY)


def walk_in(e, seen, door, tag, first):
    """From the receptionist to the battle room, the first opponent in."""
    name = 'the %s room' % tag
    check('%s: the receptionist leads to the door behind her' % name, seen.has(LOBBY, (6, 2)) and
          seen.maps()[:4] == [LOBBY, LIFT, HALL, ROOM], seen.maps())
    if first:
        check('%s: she stood behind the desk' % name, seen.has(LOBBY, DESK, _1=(6, 5)))
    check('%s: the elevator: both step in and turn round' % name, seen.has(LIFT, (1, 6), _1=(1, 5)) and
          seen.has(LIFT, (1, 4), _1=(2, 4)))
    check('%s: the elevator: out by the mat' % name, seen.has(LIFT, (2, 5), _1=(2, 6)) and seen.has(LIFT, (2, 6)))
    check('%s: the corridor: out of the elevator\'s door' % name, seen.has(HALL, (8, 2), _1=(9, 2)))
    check('%s: the corridor: to door %d' % (name, door), seen.has(HALL, (door, 2), _1=(door + 1, 2)) and
          seen.has(HALL, (door, 1)))
    check('%s: the player walks in, the opponent comes down to him' % name, seen.has(ROOM, (4, 8), _2=(1, 7)) and
          seen.has(ROOM, (4, 5), _1=(5, 1), _2=(1, 7)) and seen.has(ROOM, (4, 5), _1=(5, 5), _2=(1, 7)))


def challenge_far(e):
    """L:100, the far door; one win, save and end, continue, one win, give up."""
    party(e, [('SPECIES_TYPHLOSION', 100), ('SPECIES_FERALIGATR', 100), ('SPECIES_TYRANITAR', 100)])
    goto(e, *DESK)
    face(e, 'UP')
    seen = Seen()
    e.press('A')
    # save before entering: yes; next opponent: no; save and end: yes
    hall_shot = {'corridor_far': lambda e: map_name(e) == HALL and pos(e) == (FAR, 2),
                 'room': lambda e: map_name(e) == ROOM and pos(e) == (4, 5) and
                 any(o[0] == 1 and (o[1], o[2]) == (5, 5) for o in objects(e)),
                 'elevator': lambda e: map_name(e) == LIFT and pos(e) == (1, 4)}
    door = {}

    def note(e):
        if map_name(e) == HALL and pos(e) == (FAR, 2) and not door:
            door.update(far=(metatile(e, FAR, 0), metatile(e, FAR, 1)), near=(metatile(e, NEAR, 0), metatile(e, NEAR, 1)))
        return False
    hall_shot['_note'] = note
    texts = drive(e, seen, [True, False, True], level=10, shots=hall_shot)
    walk_in(e, seen, FAR, 'far', True)
    check('the far room: its door is drawn open, the near one shut', door.get('far') == (0x280, 0x281) and
          door.get('near') not in (None, (0x280, 0x281)), door)
    check('the far room: the first battle is won', '<BATTLE outcome=1>' in texts, [t for t in texts if 'BATTLE' in t])
    check('the far room: the opponent leaves, the receptionist walks up to the player',
          seen.has(ROOM, (4, 5), _1=(5, 2), _2=(1, 7)) and seen.has(ROOM, (4, 5), _2=(4, 6)))
    # the game saved and reset: CONTINUE
    met = set()
    for i in range(400):
        e.f(20)
        met.add(e.cb2())
        if e.cb2() == e.sym['CB2_Overworld'] and e.sym['CB2_MainMenu'] in met:
            break
        e.press('A' if i % 4 else 'START')
    e.f(30)
    check('a session saved and ended: CONTINUE in front of the receptionist', e.sym['CB2_MainMenu'] in met and
          where(e) == (LOBBY, DESK), where(e))
    seen = Seen()
    # next opponent: no; save and end: no; give the challenge up: yes
    texts = drive(e, seen, [False, False, True])
    check('the session goes on: "we\'ve been waiting", then the same way up', seen.maps()[:4] == [LOBBY, LIFT, HALL, ROOM]
          and seen.has(HALL, (FAR, 1)) and seen.has(ROOM, (4, 5), _1=(5, 5)), seen.maps())
    check('the session goes on: the second battle is won', '<BATTLE outcome=1>' in texts)
    seen = Seen()
    texts = drive(e, seen, [])
    check('the challenge given up: back in front of the receptionist, free', where(e) == (LOBBY, DESK) and not busy(e),
          (where(e), texts[-1:]))


def challenge_near(e):
    """L:10, the near door, all seven."""
    party(e, [('SPECIES_CYNDAQUIL', 10), ('SPECIES_TOTODILE', 10), ('SPECIES_CHIKORITA', 10)])
    goto(e, *DESK)
    face(e, 'UP')
    seen = Seen()
    door = {}

    def note(e):
        if map_name(e) == HALL and pos(e) == (NEAR, 2) and not door:
            door.update(far=(metatile(e, FAR, 0), metatile(e, FAR, 1)), near=(metatile(e, NEAR, 0), metatile(e, NEAR, 1)))
            e.shot(os.path.join(SHOTS, 'corridor_near.png'))
        return False
    e.press('A')
    # save before entering: yes; next opponent: yes, six times
    texts = drive(e, seen, [True] + [True] * 6 + [None], level=1, shots={'_note': note})
    walk_in(e, seen, NEAR, 'near', False)
    check('the near room: its door is drawn open, the far one shut', door.get('near') == (0x280, 0x281) and
          door.get('far') not in (None, (0x280, 0x281)), door)
    wins = sum(t == '<BATTLE outcome=1>' for t in texts)
    check('the near room: seven wins', wins == 7, wins)
    check('the near room: between battles the receptionist goes back to her corner',
          seen.has(ROOM, (4, 5), _2=(4, 6)) and seen.has(ROOM, (4, 5), _1=(5, 5), _2=(1, 7)))
    check('all seven beaten: back in front of the receptionist with the prize, free', where(e) == (LOBBY, DESK) and
          not busy(e) and any('got five' in t.lower() or 'five' in t.lower() for t in texts[-4:]), (where(e), texts[-2:]))
    leave(e, LOBBY)


def main():
    e = Emu(save=OUT + '/battle_tower_save.sav')
    base(e)
    only = sys.argv[1:]
    for step in (lobby, challenge_far, challenge_near):
        if not only or step.__name__ in only:
            if step is not lobby and map_name(e) != LOBBY:
                enter(e, LOBBY)
            step(e)
    e.quit()
    print('%d failures' % len(L.fails))
    sys.exit(1 if L.fails else 0)


if __name__ == '__main__':
    main()
