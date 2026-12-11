"""Team Rocket's hideout under Mahogany Town (B1F to B3F) against Crystal.

Nick, Dec 11: "a random encounter at like every step", "the statues ... trigger
another rocket battle", "i dont know how to get the password for the door".

- The hideout has no wild Pokemon. What looks like one on every step is
  Crystal's room of 22 floor traps on B1F: each goes off once.
- A Persian statue calls two grunts, and is quiet for good once both are beaten.
  (It used to call the first grunt on every pass: the battle leaves "won" = 1
  in VAR_RESULT, which the converted script read as Crystal's "lost".)
- The locked doors on B2F and B3F answer until they have been opened (Crystal's
  BGEVENT_IFNOTSET; they were converted as "only once opened", so they were dead).
  The two password grunts still give their passwords when already beaten.
- Every area's encounter rate and its "every floor square rolls" flag match
  pokecrystal (POKECRYSTAL, default .deps/pokecrystal).
- The generators on B2F all stand on the lab floor.

    python3 porting/playtest/regress/rocket_hideout.py
    EMU_HOST=hr VBAM_CORE=.deps/vbam/vbam_libretro.so python3 porting/playtest/regress/rocket_hideout.py
"""
import os
import re
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, '..', '..', '..'))      # kanto's import * brings its own HERE
sys.path.insert(0, os.path.dirname(HERE)); sys.path.insert(0, HERE)
from kanto import *  # noqa: E402,F401
from midgame_saves import save_reset_continue  # noqa: E402

CRYSTAL = os.environ.get('POKECRYSTAL', os.path.join(ROOT, '.deps', 'pokecrystal'))
B1F, B2F, B3F = 'MAP_TEAM_ROCKET_BASE_B1F', 'MAP_TEAM_ROCKET_BASE_B2F', 'MAP_TEAM_ROCKET_BASE_B3F'
bad = []


def check(what, ok, detail=''):
    print('%s %s %s' % ('ok  ' if ok else 'FAIL', what, detail), flush=True)
    if not ok:
        bad.append(what)


def battles(texts):
    return sum('<BATTLE' in t for t in texts)


def to(e, x, y):
    """goto, then whatever the last step set off (a step's script starts a few frames after it)."""
    t = goto(e, x, y)
    e.f(24)
    if busy(e):
        t += talk(e, press=False)
    return t


# ---- no emulator needed -------------------------------------------------------
def rates():
    """Every grass/cave table: Crystal's rate, and cave-style only where Crystal's map is a cave or dungeon."""
    if not os.path.isdir(CRYSTAL):
        print('skip rates: no pokecrystal at %s' % CRYSTAL)
        return

    def pc(e):
        m = re.fullmatch(r'(\d+) percent(?: \+ (\d+))?', e.strip())
        return int(m[1]) * 255 // 100 + int(m[2] or 0) if m else int(e)
    crys, cur = {}, None
    for f in ('johto_grass', 'kanto_grass'):
        for l in open(os.path.join(CRYSTAL, 'data/wild/%s.asm' % f)):
            l = l.split(';')[0].strip()
            m = re.match(r'def_grass_wildmons (\w+)', l)
            if m:
                cur = m[1]
            elif cur and 'percent' in l:
                crys[cur] = [pc(x) for x in l[3:].split(',')]
                cur = None
    env = {}
    for l in open(os.path.join(CRYSTAL, 'data/maps/maps.asm')):
        m = re.match(r'\s*map (\w+), \w+, (\w+),', l)
        if m:
            env[m[1].upper()] = m[2]
    ours = {}
    for l in open(os.path.join(ROOT, 'include/crystal_wild_data.h')):
        if 'sCrystalSwarmGrassMaps' in l:
            break
        m = re.match(r'\s*\{CRYSTAL_MAP_ROW\((\w+)\), ([\w |]+), \w+, \{(\d+), (\d+), (\d+)\}', l)
        if m:
            ours[m[1]] = (m[2], [int(m[3]), int(m[4]), int(m[5])])
    wrong = [k for k, (fl, r) in ours.items() if r != crys.get(k)]
    flags = [k for k, (fl, r) in ours.items()
             if (env.get(k.replace('_', '')) in ('CAVE', 'DUNGEON')) != ('CRYSTAL_GRASS_CAVE' in fl)]
    check('encounter rates are Crystal\'s (%d areas)' % len(ours), not wrong and len(ours) >= 91, wrong[:6])
    check('only Crystal\'s caves and dungeons roll on every floor square', not flags, flags[:6])
    check('every Crystal grass table is in the game', not set(crys) - set(ours), sorted(set(crys) - set(ours))[:6])
    check('the hideout has no wild table', not [k for k in ours if 'ROCKET' in k])


