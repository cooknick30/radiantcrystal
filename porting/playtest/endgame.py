# Helpers for play-testing Crystal's Kanto post-game end (Cinnabar Blue, Blaine,
# Viridian Gym Blue, Oak's Mt. Silver permission, Mt. Silver and Red's credits).
#   python3 porting/playtest/endgame.py [scene ...]   (default: every scene)
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import battle, struct
from battle import *
from enc import player_pos, warp, layout_info

UNIX = 1767700800   # a fixed RTC (daytime) so daily events don't reset
JOHTO = ['FLAG_BADGE0%d_GET' % i for i in range(1, 9)]
KANTO = ['FLAG_ENGINE_%sBADGE' % b for b in
         ('BOULDER', 'CASCADE', 'THUNDER', 'RAINBOW', 'SOUL', 'MARSH', 'VOLCANO', 'EARTH')]
PARTY = [('SPECIES_MEWTWO', 100), ('SPECIES_LUGIA', 100), ('SPECIES_HO_OH', 100),
         ('SPECIES_TYPHLOSION', 100), ('SPECIES_TYRANITAR', 100), ('SPECIES_DRAGONITE', 100)]
# Post-Elite-Four state: what Crystal's HallOfFame script and the Kanto trip set.
POSTGAME = ['FLAG_SYS_POKEMON_GET', 'FLAG_SYS_POKEDEX_GET', 'FLAG_RIVAL_NAMED', 'FLAG_SYS_GAME_CLEAR',
            'FLAG_BEAT_ELITE_FOUR', 'FLAG_TALKED_TO_OAK_IN_KANTO']
POSTGAME_CLEAR = ['FLAG_RED_IN_MT_SILVER']   # HallOfFame.asm: clearevent EVENT_RED_IN_MT_SILVER
POSTGAME_VARS = ['setvar VAR_SCENE_VICTORY_ROAD_GATE, SCENE_VICTORYROADGATE_NOOP']
DIRS = {'UP': (0, -1), 'DOWN': (0, 1), 'LEFT': (-1, 0), 'RIGHT': (1, 0)}
JUMPS = {0x38: 'RIGHT', 0x39: 'LEFT', 0x3A: 'UP', 0x3B: 'DOWN'}   # MB_JUMP_*
# MB_IMPASSABLE_*: the sides of a tile that can't be crossed
IMPASS = {0x30: 'R', 0x31: 'L', 0x32: 'U', 0x33: 'D', 0x34: 'UR', 0x35: 'UL', 0x36: 'DR', 0x37: 'DL'}
OPP = {'UP': 'DOWN', 'DOWN': 'UP', 'LEFT': 'RIGHT', 'RIGHT': 'LEFT'}
WATER = {0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x18, 0x1A}          # needs Surf


def fix_battle_syms(e):
    # battle.py hard-codes the controller addresses of one build
    battle.F_ACTION = _local('HandleInputChooseAction', 0x08000000, 0x08100000)
    battle.F_MOVE = _local('HandleInputChooseMove', 0x08000000, 0x08100000)


def _local(name, lo, hi):
    """Address of a static symbol that has namesakes elsewhere in the ROM."""
    out = subprocess.run(['arm-none-eabi-nm', ROMDIR + '/CrystalDust_legacy.elf'], capture_output=True, text=True).stdout
    for l in out.splitlines():
        p = l.split()
        if len(p) == 3 and p[2] == name and lo <= int(p[0], 16) < hi:
            return int(p[0], 16)
    raise KeyError(name)


def new_emu():
    e = Emu(save=OUT + '/endgame.sav')
    fix_battle_syms(e)
    e.time(UNIX)
    e.ls(OW_STATE)
    e.f(5)
    # options: fast text, SET battle style (no switch prompt), animations off
    o = e.r32(e.sym['gSaveBlock2Ptr']) + 0x14
    e.w16(o, (e.r16(o) & ~7) | 2 | (1 << 9) | (1 << 10))
    e.w8('gStringVar4', 0xFF)
    return e


