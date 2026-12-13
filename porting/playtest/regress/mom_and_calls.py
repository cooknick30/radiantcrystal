"""Mom spends the money she saves, and phone trainers call back.

Mom (Crystal's MomTriesToBuySomething): after a trainer battle won where the
phone has service she buys the next thing on her list once the savings have
reached it, takes the price from the savings, puts an item in the PC or a doll
in the bedroom's decorations, and phones. Not after a wild battle, not where
there is no service, and the list survives save + Continue. The last part
loads a save made before this existed with money already saved (OLD_SAVE=path).

Trainers: the wait for the next call counts minutes of play, so it ends even
if the real clock never moves; a trainer who found an item says so on a call
and hands it over when visited; a rematch offer nobody took up is gone the
next day.

    python3 porting/playtest/regress/mom_and_calls.py [part ...]
    EMU_HOST=hr VBAM_CORE=.deps/vbam/vbam_libretro.so python3 porting/playtest/regress/mom_and_calls.py
"""
import sys, os, re
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(HERE)); sys.path.insert(0, HERE)
from kanto import *
import battle
from midgame_saves import save_reset_continue

SB1_BANKED, SB2_KEY, SB1_PC_ITEMS, PC_ITEMS_COUNT = 0x3D90, 0xAC, 0x498, 50
ROUTE = 'MAP_ROUTE30', 7, 30            # phone service
NO_SERVICE = 'MAP_AZALEA_TOWN_GYM'
TRAINERS = ['TRAINER_JOEY_1', 'TRAINER_MIKEY', 'TRAINER_DON', 'TRAINER_WADE_1', 'TRAINER_ALBERT', 'TRAINER_GORDON']
bad = []


def check(what, ok, detail=''):
    print('%s %s %s' % ('ok  ' if ok else 'FAIL', what, detail), flush=True)
    if not ok:
        bad.append(what)


def contact(name):
    """Value of a PHONE_CONTACT_* enum entry (the first four are #defines)."""
    body = re.sub(r'//.*', '', re.search(r'enum\s*\{([^}]*PHONE_CONTACT_COUNT[^}]*)\}',
                                         open(ROMDIR + '/include/phone_contact.h').read()).group(1))
    names = [x.split('=')[0].strip() for x in body.split(',') if x.strip()]
    return names.index(name) + 4       # PHONE_CONTACT_NON_TRAINERS_COUNT


def banked(e):
    return e.r32(e.r32('gSaveBlock1Ptr') + SB1_BANKED) ^ e.r32(e.r32('gSaveBlock2Ptr') + SB2_KEY)


def set_banked(e, n):
    e.w32(e.r32('gSaveBlock1Ptr') + SB1_BANKED, n ^ e.r32(e.r32('gSaveBlock2Ptr') + SB2_KEY))


def pc_has(e, item, n):
    script(e, '\tcheckpcitem %s, %d\n\tcopyvar VAR_0x8000, VAR_RESULT' % (item, n))
    return e.r16(e.sym['gSpecialVar_0x8000']) != 0


