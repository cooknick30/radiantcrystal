"""Story play-test helpers: a post-League save, warps, walking, talking.

    from kanto import *
    e = Emu(); base(e)                  # strong party, Johto badges, E4 beaten, key items
    warp(e, 'MAP_VERMILION_CITY', 9, 6)
    walk(e, 'UP', 3); log = talk(e)     # press A until the script ends (battles are played)
    flag(e, 'FLAG_BEAT_MISTY'); var(e, 'VAR_SCENE_POWER_PLANT')

`const(name)` evaluates any engine constant (FLAG_*, VAR_*, MAP_*, ITEM_*) with the C
preprocessor, so test scripts can use the names in include/constants.
"""
import sys, os, re, subprocess, struct
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from battle import *
from enc import warp, player_pos

UNIX = 1700000000 + 3600 * 4   # a Tuesday, ~ 2pm UTC (day)
_C = {}


def const(name):
    """Value of an engine constant (macro expression) via the C preprocessor."""
    if isinstance(name, int):
        return name
    if name in _C:
        return _C[name]
    hdrs = ['constants/flags.h', 'constants/vars.h', 'constants/items.h', 'constants/maps.h',
            'constants/species.h', 'constants/songs.h', 'constants/opponents.h', 'constants/heal_locations.h', 'constants/event_objects.h', 'constants/moves.h', 'constants/day_night.h']
    src = ''.join('#include "%s"\n' % h for h in hdrs) + '@@ %s\n' % name
    out = subprocess.run(['cpp', '-P', '-I', ROMDIR + '/include', '-I', ROMDIR], input=src,
                         capture_output=True, text=True).stdout
    expr = out.split('@@')[-1].strip()
    _C[name] = int(eval(expr.replace('u', '')))
    return _C[name]


SB1_FLAGS, SB1_VARS, SB1_CFLAGS, SB1_CVARS = 0x1270, 0x139C, 0x3598, 0x3648


def _flag_addr(e, f):
    f = const(f)
    sb = e.r32('gSaveBlock1Ptr')
    if 0x1000 <= f < 0x1000 + 0xB0 * 8:
        return sb + SB1_CFLAGS + (f - 0x1000) // 8, f & 7
    return sb + SB1_FLAGS + f // 8, f & 7


def flag(e, f):
    a, b = _flag_addr(e, f)
    return bool(e.r8(a) >> b & 1)


def var(e, v):
    v = const(v)
    sb = e.r32('gSaveBlock1Ptr')
    if v >= 0x5000:
        return e.r16(sb + SB1_CVARS + 2 * (v - 0x5000))
    return e.r16(sb + SB1_VARS + 2 * (v - 0x4000))


def map_id(e):
    sb = e.r32('gSaveBlock1Ptr')
    g, n = e.r(sb + 4, 2)
    return (n | g << 8)


def map_name(e):
    mid = map_id(e)
    for l in open(ROMDIR + '/include/constants/map_groups.h'):
        m = re.match(r'#define (MAP_\w+)\s+\((\d+) \| \((\d+) << 8\)\)', l)
        if m and int(m.group(2)) | int(m.group(3)) << 8 == mid:
            return m.group(1)
    return hex(mid)


def has_item(e, item, n=1):
    run_script(e, '\tcheckitem %s, %d\n\tcopyvar 0x8000, VAR_RESULT\n\treleaseall\n\tend\n' % (item, n))
    e.f(4)
    return e.r16(e.sym['gSpecialVar_0x8000']) != 0


def script(e, body, frames=30):
    """Run event-script lines (each ends with a newline-separated command list)."""
    if not body.rstrip().endswith('end'):
        body = body.rstrip('\n') + '\n\treleaseall\n\tend\n'
    run_script(e, body)
    e.f(frames)


PARTY = [('SPECIES_MEWTWO', 100), ('SPECIES_TYPHLOSION', 100), ('SPECIES_FERALIGATR', 100),
         ('SPECIES_TYRANITAR', 100), ('SPECIES_DRAGONITE', 100), ('SPECIES_LUGIA', 100)]
