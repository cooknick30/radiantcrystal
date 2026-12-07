"""Pokémon Centers on FireRed's floor plan, end to end: every Center entered
by its door and left by the mat, everyone talked to (the nurse heals), the
escalator up and back down, the PC, the magazine rack and the wall map, the
scripted scenes that walk someone through the room (Bill in Ecruteak, Elm's
aide in Violet, Eusine in Celadon, the GS Ball receptionist in Goldenrod),
then save + Continue. Screenshots go to out/regress/<emu>/pokecenter/.
Exit status 1 on any failure.

    python3 porting/playtest/regress/pokecenter.py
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
    ids = {l['id'] for l in lays if l and l.get('secondary_tileset') == 'gTileset_FrlgPokemonCenter'}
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


def main():
    e = Emu(save=OUT + '/pokecenter_save.sav')
    base(e)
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
    face(e, 'UP')
    e.w(e.sym['gPlayerParty'] + 0x56, struct.pack('<H', 1))
    from PIL import Image, ImageChops
    ref = os.path.join(SHOTS, 'heal_before.png')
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
            os.replace(p, os.path.join(SHOTS, 'heal_flash.png'))
        if i > 60 and not busy(e):
            break
    wait_idle(e)
    if os.path.exists(os.path.join(SHOTS, 'heal_t.png')):
        os.remove(os.path.join(SHOTS, 'heal_t.png'))
    hp, top = party_hp(e)
    check('heal animation shows on the machine and monitor', best > 150 and lit > 20, (best, lit))
    check('healed', hp == top, (hp, top))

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
    wait_idle(e, 900); e.f(40)
    check('escalator -> 2F', where(e)[0] == 'MAP_POKECENTER_2F', where(e))
    shot(e, '2F')
    walk(e, 'RIGHT')
    goto(e, 1, 7)
    e.f(12, 'LEFT')
    for k in range(4):
        e.f(10)
        shot(e, 'escalator_down_%d' % k)
    wait_idle(e, 900); e.f(40)
    check('2F stairs -> foot of the escalator', where(e) == (C, (1, 6)), where(e))
    walk(e, 'RIGHT')
    check('step off the escalator', where(e) == (C, (2, 6)), where(e))
    shot(e, 'after_escalator')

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

    e.quit()
    print('%d failures' % len(fails))
    sys.exit(1 if fails else 0)


if __name__ == '__main__':
    main()