def script(e, body, frames=10):
    """Run an event script to its end (givemon takes a few frames each)."""
    run_script(e, body + '\treleaseall\n\tend\n')
    for _ in range(600):
        e.f(2)
        if e.r8(e.sym['sScriptContext1Status']) == 2:
            break
    e.f(frames)


def setup(e, kanto_badges=8, flags=(), clear=(), extra=''):
    """Lv.100 party, all Johto badges, `kanto_badges` Kanto badges, post-E4 flags."""
    s = ''.join('\tgivemon %s, %d, ITEM_NONE\n' % m for m in PARTY)
    for f in list(POSTGAME) + JOHTO + KANTO[:kanto_badges] + list(flags):
        s += '\tsetflag %s\n' % f
    for f in POSTGAME_CLEAR + list(clear):
        s += '\tclearflag %s\n' % f
    s += ''.join('\t%s\n' % v for v in POSTGAME_VARS)
    script(e, s + extra)


def text(e):
    return decode(e.r('gStringVar4', 400)).replace('\\n', ' ').replace('\\l', ' ').replace('\\p', ' ')


def flag(e, name):
    """FlagGet(name), asked through a tiny script so any flag constant works."""
    script(e, '\tsetvar VAR_RESULT, 0\n\tgoto_if_unset %s, T1\n\tsetvar VAR_RESULT, 1\nT1:\n' % name, 1)
    return e.r16(e.sym['gSpecialVar_Result'])


def step(e, d, n=1):
    for _ in range(n):
        x0 = player_pos(e)
        for _ in range(12):
            e.f(4, d)
            if player_pos(e) != x0:
                break
        e.f(14)


def face(e, d):
    e.f(2, d); e.f(10)


def cur_map(e):
    g, n = e.r(e.r32(e.sym['gSaveBlock1Ptr']) + 4, 2)
    return g, n


def talk(e, log=print, maxpress=400):
    """Press A, then keep pressing A through the dialogue; play any battle."""
    e.press('A')
    e.f(10)
    return finish_script(e, log, maxpress)


def talk_to(e, mapc, x, y, side='DOWN', **kw):
    """Warp next to (x, y) on the `side` of it, face it and talk."""
    dx, dy = DIRS[side]
    warp(e, mapc, x + dx, y + dy)
    back = {'DOWN': 'UP', 'UP': 'DOWN', 'LEFT': 'RIGHT', 'RIGHT': 'LEFT'}[side]
    face(e, back)
    return talk(e, **kw)


def print_enemy(msgs):
    seen = []
    for m in msgs:
        m = m.strip()
        if m.startswith('ENEMY') and m.split(' hp=')[0] not in seen:
            seen.append(m.split(' hp=')[0])
            print('    ' + seen[-1])


def battle_through(e, msgs, maxframes=60 * 60 * 20):
    """battle.run_battle, also picking the next Pokemon when one faints."""
    fr = 0
    while fr < maxframes:
        out = run_battle(e, maxframes=1200, log=lambda s: msgs.append(s))
        fr += 1200
        if out is not None:
            return out
        if e.cb2() == e.sym['CB2_UpdatePartyMenu']:
            for _ in range(6):
                e.press('DOWN', 2, 10); e.press('A', 2, 30); e.press('A', 2, 60)
                if e.cb2() != e.sym['CB2_UpdatePartyMenu']:
                    break
    return None


def finish_script(e, log=print, maxpress=400):
    """Press A until the running script (dialogue, battle) is over."""
    msgs = []; last = ''; outcome = None
    credits = {e.sym['CB2_StartCreditsSequence'], e.sym['CB2_RunCreditsSequence']}
    for i in range(maxpress):
        if e.cb2() in credits:
            log('  credits started')
            break
        if e.r32('gBattleTypeFlags') and e.cb2() != e.sym['CB2_Overworld']:
            outcome = battle_through(e, msgs)
            log('  battle outcome %s' % outcome)
            continue
        t = text(e)
        if t != last and t.strip():
            log('  | ' + t); msgs.append(t); last = t
        if not e.r8(e.sym['sScriptContext2Enabled']) and e.cb2() == e.sym['CB2_Overworld']:
            break
        e.press('A', 2, 6)
        e.f(10)
    return msgs, outcome


