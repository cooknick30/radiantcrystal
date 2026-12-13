"""Raikou and Entei roam Johto after the Burned Tower, as in Crystal.

Before this the scene set Emerald's one roamer loose (a Latias on Hoenn's
route numbers) and nothing listed the two in the Pokedex.

  * scene: the Burned Tower scene played: all three beasts are listed as seen,
    Raikou starts on Route 42 and Entei on Route 37 (InitRoamMons);
  * moves: through doors and across a route join each moves to a route beside
    the one it was on (now and then anywhere, 1 in 32); Fly and Continue put
    each on any of Crystal's 16 routes; where they are is saved;
  * rate: with both on the player's route, of the wild battles in its grass
    about 25 in 256 are Raikou and 25 in 256 Entei (CheckEncounterRoamMon);
    none when they are elsewhere, none while surfing;
  * battle: Raikou met in the grass at Lv.40 with the roamer battle type, it
    flees; hurt first, it is met again with the same HP, IVs and personality;
    knocked out, it is gone for good and Entei still roams; Entei caught
    with a ball is in the party and gone from the routes; save + Continue
    keeps all of it;
  * dex: the Pokedex AREA page of Raikou marks the route it is on;
  * make SAVE [before]: (with ROM_DIR=<a built worktree from before the fix>
    and its own PLAYTEST_OUT) a save made after the scene (or before it);
    saves/ holds some made by main 2720cca9 on each emulator;
  * old SAVE: Continue such a save: both roam and all three are seen without
    replaying the scene (not before the scene).
Screenshots go to out/regress/<emu>/roamers/. Exit status 1 on any failure.

    python3 porting/playtest/regress/roamers.py
    EMU_HOST=hr VBAM_CORE=.deps/vbam/vbam_libretro.so python3 porting/playtest/regress/roamers.py
"""
import os
import random
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(HERE))
sys.path.insert(0, HERE)
from emu import Emu, OUT, ROMDIR, run_script, decode_mon, sp  # noqa: E402
from enc import warp  # noqa: E402
import kanto as K  # noqa: E402
from kanto import const, flag, busy, pos, map_name, script  # noqa: E402
import battle as B  # noqa: E402
from midgame_saves import save_reset_continue  # noqa: E402

EMU = 'vbam' if os.environ.get('EMU_HOST') == 'hr' else 'mgba'
SHOTS = os.path.join(OUT, 'regress', EMU, 'roamers')
os.makedirs(SHOTS, exist_ok=True)
SAVES = os.path.join(HERE, 'saves')
ROAMER = 0x31DC                     # SaveBlock1.roamer
NAT = {'RAIKOU': 243, 'ENTEI': 244, 'SUICUNE': 245, 'PIDGEY': 16}
BEASTS = ('RAIKOU', 'ENTEI', 'SUICUNE')
BATTLE_TYPE_ROAMER = 1 << 10
fails = []

# pokecrystal data/wild/roammon_maps.asm
ROUTES = {
    29: (30, 46), 30: (29, 31), 31: (30, 32, 36), 32: (36, 31, 33), 33: (32, 34), 34: (33, 35), 35: (34, 36),
    36: (35, 31, 32, 37), 37: (36, 38, 42), 38: (37, 39, 42), 39: (38,), 42: (43, 44, 37, 38), 43: (42, 44),
    44: (42, 43, 45), 45: (44, 46), 46: (45, 29),
}


def route_const(n):
    for name in ('MAP_ROUTE%d' % n, 'MAP_ROUTE_%d' % n):
        try:
            return const(name)
        except Exception:
            pass
    raise KeyError(n)


def map_const_id(name):
    v = const(name)
    return v >> 8, v & 0xFF         # group, num


ROUTE_OF = {}


def route_ids():
    if not ROUTE_OF:
        for n in ROUTES:
            v = route_const(n)
            ROUTE_OF[(v >> 8, v & 0xFF)] = n
    return ROUTE_OF


def check(what, ok, got=''):
    print(('ok   ' if ok else 'FAIL ') + what + (' (%s)' % (got,) if got != '' else ''), flush=True)
    if not ok:
        fails.append(what)
    return ok


def shot(e, name):
    e.shot(os.path.join(SHOTS, name + '.png'))


def roamers(e):
    """[(route or (group, num), hp, ivs, personality)] for Raikou and Entei, active bits, generated bits."""
    a = e.r32('gSaveBlock1Ptr') + ROAMER
    raw = e.r(a, 0x1C)
    out = []
    for i in range(2):
        ivs, pers, hp, g, n = struct.unpack('<IIHBB', raw[i * 12:i * 12 + 12])
        out.append({'route': route_ids().get((g, n), (g, n)), 'hp': hp, 'ivs': ivs, 'pers': pers})
    return out, raw[0x18], raw[0x19]


def where(e):
    r, active, _ = roamers(e)
    return tuple(r[i]['route'] if active >> i & 1 else None for i in range(2))


def put(e, i, route):
    v = route_const(route)
    a = e.r32('gSaveBlock1Ptr') + ROAMER + i * 12 + 10
    e.w(a, bytes([v >> 8, v & 0xFF]))


