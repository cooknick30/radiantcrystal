"""Pokémon Centers on FireRed's floor plan, end to end: every Center entered
by its door and left by the mat, everyone talked to (the nurse heals), the
escalator up and back down, the PC, the magazine rack and the wall map, the
scripted scenes that walk someone through the room (Bill in Ecruteak, Elm's
aide in Violet, Eusine in Celadon, the GS Ball receptionist in Goldenrod),
then save + Continue. Upstairs (FireRed's Cable Club floor): the three
attendants over the counter, the gates, the PC, save + Continue, and the walks
into and out of the link rooms that nothing plays in this version. The Indigo
Plateau's Center (FireRed's own room for it): doors, nurse, shop, PC, wall
map, the man who teleports you home, escalator, the Elite Four's door, the
rival's ambush, save + Continue.
Screenshots go to out/regress/<emu>/pokecenter/.
Exit status 1 on any failure.

    python3 porting/playtest/regress/pokecenter.py            (add "indigo" for that room alone)
    EMU_HOST=hr VBAM_CORE=.deps/vbam/vbam_libretro.so python3 porting/playtest/regress/pokecenter.py
"""
import glob
import json
import os
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(HERE))
from emu import *  # noqa: E402,F401
from enc import warp  # noqa: E402
from kanto import (objects, base, pos, map_name, goto, walk, face, talk, talk_to, templates,  # noqa: E402
                   wait_idle, busy, script, last_heal, const)
from kanto import flag as flag_set, var as var_value  # noqa: E402
import endgame as EG  # noqa: E402

EMU = 'vbam' if os.environ.get('EMU_HOST') == 'hr' else 'mgba'
SHOTS = os.path.join(OUT, 'regress', EMU, 'pokecenter')
os.makedirs(SHOTS, exist_ok=True)
fails = []


def check(what, ok, got=''):
    print(('ok   ' if ok else 'FAIL ') + what + (' (%s)' % (got,) if got else ''), flush=True)
    if not ok:
        fails.append(what)


def where(e):
    return map_name(e), pos(e)


def shot(e, name):
    e.shot(os.path.join(SHOTS, name + '.png'))


def push(e, d, frames=40):
    """Hold a direction (onto the mat's edge, the escalator, a door) and wait for the warp."""
    e.f(frames, d)
    wait_idle(e, 900)
    e.f(30)


def centers():
    """[(map constant, map folder, outside map constant, door x, door y)] of the FireRed-plan Centers."""
    lays = json.load(open(ROMDIR + '/data/layouts/layouts.json'))['layouts']
    ids = {l['id'] for l in lays if l and l.get('secondary_tileset') == 'gTileset_FrlgPokemonCenter'
           and l['width'] == 15}       # the Indigo Plateau's (25 wide) has its own test
    maps = {}
    for f in sorted(glob.glob(ROMDIR + '/data/maps/*/map.json')):
        m = json.load(open(f))
        if m.get('layout') in ids:
            maps[m['id']] = m['name']
    out = []
    for f in sorted(glob.glob(ROMDIR + '/data/maps/*/map.json')):
        m = json.load(open(f))
        for w in m.get('warp_events', []):
            if w['dest_map'] in maps and m['id'] not in maps and 'POKECENTER_2F' not in m['id'] \
                    and 'POKEMON_CENTER_2F' not in m['id'] and 'ADMIN' not in m['id']:
                out.append((w['dest_map'], maps.pop(w['dest_map']), m['id'], w['x'], w['y']))
    return out, maps


def people(e, label):
    """Talk to everyone in the room (the nurse over her counter)."""
    shown = {o[0]: o[1:3] for o in objects(e)}
    for lid, t in sorted(templates(e).items()):
        if lid not in shown:        # hidden by its flag, or kept off the map until a scene
            continue
        texts = []
        for _ in range(4):      # one that walks about may step away as we turn to him
            try:
                if shown[lid] == (7, 2):
                    goto(e, 7, 4)
                    face(e, 'UP')
                    texts = talk(e)
                else:
                    texts = talk_to(e, lid)
            except RuntimeError as err:
                print('     ' + str(err))
                texts = []
            if texts:
                break
        check('%s: talk to object %d' % (label, lid), bool(texts), texts[:1])


def party_hp(e, slot=0):
    raw = e.r(e.sym['gPlayerParty'] + 100 * slot + 0x56, 4)
    return struct.unpack('<HH', raw)


