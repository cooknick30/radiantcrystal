"""People who trade one item for another.

Mr. Pokemon's Red Scale for the Exp. Share: NO keeps the scale, YES with a
full ITEMS pocket says the pocket is full and keeps the scale (it used to
close without a word, which looked as if YES did nothing), YES with room
hands over the Exp. Share and takes the scale; then save, reset, Continue.
Also the Eon Mail for a Revive in Goldenrod's Pokemon Center.

    python3 porting/playtest/regress/item_trades.py
    EMU_HOST=hr VBAM_CORE=.deps/vbam/vbam_libretro.so python3 porting/playtest/regress/item_trades.py
"""
import sys, os, json
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(HERE)); sys.path.insert(0, HERE)
from kanto import *
from midgame_saves import save_reset_continue

bad = []


def check(what, ok, detail=''):
    print('%s %s %s' % ('ok  ' if ok else 'FAIL', what, detail), flush=True)
    if not ok:
        bad.append(what)


def fillers(e):
    """One of each item for every slot of the ITEMS pocket (Crystal's 20)."""
    n = e.r8(e.sym['gBagPockets'] + 4)
    items = json.load(open(ROMDIR + '/src/data/items.json'))['items']
    return [i['itemId'] for i in items if i.get('pocket') == 'POCKET_ITEMS'
            and i['itemId'] not in ('ITEM_NONE', 'ITEM_EXP_SHARE', 'ITEM_REVIVE')][:n]


def local_id(map_dir, script_name):
    objs = json.load(open('%s/data/maps/%s/map.json' % (ROMDIR, map_dir)))['object_events']
    return [o['script'] for o in objs].index(script_name) + 1


def said(texts):
    return ' | '.join(texts).replace('\\n', ' ').replace('\\l', ' ').replace('\\p', ' ')


def mr_pokemon(e):
    who = local_id('Route30_MrPokemonsHouse', 'MrPokemonsHouse_MrPokemonScript')
    warp(e, 'MAP_ROUTE30_MR_POKEMONS_HOUSE', 3, 7)
    for _ in range(3):                       # the Mystery Egg scene, if this save has not had it
        talk(e, press=False); e.f(30)
    script(e, '\tsetflag FLAG_GAVE_MYSTERY_EGG_TO_ELM\n\tadditem ITEM_RED_SCALE, 1')
    check('holding the Red Scale', has_item(e, 'ITEM_RED_SCALE') and not has_item(e, 'ITEM_EXP_SHARE'))

    t = said(talk_to(e, who, answers=[False]))
    check('NO: he asks for the scale', 'would you care to trade it' in t, t[-160:])
    check('NO: scale kept, no Exp. Share', has_item(e, 'ITEM_RED_SCALE') and not has_item(e, 'ITEM_EXP_SHARE'))

    fill = fillers(e)
    script(e, ''.join('\tadditem %s, 1\n' % i for i in fill), 60)
    check('ITEMS pocket filled', all(has_item(e, i) for i in fill) and len(fill) >= 20, '%d items' % len(fill))
    shown = []

    def log(s):
        if 'is full' in s and not shown:
            e.f(40); e.shot(os.path.join(OUT, 'item_trades_full.png')); shown.append(s)
    t = said(talk_to(e, who, log=log))
    check('full pocket: the game says so', 'ITEMS POCKET is full' in t and 'EXP.SHARE' in t, t[-200:])
    check('full pocket: scale kept, no Exp. Share', has_item(e, 'ITEM_RED_SCALE') and not has_item(e, 'ITEM_EXP_SHARE'))
    check('full pocket: free to walk', not busy(e))

    script(e, '\tremoveitem %s, 1' % fill[0])
    t = said(talk_to(e, who))
    check('YES: Exp. Share handed over', 'Obtained the EXP.SHARE' in t and 'new discoveries' in t, t[-200:])
    check('YES: Exp. Share in the bag, scale gone', has_item(e, 'ITEM_EXP_SHARE') and not has_item(e, 'ITEM_RED_SCALE'))
    t = said(talk_to(e, who))
    check('afterwards he only chats', 'new discoveries' in t and 'trade' not in t, t[-120:])
    check('still one Exp. Share', not has_item(e, 'ITEM_EXP_SHARE', 2))

    place = map_name(e), pos(e)
    check('save, reset, Continue', save_reset_continue(e))
    check('same place after Continue', (map_name(e), pos(e)) == place, '%s %s' % (map_name(e), pos(e)))
    check('after Continue: Exp. Share kept, scale gone',
          has_item(e, 'ITEM_EXP_SHARE') and not has_item(e, 'ITEM_RED_SCALE') and all(has_item(e, i) for i in fill[1:]))
    script(e, ''.join('\tremoveitem %s, 1\n' % i for i in fill[1:]), 60)


def eon_mail(e):
    who = local_id('GoldenrodCity_PokemonCenter_1F', 'GoldenrodPokecenter1FPokefanF')
    warp(e, 'MAP_GOLDENROD_CITY_POKEMON_CENTER_1F', 9, 7)
    script(e, '\tadditem ITEM_EON_MAIL, 1')
    n = 1 if has_item(e, 'ITEM_REVIVE') else 0
    while has_item(e, 'ITEM_REVIVE', n + 1): n += 1
    t = said(talk_to(e, who))
    check('Eon Mail: Revive handed over', has_item(e, 'ITEM_REVIVE', n + 1) and not has_item(e, 'ITEM_EON_MAIL'), t[-160:])


def main():
    sav = os.path.join(OUT, 'item_trades.sav')
    if os.path.exists(sav):
        os.remove(sav)
    e = Emu(save=sav)
    base(e)
    mr_pokemon(e)
    eon_mail(e)
    print('FAILED: ' + ', '.join(bad) if bad else 'all OK')
    return 1 if bad else 0


if __name__ == '__main__':
    sys.exit(main())