def tanks():
    """B2F: every generator square is the lab-floor drawing."""
    kinds = {}
    for l in open(os.path.join(ROOT, 'data/tilesets/secondary/crystal_facility_cave/variants.txt')):
        p = l.split()
        if len(p) >= 3 and not l.startswith('#'):
            kinds[int(p[0], 16)] = (int(p[1], 16), p[2])
    d = open(os.path.join(ROOT, 'data/layouts/TeamRocketBaseB2F/map.bin'), 'rb').read()
    ids = [struct.unpack_from('<H', d, 2 * i)[0] & 0x3FF for i in range(len(d) // 2)]
    tank = [kinds[i] for i in ids if i in kinds and kinds[i][0] in (0x299, 0x29A, 0x29B, 0x29C, 0x29D, 0x2A2, 0x2A3)]
    tank += [kinds[i] for i in ids if i in kinds and kinds[i][0] in (0x284, 0x2A1) and kinds[i][1] != 'base']
    check('B2F generators stand on the lab floor (%d squares)' % len(tank),
          len(tank) >= 24 and all(k == 'lab' for _, k in tank), [t for t in tank if t[1] != 'lab'][:4])


# ---- in the running game ------------------------------------------------------
TRAPS = [(2, 7), (3, 7), (4, 7), (1, 8), (3, 8), (5, 8), (3, 9), (4, 9), (1, 10), (2, 10), (3, 10), (5, 10),
         (2, 11), (4, 11), (1, 12), (2, 12), (4, 12), (5, 12), (1, 13), (3, 13), (4, 13), (5, 13)]
CAMERAS = {1: ((26, 2), (24, 2)), 3: ((26, 6), (24, 6))}


def fresh(e):
    """The hideout as it is before the player goes in."""
    clr = ['FLAG_TEAM_ROCKET_BASE_POPULATION', 'FLAG_CLEARED_ROCKET_HIDEOUT', 'FLAG_OPENED_DOOR_TO_GIOVANNIS_OFFICE',
           'FLAG_OPENED_DOOR_TO_ROCKET_HIDEOUT_TRANSMITTER', 'FLAG_LEARNED_SLOWPOKETAIL', 'FLAG_LEARNED_RATICATE_TAIL',
           'FLAG_LEARNED_HAIL_GIOVANNI']
    clr += ['FLAG_SECURITY_CAMERA_%d' % i for i in range(1, 6)] + ['FLAG_EXPLODING_TRAP_%d' % i for i in range(1, 23)]
    script(e, ''.join('\tclearflag %s\n' % f for f in clr) +
           '\tsetvar VAR_SCENE_TEAM_ROCKET_BASE_B2F, 3\n\tsetvar VAR_SCENE_TEAM_ROCKET_BASE_B3F, 3\n', 90)
    wait_idle(e)


def cameras(e):
    for n, (off, on) in CAMERAS.items():
        f = 'FLAG_SECURITY_CAMERA_%d' % n
        warp(e, B1F, *off)
        # As after picking up an item: the script result is 1 when the statue goes off.
        script(e, '\tsetvar VAR_RESULT, 1\n'); wait_idle(e)
        t = to(e, *on)
        check('statue %d calls two grunts' % n, battles(t) == 2, 'battles %d' % battles(t))
        check('statue %d is switched off after both are beaten' % n, flag(e, f))
        again = 0
        for _ in range(3):
            to(e, *off)
            again += battles(to(e, *on))
        check('statue %d stays quiet on later passes' % n, again == 0 and not busy(e), 'battles %d' % again)


def traps(e):
    warp(e, B1F, 1, 7)
    n = 0
    for x, y in TRAPS:
        n += battles(to(e, x, y))
    left = [i for i in range(1, 23) if not flag(e, 'FLAG_EXPLODING_TRAP_%d' % i)]
    check('the 22 floor traps each go off once', n == 22 and not left, 'battles %d, unset %s' % (n, left))
    n = 0
    for x, y in TRAPS + TRAPS[::-1]:
        n += battles(to(e, x, y))
    check('no trap goes off a second time', n == 0, 'battles %d' % n)


def no_wild(e):
    for m, (x, y), d in ((B1F, (10, 15), 'RIGHT'), (B2F, (8, 1), 'RIGHT'), (B3F, (20, 1), 'RIGHT')):
        warp(e, m, x, y)
        back = {'RIGHT': 'LEFT', 'LEFT': 'RIGHT'}[d]
        steps, quiet = 0, True
        for _ in range(20):
            for dd in (d, back):
                if not walk(e, dd, 4):
                    quiet = False
                steps += 4
        check('%s: no wild battle in %d steps' % (m, steps), quiet and not busy(e) and map_name(e) == m, str(pos(e)))
        if not quiet:
            talk(e, press=False)


def doors(e):
    # B3F: everyone already beaten (a save from before the fix), no password learned yet.
    script(e, '\tsettrainerflag TRAINER_GRUNT_F_5\n\tsettrainerflag TRAINER_GRUNT_M_28\n'); wait_idle(e)
    warp(e, B3F, 10, 10)
    face(e, 'UP')
    t = ' '.join(talk(e))
    check('B3F door says it needs two passwords', 'passwords' in t and not flag(e, 'FLAG_OPENED_DOOR_TO_GIOVANNIS_OFFICE'), t[:50])
    for lid, at, f in ((4, (21, 8), 'FLAG_LEARNED_SLOWPOKETAIL'), (5, (5, 15), 'FLAG_LEARNED_RATICATE_TAIL')):
        warp(e, B3F, *at)
        t = talk_to(e, lid)
        check('beaten grunt %d still gives the password' % lid, flag(e, f) and battles(t) == 0, ' '.join(t)[:40])
    warp(e, B3F, 10, 10)
    face(e, 'UP')
    talk(e)
    check('B3F door opens with both passwords', flag(e, 'FLAG_OPENED_DOOR_TO_GIOVANNIS_OFFICE'))
    check('the opened door says nothing more', talk(e) == [])
    walk(e, 'UP', 2)
    check('the player can walk through it', pos(e) == (10, 8), str(pos(e)))

    # B2F: the transmitter room's door needs the Murkrow's password.
    warp(e, B2F, 14, 13)
    face(e, 'UP')
    t = ' '.join(talk(e))
    check('B2F door answers without the password', bool(t) and not flag(e, 'FLAG_OPENED_DOOR_TO_ROCKET_HIDEOUT_TRANSMITTER'), t[:50])
    script(e, '\tsetflag FLAG_LEARNED_HAIL_GIOVANNI\n'); wait_idle(e)
    face(e, 'UP')
    talk(e)
    check('B2F door opens with the password', flag(e, 'FLAG_OPENED_DOOR_TO_ROCKET_HIDEOUT_TRANSMITTER'))
    walk(e, 'UP', 2)
    check('the player can walk through it (B2F)', pos(e) == (14, 11), str(pos(e)))


def saved(e):
    warp(e, B1F, 26, 2)
    ok = save_reset_continue(e)
    check('save, reset, Continue in the hideout', ok and map_name(e) == B1F and pos(e) == (26, 2), '%s %s' % (map_name(e), pos(e)))
    n = battles(to(e, 24, 2))
    check('the statue is still quiet after Continue', n == 0 and flag(e, 'FLAG_SECURITY_CAMERA_1'), 'battles %d' % n)
    warp(e, B1F, 1, 7)
    n = sum(battles(to(e, x, y)) for x, y in TRAPS[:8])
    check('the traps are still spent after Continue', n == 0, 'battles %d' % n)
    check('both doors are still open after Continue', flag(e, 'FLAG_OPENED_DOOR_TO_GIOVANNIS_OFFICE')
          and flag(e, 'FLAG_OPENED_DOOR_TO_ROCKET_HIDEOUT_TRANSMITTER'))
    warp(e, B3F, 10, 10)
    walk(e, 'UP', 2)
    check('the B3F door is drawn open after Continue', pos(e) == (10, 8), str(pos(e)))


def main():
    rates()
    tanks()
    sav = os.path.join(OUT, 'rocket_hideout.sav')
    if os.path.exists(sav):
        os.remove(sav)
    e = Emu(save=sav)
    base(e)
    fresh(e)
    cameras(e)
    traps(e)
    no_wild(e)
    doors(e)
    saved(e)
    print('FAILED: ' + ', '.join(bad) if bad else 'all OK')
    return 1 if bad else 0


if __name__ == '__main__':
    sys.exit(main())