def watch(e, frames=900, a_every=24):
    """Let a scene run (A every so often for its text) and return where
    everyone was seen: {local id: [(x, y), ...]} with 255 the player."""
    seen = {}
    for i in range(frames // 4):
        e.f(4, 'A') if i % (a_every // 4) == 0 else e.f(4)
        for lid, x, y, _ in objects(e):
            if not seen.get(lid) or seen[lid][-1] != (x, y):
                seen.setdefault(lid, []).append((x, y))
        if i > 30 and not busy(e):
            break
    return seen


def metatile(e, x, y):
    """(metatile id, solid?) of a map square as the game has it now."""
    width = struct.unpack('<i', e.r(e.sym['gBackupMapLayout'], 4))[0]
    v = e.r16(e.sym['gBackupMapData'] + 2 * (width * (y + 7) + x + 7))
    return v & 0x3FF, bool(v & 0xC00)


GATE, OPEN_FLOOR = 0x2F9, 0x2C5     # FireRed's counter gate, and the floor it opens to


F = 'MAP_POKECENTER_2F'
UPSTAIRS_STATE = os.path.join(SHOTS, 'upstairs.ss')


def fresh(e, flags=''):
    """Back at the top of the escalator, just come up from Cherrygrove."""
    e.ls(UPSTAIRS_STATE); e.f(5)
    script(e, '\tsetflag FLAG_GAVE_MYSTERY_EGG_TO_ELM\n' + flags + '\tend\n')


def upstairs(e, C):
    """The floor upstairs, from the top of Cherrygrove's escalator."""
    check('escalator -> off its top step upstairs', where(e) == (F, (2, 6)), where(e))
    obj = {o[0]: o[1:3] for o in objects(e)}
    check('attendants behind the counter', obj.get(1) == (6, 2) and obj.get(2) == (10, 2) and obj.get(3) == (2, 2), obj)
    shot(e, '2F')
    e.ss(UPSTAIRS_STATE)

    # the attendants: Crystal's answer when no friend is on the cable, and nobody walks anywhere
    for lid, name, spot, open_flags in ((1, 'Trade Center', (6, 4), ''), (2, 'Colosseum', (10, 4), ''),
                                        (3, 'Time Capsule', (2, 4),
                                         '\tclearflag FLAG_MET_BILL\n\tclearflag FLAG_ENGINE_TIME_CAPSULE\n')):
        for yes in (True, False):
            fresh(e, open_flags)
            goto(e, *spot)
            face(e, 'UP')
            texts = talk(e, answers=[yes, True, True])
            e.f(30)
            said = ' / '.join(t.replace('\\n', ' ') for t in texts)
            want = 'not ready' if yes else ''
            check('%s attendant, %s: %s' % (name, 'YES' if yes else 'NO', 'friend not ready' if yes else 'nothing more'),
                  texts and want in said and ('not ready' in said) == yes and where(e) == (F, spot) and not busy(e),
                  (said[-60:], where(e)))
        if lid == 1:
            shot(e, '2F_trade')
    fresh(e)
    goto(e, 2, 4); face(e, 'UP')
    texts = talk(e)
    check('Time Capsule attendant answers before it opens too', texts and where(e) == (F, (2, 4)), texts[-1:])

    # the gates in the counter are shut, the doors behind them out of reach
    for gx in (5, 9):
        fresh(e)
        goto(e, gx, 4)
        e.f(40, 'UP'); e.f(20)
        check('gate (%d,3) is shut' % gx, where(e) == (F, (gx, 4)) and metatile(e, gx, 3) == (GATE, True),
              (where(e), metatile(e, gx, 3)))

    # the PC in the counter: opens, and shows its own art again afterwards
    fresh(e)
    goto(e, 3, 4); face(e, 'UP')
    before = metatile(e, 3, 3)
    e.press('A')
    for _ in range(60):
        e.f(4)
    lit = metatile(e, 3, 3)
    texts = talk(e, press=False)
    for _ in range(8):
        e.press('B', after=20)
    wait_idle(e, 600); e.f(30)
    check('PC upstairs opens', lit != before and where(e) == (F, (3, 4)), (before, lit, where(e)))
    check('PC shows its own art again when switched off', metatile(e, 3, 3) == before, (before, metatile(e, 3, 3)))
    shot(e, '2F_pc_after')

    # the link record machine (Crystal's sign): nothing to show without link battles, and no harm
    fresh(e)
    goto(e, 8, 4); face(e, 'UP')
    e.press('A'); e.f(40); wait_idle(e)
    check('link record machine leaves the player free', where(e) == (F, (8, 4)) and not busy(e), where(e))

    # save + Continue upstairs, then down to the town we came up from
    fresh(e)
    goto(e, 12, 6)
    ok = EG.save_and_continue(e)
    check('save + continue upstairs', ok and where(e) == (F, (12, 6)), where(e))
    shot(e, '2F_after_continue')
    goto(e, 2, 6)
    e.f(12, 'LEFT')
    for k in range(4):
        e.f(10)
        shot(e, 'escalator_down_%d' % k)
    for _ in range(40):
        e.f(10)
        if where(e) == (C, (2, 6)) and not busy(e):
            break
    check('stairs down -> off the foot of the escalator', where(e) == (C, (2, 6)), where(e))
    shot(e, 'after_escalator')


def heal_animation(e, tag):
    """In front of the nurse: her heal shows on the machine and the monitor, and heals."""
    from PIL import Image, ImageChops
    face(e, 'UP')
    e.w(e.sym['gPlayerParty'] + 0x56, struct.pack('<H', 1))
    ref = os.path.join(SHOTS, tag + 'heal_before.png')
    e.shot(ref)
    refim = Image.open(ref).convert('RGB')
    box = (80, 8, 150, 48)                       # the machine and the monitor
    best, lit = 0, 0
    e.press('A')
    for i in range(500):
        e.f(3, 'A') if i % 8 == 0 else e.f(3)
        p = os.path.join(SHOTS, 'heal_t.png')
        e.shot(p)
        d = ImageChops.difference(Image.open(p).convert('RGB').crop(box), refim.crop(box))
        n = sum(1 for px in d.getdata() if px != (0, 0, 0))
        if n:
            lit += 1
        if n > best:
            best = n
            os.replace(p, os.path.join(SHOTS, tag + 'heal_flash.png'))
        if i > 60 and not busy(e):
            break
    wait_idle(e)
    if os.path.exists(os.path.join(SHOTS, 'heal_t.png')):
        os.remove(os.path.join(SHOTS, 'heal_t.png'))
    hp, top = party_hp(e)
    check(tag + 'heal animation shows on the machine and monitor', best > 150 and lit > 20, (best, lit))
    check(tag + 'healed', hp == top, (hp, top))


I = 'MAP_INDIGO_PLATEAU_POKECENTER_1F'


def weekday(e, days):
    """Make today one of `days` (0 Sunday .. 6 Saturday) by the save's own
    day-of-week offset, which no emulator's clock has a say in."""
    off = e.r32(e.sym['gSaveBlock2Ptr']) + 0x98 + 5         # localTimeOffset.dayOfWeek
    for k in range(7):
        e.w8(off, k)
        script(e, '\tspecialvar VAR_RESULT, Crystal_GetWeekday\n\tend\n')
        if e.r16(e.sym['gSpecialVar_Result']) in days:
            return e.r16(e.sym['gSpecialVar_Result'])
    return None


def indigo(e):
    """The Indigo Plateau's Center on FireRed's own room for it: both doors
    in, nurse, shop, PC, wall map, the man who teleports you home, the
    escalator, the door to the Elite Four, the rival's ambush from each
    square before that door, save + Continue."""
    r23 = json.load(open(ROMDIR + '/data/maps/Route23/map.json'))
    doors = [(w['x'], w['y']) for w in r23['warp_events'] if w['dest_map'] == I]
    check('Indigo: Route 23 has its two doors', len(doors) == 2, doors)
    script(e, '\tclearflag FLAG_TELEPORT_GUY\n\tsetflag FLAG_INDIGO_PLATEAU_POKECENTER_RIVAL\n'
              '\tsetvar VAR_SCENE_INDIGO_PLATEAU_POKECENTER_1F, 0\n\tclearflag FLAG_BEAT_RIVAL_IN_MT_MOON\n\tend\n')
    script(e, '\tsetrespawn HEAL_LOCATION_NEW_BARK_TOWN\n\tend\n')
    before = last_heal(e)
    for dx, dy in doors:
        warp(e, 'MAP_ROUTE_23', dx, dy + 1)
        push(e, 'UP')
        check('Indigo: Route 23 door (%d,%d) -> mat' % (dx, dy), where(e) == (I, (11, 16)), where(e))
    check('Indigo: walking in makes the Plateau the blackout respawn',
          last_heal(e) != before and last_heal(e)[0] == 'MAP_ROUTE_23', (before, last_heal(e)))
    shot(e, 'indigo_mat')
    for x in (10, 12):
        goto(e, x, 16)
        e.f(40, 'DOWN'); e.f(40)
        check('Indigo: mat side square (%d,16) stays inside' % x, where(e) == (I, (x, 16)), where(e))
    tm = {lid: t[:2] for lid, t in templates(e).items()}
    check('Indigo: everyone on FireRed\'s squares',
          tm == {1: (13, 10), 2: (0, 7), 3: (16, 15), 4: (4, 9), 5: (7, 14), 6: (6, 14)}, tm)

    # nurse
    goto(e, 13, 12)
    e.f(20)
    shot(e, 'indigo_nurse')
    heal_animation(e, 'indigo_')
    check('Indigo: still in front of the nurse', where(e) == (I, (13, 12)), where(e))

    # the shop's clerk, over his counter
    from PIL import Image
    goto(e, 2, 7)
    face(e, 'LEFT')
    e.f(20)
    shot(e, 'indigo_shop_room')
    e.press('A'); e.f(40)
    opened = False
    for i in range(30):
        e.press('A', 2, 30)
        if e.cb2() != e.sym['CB2_Overworld']:
            opened = True
            break
    e.f(90)
    shot(e, 'indigo_shop')
    # the buy menu shows the room beside its list, and loads its own colours
    # over palette 11: nothing of the room may be drawn with that palette
    room = set(Image.open(os.path.join(SHOTS, 'indigo_shop_room.png')).convert('RGB').getdata())
    pane = set(Image.open(os.path.join(SHOTS, 'indigo_shop.png')).convert('RGB').crop((0, 40, 80, 104)).getdata())
    check('Indigo: the room beside the shop\'s list keeps its colours', pane <= room, sorted(pane - room)[:4])
    for _ in range(30):
        e.press('B', 2, 30)
        if e.cb2() == e.sym['CB2_Overworld'] and not busy(e):
            break
    wait_idle(e)
    check('Indigo: clerk sells over the counter', opened and where(e) == (I, (2, 7)) and not busy(e), (opened, where(e)))
    for y in (5, 6, 7, 8):
        goto(e, 2, y)
        e.f(30, 'LEFT'); e.f(10)
        check('Indigo: counter square (1,%d) is solid' % y, where(e) == (I, (2, y)), where(e))

    # PC and wall map
    goto(e, 17, 10)
    face(e, 'UP')
    before_pc = metatile(e, 17, 9)
    e.press('A'); e.f(90)
    check('Indigo: PC boots', busy(e))
    shot(e, 'indigo_pc')
    for _ in range(12):
        e.press('B', 2, 20)
        if not busy(e):
            break
    wait_idle(e); e.f(30)
    check('Indigo: PC closes and shows its own art again',
          not busy(e) and where(e) == (I, (17, 10)) and metatile(e, 17, 9)[0] == before_pc[0],
          (where(e), before_pc, metatile(e, 17, 9)))
    for x in (19, 20):
        goto(e, x, 10)
        face(e, 'UP')
        e.press('A'); e.f(60)
        for _ in range(20):
            if e.cb2() != e.sym['CB2_Overworld']:
                break
            e.press('A', 2, 30)
        opened = e.cb2() != e.sym['CB2_Overworld']
        e.f(60)
        for _ in range(20):
            e.press('B', 2, 30)
            if e.cb2() == e.sym['CB2_Overworld'] and not busy(e):
                break
        wait_idle(e)
        check('Indigo: wall map opens and closes from (%d,10)' % x, opened and where(e) == (I, (x, 10)), (opened, where(e)))

    # everyone else
    goto(e, 9, 14)
    e.f(20)
    shot(e, 'indigo_left_wing')
    for lid, who in ((3, 'the trainer pacing the room'), (6, 'Abra')):
        texts = []
        for _ in range(4):
            try:
                texts = talk_to(e, lid)
            except RuntimeError as err:
                print('     ' + str(err))
            if texts:
                break
        check('Indigo: talk to %s' % who, bool(texts) and where(e)[0] == I, texts[:1])
    texts = talk_to(e, 5, answers=[False])
    check('Indigo: the teleport man, NO: stays', bool(texts) and where(e)[0] == I and not busy(e), (texts[:1], where(e)))
    e.ss(os.path.join(SHOTS, 'indigo.ss'))
    texts = talk_to(e, 5, answers=[True])
    for _ in range(60):
        e.f(10)
        if where(e)[0] != I and not busy(e):
            break
    check('Indigo: the teleport man, YES: home to New Bark Town', where(e) == ('MAP_NEW_BARK_TOWN', (13, 6)), where(e))
    e.ls(os.path.join(SHOTS, 'indigo.ss')); e.f(5)

    # the escalator up and back down
    goto(e, 2, 14)
    e.f(12, 'LEFT')
    for k in range(4):
        e.f(10)
        shot(e, 'indigo_escalator_up_%d' % k)
    for _ in range(40):
        e.f(10)
        if where(e) == (F, (2, 6)) and not busy(e):
            break
    check('Indigo: escalator -> off its top step upstairs', where(e) == (F, (2, 6)), where(e))
    e.f(30)
    e.f(12, 'LEFT')
    for _ in range(50):
        e.f(10)
        if where(e) == (I, (2, 14)) and not busy(e):
            break
    check('Indigo: stairs down -> off the foot of the escalator', where(e) == (I, (2, 14)), where(e))
    shot(e, 'indigo_after_escalator')

    # the door to the Elite Four, and nobody ambushes on the wrong day or before Mt. Moon
    e.ss(os.path.join(SHOTS, 'indigo.ss'))
    day = weekday(e, (0, 2, 4, 5, 6))
    script(e, '\tsetflag FLAG_BEAT_RIVAL_IN_MT_MOON\n\tclearflag FLAG_ENGINE_INDIGO_PLATEAU_RIVAL_FIGHT\n\tend\n')
    goto(e, 4, 4)
    walk(e, 'UP', 2, stop_on_script=False)
    wait_idle(e)
    check('Indigo: no rival on weekday %s' % day, where(e) == (I, (4, 2)) and 4 not in [o[0] for o in objects(e)],
          (where(e), objects(e)))
    shot(e, 'indigo_door')
    push(e, 'UP')
    check('Indigo: door -> Will\'s room', where(e)[0] == 'MAP_WILLS_ROOM', where(e))
    script(e, '\twarp MAP_INDIGO_PLATEAU_POKECENTER_1F, 3, 0, 0\n\twaitstate\n\tend\n', frames=120)
    wait_idle(e)
    check('Indigo: arriving by the Elite Four\'s door', where(e) == (I, (4, 1)) or where(e) == (I, (4, 2)), where(e))

    # the rival's ambush (Mondays and Wednesdays, once he has been beaten in Mt. Moon)
    for (tx, ty), came, side, rival_at in (((3, 2), (3, 3), 'UP', (4, 2)), ((4, 2), (4, 3), 'UP', (5, 2)),
                                           ((5, 2), (5, 3), 'UP', (4, 2)), ((3, 2), (2, 3), None, (4, 2))):
        e.ls(os.path.join(SHOTS, 'indigo.ss')); e.f(5)
        day = weekday(e, (1, 3))
        script(e, '\tsetflag FLAG_BEAT_RIVAL_IN_MT_MOON\n\tclearflag FLAG_ENGINE_INDIGO_PLATEAU_RIVAL_FIGHT\n\tend\n')
        if side is None:        # round the statue's side: (3,3) then up
            goto(e, 3, 3)
        else:
            goto(e, *came)
        e.f(16, 'UP')
        seen = {}
        texts = []
        for i in range(160):
            e.f(4)
            for lid, x, y, _ in objects(e):
                if not seen.get(lid) or seen[lid][-1] != (x, y):
                    seen.setdefault(lid, []).append((x, y))
            if (seen.get(4) or [None])[-1] == rival_at:
                break
        r = seen.get(4, [])
        check('Indigo: rival walks up beside the player at (%d,%d) on weekday %s' % (tx, ty, day),
              where(e) == (I, (tx, ty)) and r[:1] == [(rival_at[0], 9)] and r[-1:] == [rival_at], (where(e), r))
        e.f(40)
        if (tx, ty) == (4, 2) and side:
            shot(e, 'indigo_rival')
        texts = talk(e, press=False)
        fought = any('BATTLE' in t for t in texts)
        e.f(30)
        wait_idle(e, 900)
        check('Indigo: rival fights, then walks off and is gone',
              fought and where(e) == (I, (tx, ty)) and 4 not in [o[0] for o in objects(e)] and not busy(e)
              and flag_set(e, 'FLAG_ENGINE_INDIGO_PLATEAU_RIVAL_FIGHT'),
              (fought, where(e), objects(e)))
        if side:
            continue
        # once fought he does not come back today, and the door still works
        walk(e, 'RIGHT', 1, stop_on_script=False)
        wait_idle(e)
        check('Indigo: no second ambush', where(e) == (I, (4, 2)) and not busy(e), where(e))
        push(e, 'UP')
        check('Indigo: door -> Will\'s room after the fight', where(e)[0] == 'MAP_WILLS_ROOM', where(e))

    # save + Continue, out by the mat
    e.ls(os.path.join(SHOTS, 'indigo.ss')); e.f(5)
    goto(e, 5, 12)
    ok = EG.save_and_continue(e)
    check('Indigo: save + continue', ok and where(e) == (I, (5, 12)), where(e))
    e.f(40)
    shot(e, 'indigo_after_continue')
    goto(e, 11, 16)
    push(e, 'DOWN')
    check('Indigo: mat -> Route 23', where(e) == ('MAP_ROUTE_23', (doors[0][0], doors[0][1] + 1)), where(e))


def link_room_walks(e):
    """The walks into and out of the link rooms. Nothing plays them in this
    version; they are kept in step with FireRed's room, so they are run here."""
    def scene(body, frames=2400):
        run_script(e, body)
        return watch(e, frames)

    def gender(female):
        e.w8(e.r32(e.sym['gSaveBlock2Ptr']) + 8, 1 if female else 0)

    for lid, name, spot, gate, call in (
            (1, 'Trade Center', (6, 4), 5, 'Pokecenter2F_CheckGender_Call'),
            (2, 'Colosseum', (10, 4), 9, 'Pokecenter2F_CheckGender_Call'),
            (2, 'Colosseum (Mobile)', (10, 4), 9, 'Pokecenter2F_BattleTradeMobile_WalkIn_Call'),
            (3, 'Time Capsule', (2, 4), 5, 'Pokecenter2F_TimeCapsuleScript_CheckPlayerGender_Call')):
        for female in (False, True):
            if female and 'Mobile' in name:
                continue
            fresh(e)
            gender(female)
            goto(e, *spot); face(e, 'UP')
            seen = scene('\tlockall\n\tsetvar VAR_LAST_TALKED, %d\n\tcall %s\n\treleaseall\n\tend\n' % (lid, call))
            p = seen.get(255, [])
            check('walk in, %s%s: through gate (%d,3) to its door' % (name, ' (girl)' if female else '', gate),
                  where(e) == (F, (gate, 1)) and (gate, 3) in p and (gate, 2) in p
                  and metatile(e, gate, 3) == (OPEN_FLOOR, False)
                  and flag_set(e, 'FLAG_ENGINE_KRIS_IN_CABLE_CLUB') == female,
                  (where(e), p, metatile(e, gate, 3)))
            if lid == 1 and not female:
                shot(e, '2F_walk_in')
    gender(False)

    for var, name, door_warp, gate, who in (
            ('SCENE_POKECENTER2F_LEAVE_TRADE_CENTER', 'Trade Center', 1, 5, 1),
            ('SCENE_POKECENTER2F_LEAVE_COLOSSEUM', 'Colosseum', 2, 9, 2),
            ('SCENE_POKECENTER2F_LEAVE_TIME_CAPSULE', 'Time Capsule', 1, 5, 3),
            ('SCENE_POKECENTER2F_LEAVE_MOBILE_TRADE_ROOM', 'Trade Center (Mobile)', 1, 5, 1),
            ('SCENE_POKECENTER2F_LEAVE_MOBILE_BATTLE_ROOM', 'Colosseum (Mobile)', 2, 9, 2)):
        for girl in (False, True):
            if girl and 'Mobile' in name:
                continue
            fresh(e, '\t%s FLAG_ENGINE_KRIS_IN_CABLE_CLUB\n' % ('setflag' if girl else 'clearflag'))
            # arrive in the room's door with the scene set, as coming back from the link room does
            run_script(e, '\tsetvar VAR_SCENE_POKECENTER_2F, %s\n\twarp MAP_POKECENTER_2F, %d, 0, 0\n\twaitstate\n\tend\n'
                       % (var, door_warp))
            seen = watch(e, 2400, a_every=4000)
            p = seen.get(255, [])
            check('walk out, %s%s: door -> in front of the counter, gate shut behind' % (name, ' (girl)' if girl else ''),
                  where(e) == (F, (gate, 4)) and (gate, 1) in p and not busy(e)
                  and metatile(e, gate, 3) == (GATE, True) and var_value(e, 'VAR_SCENE_POKECENTER_2F') == 0
                  and not flag_set(e, 'FLAG_ENGINE_KRIS_IN_CABLE_CLUB'),
                  (where(e), p, metatile(e, gate, 3)))
            if who == 1 and not girl and 'Mobile' not in name:
                shot(e, '2F_walk_out')


def main():
    e = Emu(save=OUT + '/pokecenter_save.sav')
    base(e)
    # the GS Ball scene meets a League winner at Goldenrod's door (crystal_events.py gs_ball);
    # here it is played further down, so it must not start on the way in
    script(e, '\tsetflag FLAG_GOT_GS_BALL_FROM_GOLDENROD_POKEMON_CENTER\n\tend\n')
    if sys.argv[1:] == ['indigo']:      # that room alone
        indigo(e)
        e.quit()
        print('%d failures' % len(fails))
        sys.exit(1 if fails else 0)
    todo, missing = centers()
    check('every Center has an outside door', not missing, sorted(missing.values()))
    check('21 Centers on FireRed\'s plan', len(todo) == 21, len(todo))

    # ---- every Center: in by the door, everyone talked to, out by the mat
    # Bill's scene (Ecruteak) has its own test below
    script(e, '\tsetvar VAR_SCENE_ECRUTEAK_POKECENTER_1F, 1\n\tsetflag FLAG_ECRUTEAK_POKE_CENTER_BILL\n\tend\n')
    for mapc, name, outside, dx, dy in todo:
        warp(e, outside, dx, dy + 1)
        push(e, 'UP')
        check('%s: door -> mat' % name, where(e) == (mapc, (7, 8)), where(e))
        e.w(e.sym['gPlayerParty'] + 0x56, struct.pack('<H', 1))      # the nurse has something to heal
        people(e, name)
        hp, top = party_hp(e)
        check('%s: nurse healed' % name, hp == top, (hp, top))
        goto(e, 7, 4)
        face(e, 'UP')
        e.f(20)
        shot(e, name)
        goto(e, 7, 8)
        push(e, 'DOWN')
        check('%s: mat -> %s' % (name, outside), where(e) == (outside, (dx, dy + 1)), where(e))

    # ---- one Center in detail
    C = 'MAP_CHERRYGROVE_CITY_POKEMON_CENTER_1F'
    out = next(t for t in todo if t[0] == C)
    script(e, '\tsetrespawn HEAL_LOCATION_NEW_BARK_TOWN\n\tend\n')
    before = last_heal(e)
    warp(e, out[2], out[3], out[4] + 1)
    push(e, 'UP')
    check('walking in makes the town the blackout respawn', last_heal(e) != before and last_heal(e)[0] == out[2],
          (before, last_heal(e)))

    # the mat: only its middle square leaves, as in FireRed
    for x in (6, 8):
        goto(e, x, 8)
        e.f(40, 'DOWN'); e.f(40)
        check('mat side square (%d,8) stays inside' % x, where(e) == (C, (x, 8)), where(e))

    # heal: the balls on the machine, the monitor's flash
    goto(e, 7, 4)
    heal_animation(e, '')

    # PC, magazine rack, wall map
    goto(e, 11, 2)
    face(e, 'UP')
    e.press('A'); e.f(90)
    check('PC boots', busy(e))
    shot(e, 'pc')
    for _ in range(12):
        e.press('B', 2, 20)
        if not busy(e):
            break
    wait_idle(e)
    check('PC closes', not busy(e) and where(e) == (C, (11, 2)), where(e))
    goto(e, 2, 2)
    face(e, 'UP')
    t = talk(e)
    check('magazine rack reads', bool(t), t[:1])
    goto(e, 12, 2)
    face(e, 'UP')
    e.press('A'); e.f(60)
    for _ in range(20):
        if e.cb2() != e.sym['CB2_Overworld']:
            break
        e.press('A', 2, 30)
    opened = e.cb2() != e.sym['CB2_Overworld']
    e.f(60)
    shot(e, 'wall_map')
    for _ in range(20):
        e.press('B', 2, 30)
        if e.cb2() == e.sym['CB2_Overworld'] and not busy(e):
            break
    wait_idle(e)
    check('wall map opens and closes', opened and where(e) == (C, (12, 2)), (opened, where(e)))

    # escalator up, and back down
    goto(e, 2, 6)
    e.f(12, 'LEFT')
    for k in range(6):
        e.f(8)
        shot(e, 'escalator_up_%d' % k)
    for _ in range(40):
        e.f(10)
        if where(e) == ('MAP_POKECENTER_2F', (2, 6)) and not busy(e):
            break
    e.f(40)
    upstairs(e, C)

    # save + Continue in front of the nurse
    goto(e, 7, 4)
    face(e, 'UP')
    e.f(20)
    shot(e, 'before_save')
    ok = EG.save_and_continue(e)
    check('save + continue in the Center', ok and where(e) == (C, (7, 4)), where(e))
    e.f(40)
    shot(e, 'after_continue')
    goto(e, 7, 8)
    push(e, 'DOWN')
    check('out after Continue', where(e)[0] == out[2], where(e))

    # ---- scenes that walk someone through the room
    # Ecruteak: Bill comes down, walks to the nurse, then out past the player
    script(e, '\tsetvar VAR_SCENE_ECRUTEAK_POKECENTER_1F, 0\n\tclearflag FLAG_ECRUTEAK_POKE_CENTER_BILL\n\tend\n')
    eo = next(t for t in todo if t[1] == 'EcruteakPokecenter1F')
    warp(e, eo[2], eo[3], eo[4] + 1)
    e.f(40, 'UP')
    seen = watch(e, 3000)
    bill = seen.get(5, [])
    check('Bill: escalator -> nurse', (1, 6) in bill and (7, 4) in bill and (2, 4) in bill, bill)
    check('Bill: leaves by the mat', bill[-1:] == [(8, 8)], bill[-3:])
    check('Bill: player ends below the nurse\'s spot', pos(e) == (7, 5), pos(e))
    check('Bill gone', 5 not in [o[0] for o in objects(e)], objects(e))
    shot(e, 'ecruteak_after_bill')

    # Violet: Elm's aide gives the egg and walks out, from either side of him
    vo = next(t for t in todo if t[1] == 'VioletCity_PokemonCenter_1F')
    for stand, d, path_end in (((8, 5), 'UP', (7, 8)), ((7, 4), 'RIGHT', (8, 8))):
        script(e, '\tclearflag FLAG_ELMS_AIDE_IN_VIOLET_POKEMON_CENTER\n\tclearflag FLAG_GOT_TOGEPI_EGG_FROM_ELMS_AIDE\n'
                  '\tclearflag FLAG_REFUSED_TO_TAKE_EGG_FROM_ELMS_AIDE\n\tend\n')
        script(e, '\tspecial HealPlayerParty\n\tend\n')
        e.w8(e.sym['gPlayerPartyCount'], 3)       # room for the egg
        e.w(e.sym['gPlayerParty'] + 300, bytes(300))
        warp(e, vo[0], 7, 7)
        aide = [o for o in objects(e) if o[0] == 5]
        check('aide stands right of the healing spot', aide and aide[0][1:3] == (8, 4), aide)
        goto(e, *stand)
        face(e, d)
        e.press('A')
        seen = watch(e, 3000)
        a = seen.get(5, [])
        check('aide walks out from %s' % (stand,), a[-1:] == [path_end], a)
        check('aide gone', 5 not in [o[0] for o in objects(e)], objects(e))

    # Celadon: Eusine walks out (his two routes, run directly)
    co = next(t for t in todo if t[1] == 'CeladonPokecenter1F')
    for label, stand, d, end in (('Movement1', (7, 4), 'RIGHT', (8, 8)), ('Movement2', (8, 5), 'UP', (7, 8))):
        script(e, '\tclearflag FLAG_SET_WHEN_FOUGHT_HO_OH\n\tend\n')
        warp(e, co[0], 7, 7)
        eus = [o for o in objects(e) if o[0] == 5]
        check('Eusine stands right of the healing spot', eus and eus[0][1:3] == (8, 4), eus)
        goto(e, *stand)
        face(e, d)
        run_script(e, '\tlock\n\tapplymovement 5, 0x%X\n\twaitmovement 0\n'
                      '\tremoveobject 5\n\trelease\n\tend\n' % e.sym['CeladonPokecenter1F_CeladonEusine_' + label])
        seen = watch(e, 1200)
        a = seen.get(5, [])
        check('Eusine walks out (%s)' % label, a[-1:] == [end], a)

    # Goldenrod: the GS Ball receptionist comes from the escalator to the mat and goes back
    go = next(t for t in todo if t[1] == 'GoldenrodCity_PokemonCenter_1F')
    for side, x, stop in (('Left', 7, (7, 7)), ('Right', 8, (8, 7))):
        warp(e, go[0], 7, 6)
        script(e, '\tclearflag FLAG_GOT_GS_BALL_FROM_GOLDENROD_POKEMON_CENTER\n\tend\n')
        goto(e, x, 7)
        walk(e, 'DOWN', stop_on_script=False) if (x, 8) != pos(e) else None
        wait_idle(e)
        check('on the mat (%d,8)' % x, pos(e) == (x, 8), pos(e))
        run_script(e, '\tlockall\n\tgoto GoldenrodPokecenter1F_GSBallScene%s_gsball\n' % side)
        seen = watch(e, 3000)
        r = seen.get(2, [])
        check('receptionist: escalator -> player on the %s mat square -> escalator' % side.lower(),
              (2, 6) in r and stop in r and r[-1:] == [(1, 6)], r)
        goto(e, 9, 6); goto(e, 4, 6)
        check('receptionist gone after the scene', 2 not in [o[0] for o in objects(e)], objects(e))
        shot(e, 'goldenrod_gsball_%s' % side.lower())

    link_room_walks(e)
    indigo(e)

    e.quit()
    print('%d failures' % len(fails))
    sys.exit(1 if fails else 0)


if __name__ == '__main__':
    main()