def _grid(e):
    """(width, height, f(x, y) -> (behavior, collision, elevation)) in map coordinates."""
    w, h, B = layout_info(e)
    bl = e.r('gBackupMapLayout', 12); _, _, mp = struct.unpack('<iiI', bl)
    raw = struct.unpack('<%dH' % (w * h), e.r(mp, 2 * w * h))
    def G(x, y):
        beh, col = B(x + 7, y + 7)
        return beh, col, raw[(x + 7) + (y + 7) * w] >> 12
    return w - 15, h - 14, G


def _path(e, tx, ty):
    """Shortest walk to (tx, ty): BFS over (x, y, elevation) like the engine's
    collision checks, hopping ledges in their direction, never surfing."""
    from collections import deque
    W, H, G = _grid(e)
    px, py = player_pos(e); px -= 7; py -= 7
    pid = e.r8(e.sym['gPlayerAvatar'] + 5)
    z0 = e.r8(e.sym['gObjectEvents'] + 0x24 * pid + 0xB) & 0xF   # currentElevation
    s0 = (px, py, z0)
    prev = {s0: None}; q = deque([s0]); goal = None
    while q:
        c = q.popleft()
        if c[:2] == (tx, ty):
            goal = c
            break
        for d, (dx, dy) in DIRS.items():
            n = (c[0] + dx, c[1] + dy)
            if not (0 <= n[0] < W and 0 <= n[1] < H):
                continue
            if d[0] in IMPASS.get(G(c[0], c[1])[0], ''):
                continue
            beh, col, z = G(*n)
            if OPP[d][0] in IMPASS.get(beh, ''):
                continue
            if beh in JUMPS:
                # a ledge: only hopped over in its own direction, landing one further
                if JUMPS[beh] != d:
                    continue
                n = (n[0] + dx, n[1] + dy)
                if not (0 <= n[0] < W and 0 <= n[1] < H):
                    continue
                beh, col, z = G(*n)
            if (col and n != (tx, ty)) or beh in WATER:
                continue
            if c[2] and z not in (0, 15) and z != c[2]:
                continue
            nz = c[2] if (z == 15 or G(c[0], c[1])[2] == 15) else z
            ns = (n[0], n[1], nz)
            if ns in prev:
                continue
            prev[ns] = (c, d); q.append(ns)
    if goal is None:
        return None
    path = []; c = goal
    while prev[c]:
        c, d = prev[c]; path.append(d)
    return path[::-1]


def walk_to(e, tx, ty, maxsteps=300, log=print):
    """Walk (BFS over passable tiles, map coordinates) to (tx, ty) on this map,
    playing through any scene that starts on the way."""
    start = cur_map(e)
    for _ in range(maxsteps):
        path = _path(e, tx, ty)
        if path is None:
            log('    no path to %s' % ((tx, ty),))
            return False
        if not path:
            return True
        step(e, path[0])
        e.f(16)   # a ledge hop takes longer than a step
        if e.r8(e.sym['sScriptContext2Enabled']) or e.cb2() != e.sym['CB2_Overworld']:
            finish_script(e, log)
        if cur_map(e) != start:
            e.f(60)
            return True
    return False


def report(name, ok, detail=''):
    print('%-28s %s %s' % (name, 'OK ' if ok else 'BAD', detail))
    return ok


def scene_cinnabar(e):
    setup(e, kanto_badges=6)
    msgs, _ = talk_to(e, 'MAP_CINNABAR_ISLAND', 9, 6)
    return report('cinnabar blue teleports', flag(e, 'FLAG_BLUE_IN_CINNABAR') and not flag(e, 'FLAG_VIRIDIAN_GYM_BLUE'))


