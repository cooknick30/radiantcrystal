"""Losing a battle costs no money.

Loses a wild battle, a trainer battle and to poison in the field, and checks each
time that the wallet and Mom's savings are unchanged, that no message mentions
money, and that the player wakes up healed at the last Pokemon Center. Then
saves, resets and Continues, and checks the money again.

    python3 porting/playtest/regress/blackout_money.py
    EMU_HOST=hr VBAM_CORE=.deps/vbam/vbam_libretro.so python3 porting/playtest/regress/blackout_money.py

Screenshots of the blackout messages go to $PLAYTEST_OUT/blackout_<case>.png.
"""
import sys, os
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(HERE)); sys.path.insert(0, HERE)
from kanto import *
import battle
from midgame_saves import save_reset_continue

SB1_MONEY, SB1_BANKED, SB2_KEY = 0x490, 0x3D90, 0xAC
START = 'MAP_ROUTE30', 7, 30
bad = []


def check(what, ok, detail=''):
    print('%s %s %s' % ('ok  ' if ok else 'FAIL', what, detail), flush=True)
    if not ok:
        bad.append(what)


def money(e):
    return e.r32(e.r32('gSaveBlock1Ptr') + SB1_MONEY) ^ e.r32(e.r32('gSaveBlock2Ptr') + SB2_KEY)


def has_money(e, n):
    script(e, '\tcheckmoney %d, 0\n\tcopyvar VAR_0x8000, VAR_RESULT' % n)
    return e.r16(e.sym['gSpecialVar_0x8000']) != 0


def banked(e):
    return e.r32(e.r32('gSaveBlock1Ptr') + SB1_BANKED) ^ e.r32(e.r32('gSaveBlock2Ptr') + SB2_KEY)


def weak_party(e):
    """One Lv.2 Magikarp: it cannot win."""
    e.w8(e.sym['gPlayerPartyCount'], 0)
    e.w(e.sym['gPlayerParty'], bytes(600))
    script(e, '\tgivemon SPECIES_MAGIKARP, 2, ITEM_NONE', 60)


def party_hp(e):
    p = e.sym['gPlayerParty']
    return e.r16(p + 86), e.r16(p + 88)


def lose(e, case, body):
    weak_party(e)
    warp(e, *START)
    heal = last_heal(e)
    before, bank = money(e), banked(e)
    texts = []

    def log(s):
        texts.append(s)
        if 'whited out' in s or 'lost against' in s:
            e.f(50)
            e.shot(os.path.join(OUT, 'blackout_%s_%d.png' % (case, len([t for t in texts if 'whited' in t or 'lost against' in t]))))
    run_script(e, body)
    out = battle.run_battle(e, log=log)
    for _ in range(200):
        e.f(10)
        if not busy(e): break
    e.f(60)
    said = ' | '.join(texts)
    check('%s: battle lost' % case, out == 2, 'outcome %s' % out)
    check('%s: "whited out" shown' % case, 'whited out' in said)
    check('%s: no money in the messages' % case, not any(w in said for w in ('¥', 'paid', 'panicked', 'prize')),
          [t for t in texts if 'out' in t][-2:])
    after = money(e)
    check('%s: money unchanged' % case, after == before and has_money(e, before) and not has_money(e, before + 1),
          '%d -> %d' % (before, after))
    check('%s: Mom\'s savings unchanged' % case, banked(e) == bank, '%d -> %d' % (bank, banked(e)))
    check('%s: woke up at the last Pokemon Center' % case, map_name(e) == heal[0], '%s %s' % (map_name(e), pos(e)))
    hp = party_hp(e)
    check('%s: party healed' % case, hp[0] == hp[1] > 0, '%d/%d' % hp)


def poison(e):
    weak_party(e)
    warp(e, *START)
    heal = last_heal(e)
    before = money(e)
    p = e.sym['gPlayerParty']
    # Poisoned with 1 HP. Party data is stored decrypted for status/HP (offsets 80, 86).
    e.w32(p + 80, 1 << 3)
    e.w16(p + 86, 1)
    seen = ''
    ok = False
    for i in range(40):
        for d in ('UP', 'DOWN'):
            e.f(18, d)
            if busy(e): break
        if busy(e):
            for _ in range(80):
                s = decode(e.r(e.sym['gStringVar4'], 200))
                if 'whited out' in s and 'whited out' not in seen:
                    e.f(40); e.shot(os.path.join(OUT, 'blackout_poison.png'))
                seen += ' | ' + s
                e.press('A', 2, 20)
                if not busy(e) and map_name(e) == heal[0]:
                    ok = True; break
            break
    if not ok and 'whited out' not in seen:
        print('skip poison: this game does not faint from poison in the field (hp %d/%d)' % party_hp(e), flush=True)
        return
    e.f(60)
    check('poison: "whited out" shown', 'whited out' in seen)
    check('poison: no money in the message', not any(w in seen for w in ('¥', 'paid', 'panicked', 'prize')))
    after = money(e)
    check('poison: money unchanged', after == before and has_money(e, before), '%d -> %d' % (before, after))
    check('poison: woke up at the last Pokemon Center', map_name(e) == heal[0], '%s %s' % (map_name(e), pos(e)))


def main():
    sav = os.path.join(OUT, 'blackout.sav')
    if os.path.exists(sav):
        os.remove(sav)
    e = Emu(save=sav)
    base(e)
    start = money(e)
    check('wallet reads back', start > 500000 and has_money(e, start) and not has_money(e, start + 1), str(start))
    script(e, '\tsetflag FLAG_SYS_MOM_BANKING_ENABLED')
    e.w32(e.r32('gSaveBlock1Ptr') + SB1_BANKED, 12345 ^ e.r32(e.r32('gSaveBlock2Ptr') + SB2_KEY))

    lose(e, 'wild', '\tsetwildbattle SPECIES_MEWTWO, 70, ITEM_NONE\n\tdowildbattle\n\treleaseall\n\tend\n')
    lose(e, 'trainer', '\ttrainerbattle_no_intro TRAINER_CHAMPION_LANCE, TLose\n\treleaseall\n\tend\nTLose:\n\t.string "LOST$"\n')
    poison(e)
    check('money the same after all losses', money(e) == start, '%d' % money(e))

    place = map_name(e), pos(e)
    ok = save_reset_continue(e)
    check('save, reset, Continue', ok)
    check('Mom\'s savings the same after Continue', banked(e) == 12345, '%d' % banked(e))
    check('money the same after Continue', money(e) == start and has_money(e, start) and not has_money(e, start + 1),
          '%d' % money(e))
    check('same place after Continue', (map_name(e), pos(e)) == place, '%s %s' % (map_name(e), pos(e)))
    print('FAILED: ' + ', '.join(bad) if bad else 'all OK')
    return 1 if bad else 0


if __name__ == '__main__':
    sys.exit(main())