def seen(e, name):
    """The Pokedex's seen bit, in all three places the game keeps it."""
    n = NAT[name] - 1
    sb1, sb2 = e.r32('gSaveBlock1Ptr'), e.r32('gSaveBlock2Ptr')
    bits = [e.r8(sb2 + 0x18 + 0x44 + n // 8) >> (n % 8) & 1]
    for off in SEEN_COPIES:
        bits.append(e.r8(sb1 + off + n // 8) >> (n % 8) & 1)
    return all(bits), bits


def _seen_copies():
    """Offsets of SaveBlock1.seen1 and .seen2, from the comments in global.h."""
    import re
    src = open(os.path.join(ROMDIR, 'include/global.h')).read()
    out = []
    for f in ('seen1', 'seen2'):
        m = re.search(r'/\*(0x[0-9A-Fa-f]+)\*/\s*u8 %s\[' % f, src)
        out.append(int(m.group(1), 16))
    return out


SEEN_COPIES = _seen_copies()


def idle(e, n=400):
    for _ in range(n):
        if e.cb2() == e.sym['CB2_Overworld'] and not busy(e):
            e.f(10)
            if e.cb2() == e.sym['CB2_Overworld'] and not busy(e):
                return True
        e.press('B', 2, 10)
    return False


def play_scene(e):
    """Walk into the beasts' platform on B1F and watch them run."""
    warp(e, 'MAP_BURNED_TOWER_B1F', 10, 9)
    idle(e)
    for _ in range(4):
        if flag(e, 'FLAG_RELEASED_THE_BEASTS'):
            break
        K.walk(e, 'UP', 1, stop_on_script=True)
        e.f(20)
        for _ in range(600):
            if not busy(e):
                break
            e.press('B', 2, 10)
    idle(e)


def scene(e):
    K.base(e, clear=['FLAG_RELEASED_THE_BEASTS'])
    r, active, gen = roamers(e)
    check('before the scene: nothing roams, Raikou and Entei are not in the Pokedex',
          active == 0 and not seen(e, 'RAIKOU')[0] and not seen(e, 'ENTEI')[0], (active, seen(e, 'RAIKOU'), seen(e, 'ENTEI')))
    play_scene(e)
    shot(e, 'after_scene')
    check('the Burned Tower scene played', flag(e, 'FLAG_RELEASED_THE_BEASTS') and map_name(e) == 'MAP_BURNED_TOWER_B1F',
          (map_name(e), pos(e)))
    check('after the scene: Raikou, Entei and Suicune are listed as seen',
          all(seen(e, n)[0] for n in BEASTS), {n: seen(e, n)[1] for n in BEASTS})
    r, active, gen = roamers(e)
    check('after the scene: Raikou is on Route 42 and Entei on Route 37, both roaming, not met yet',
          (r[0]['route'], r[1]['route'], active, gen) == (42, 37, 3, 0), (r, active, gen))


def ready(e):
    """A post-League save with the beasts released by the scene's own special."""
    K.base(e)
    # Route 37's trainers are beaten: Psychic Greg stands there at night only
    # and stops whoever walks in the grass in front of him. VBA-M reads the
    # host's clock, so the grass parts failed in CI whenever a run fell in
    # the game's night (no wild battle, 40 minutes of retries).
    script(e, '\tsetflag FLAG_RELEASED_THE_BEASTS\n\tspecial InitRoamer\n'
              '\tsettrainerflag TRAINER_PSYCHIC_GREG\n\tsettrainerflag TRAINER_TWINS_ANNANDANNE_1\n\tsettrainerflag TRAINER_TWINS_ANNANDANNE_2\n')
    e.f(20)


def save_reset_continue_after(e, wait):
    """Save, reset, wait `wait` frames more at the title before pressing on
    (a player never presses on the same frame twice; the emulators here would,
    and the game's random numbers run on from the boot), Continue."""
    run_script(e, '\tspecial SaveGame\n\twaitstate\n\treleaseall\n\tend\n')
    for _ in range(40):
        e.press('A', 2, 20)
        if not e.r8(e.sym['sScriptContext2Enabled']) and e.cb2() == e.sym['CB2_Overworld']:
            break
    e.f(60)
    e.f(10, 'A', 'B', 'START', 'SELECT')
    e.f(wait)
    seen_cb = set()
    for i in range(300):
        e.f(20)
        seen_cb.add(e.cb2())
        if e.cb2() == e.sym['CB2_Overworld'] and e.sym['CB2_MainMenu'] in seen_cb:
            e.f(120)
            return True
        e.press('A' if i % 4 else 'START')
    return False


def moves(e):
    ready(e)
    # through doors: Ecruteak's Center in and out, many times
    warp(e, 'MAP_ECRUTEAK_CITY', 23, 28)
    idle(e)
    steps = near = other = bad = 0
    spots = [('MAP_ECRUTEAK_CITY', 23, 28), ('MAP_ECRUTEAK_POKECENTER_1F', 7, 7)]
    for i in range(120):
        before = where(e)
        m = spots[(i + 1) % 2]
        run_script(e, '\twarp %s, 255, %d, %d\n\twaitstate\n\treleaseall\n\tend\n' % m)
        for _ in range(200):
            e.f(4)
            if map_name(e) == m[0] and e.cb2() == e.sym['CB2_Overworld'] and not busy(e):
                break
        e.f(6)
        after = where(e)
        for b, a in zip(before, after):
            steps += 1
            if a not in ROUTES:
                bad += 1
            elif a in ROUTES[b]:
                near += 1
            else:
                other += 1
    check('through 120 doors: each always stands on one of the 16 routes', bad == 0 and steps == 240, (steps, bad))
    check('through doors: nearly every move is to a route beside the last one (1 in 32 is a jump)',
          near >= steps * 0.85 and other <= steps * 0.15, 'beside %d, elsewhere %d' % (near, other))
    # across a route join on foot: Route 37 -> Route 36 (below it)
    warp(e, 'MAP_ROUTE_37', 7, 14)
    idle(e)
    here = map_name(e)
    ok = K._passable(e)
    for x in range(20):
        if ok(x, 17) and ok(x, 16) and K.path_to(e, x, 17) is not None:
            K.goto(e, x, 17)
            break
    put(e, 0, 29)
    put(e, 1, 45)
    for _ in range(3):
        if map_name(e) != here:
            break
        K.walk(e, 'DOWN', 1, stop_on_script=False)
    e.f(30)
    w = where(e)
    check('walking across a route join moves both on', map_name(e) != here and w[0] != 29 and w[1] != 45
          and w[0] in ROUTES and w[1] in ROUTES, (here, map_name(e), w))
    # saved and kept: Continue scatters them (JumpRoamMons), still on the routes
    spots = set()
    ok = True
    for i in range(3):
        ok = save_reset_continue_after(e, 37 * i) and ok
        w = where(e)
        spots.add(w)
        ok = ok and w[0] in ROUTES and w[1] in ROUTES
    r, active, gen = roamers(e)
    check('save + Continue three times: both still roam, each on one of the routes', ok and active == 3, sorted(spots))
    check('Continue puts them on different routes from time to time', len(spots) >= 2, sorted(spots))


def fly(e):
    import field_moves as FM
    FM.setup(e, ['MOVE_FLY'], extra='\tsetflag FLAG_RELEASED_THE_BEASTS\n\tspecial InitRoamer\n')
    warp(e, 'MAP_NEW_BARK_TOWN', 13, 6)
    idle(e)
    squares = FM.mapsec_squares(0)
    seen_spots = set()
    ok = True
    names = [k for k in squares if k and 'NEW_BARK' in k] * 2
    for i in range(6):
        put(e, 0, 39)
        put(e, 1, 39)
        r = FM.fly_to(e, squares[names[i % 2]])
        ok = ok and r == 'flew'
        idle(e)
        w = where(e)
        ok = ok and w[0] in ROUTES and w[1] in ROUTES
        seen_spots.add(w)
    check('Fly six times: each time both are put on one of the 16 routes, not left beside Route 39',
          ok and any(w[0] not in (38, 39) or w[1] not in (38, 39) for w in seen_spots), sorted(seen_spots))


GRASS = ('MAP_ROUTE_37', 8, 5)
TRAINERS = ('TRAINER_TWINS_ANNANDANNE_1', 'TRAINER_TWINS_ANNANDANNE_2', 'TRAINER_PSYCHIC_GREG')


def find_grass(e):
    """A square of tall grass on Route 37 with grass beside it (left/right)."""
    from enc import find_pair
    # Route 37's trainers count as beaten: Psychic Greg looks up the grass's
    # left column, and his battle (or his "!" waiting for A) is not one this
    # test plays. It used to stall whenever a walk ended on that column.
    script(e, ''.join('\tsettrainerflag %s\n' % t for t in TRAINERS))
    e.f(10)
    warp(e, GRASS[0], GRASS[1], GRASS[2])
    idle(e)
    c = find_pair(e, lambda b: b in (2, 3))
    return c[0][1], c[0][2]


def meet(e, state, want=None, tries=400):
    """Walk in the grass from `state` until a wild battle starts (retrying
    with other luck until it is with `want`). The enemy, the battle type."""
    for _ in range(tries):
        e.ls(state)
        e.f(2)
        e.w('gRngValue', struct.pack('<I', random.getrandbits(32)))
        e.w('gEnemyParty', bytes(100))
        e.w32(e.sym['gBattleTypeFlags'], 0)      # left set by the battle before
        for s in range(400):
            e.f(18, 'LEFT' if s % 2 == 0 else 'RIGHT')
            if e.cb2() != e.sym['CB2_Overworld'] or e.r32('gBattleTypeFlags'):
                break
        else:
            # No wild battle in 400 steps of grass: the player is not walking
            # (seen in CI on VBA-M, twice, 40 minutes of retries each time).
            # Say what holds the player and stop instead.
            stuck = os.path.join(OUT, 'roamers_no_battle_%s.png' % EMU)
            e.shot(stuck)
            print('no wild battle from %s: at %s on %s, script lock %d, see %s' % (
                os.path.basename(state), pos(e), map_name(e), e.r8(e.sym['sScriptContext2Enabled']), stuck), flush=True)
            return None, None, 0
        e.f(2)
        m = decode_mon(e.r('gEnemyParty', 100))
        tf = e.r32('gBattleTypeFlags')
        name = sp(m['species'])[8:] if m else None
        if want is None or name == want:
            return name, m, tf
    return None, None, 0


def grass_state(e, name, on=(37, 37), party=None):
    """A save state standing in Route 37's grass with the roamers on `on`."""
    ready(e)
    if party:
        script(e, party)
        e.f(30)
    x, y = find_grass(e)
    warp(e, GRASS[0], x, y)
    idle(e)
    for i, r in enumerate(on):
        put(e, i, r)
    p = os.path.join(OUT, 'roamers_%s_%s.ss' % (name, EMU))
    e.ss(p)
    return p


def rate(e, n=int(os.environ.get('ROAMER_SAMPLES', '400'))):
    st = grass_state(e, 'both')
    got = {}
    bad = []
    for _ in range(n):
        name, m, tf = meet(e, st)
        got[name] = got.get(name, 0) + 1
        roam = bool(tf & BATTLE_TYPE_ROAMER)
        if roam != (name in ('RAIKOU', 'ENTEI')) or (roam and m['level'] != 40):
            bad.append((name, m and m['level'], hex(tf)))
    lo, hi = n * 25 / 256 * 0.45, n * 25 / 256 * 1.7
    check('Route 37 grass, both there, %d wild battles: about 25 in 256 are Raikou and 25 in 256 Entei' % n,
          lo <= got.get('RAIKOU', 0) <= hi and lo <= got.get('ENTEI', 0) <= hi, got)
    check('every Raikou/Entei battle is a Lv.40 roamer battle, and no other battle is', not bad, bad[:3])
    st = grass_state(e, 'away', on=(42, 36))
    got = {}
    for _ in range(max(60, n // 4)):
        name, m, tf = meet(e, st)
        got[name] = got.get(name, 0) + 1
    check('Route 37 grass with Raikou on Route 42 and Entei on Route 36: neither is met',
          'RAIKOU' not in got and 'ENTEI' not in got and sum(got.values()) >= 60, got)


def fight(e, name, catch=False):
    """Play the battle that has just started: attack every turn, or throw the
    Master Ball. Back in the overworld at the end."""
    ctl = e.sym['gBattlerControllerFuncs']
    threw = False
    began = False
    for i in range(6000):
        e.f(2)
        # (gBattleTypeFlags stays set after a battle: waiting for it to clear
        # kept pressing A in the overworld to the end of this loop)
        began = began or e.cb2() & ~1 == e.sym['BattleMainCB2'] & ~1
        if e.cb2() == e.sym['CB2_Overworld'] and began and i > 60:
            break
        f = e.r32(ctl) & ~1
        if f == B.F_ACTION & ~1:
            e.f(20)
            if catch and not threw:
                shot(e, name)
                for k in ('RIGHT', 'A'):
                    e.press(k, 2, 14)
                e.f(90)
                for _ in range(6):
                    if e.r8(e.sym['gBagPositionStruct'] + 5) == 1:
                        break
                    e.press('RIGHT', 2, 40)
                for k in ('A', 'A'):
                    e.press(k, 2, 30)
                threw = True
                e.f(300)
            else:
                shot(e, name)
                e.press('A', 2, 20)
        elif f == B.F_MOVE & ~1:
            e.press('A', 2, 20)
        elif i % 10 == 0:
            e.press('B' if catch else 'A', 2, 4)
    for _ in range(200):
        if e.cb2() == e.sym['CB2_Overworld'] and not busy(e):
            break
        e.press('B', 2, 20)
    e.f(40)


def battle(e):
    # a weak party first: Raikou is hurt, then runs
    ready(e)        # beasts loose, Route 37's trainers beaten
    party = e.sym['gPlayerParty']
    e.w(e.sym['gPlayerPartyCount'], bytes([0]))
    e.w(party, bytes(600))
    # faster than Raikou, and SonicBoom takes exactly 20 HP
    script(e, '\tgivemon SPECIES_ELECTRODE, 60, ITEM_NONE\n\tsetmonmove 0, 0, MOVE_SONIC_BOOM\n\tadditem ITEM_MASTER_BALL, 1\n')
    e.f(30)
    x, y = find_grass(e)
    warp(e, GRASS[0], x, y)
    idle(e)
    put(e, 0, 37)
    put(e, 1, 37)
    st = os.path.join(OUT, 'roamers_battle_%s.ss' % EMU)
    e.ss(st)
    name, m, tf = meet(e, st, 'RAIKOU')
    if not check('Raikou is met in Route 37 grass: Lv.40, a roamer battle', name == 'RAIKOU' and m['level'] == 40
                 and tf & BATTLE_TYPE_ROAMER, (name, m and m['level'], hex(tf))):
        return
    r, active, gen = roamers(e)
    first = dict(r[0])
    check('its HP, IVs and personality are remembered from the first meeting',
          gen & 1 and first['hp'] == m['maxhp'] and first['pers'] == m['pid'], (first, gen, m['maxhp'], m['pid']))
    # SonicBoom misses one time in ten: play the turn again with other luck
    st1 = os.path.join(OUT, 'roamers_battle1_%s.ss' % EMU)
    e.ss(st1)
    for _ in range(8):
        fight(e, 'raikou_first')
        r, active, gen = roamers(e)
        hurt = r[0]['hp']
        if hurt != first['hp']:
            break
        e.ls(st1)
        e.f(2)
        e.w('gRngValue', struct.pack('<I', random.getrandbits(32)))
    check('Raikou ran away: still roaming, on another route, with the HP it left with',
          active == 3 and r[0]['route'] != 37 and r[0]['route'] in ROUTES and 0 < hurt <= first['hp']
          and e.r8(e.sym['gPlayerPartyCount']) == 1, (r[0], active, 'full %d' % first['hp']))
    check('SonicBoom took 20 HP off it before it ran', hurt == first['hp'] - 20, (hurt, first['hp']))
    check('save + Continue after the battle', save_reset_continue(e))
    r2, active, gen = roamers(e)
    check('after Continue: same HP, IVs and personality, still roaming',
          (r2[0]['hp'], r2[0]['ivs'], r2[0]['pers'], active, gen & 1) == (hurt, first['ivs'], first['pers'], 3, 1), (r2[0], active, gen))
    # met again with the same HP; a strong Pokemon now knocks it out
    idle(e)
    script(e, '\tgivemon SPECIES_MEWTWO, 100, ITEM_NONE\n')
    e.f(30)
    idle(e)
    raw = e.r(party, 200)
    e.w(party, raw[100:200] + raw[0:100])
    # Back onto the grass square the first walk started from: the first
    # battle leaves the player wherever its last step ended, and from some of
    # those squares meet()'s left-right walk drifts off the grass and finds no
    # battle for half an hour (CI once sat in this step until it was stopped).
    warp(e, GRASS[0], x, y)
    idle(e)
    put(e, 0, 37)
    put(e, 1, 37)
    st2 = os.path.join(OUT, 'roamers_battle2_%s.ss' % EMU)
    check('nothing holds the player before Raikou is looked for again', idle(e) and e.r8(e.sym['gPlayerPartyCount']) == 2,
          (busy(e), e.r8(e.sym['gPlayerPartyCount'])))
    e.ss(st2)
    name, m, tf = meet(e, st2, 'RAIKOU')
    check('Raikou met again: the HP it ran away with, the same IVs',
          name == 'RAIKOU' and m['hp'] == hurt and m['maxhp'] == first['hp'] and m['pid'] == first['pers'],
          (name, m and (m['hp'], m['maxhp'], m['iv'], m['pid'])))
    fight(e, 'raikou_again')
    r, active, gen = roamers(e)
    check('Raikou knocked out: gone for good, Entei still roams', active == 2, (r, active))
    st3 = os.path.join(OUT, 'roamers_battle3_%s.ss' % EMU)
    put(e, 1, 37)
    warp(e, GRASS[0], x, y)
    idle(e)
    put(e, 1, 37)
    e.ss(st3)
    got = {}
    for _ in range(40):
        n2, _m, _tf = meet(e, st3)
        got[n2] = got.get(n2, 0) + 1
    check('Raikou is never met again (40 wild battles on the route it was last put on)', 'RAIKOU' not in got, got)
    name, m, tf = meet(e, st3, 'ENTEI')
    check('Entei is met there: Lv.40, a roamer battle', name == 'ENTEI' and m['level'] == 40 and tf & BATTLE_TYPE_ROAMER,
          (name, m and m['level']))
    fight(e, 'entei', catch=True)
    shot(e, 'entei_caught')
    r, active, gen = roamers(e)
    mons = [decode_mon(e.r(party + 100 * i, 100)) for i in range(e.r8(e.sym['gPlayerPartyCount']))]
    names = [sp(x['species'])[8:] for x in mons if x]
    check('Entei caught with a ball: it is in the party and roams no more', 'ENTEI' in names and active == 0, (names, active))
    check('save + Continue after catching it', save_reset_continue(e))
    r, active, gen = roamers(e)
    check('after Continue: nothing roams any more', active == 0, (r, active))


def surf(e):
    """No roamer on water: Route 42's pond with both put there."""
    import field_moves as FM
    FM.setup(e, ['MOVE_SURF'], extra='\tsetflag FLAG_RELEASED_THE_BEASTS\n\tspecial InitRoamer\n')
    M = FM.MD.maps()
    mid = 'MAP_ROUTE_42'
    spots = sorted(v for v in FM.shores(M[mid]).values() if v[3])
    if not spots:
        check('Route 42 has a shore to surf from', False, mid)
        return
    x, y, d, _room = spots[0]
    warp(e, mid, x, y)
    FM.free(e)
    K.face(e, d)
    FM.start_surf(e)
    e.f(60)
    check('surfing on Route 42', FM.avatar(e) & FM.SURFING, (pos(e), FM.avatar(e)))
    FM.walk1(e, d)                    # one square out, so the way back stays on water
    put(e, 0, 42)
    put(e, 1, 42)
    st = os.path.join(OUT, 'roamers_surf_%s.ss' % EMU)
    e.ss(st)
    got = {}
    for _ in range(60):
        e.ls(st)
        e.f(2)
        e.w('gRngValue', struct.pack('<I', random.getrandbits(32)))
        e.w('gEnemyParty', bytes(100))
        e.w32(e.sym['gBattleTypeFlags'], 0)
        name = None
        for s in range(300):
            p0 = pos(e)
            for _f in range(40):
                e.f(1, FM.OPP[d] if s % 2 else d)
                if e.cb2() != e.sym['CB2_Overworld'] or e.r32('gBattleTypeFlags') or busy(e) or pos(e) != p0:
                    break
            e.f(10)
            if e.cb2() != e.sym['CB2_Overworld'] or e.r32('gBattleTypeFlags'):
                e.f(2)
                m = decode_mon(e.r('gEnemyParty', 100))
                name = sp(m['species'])[8:] if m else None
                break
            if not FM.avatar(e) & FM.SURFING:
                name = 'landed'
                break
            e.f(4)
        got[name] = got.get(name, 0) + 1
    check('surfing on the route both are on: 60 wild battles, never one of them',
          'RAIKOU' not in got and 'ENTEI' not in got and sum(v for k, v in got.items() if k and k != 'landed') >= 40, got)


def set_seen(e, nat):
    n = nat - 1
    sb1, sb2 = e.r32('gSaveBlock1Ptr'), e.r32('gSaveBlock2Ptr')
    for a in [sb2 + 0x18 + 0x44] + [sb1 + off for off in SEEN_COPIES]:
        e.w8(a + n // 8, e.r8(a + n // 8) | 1 << (n % 8))


def dex(e):
    """The AREA page: Johto's own town map under the marks (it drew Emerald's
    Hoenn), Kanto's in Kanto, SELECT for the other region once Kanto is open."""
    from PIL import Image
    ready(e)
    set_seen(e, 16)
    warp(e, 'MAP_ECRUTEAK_CITY', 23, 28)
    idle(e)

    def keys(*ks):
        for k in ks:
            if k.startswith('w'):
                e.f(int(k[1:]))
            else:
                e.press(k, 2, 14)

    def frames(tag):
        """The page as drawn, and six more frames a fifth of a second apart
        (the mark's glow pulses)."""
        e.f(40)
        p = os.path.join(SHOTS, 'dex_area_%s.png' % tag)
        e.shot(p)
        ims = [Image.open(p).convert('RGB')]
        for k in range(6):
            e.f(12)
            q = os.path.join(SHOTS, 'dex_area_%s_%d.png' % (tag, k))
            e.shot(q)
            ims.append(Image.open(q).convert('RGB'))
            os.remove(q)
        return ims

    def open_area(species, tag):
        idle(e)
        keys('START', 'w20', 'A', 'w120')
        view = e.r32(e.sym['sPokedexView'])
        idx = None
        for i in range(400):
            num, bits = struct.unpack('<HH', e.r(view + 4 * i, 4))
            if num == NAT[species]:
                idx = i, bits & 1
                break
        if not idx or not idx[1]:
            check('%s is in the Pokedex list as seen' % species, False, idx)
            return None
        keys('B', 'w90')                 # leave, reopen with the list on it
        idle(e)
        e.w16(e.sym['sLastSelectedPokemon'], idx[0])
        keys('START', 'w20', 'A', 'w120')
        shot(e, 'dex_list_%s' % tag)
        keys('A', 'w120')
        keys('LEFT', 'LEFT', 'LEFT', 'A', 'w160')    # AREA, wherever the cursor was left
        return frames(tag)

    def close():
        keys('B', 'w60', 'B', 'w60', 'B', 'w90')
        idle(e)

    def blinking(ims):
        """Pixels that change between the frames: the marked area's glow."""
        w, h = ims[0].size
        box = None
        n = 0
        base = ims[0].load()
        others = [im.load() for im in ims[1:]]
        for y in range(h):
            for x in range(w):
                if any(o[x, y] != base[x, y] for o in others):
                    n += 1
                    box = (x, y, x, y) if box is None else (min(box[0], x), min(box[1], y), max(box[2], x), max(box[3], y))
        return n, box

    def town_map(region):
        """The region's town map as the Pokegear draws it: (tile x, tile y) -> its 8x8 pixels."""
        pal = open(os.path.join(ROMDIR, 'graphics/region_map/region_map.gbapal'), 'rb').read()
        cols = [struct.unpack('<H', pal[i:i + 2])[0] for i in range(0, len(pal), 2)]
        gfx = open(os.path.join(ROMDIR, 'graphics/region_map/region_map.4bpp'), 'rb').read()
        tm = open(os.path.join(ROMDIR, 'graphics/region_map/%s_map.bin' % region), 'rb').read()
        out = {}
        for i in range(640):
            v = struct.unpack('<H', tm[i * 2:i * 2 + 2])[0]
            n, hf, vf, p = v & 0x3FF, v >> 10 & 1, v >> 11 & 1, v >> 12
            if p < 7:
                continue
            d = gfx[n * 32:n * 32 + 32]
            px = []
            for y in range(8):
                for x in range(8):
                    sx, sy = (7 - x if hf else x), (7 - y if vf else y)
                    px.append(cols[(p - 7) * 16 + (d[sy * 4 + sx // 2] >> (4 * (sx % 2)) & 15)])
            out[(i % 32, i // 32)] = px
        return out

    def same_map(im, region, skip):
        """How many of the town map's tiles the page shows unchanged, of those
        not under a mark, the header, the player's head or the corner button."""
        tiles = town_map(region)
        px = im.load()
        good = total = 0
        del bad_tiles[:]
        for (tx, ty), want in tiles.items():
            if ty < 3 or (tx, ty) in skip or (24 <= tx < 27 and 16 <= ty < 19) or tx >= 30:     # row 2 is under the header's edge
                continue
            total += 1
            got = []
            for y in range(8):
                for x in range(8):
                    r, g, b = px[tx * 8 + x, ty * 8 + y]
                    got.append((r >> 3) | (g >> 3) << 5 | (b >> 3) << 10)
            good += got == want
            if got != want:
                bad_tiles.append((tx, ty))
        return good, total

    def squares(region, sec):
        """Screen tiles of a place on a region's town map."""
        import re
        ids = {}
        for l in open(os.path.join(ROMDIR, 'include/constants/region_map_sections.h')):
            m = re.match(r'#define MAPSEC_(\w+)\s+(0x[0-9A-Fa-f]+)', l)
            if m:
                ids.setdefault(m.group(1), int(m.group(2), 16))
        lay = open(os.path.join(ROMDIR, 'graphics/region_map/mapsec_layout_%s_primary.bin' % region), 'rb').read()
        return [(i % 22 + 4, i // 22 + 4) for i, v in enumerate(lay) if v == ids[sec]]

    bad_tiles = []
    _ex, _ey = squares('johto', 'ECRUTEAK_CITY')[0]
    HEAD = {(_ex + dx, _ey + dy) for dx in (-1, 0, 1) for dy in (-1, 0, 1)}      # the player's head at Ecruteak

    def pulsing(ims):
        """Tiles with a pixel that changes between the frames, and the tiles round them."""
        out = set()
        base = ims[0].load()
        others = [im.load() for im in ims[1:]]
        for ty in range(20):
            for tx in range(30):
                if any(o[tx * 8 + x, ty * 8 + y] != base[tx * 8 + x, ty * 8 + y] for o in others for x in range(8) for y in range(8)):
                    out |= {(tx + dx, ty + dy) for dx in (-1, 0, 1) for dy in (-1, 0, 1)}
        return out

    def marked(box):
        if not box:
            return set()
        return {(x, y) for x in range(box[0] // 8 - 1, box[2] // 8 + 2) for y in range(box[1] // 8 - 1, box[3] // 8 + 2)}

    put(e, 0, 42)
    a = open_area('RAIKOU', 'raikou_route42')
    if a:
        na, ba = blinking(a)
        check("Raikou's AREA page marks a place when it is on Route 42", na > 20, (na, ba))
        sq = squares('johto', 'ROUTE_42')
        want = (min(x for x, y in sq) * 8, min(y for x, y in sq) * 8, max(x for x, y in sq) * 8 + 7, max(y for x, y in sq) * 8 + 7)
        check("the mark covers Route 42's squares of the town map and nothing else",
              ba and all(abs(ba[i] - want[i]) <= 3 for i in range(4)), (ba, want))
        good, total = same_map(a[0], 'johto', pulsing(a) | HEAD)
        check("the page draws Johto's town map, tile for tile", total > 300 and good == total, '%d of %d tiles, not %s' % (good, total, bad_tiles[:30]))
        close()
    put(e, 0, 29)
    b = open_area('RAIKOU', 'raikou_route29')
    if a and b:
        nb, bb = blinking(b)
        check('and another place when it is on Route 29 (south-east of it)', nb > 20 and bb and ba and bb[0] > ba[0] and bb[1] > ba[1], (nb, bb, ba))
        # SELECT does nothing before the player has been to Kanto
        keys('SELECT', 'w120')
        b2 = frames('raikou_select_no_kanto')
        good, total = same_map(b2[0], 'johto', pulsing(b2) | HEAD)
        check('SELECT before Kanto was reached: still Johto', good == total and blinking(b2)[0] > 20, '%d of %d, not %s' % (good, total, bad_tiles[:20]))
        close()
    put(e, 1, 37)
    c = open_area('ENTEI', 'entei_route37')
    if c:
        nc, bc = blinking(c)
        check("Entei's AREA page marks a place when it is on Route 37", nc > 20, (nc, bc))
        close()
    script(e, '\tsetflag FLAG_ENGINE_FLYPOINT_VERMILION\n')
    e.f(20)
    p = open_area('PIDGEY', 'pidgey_johto')
    if p:
        n_, b_ = blinking(p)
        check("a common Pokemon (Pidgey): Johto's map with its routes marked", n_ > 200, (n_, b_))
        # been to Kanto: SELECT turns to Kanto's map and back
        keys('SELECT', 'w160')
        k = frames('pidgey_kanto')
        nk, bk = blinking(k)
        good, total = same_map(k[0], 'kanto', pulsing(k))
        check("SELECT after reaching Kanto: Kanto's town map, Pidgey's Kanto routes marked, no player head",
              nk > 200 and total > 150 and good == total, 'glow %d, %d of %d tiles, not %s' % (nk, good, total, bad_tiles[:20]))
        for _ in range(9):
            keys('SELECT', 'w160')
        j = frames('pidgey_back_in_johto')
        good, total = same_map(j[0], 'johto', pulsing(j) | HEAD)
        check('SELECT ten times in all: Johto again, drawn whole', blinking(j)[0] > 200 and total > 100 and good == total,
              '%d of %d, not %s' % (good, total, bad_tiles[:20]))
        close()
        r = open_area('RAIKOU', 'raikou_johto_again')
        if r:
            keys('SELECT', 'w160')
            rk = frames('raikou_kanto')
            check("Raikou on Kanto's map: nothing marked (it roams Johto)", blinking(rk)[0] <= 20, blinking(rk))
            close()
    # standing in Kanto the page opens on Kanto's map
    warp(e, 'MAP_VERMILION_CITY', 9, 7)
    idle(e)
    VERMILION = squares('kanto', 'VERMILION_CITY')[0]
    v = open_area('PIDGEY', 'pidgey_from_vermilion')
    if v:
        nv, bv = blinking(v)
        vx, vy = None, None
        good, total = same_map(v[0], 'kanto', pulsing(v))
        # the player's head covers a few tiles at Vermilion
        check("opened in Vermilion: Kanto's town map with Pidgey's Kanto routes, the player's head at Vermilion",
              nv > 200 and total > 150 and good >= total - 9 and bad_tiles and all(abs(x - VERMILION[0]) <= 2 and abs(y - VERMILION[1]) <= 2 for x, y in bad_tiles),
              'glow %d, %d of %d tiles, not %s, Vermilion %s' % (nv, good, total, bad_tiles[:20], VERMILION))
        close()
    warp(e, 'MAP_ECRUTEAK_CITY', 23, 28)
    idle(e)
    # knocked out or caught: no place any more
    a8 = e.r32('gSaveBlock1Ptr') + ROAMER + 0x18
    e.w8(a8, 2)
    put(e, 0, 42)
    d = open_area('RAIKOU', 'raikou_gone')
    if d:
        nd, bd = blinking(d)
        check("Raikou's AREA page marks nothing once it no longer roams", nd <= 20, (nd, bd))
        close()
    e.w8(a8, 3)
    check('after all that, save + Continue', save_reset_continue(e))


def make(path, before=False):
    """With an older build: a save made after (or before) the Burned Tower scene."""
    e = Emu(save=path)
    K.base(e, clear=['FLAG_RELEASED_THE_BEASTS'])
    if not before:
        play_scene(e)
        check('older build: the scene played', flag(e, 'FLAG_RELEASED_THE_BEASTS'), map_name(e))
    warp(e, 'MAP_ECRUTEAK_CITY', 23, 28)
    idle(e)
    run_script(e, '\tspecial SaveGame\n\twaitstate\n\treleaseall\n\tend\n')
    for _ in range(40):
        e.press('A', 2, 20)
        if not e.r8(e.sym['sScriptContext2Enabled']) and e.cb2() == e.sym['CB2_Overworld']:
            break
    e.f(120)
    e.quit()


def old(path):
    before = 'before' in os.path.basename(path)
    scratch = os.path.join(OUT, 'roamers_old_%s.sav' % EMU)
    with open(path, 'rb') as f, open(scratch, 'wb') as g:
        g.write(f.read())
    e = Emu(save=scratch)
    e.time(K.UNIX)
    seen_cb = set()
    for _ in range(400):
        e.f(20)
        e.press('A', 2, 6)
        seen_cb.add(e.cb2())
        if e.cb2() == e.sym['CB2_Overworld'] and e.sym['CB2_MainMenu'] in seen_cb:
            e.f(160)
            break
    tag = os.path.basename(path)
    r, active, gen = roamers(e)
    ok = (map_name(e) == 'MAP_ECRUTEAK_CITY' or not tag.startswith('roamers_')) and not busy(e)
    if before:
        check('%s (saved before the scene) continues: nothing roams, the two are not seen' % tag,
              ok and active == 0 and e.r(e.r32('gSaveBlock1Ptr') + ROAMER, 0x1C) == bytes(0x1C)
              and not seen(e, 'RAIKOU')[0] and not seen(e, 'ENTEI')[0], (map_name(e), r, active))
    else:
        check('%s (saved after the scene by the old build) continues: Raikou and Entei roam the routes' % tag,
              ok and active == 3 and gen == 0 and r[0]['route'] in ROUTES and r[1]['route'] in ROUTES, (map_name(e), r, active, gen))
        check('%s: all three are listed as seen without replaying the scene' % tag,
              all(seen(e, n)[0] for n in BEASTS), {n: seen(e, n)[1] for n in BEASTS})
        check('%s: save again, Continue' % tag, save_reset_continue(e))
        r, active, gen = roamers(e)
        check('%s: still roaming and seen after that' % tag, active == 3 and all(seen(e, n)[0] for n in BEASTS)
              and r[0]['route'] in ROUTES and r[1]['route'] in ROUTES, (r, active))
    shot(e, 'old_' + tag.replace('.sav', ''))
    return e


PARTS = [scene, moves, fly, rate, surf, battle, dex]


def main():
    a = sys.argv[1:]
    if a[:1] == ['make']:
        make(a[1], before=a[2:] == ['before'])
    elif a[:1] == ['old'] and a[1:]:
        old(a[1]).quit()
    else:
        for part in PARTS:
            if a and part.__name__ not in a:
                continue
            print('== ' + part.__name__, flush=True)
            e = Emu(save=os.path.join(OUT, 'roamers_%s_%s.sav' % (part.__name__, EMU)))
            try:
                part(e)
            finally:
                e.quit()
        if not a or 'old' in a:
            for name in sorted(os.listdir(SAVES)) if os.path.isdir(SAVES) else ():
                if name.startswith('roamers_') and name.endswith('.sav'):
                    old(os.path.join(SAVES, name)).quit()
    print('%d FAILED' % len(fails) if fails else 'all passed')
    sys.exit(1 if fails else 0)


if __name__ == '__main__':
    main()