def scene_blaine(e):
    setup(e, kanto_badges=6)
    msgs, out = talk_to(e, 'MAP_SEAFOAM_GYM', 6, 3)
    print_enemy(msgs)
    return report('blaine volcano badge', out == 1 and flag(e, 'FLAG_ENGINE_VOLCANOBADGE') and flag(e, 'FLAG_BEAT_BLAINE')
                  and not flag(e, 'FLAG_SEAFOAM_GYM_GYM_GUIDE'))


def scene_viridian(e):
    setup(e, kanto_badges=7, clear=['FLAG_VIRIDIAN_GYM_BLUE'], flags=['FLAG_BLUE_IN_CINNABAR'])
    msgs, out = talk_to(e, 'MAP_VIRIDIAN_GYM', 2, 2)
    print_enemy(msgs)
    return report('viridian blue earth badge', out == 1 and flag(e, 'FLAG_ENGINE_EARTHBADGE') and flag(e, 'FLAG_BEAT_BLUE'))


def scene_oak(e, badges=8):
    setup(e, kanto_badges=badges)
    msgs, out = talk_to(e, 'MAP_OAKS_LAB', 6, 3)
    opened = flag(e, 'FLAG_OPENED_MT_SILVER')
    return report('oak with %d kanto badges' % badges, opened == (badges == 8), 'opened=%d' % opened)


def mapname(e):
    import json
    g, n = cur_map(e)
    groups = json.load(open(ROMDIR + '/data/maps/map_groups.json'))
    return groups[groups['group_order'][g]][n]


def go(e, x, y, then=None):
    walk_to(e, x, y)
    if then:
        step(e, then)
        e.f(60)
    print('    at %s %s' % (mapname(e), tuple(v - 7 for v in player_pos(e))))


def scene_gate(e, opened=True):
    """Route 26 -> Victory Road Gate -> Route 28 -> Mt. Silver -> Silver Cave Room 3."""
    setup(e, kanto_badges=8, flags=['FLAG_OPENED_MT_SILVER'] if opened else [])
    warp(e, 'MAP_VICTORY_ROAD_GATE', 7, 9)
    go(e, 4, 10, 'DOWN')       # Route 28's mat (the black belt stands on it until Mt. Silver opens)
    return mapname(e)


def edge(e, side):
    """Walk off the map edge on `side` (through the map connection)."""
    w, h, B = layout_info(e)
    W, H = w - 15, h - 14
    cands = []
    for i in range(H if side in ('LEFT', 'RIGHT') else W):
        x, y = {'LEFT': (0, i), 'RIGHT': (W - 1, i), 'UP': (i, 0), 'DOWN': (i, H - 1)}[side]
        if B(x + 7, y + 7)[1] == 0 and _path(e, x, y) is not None:
            cands.append((len(_path(e, x, y)), x, y))
    if not cands:
        print('    no way off the %s edge' % side)
        return
    _, x, y = min(cands)
    go(e, x, y, side)


def credits_to_field(e, maxframes=60 * 60 * 20, log=print):
    """Follow Red's credits until the overworld is back; returns the frames taken."""
    rev = {}
    for k, v in e.sym.items():
        rev.setdefault(v, k)
    last = None; fr = 0; shots = 0
    while fr < maxframes:
        e.f(30); fr += 30
        c = e.cb2()
        if c != last:
            log('    %6d %s' % (fr, rev.get(c, hex(c)))); last = c
        if c == e.sym['CB2_Overworld'] and fr > 120 and not e.r8(e.sym['sScriptContext2Enabled']):
            break
        if c == e.sym.get('CB2_RunCreditsSequence') and fr % 3000 == 0 and shots < 4:
            e.shot(OUT + '/credits%d.png' % shots); shots += 1
        if fr % 600 == 0:
            e.press('A')   # "THE END" waits for a button
    e.f(120)
    return fr