KEY_ITEMS = ['ITEM_SS_TICKET', 'ITEM_HM01', 'ITEM_HM02', 'ITEM_HM03', 'ITEM_HM04', 'ITEM_HM05', 'ITEM_HM06', 'ITEM_HM07']
POST_E4_FLAGS = ['FLAG_SYS_POKEMON_GET', 'FLAG_SYS_POKEDEX_GET', 'FLAG_RIVAL_NAMED', 'FLAG_SYS_POKEGEAR_GET', 'FLAG_SYS_HAS_MAP_CARD',
                 'FLAG_SYS_HAS_RADIO_CARD', 'FLAG_ENGINE_PHONE_CARD', 'FLAG_SYS_GAME_CLEAR', 'FLAG_BEAT_ELITE_FOUR',
                 'FLAG_GOT_SS_TICKET_FROM_ELM', 'FLAG_CLEARED_RADIO_TOWER', 'FLAG_CLEARED_ROCKET_HIDEOUT',
                 'FLAG_BEAT_ELITE_4_WILL', 'FLAG_BEAT_ELITE_4_KOGA', 'FLAG_BEAT_ELITE_4_BRUNO',
                 'FLAG_BEAT_ELITE_4_KAREN', 'FLAG_BEAT_CHAMPION_LANCE',
                 # HallOfFameEnterScript
                 'FLAG_TELEPORT_GUY', 'FLAG_RIVAL_SPROUT_TOWER', 'FLAG_OLIVINE_PORT_SPRITES_BEFORE_HALL_OF_FAME',
                 # the GS Ball is already handed over, or its scene would meet every test that walks
                 # into Goldenrod's Center (crystal_events.py gs_ball clears this and plays it)
                 'FLAG_GOT_GS_BALL_FROM_GOLDENROD_POKEMON_CENTER'] + ['FLAG_BADGE0%d_GET' % i for i in range(1, 9)]

POST_E4_CLEAR = ['FLAG_RED_IN_MT_SILVER', 'FLAG_OLIVINE_PORT_SPRITES_AFTER_HALL_OF_FAME']


def base(e, path=None, flags=(), clear=()):
    """Post-League start: new game state + strong party, Johto badges, E4 flags, S.S. Ticket, HMs.
    Saved to out/kanto_base.ss and reused."""
    path = path or os.path.join(OUT, 'kanto_base%s.ss' % SS_TAG)
    e.time(UNIX)
    rom = os.path.getmtime(ROMDIR + '/CrystalDust_legacy.gba')
    if not os.path.exists(OW_STATE) or os.path.getmtime(OW_STATE) < rom:
        subprocess.run([sys.executable, os.path.join(HERE, 'boot.py')], check=True, capture_output=True)
    if os.path.exists(path) and os.path.getmtime(path) > rom and not flags and not clear:
        e.ls(path); e.f(2)
        return
    e.ls(OW_STATE); e.f(5)
    body = ''.join('\tgivemon %s, %d, ITEM_NONE\n' % m for m in PARTY)
    body += ''.join('\tadditem %s\n' % i for i in KEY_ITEMS)
    known = set(re.findall(r'#define (FLAG_\w+)', open(ROMDIR + '/include/constants/flags.h').read() +
                           open(ROMDIR + '/include/constants/crystal_flags.h').read()))
    body += ''.join('\tsetflag %s\n' % f for f in list(POST_E4_FLAGS) + list(flags) if f in known)
    body += ''.join('\tclearflag %s\n' % f for f in list(POST_E4_CLEAR) + list(clear) if f in known)
    body += '\taddmoney 500000, 0\n\treleaseall\n\tend\n'
    run_script(e, body); e.f(60)
    # The script above can take longer than that (VBA-M): a caller that starts
    # its own script at once would cut it off before the flags are set.
    for _ in range(300):
        if not e.r8(e.sym['sScriptContext2Enabled']):
            break
        e.f(4)
    e.f(10)
    # options: fast text, SET battle style (no switch prompt), battle animations off
    sb2 = e.r32('gSaveBlock2Ptr')
    o = e.r16(sb2 + 0x14)
    e.w16(sb2 + 0x14, (o & ~7) | 2 | 1 << 9 | 1 << 10)
    if not flags and not clear:
        e.ss(path)


def busy(e):
    return e.r8(e.sym['sScriptContext2Enabled']) or e.cb2() != e.sym['CB2_Overworld']