def call(e, wait=240):
    """The lines of the call that starts within `wait` frames, or []."""
    for _ in range(wait // 4):
        if busy(e):
            break
        e.f(4)
    else:
        return []
    e.f(120)
    first = decode(e.r(e.sym['gStringVar4'], 400))
    return [first] + talk(e, press=False)


def after_battle(e):
    """Back on the map with the battle's script over. A call that is due
    starts on the very next frame, so stop on the first free one."""
    for _ in range(400):
        if e.cb2() == e.sym['CB2_Overworld'] and not e.r8(e.sym['sScriptContext2Enabled']):
            return
        e.f(1)


def win(e, trainer):
    run_script(e, '\ttrainerbattle_no_intro %s, TLose\n\treleaseall\n\tend\nTLose:\n\t.string "LOST$"\n' % trainer)
    battle.run_battle(e, log=lambda s: None)
    after_battle(e)


def wild(e):
    run_script(e, '\tsetwildbattle SPECIES_RATTATA, 3, ITEM_NONE\n\tdowildbattle\n\treleaseall\n\tend\n')
    battle.run_battle(e, log=lambda s: None)
    after_battle(e)


def which(e):
    return var(e, 'VAR_CRYSTAL_MOM_ITEMS') & 15


def mom(e):
    script(e, '\tsetflag FLAG_PHONE_CARD_MOM\n\tclearflag FLAG_SYS_MOM_BANKING_ENABLED\n')
    warp(e, *ROUTE)
    check('a new game starts at the top of her list', var(e, 'VAR_CRYSTAL_MOM_ITEMS') == 0)

    set_banked(e, 899)
    win(e, TRAINERS[0])
    check('899 saved: she buys nothing', call(e) == [] and banked(e) == 899 and which(e) == 0)

    set_banked(e, 33070)                # what the tester had saved
    wild(e)
    check('a wild battle does not make her look', call(e) == [] and banked(e) == 33070 and which(e) == 0)

    warp(e, NO_SERVICE, 4, 14)
    win(e, TRAINERS[1])
    check('no phone service: she does not buy', call(e) == [] and banked(e) == 33070 and which(e) == 0)
    warp(e, *ROUTE)
    check('and does not catch up by herself on the next route', call(e) == [] and which(e) == 0)

    want = [('SUPER POTION', 'ITEM_SUPER_POTION', 900, 600, None), ('REPEL', 'ITEM_REPEL', 4000, 270, None),
            ('SUPER POTION', 'ITEM_SUPER_POTION', 7000, 600, None),
            ('CHARMANDER DOLL', None, 10000, 1800, 'FLAG_DECO_CHARMANDER_DOLL'),
            ('MOON STONE', 'ITEM_MOON_STONE', 15000, 3000, None), ('SUPER POTION', 'ITEM_SUPER_POTION', 19000, 600, None)]
    potions = 0
    for i, (name, item, trigger, cost, deco) in enumerate(want):
        set_banked(e, trigger - 1)
        win(e, TRAINERS[i % len(TRAINERS)])
        check('purchase %d: one short of %d, nothing' % (i + 1, trigger), call(e) == [] and which(e) == i)
        set_banked(e, trigger)
        win(e, TRAINERS[(i + 1) % len(TRAINERS)])
        t = call(e)
        text = ' '.join(t)
        if item == 'ITEM_SUPER_POTION':
            potions += 1
        got = pc_has(e, item, potions if item == 'ITEM_SUPER_POTION' else 1) if item else flag(e, deco)
        check('purchase %d: %s for %d at %d saved, and she calls' % (i + 1, name, cost, trigger),
              name in text and 'MOM' in text and got and banked(e) == trigger - cost and which(e) == i + 1
              and ('your PC' in text) == bool(item) and ('your room' in text) == (not item) and not busy(e),
              (t, banked(e), which(e)))
        if i == 0:
            e.shot(os.path.join(OUT, 'mom_and_calls_after_call.png'))

    # a backlog (savings from before she shopped, or a big deposit): she buys
    # everything that is due on one trip and calls once
    script(e, '\tsetvar VAR_CRYSTAL_MOM_ITEMS, 0\n\tclearflag FLAG_DECO_CHARMANDER_DOLL\n')
    set_banked(e, 33070)
    win(e, TRAINERS[0])
    t = call(e)
    text = ' '.join(t)
    check('33070 saved and nothing bought yet: six purchases, one call',
          len(t) > 0 and '6 things' in text and 'your PC' in text and 'your room' in text and which(e) == 6
          and banked(e) == 33070 - 6870 and flag(e, 'FLAG_DECO_CHARMANDER_DOLL')
          and pc_has(e, 'ITEM_SUPER_POTION', 6) and pc_has(e, 'ITEM_MOON_STONE', 2) and pc_has(e, 'ITEM_REPEL', 2)
          and not busy(e), (t, banked(e), which(e)))
    e.shot(os.path.join(OUT, 'mom_and_calls_after_backlog.png'))
    left = banked(e)
    win(e, TRAINERS[0])
    check('26200 left: the 30000 doll has to wait', call(e) == [] and banked(e) == left == 26200 and which(e) == 6)

    ok = save_reset_continue(e)
    check('save, reset, Continue keeps her place in the list', ok and which(e) == 6 and banked(e) == left,
          (which(e), banked(e)))
    set_banked(e, 30000)
    win(e, TRAINERS[1])
    t = call(e)
    check('after Continue: the Clefairy doll at 30000', 'CLEFAIRY DOLL' in ' '.join(t)
          and flag(e, 'FLAG_DECO_CLEFAIRY_DOLL') and banked(e) == 25200 and which(e) == 7, t)

    # everyday items: only when the savings sit exactly on the next 2300 mark
    # (the mark only ever moves up: it stands at 27600 after the 26200 above)
    set_banked(e, 2300 * 11)
    win(e, TRAINERS[5])
    check('savings on a mark already passed: nothing', call(e) == [] and banked(e) == 2300 * 11)
    set_banked(e, 2300 * 12)
    win(e, TRAINERS[2])
    t = call(e)
    spent = 2300 * 12 - banked(e)
    check('savings exactly on a 2300 mark: an everyday item', len(t) > 0 and spent in (600, 90, 180, 450, 500)
          and which(e) == 7, (t, spent))
    set_banked(e, 2300 * 13 + 1)
    win(e, TRAINERS[3])
    check('one off the mark: nothing', call(e) == [] and banked(e) == 2300 * 13 + 1)

    # with saving switched on, a quarter of the prize goes to her first
    script(e, '\tsetflag FLAG_SYS_MOM_BANKING_ENABLED\n')
    set_banked(e, 39990)
    win(e, TRAINERS[4])
    t = call(e)
    check('the prize money she keeps counts at once (Hyper Potion at 40000)',
          'HYPER POTION' in ' '.join(t) and which(e) == 8 and pc_has(e, 'ITEM_HYPER_POTION', 1), (t, banked(e)))


def minutes(e, n):
    """Let n minutes of play pass without running them."""
    a = e.sym['gMain'] + 0x20           # vblankCounter1
    e.w32(a, e.r32(a) + n * 3600)


def state(e):
    s = e.sym['gMatchCallState']
    return dict(remaining=e.r8(s + 6), cycle=e.r8(s + 7))


def next_call(e, tries=40):
    for _ in range(tries):
        minutes(e, 21)
        t = call(e, wait=40)
        if t:
            return t
    return []


def trainers(e):
    script(e, '\tsetvar VAR_0x8008, %d\n\tsetvar VAR_RESULT, TRUE\n'
              '\tspecialvar VAR_0x8009, Crystal_RegisterCellNum\n\tend\n' % contact('PHONE_CONTACT_ALAN'), frames=10)
    check('Alan\'s number is registered', e.r16(e.sym['gSpecialVar_0x8009']) == 0)
    warp(e, *ROUTE)
    e.f(30)
    check('the wait starts at 20 minutes', state(e) == dict(remaining=20, cycle=0), state(e))
    if os.environ.get('EMU_HOST') != 'hr':
        e.time(UNIX + 5 * 3600); e.f(60)     # five hours on the clock, no play
        check('the clock jumping ahead does not end the wait', state(e) == dict(remaining=20, cycle=0)
              and not busy(e), state(e))
    # 20 real minutes of play, frame by frame
    for _ in range(19):
        e.f(3600)
    check('19 minutes of play: one minute left', state(e)['remaining'] <= 2 and state(e)['cycle'] == 0
          and not busy(e), state(e))
    e.f(3600 + 600)
    t = call(e, wait=40)
    check('20 minutes of play end the wait (a call, or the next wait of 10)',
          bool(t) or state(e)['cycle'] == 1, (t, state(e)))

    found = None
    for i in range(60):
        t = next_call(e)
        if not t:
            break
        text = ' '.join(t)
        if 'found something' in text:
            found = t
            break
        if 'rematch' in text or 'waiting' in text:
            # an offer nobody takes up: gone the next day
            sb2 = e.r32('gSaveBlock2Ptr')
            ready = var(e, 'VAR_CRYSTAL_PHONE_EXT_1') | var(e, 'VAR_CRYSTAL_PHONE_EXT_0') | var(e, 'VAR_CRYSTAL_PHONE_EXT_2')
            e.w16(sb2 + 0x98, (e.r16(sb2 + 0x98) - 1) & 0xFFFF)     # localTimeOffset.days: tomorrow
            e.f(30)
            after = var(e, 'VAR_CRYSTAL_PHONE_EXT_1') | var(e, 'VAR_CRYSTAL_PHONE_EXT_0') | var(e, 'VAR_CRYSTAL_PHONE_EXT_2')
            check('a rematch offer left alone is gone the next day', ready & 0x8888 and not after & 0x8888,
                  (hex(ready), hex(after)))
    check('Alan calls to say he found something', found is not None and flag(e, 'FLAG_ENGINE_ALAN_HAS_FIRE_STONE'), found)

    ok = save_reset_continue(e)
    check('save, reset, Continue: he still has it', ok and flag(e, 'FLAG_ENGINE_ALAN_HAS_FIRE_STONE'))
    t = next_call(e)
    check('and calls keep coming after Continue', bool(t), t)
    warp(e, 'MAP_ROUTE36', 30, 13)
    script(e, '\tsettrainerflag TRAINER_ALAN\n')
    had = has_item(e, 'ITEM_FIRE_STONE')
    t = talk_to(e, 2)
    check('visiting Alan: he hands over the Fire Stone', not had and has_item(e, 'ITEM_FIRE_STONE')
          and not flag(e, 'FLAG_ENGINE_ALAN_HAS_FIRE_STONE') and flag(e, 'FLAG_ALAN_GAVE_FIRE_STONE'), t[-2:])


def old_save(e):
    """A save from before this existed: 33,070 saved, nothing bought yet."""
    path = os.environ.get('OLD_SAVE', '')
    if not os.path.exists(path):
        print('skip old_save: set OLD_SAVE to a .sav made before this change')
        return
    import shutil
    shutil.copy(path, OUT + '/mom_and_calls_old.sav')
    path = OUT + '/mom_and_calls_old.sav'
    e2 = Emu(save=path)
    e2.time(UNIX); e2.f(300)
    for _ in range(60):
        if e2.cb2() == e2.sym['CB2_Overworld']:
            break
        e2.press('A'); e2.f(60)
    e2.f(120)
    check('the old save loads', e2.cb2() == e2.sym['CB2_Overworld'], map_name(e2))
    check('it has savings and an untouched list', banked(e2) >= 900 and var(e2, 'VAR_CRYSTAL_MOM_ITEMS') == 0, banked(e2))
    before = banked(e2)
    warp(e2, *ROUTE)
    script(e2, '\tclearflag FLAG_SYS_MOM_BANKING_ENABLED\n')
    win(e2, TRAINERS[0])
    t = call(e2)
    check('old save: Mom catches up after the next trainer battle with one call',
          '6 things' in ' '.join(t) and banked(e2) == before - 6870 and which(e2) == 6, (t, banked(e2)))
    win(e2, TRAINERS[1])
    check('old save: and stays quiet after the battle after that', call(e2) == [] and which(e2) == 6)
    e2.quit()


def gina(e):
    """One of the first seven phone trainers, who run Crystal's own call scripts."""
    script(e, '\tsetvar VAR_0x8008, %d\n\tsetvar VAR_RESULT, TRUE\n'
              '\tspecialvar VAR_0x8009, Crystal_RegisterCellNum\n\tend\n' % contact('PHONE_CONTACT_GINA'), frames=10)
    warp(e, *ROUTE)
    e.f(30)
    found = None
    for i in range(60):
        t = next_call(e)
        if flag(e, 'FLAG_CRYSTAL_PHONE_GINA_HAS_LEAF_STONE'):
            found = t
            break
    check('Gina calls to say she has a Leaf Stone', found is not None, found)
    warp(e, 'MAP_ROUTE34', 12, 27)
    script(e, '\tsettrainerflag TRAINER_GINA\n')
    had = has_item(e, 'ITEM_LEAF_STONE')
    t = talk_to(e, 4)
    check('visiting Gina: she hands over the Leaf Stone', not had and has_item(e, 'ITEM_LEAF_STONE')
          and not flag(e, 'FLAG_CRYSTAL_PHONE_GINA_HAS_LEAF_STONE'), t[-2:])


PARTS = [mom, trainers, gina, old_save]


def main():
    names = sys.argv[1:]
    e = Emu(save=OUT + '/mom_and_calls.sav')
    for part in PARTS:
        if names and part.__name__ not in names:
            continue
        print('== ' + part.__name__, flush=True)
        base(e)
        part(e)
    e.quit()
    print('FAILED: %s' % bad if bad else 'all ok')
    sys.exit(1 if bad else 0)


if __name__ == '__main__':
    main()