def scene_red(e, state=None):
    """Talk to Red in Silver Cave Room 3, beat him, watch the credits."""
    if state:
        e.ls(state); e.f(5)
    else:
        setup(e, kanto_badges=8, flags=['FLAG_OPENED_MT_SILVER'])
        warp(e, 'MAP_SILVER_CAVE_ROOM_3', 9, 11)
        face(e, 'UP')
    e.press('A'); e.f(10)
    msgs, out = finish_script(e)
    print_enemy(msgs)
    fr = credits_to_field(e)
    where = mapname(e), tuple(v - 7 for v in player_pos(e))
    e.shot(OUT + '/after_red.png')
    e.ss(OUT + '/after_red.ss')
    ok = out == 1 and where == ('SilverCaveOutside', (23, 20)) and flag(e, 'FLAG_RED_IN_MT_SILVER')
    return report('red, credits, back at mt.silver', ok, '%s after %d frames' % (where, fr))


def scene_sandstorm(e):
    """Route 27 Sandstorm House: TM37 only for a lead with happiness >= 150."""
    setup(e)   # Lv.100 givemon Pokemon start at base happiness: she says no
    msgs, _ = talk_to(e, 'MAP_ROUTE_27_SANDSTORM_HOUSE', 2, 4)
    return report('sandstorm house (unhappy)', not flag(e, 'FLAG_GOT_TM37_SANDSTORM')
                  and any('more' in m or 'bond' in m or 'trust' in m for m in msgs[1:]), msgs[-1][:60] if msgs else '')


def scene_mtsilver(e):
    """Walk Route 26 gate -> Route 28 -> Mt. Silver Pokemon Center -> Rooms 1-3 to Red."""
    print(scene_gate(e, True))
    script(e, '\tsetvar VAR_REPEL_STEP_COUNT, 250\n')   # skip wild battles on the way
    edge(e, 'LEFT')
    go(e, 23, 19)            # Pokemon Center
    go(e, 7, 8, 'DOWN')   # the Center's mat (FireRed's room)
    go(e, 18, 11)            # Silver Cave
    go(e, 15, 1); go(e, 11, 5)
    go(e, 9, 11); face(e, 'UP')
    return report('walk to red', mapname(e) == 'SilverCaveRoom3' and player_pos(e) == (16, 18))


def save_and_continue(e):
    """Save (the start menu's save dialog), soft-reset, Continue: where are we?"""
    before = mapname(e), player_pos(e)
    run_script(e, '\tspecial SaveGame\n\twaitstate\n\treleaseall\n\tend\n')
    for _ in range(40):
        e.press('A', 2, 20)
        if not e.r8(e.sym['sScriptContext2Enabled']) and e.cb2() == e.sym['CB2_Overworld']:
            break
    e.f(60)
    e.f(10, 'A', 'B', 'START', 'SELECT')   # soft reset
    seen = set()
    for i in range(300):
        e.f(20)
        seen.add(e.cb2())
        if e.cb2() == e.sym['CB2_Overworld'] and e.sym['CB2_MainMenu'] in seen:
            e.f(120)
            break
        e.press('A' if i % 4 else 'START')
    after = mapname(e), player_pos(e)
    ok = before == after and e.sym['CB2_MainMenu'] in seen
    return report('save after credits, continue', ok, '%s -> %s' % (before, after))


SCENES = ['cinnabar', 'blaine', 'viridian', 'oak7', 'oak', 'gate_closed', 'sandstorm', 'mtsilver']   # mtsilver ends with Red and the credits

if __name__ == '__main__':
    results = {}
    for s in sys.argv[1:] or SCENES:
        print('== ' + s)
        e = new_emu()
        if s == 'oak7':
            r = scene_oak(e, 7)
        elif s == 'gate_closed':
            r = report('gate blocked before oak', scene_gate(e, False) == 'VictoryRoadGate')
        elif s == 'mtsilver':
            r = scene_mtsilver(e)
            if r:
                e.ss(OUT + '/eg_red.ss')
                r = scene_red(e, OUT + '/eg_red.ss') and save_and_continue(e)
        else:
            r = globals()['scene_' + s](e)
        e.shot(OUT + '/eg_%s.png' % s)
        results[s] = r
        e.p.kill()
    print('\n'.join('%-12s %s' % (k, 'OK' if v else 'BAD') for k, v in results.items()))