def wait_idle(e, maxf=600):
    for _ in range(maxf // 4):
        if not busy(e):
            return True
        e.f(4)
    return False


DIRS = {'UP': (0, -1), 'DOWN': (0, 1), 'LEFT': (-1, 0), 'RIGHT': (1, 0)}


def step(e, d):
    """One step (or a turn if facing elsewhere). Returns the new position."""
    p0 = player_pos(e)
    for i in range(30):
        e.f(1, d)
        if player_pos(e) != p0:
            break
    e.f(14)
    return player_pos(e)


def walk(e, d, n=1, stop_on_script=True):
    for _ in range(n):
        p0 = player_pos(e)
        p = step(e, d)
        if p == p0:
            p = step(e, d)   # first press may only turn the player
        if stop_on_script and busy(e):
            return False
    return True


FACING = {'DOWN': 1, 'UP': 2, 'LEFT': 3, 'RIGHT': 4}


def facing(e):
    oid = e.r8(e.sym['gPlayerAvatar'] + 5)
    return e.r8(e.sym['gObjectEvents'] + 0x24 * oid + 0x18) & 0xF


def face(e, d):
    """Turn the player to face `d` (waits until the turn has happened)."""
    e.f(8)
    for _ in range(5):
        if facing(e) == FACING[d]:
            break
        e.f(2, d)
        e.f(10)
    e.f(4)


def tasks(e):
    out = []
    base_ = e.sym['gTasks']
    for i in range(16):
        t = e.r(base_ + 0x28 * i, 0x28)
        func, active = struct.unpack('<I', t[0:4])[0] & ~1, t[4]
        if active:
            out.append(func)
    return out


def yesno_open(e):
    f = e.sym.get('Task_HandleYesNoInput')
    return f is not None and (f & ~1) in tasks(e)


def multichoice_open(e):
    f = e.sym.get('Task_HandleMultichoiceInput')
    return f is not None and (f & ~1) in tasks(e)


def grid_open(e):
    f = e.sym.get('Task_HandleMultichoiceGridInput')
    return f is not None and (f & ~1) in tasks(e)


def BATTLE_CB2(e):
    return {e.sym[n] & ~1 for n in ('BattleMainCB2', 'CB2_InitBattle', 'CB2_HandleStartBattle',
                                     'CB2_InitBattleInternal', 'CB2_PreInitMultiBattle') if n in e.sym}


def talk(e, answers=(), maxf=60 * 120, log=None, press=True, battle_log=None, choose=None):
    """Press A (or start by A) and follow the script until the player is free again.
    `answers`: list of True/False for successive yes/no boxes (default yes).
    Battles are played with run_battle. Returns the list of texts shown."""
    texts = []
    answers = list(answers)
    last = None
    sv4 = e.sym['gStringVar4']
    e.w8(sv4, 0xFF)
    if press:
        e.press('A')
    fr = 0
    idle = 0
    pending = None
    while fr < maxf:
        s = decode(e.r(sv4, 400))
        if s != last:
            last = s
            if s.strip():
                texts.append(s)
                if log: log('  TEXT: ' + s.replace('\\n', ' ').replace('\\l', ' ').replace('\\p', ' '))
        if e.cb2() in BATTLE_CB2(e):
            out = run_battle(e, log=battle_log or (lambda *_: None))
            if out is None: e.shot(OUT + '/stuck_battle.png')
            texts.append('<BATTLE outcome=%s>' % out)
            if log: log('  BATTLE outcome %s' % out)
            if out is None:
                raise RuntimeError('battle did not finish')
            continue
        if yesno_open(e):
            a = answers.pop(0) if answers else True
            if log: log('  YESNO -> %s' % a)
            e.f(10)
            if not a:
                e.press('DOWN', 2, 6)
            e.press('A', 2, 10)
            fr += 20
            continue
        if grid_open(e):                   # a grid menu (Earl's blackboard): B leaves it
            e.f(10)
            e.press('B', 2, 10)
            fr += 20
            continue
        if multichoice_open(e) and choose is not None:
            if pending is None:            # a new menu: take the next answer
                pending = choose.pop(0) if isinstance(choose, list) else choose
                if log: log('  MULTICHOICE -> %d' % pending)
            cur = e.sym['sMenu'] + 2
            for _ in range(12):            # set the cursor absolutely (an A can be eaten)
                if e.r8(cur) == pending:
                    break
                e.press('DOWN' if e.r8(cur) < pending else 'UP', 2, 6)
            e.press('A', 2, 10)
            for _ in range(30):
                if not multichoice_open(e):
                    pending = None
                    break
                e.f(2)
            continue
        if not busy(e):
            idle += 1
            if idle > 6:
                break
            e.f(4)
        else:
            idle = 0
            e.f(4, 'A') if fr % 16 == 0 else e.f(4)
        fr += 4
    return texts


def show(texts):
    for t in texts:
        print('   |', t.replace('\\n', ' ').replace('\\l', ' ').replace('\\p', ' / '))


def objects(e):
    """Visible object events: (localId, x, y, graphicsId)."""
    out = []
    for i in range(16):
        o = e.r(e.sym['gObjectEvents'] + 0x24 * i, 0x24)
        if o[0] & 1 and not (o[1] & 0x20):  # active, not invisible
            x, y = struct.unpack('<hh', o[0x10:0x14])
            out.append((o[8], x - 7, y - 7, o[5]))
    return out


def pos(e):
    """Player position in map coordinates (as in map.json / Crystal)."""
    x, y = player_pos(e)
    return x - 7, y - 7


def last_heal(e):
    """SaveBlock1.lastHealLocation as (map name, x, y)."""
    sb = e.r32('gSaveBlock1Ptr')
    g, n, w, _, x, y = struct.unpack('<bbbbhh', e.r(sb + 0x1C, 8))
    mid = n | g << 8
    for l in open(ROMDIR + '/include/constants/map_groups.h'):
        m = re.match(r'#define (MAP_\w+)\s+\((\d+) \| \((\d+) << 8\)\)', l)
        if m and int(m.group(2)) | int(m.group(3)) << 8 == mid:
            return m.group(1), x, y
    return hex(mid), x, y


WATER = {0x10, 0x11, 0x12, 0x13, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1A, 0x1B}


def _passable(e):
    from enc import layout_info
    w, h, B = layout_info(e)
    occ = {(x, y) for (lid, x, y, g) in objects(e) if lid != 255}
    def ok(x, y):
        gx, gy = x + 7, y + 7
        if not (7 <= gx < w - 8 and 7 <= gy < h - 7) or (x, y) in occ:
            return False
        b, c = B(gx, gy)
        return c == 0 and b not in WATER
    return ok


def local_warps(e):
    """Warps of the current map that lead elsewhere on the same map: (x, y) -> (x, y)."""
    ev = e.r32(e.sym['gMapHeader'] + 4)
    n = e.r8(ev + 1)
    wp = e.r32(ev + 8)
    raw = e.r(wp, 8 * n) if n else b''
    ws = [struct.unpack('<hhBBBB', raw[i * 8:i * 8 + 8]) for i in range(n)]
    sb = e.r32('gSaveBlock1Ptr')
    g, m = struct.unpack('<bb', e.r(sb + 4, 2))
    out = {}
    for x, y, _, wid, mnum, mgrp in ws:
        if (mgrp, mnum) == (g & 0xFF, m & 0xFF) and wid < n:
            out[(x, y)] = ws[wid][0:2]
    return out


def path_to(e, tx, ty, adjacent=False):
    """BFS over the collision map; returns a list of directions."""
    from collections import deque
    ok = _passable(e)
    jumps = local_warps(e)
    start = pos(e)
    goals = {(tx, ty)} if not adjacent else {(tx + dx, ty + dy) for dx, dy in DIRS.values()}
    prev = {start: None}
    q = deque([start])
    while q:
        p = q.popleft()
        if p in goals:
            out = []
            while prev[p]:
                p0, d = prev[p]
                out.append(d)
                p = p0
            return out[::-1]
        for d, (dx, dy) in DIRS.items():
            n = (p[0] + dx, p[1] + dy)
            if n in jumps and n not in goals:
                n = jumps[n]   # a warp pad to elsewhere on this map
            if n not in prev and (ok(*n) or n in goals and not adjacent and n == (tx, ty)):
                prev[n] = (p, d)
                q.append(n)
    return None


def goto(e, tx, ty, log=None, maxtries=8):
    """Walk to (tx, ty); scripts/battles that start on the way are played (talk).
    Returns the texts of any scripts that ran."""
    texts = []
    for _ in range(maxtries):
        if pos(e) == (tx, ty):
            break
        p = path_to(e, tx, ty)
        if p is None:
            raise RuntimeError('no path from %s to %s' % (pos(e), (tx, ty)))
        for d in p:
            if not walk(e, d):
                texts += talk(e, press=False, log=log)
                break
            if pos(e) == (tx, ty):
                break
    if busy(e):
        texts += talk(e, press=False, log=log)
    return texts


def talk_to(e, lid, log=None, **kw):
    """Walk next to object `lid`, face it and talk (scripts met on the way are played)."""
    texts = []
    for attempt in range(12):
        live = {o[0]: (o[1], o[2]) for o in objects(e)}
        if lid in live:
            x, y = live[lid]
        else:
            t = templates(e).get(lid)
            if not t:
                raise RuntimeError('no object %d (have %s)' % (lid, objects(e)))
            x, y = t[0], t[1]
        px, py = pos(e)
        if lid in live and abs(x - px) + abs(y - py) == 1:
            d = {(0, -1): 'UP', (0, 1): 'DOWN', (-1, 0): 'LEFT', (1, 0): 'RIGHT'}[(x - px, y - py)]
            face(e, d)
            return texts + talk(e, log=log, **kw)
        p = path_to(e, x, y, adjacent=True)
        if not p:
            e.f(30)   # a wandering NPC may be in the way
            continue
        for d in p[:6]:
            if not walk(e, d):
                texts += talk(e, press=False, log=log)
                break
    raise RuntimeError('could not reach object %d at %s from %s' % (lid, (x, y), pos(e)))

def templates(e):
    """Object templates of the current map: localId -> (x, y, script address, flag)."""
    sb = e.r32('gSaveBlock1Ptr')
    n = e.r8(e.r32(e.sym['gMapHeader'] + 4))   # gMapHeader.events->objectEventCount
    raw = e.r(sb + 0xC70, 0x18 * 64)
    out = {}
    for i in range(n):
        t = raw[i * 0x18:(i + 1) * 0x18]
        if t[0] == 0 and t[1] == 0:
            continue
        x, y = struct.unpack('<hh', t[4:8])
        out[t[0]] = (x, y, struct.unpack('<I', t[0x10:0x14])[0], struct.unpack('<H', t[0x14:0x16])[0])
    return out


def open_pokegear(e):
    """START menu -> POKéGEAR (4th entry with a Pokédex)."""
    e.w8('sStartMenuCursorPos', 0)
    e.press('START', 2, 30)
    for _ in range(3):
        e.press('DOWN', 2, 8)
    e.press('A', 2, 90)


def radio(e, freq, listen=240, close=True):
    """Open the Pokégear, go to the radio card, tune to `freq` MHz (e.g. 20.0), listen, close.
    Returns the station byte and the music playing while tuned."""
    pg = e.sym['sPokegearStruct']
    open_pokegear(e)
    for _ in range(4):
        if e.r8(pg + 0x1A) == 3:
            break
        e.press('SELECT', 2, 40)
    want = int(freq * 2 - 1)
    for _ in range(60):
        st = e.r8(pg + 0x1D)
        if st == want:
            break
        e.press('RIGHT' if st < want else 'LEFT', 2, 6)
    e.f(listen)
    song = e.r16(e.sym['sCurrentMapMusic']) if 'sCurrentMapMusic' in e.sym else None
    if close:
        close_pokegear(e)
    return e.r8(pg + 0x1D), song


def close_pokegear(e):
    """B out of the Pokégear, then out of the START menu it returns to."""
    e.press('B', 2, 90)
    e.f(30)
    e.press('B', 2, 20)


def grid(e):
    """Print the current map's collision (# solid, ~ water-ish behaviour, . walkable)."""
    from enc import layout_info
    w, h, B = layout_info(e)
    for y in range(7, h - 7):
        row = ''
        for x in range(7, w - 8):
            b, c = B(x, y)
            row += '#' if c else ('~' if b in (0x10, 0x11, 0x12, 0x13, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1A, 0x1B) else '.')
        print('%2d %s' % (y - 7, row))


def beaten(e, trainer):
    """Trainer flag of TRAINER_x (set by trainerbattle)."""
    return flag(e, const('TRAINER_FLAGS_START') + const(trainer))
