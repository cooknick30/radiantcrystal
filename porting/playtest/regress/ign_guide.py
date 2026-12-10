"""Side events a Gold/Silver/Crystal walkthrough tells the player to do, played
in game: the people who hand over an item or a Pokémon (the weekday siblings,
the rod gurus, TM givers, Kiyo's Tyrogue, the in-game trades, ...), each with
the conditions the walkthrough names (weekday, night, badge, an earlier event).

Every scene starts from the post-League test save, sets what the event needs,
goes to the map, finds the person whose script hands the thing over, stands
beside them and talks. Exit status 1 on any failure. Scenes can be named on
the command line.

    python3 porting/playtest/regress/ign_guide.py
    EMU_HOST=hr VBAM_CORE=.deps/vbam/vbam_libretro.so python3 porting/playtest/regress/ign_guide.py
"""
import json
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(HERE))
from emu import *  # noqa: E402,F401
from enc import warp, layout_info  # noqa: E402
from kanto import (const, objects, base, pos, face, talk, talk_to, has_item, script, flag, map_name)  # noqa: E402
import guide_events as GE  # noqa: E402
import endgame as EG  # noqa: E402

REPO = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..'))
assert os.path.isdir(os.path.join(REPO, 'data', 'maps')), REPO
MAPS = os.path.join(REPO, 'data', 'maps')
fails = []


def check(what, ok, got=''):
    print(('ok   ' if ok else 'FAIL ') + what + (' (%s)' % (got,) if got != '' else ''), flush=True)
    if not ok:
        fails.append(what)


def blocks(folder):
    """label -> script text, from the map's scripts (poryscript's raw sections included)."""
    out, cur = {}, None
    for name in ('scripts.inc', 'legacy_scripts.inc'):
        p = os.path.join(MAPS, folder, name)
        if not os.path.exists(p):
            continue
        for line in open(p, errors='replace'):
            m = re.match(r'(\w+)::?', line)
            if m:
                cur = m[1]
                out.setdefault(cur, '')
            elif cur:
                out[cur] += line
    return out


def giver(folder, token):
    """The object (localId, x, y) whose script, followed through its jumps, mentions `token`."""
    B = blocks(folder)
    mj = json.load(open(os.path.join(MAPS, folder, 'map.json')))
    hits = []
    for i, o in enumerate(mj['object_events']):
        seen, todo = set(), [o.get('script', '')]
        while todo and len(seen) < 60:
            lab = todo.pop()
            if lab in seen or lab not in B:
                continue
            seen.add(lab)
            body = B[lab]
            if re.search(r'\b(%s)(_\w+)?\b' % token, body):
                hits.append((i + 1, o['x'], o['y']))
                todo = []
                break
            todo += re.findall(r'(?:goto|call|goto_if_\w+|call_if_\w+)\s+(?:[\w, ]*,\s*)?(\w+)\s*$', body, re.M)
            nxt = list(B)
            k = nxt.index(lab)
            if k + 1 < len(nxt) and not re.search(r'^\s*(end|return|goto \w+)\s*$', body.strip().split('\n')[-1] if body.strip() else 'end'):
                todo.append(nxt[k + 1])     # falls through into the next label
    return mj['id'], hits


def stand_by(e, mapc, lid, x, y):
    """Warp onto a free square beside the object and face it."""
    warp(e, mapc, x, y + 1)
    live = {o[0]: (o[1], o[2]) for o in objects(e)}
    if lid not in live:
        return False
    x, y = live[lid]
    w, h, B = layout_info(e)
    taken = {(o[1], o[2]) for o in objects(e) if o[0] != 255}
    for dx, dy, d in ((0, 1, 'UP'), (-1, 0, 'RIGHT'), (1, 0, 'LEFT'), (0, -1, 'DOWN')):
        if 0 <= x + dx < w - 15 and 0 <= y + dy < h - 14 and B(x + dx + 7, y + dy + 7)[1] == 0 and (x + dx, y + dy) not in taken:
            if pos(e) != (x + dx, y + dy):
                warp(e, mapc, x + dx, y + dy)
            live = {o[0]: (o[1], o[2]) for o in objects(e)}
            if live.get(lid) != (x, y):
                break                        # a walker: let talk_to chase it
            face(e, d)
            return True
    return None


def visit(e, folder, token, answers=(), **kw):
    """Talk to whoever gives `token` on that map. Returns (texts, found)."""
    mapc, hits = giver(folder, token)
    if not hits:
        return [], 'nobody on %s hands over %s' % (folder, token)
    lid, x, y = hits[0]
    near = stand_by(e, mapc, lid, x, y)
    if near is False:
        return [], 'object %d of %s is not there' % (lid, folder)
    t = talk(e, answers=answers, **kw) if near else talk_to(e, lid, answers=answers, **kw)
    return t, ''


def species(e):
    return [m['species'] for m in GE.party(e)]


# name, map folder, what is handed over, flags to set, flags to clear, weekday, time of day, extra script
GIFTS = [
    ('Tuscany, Tuesday, Route 29', 'Route29', 'ITEM_PINK_BOW', [], [], 2, None, ''),
    ('Frieda, Friday, Route 32', 'Route32', 'ITEM_POISON_BARB', [], [], 5, None, ''),
    ('Arthur, Thursday, Route 36', 'Route36', 'ITEM_HARD_STONE', [], [], 4, None, ''),
    ('Sunny, Sunday, Route 37', 'Route37', 'ITEM_MAGNET', [], [], 0, None, ''),
    ('Monica, Monday, Route 40', 'Route40', 'ITEM_SHARP_BEAK', [], [], 1, None, ''),
    ('Wesley, Wednesday, Lake of Rage', 'LakeOfRage', 'ITEM_BLACKBELT_I', [], [], 3, None, ''),
    ('Santos, Saturday, Blackthorn', 'BlackthornCity', 'ITEM_SPELL_TAG', [], [], 6, None, ''),
    ('Mystic Water man past Cherrygrove water', 'CherrygroveCity', 'ITEM_MYSTIC_WATER', [], [], None, None, ''),
    ('Miracle Seed man, Route 32', 'Route32', 'ITEM_MIRACLE_SEED', ['FLAG_GOT_TOGEPI_EGG_FROM_ELMS_AIDE'], [], None, None, ''),
    ('Roar TM man behind the Cut tree, Route 32', 'Route32', 'ITEM_TM05', [], [], None, None, ''),
    ('Old Rod, Route 32 Center', 'Route32_PokemonCenter_1F', 'ITEM_OLD_ROD', [], [], None, None, ''),
    ("King's Rock man, Slowpoke Well B2F", 'SlowpokeWellB2F', 'ITEM_KINGS_ROCK', [], [], None, None, ''),
    ('Charcoal after the Farfetch\'d', 'AzaleaTown_CharcoalKiln', 'ITEM_CHARCOAL', ['FLAG_GOT_HM01_CUT'], [], None, None, ''),
    ('Headbutt TM, Ilex Forest', 'IlexForest', 'ITEM_TM02', [], [], None, None, ''),
    ('Sweet Scent TM in the forest gate', 'Route34_IlexNorthGatehouse', 'ITEM_TM12', [], ['FLAG_FOREST_IS_RESTLESS'], None, None, ''),
    ('Soft Sand from the three sisters, Route 34', 'Route34', 'ITEM_SOFT_SAND', [], [], None, None, ''),
    ('Squirtbottle after Whitney', 'GoldenrodCity_FlowerShop', 'ITEM_SQUIRTBOTTLE',
     ['FLAG_MET_FLORIA', 'FLAG_TALKED_TO_FLORIA_AT_FLOWER_SHOP'], ['FLAG_FOUGHT_SUDOWOODO', 'FLAG_GOT_SQUIRTBOTTLE'], None, None, ''),
    ('Quick Claw, National Park bench', 'NationalPark', 'ITEM_QUICK_CLAW', [], [], None, None, ''),
    ('Rock Smash TM after Sudowoodo', 'Route36', 'ITEM_TM08', ['FLAG_FOUGHT_SUDOWOODO'], [], None, None, ''),
    ('Itemfinder house, Ecruteak', 'EcruteakItemfinderHouse', 'ITEM_ITEMFINDER', [], [], None, None, ''),
    ('Snore TM once the Miltank is well', 'Route39Farmhouse', 'ITEM_TM13', ['FLAG_HEALED_MOOMOO'], [], None, None, ''),
    ('Good Rod, Olivine', 'OlivineGoodRodHouse', 'ITEM_GOOD_ROD', [], [], None, None, ''),
    ("Fly from Chuck's wife", 'CianwoodCity', 'ITEM_HM02', ['FLAG_BEAT_CHUCK'], ['FLAG_GOT_HM02_FLY'], None, None, ''),
    ('Exp. Share for the Red Scale', 'Route30_MrPokemonsHouse', 'ITEM_EXP_SHARE', ['FLAG_GAVE_MYSTERY_EGG_TO_ELM'], [], None, None,
     '\tadditem ITEM_RED_SCALE\n'),
    ('Hidden Power TM house', 'LakeOfRageHiddenPowerHouse', 'ITEM_TM10', [], [], None, None, ''),
    ('Sunny Day TM, Radio Tower 3F', 'RadioTower_3F', 'ITEM_TM11', [], [], None, None, ''),
    ('Pink Bow from DJ Mary, Radio Tower 4F', 'RadioTower_4F', 'ITEM_PINK_BOW', [], [], None, None, ''),
    ('BlackGlasses man, Dark Cave', 'DarkCave_B1F', 'ITEM_BLACK_GLASSES', [], [], None, None, ''),
    ('Psychic TM, Saffron', 'MrPsychicsHouse', 'ITEM_TM29', [], [], None, None, ''),
    ('Up-Grade, Silph Co.', 'SilphCo1F', 'ITEM_UP_GRADE', [], [], None, None, ''),
    ('Cleanse Tag house, Route 5', 'Route5CleanseTagHouse', 'ITEM_CLEANSE_TAG', [], [], None, None, ''),
    ('Curse TM at night, Celadon Mansion roof', 'CeladonMansionRoofHouse', 'ITEM_TM03', [], [], None, 'TIME_NIGHT', ''),
    ('Super Rod house, Route 12', 'Route12SuperRodHouse', 'ITEM_SUPER_ROD', [], [], None, None, ''),
    ('Nugget house, Route 2', 'Route2NuggetHouse', 'ITEM_NUGGET', [], [], None, None, ''),
    ('Silver Wing man, Pewter', 'PewterCity', 'ITEM_SILVER_WING', [], [], None, None, ''),
    ('Dream Eater TM, Viridian', 'ViridianCity', 'ITEM_TM42', [], [], None, None, ''),
    ('Steel Wing TM house, Route 28', 'Route28SteelWingHouse', 'ITEM_TM47', [], [], None, None, ''),
    ('Rare Candy from the Fan Club chairman', 'PokemonFanClub', 'ITEM_RARE_CANDY', [], [], None, None, ''),
    ('HP Up at Vermilion with every badge', 'VermilionCity', 'ITEM_HP_UP',
     ['FLAG_ENGINE_%sBADGE' % b for b in ('BOULDER', 'CASCADE', 'THUNDER', 'RAINBOW', 'SOUL', 'MARSH', 'VOLCANO', 'EARTH')], [], None, None, ''),
    ('Nugget at the end of Route 25', 'Route25', 'ITEM_NUGGET', [], [], None, None, ''),
    ('Bicycle, Goldenrod', 'GoldenrodCity_BikeShop', 'ITEM_BICYCLE', [], [], None, None, ''),
    ('Berry from the man on Route 30', 'Route30_BerryMansHouse', 'ITEM_BERRY', [], [], None, None, ''),
]


def gift(e, row):
    name, folder, token, sets, clears, day, tod, extra = row
    body = ''.join('\tsetflag %s\n' % f for f in sets) + ''.join('\tclearflag %s\n' % f for f in clears)
    body += '\tremoveitem %s, 99\n' % token + extra
    script(e, body)
    if day is not None or tod:
        check('%s: clock set' % name, GE.clock(e, [day] if day is not None else range(7), tod))
    t, why = visit(e, folder, token)
    if not has_item(e, token) and not why:
        t += visit(e, folder, token)[0]        # a first meeting only introduces them
    check(name, has_item(e, token), why or t[-2:])


def tyrogue(e):
    GE.keep(e, 5)
    script(e, '\tclearflag FLAG_GOT_TYROGUE_FROM_KIYO\n')
    t, why = visit(e, 'MountMortarB1F', 'SPECIES_TYROGUE')
    if const('SPECIES_TYROGUE') not in species(e) and not why:
        t += visit(e, 'MountMortarB1F', 'SPECIES_TYROGUE')[0]
    mons = GE.party(e)
    check('Kiyo gives a Tyrogue after his battle (five in the party)',
          len(mons) == 6 and mons[5]['species'] == const('SPECIES_TYROGUE') and mons[5]['level'] == 10,
          why or [(m['species'], m['level']) for m in mons][-1:])


def eevee(e):
    GE.keep(e, 5)
    script(e, '\tclearflag FLAG_MET_BILL\n\tclearflag FLAG_GOT_EEVEE\n')
    t, why = visit(e, 'GoldenrodCity_BillsFamilysHouse', 'SPECIES_EEVEE')
    mons = GE.party(e)
    check('Bill gives an Eevee at his house once met in Ecruteak',
          len(mons) == 6 and mons[5]['species'] == const('SPECIES_EEVEE'), why or t[-2:])


TRADES = [    # folder, the Pokémon they want, what they give (Crystal's trades)
    ('VioletCity_House', 'SPECIES_BELLSPROUT', 'SPECIES_ONIX', 'Kyle, Violet City'),
    ('GoldenrodCity_DeptStore_5F', 'SPECIES_ABRA', 'SPECIES_MACHOP', 'Mike, Goldenrod Dept. Store 5F'),
    ('OlivineTimsHouse', 'SPECIES_KRABBY', 'SPECIES_VOLTORB', 'Tim, Olivine'),
    ('Route14', 'SPECIES_CHANSEY', 'SPECIES_AERODACTYL', 'Kim, Route 14'),
    ('PewterPokecenter1F', 'SPECIES_HAUNTER', 'SPECIES_XATU', 'Chris, Pewter Center'),
]


def trade(e, row):
    folder, want, give, who = row
    folders = [d for d in sorted(os.listdir(MAPS)) if d.startswith(folder)]
    hit = None
    for d in folders:
        mapc, hits = giver(d, 'Crystal_EventScript_NPCTrade')
        if hits:
            hit = (d, mapc, hits[0])
            break
    if not hit:
        check('%s: the trader is on the map' % who, False, folders)
        return
    GE.keep(e, 3)
    script(e, '\tgivemon %s, 20, ITEM_NONE\n' % want)
    GE.swap(e, 0, 3)                          # the party menu's first entry is the one offered
    d, mapc, (lid, x, y) = hit
    near = stand_by(e, mapc, lid, x, y)
    t = talk(e, maxf=60 * 240) if near else talk_to(e, lid, maxf=60 * 240)
    for _ in range(4):                        # a walker (Kim) may step away as we turn to her
        if t:
            break
        t = talk_to(e, lid, maxf=60 * 240)
    sp = species(e)
    check('%s trades %s for %s' % (who, give[8:].title(), want[8:].title()),
          const(give) in sp and const(want) not in sp, (sp, t[-1:]))


def lapras(e):
    for day, there in ((5, True), (4, False)):
        GE.clock(e, [day])
        script(e, '\tclearflag FLAG_UNION_CAVE_B2F_LAPRAS\n')
        warp(e, 'MAP_UNION_CAVE_B2F', 11, 30)
        mapc, hits = giver('UnionCave_B2F', 'SPECIES_LAPRAS')
        live = [o[0] for o in objects(e)]
        check('Union Cave B2F: Lapras is %s on a %s' % ('there' if there else 'away', 'Friday' if there else 'Thursday'),
              bool(hits) and (hits[0][0] in live) == there, (hits, live))


def odd_egg(e):
    """Crystal only: the Day-Care man hands over the Odd Egg on the first visit."""
    GE.keep(e, 5)
    script(e, '\tclearflag FLAG_GOT_ODD_EGG\n')
    mj = json.load(open(os.path.join(MAPS, 'Route34_DayCare', 'map.json')))
    lid = next(i + 1 for i, o in enumerate(mj['object_events']) if o['script'] == 'Route34_DayCare_EventScript_DaycareManInside')
    warp(e, mj['id'], mj['warp_events'][0]['x'], mj['warp_events'][0]['y'])
    t, why = talk_to(e, lid), ''
    mons = GE.party(e)
    egg = mons[5] if len(mons) == 6 else {}
    babies = [const('SPECIES_' + n) for n in ('PICHU', 'CLEFFA', 'IGGLYBUFF', 'SMOOCHUM', 'MAGBY', 'ELEKID', 'TYROGUE')]
    check('the Day-Care man gives the Odd Egg (a baby that knows Dizzy Punch)',
          flag(e, 'FLAG_GOT_ODD_EGG') and egg.get('species') in babies and const('MOVE_DIZZY_PUNCH') in egg.get('moves', []),
          why or (egg.get('species'), egg.get('moves'), t[-1:]))


def moomoo(e):
    """Seven Berries make the sick Miltank well; then the farmer sells Moomoo Milk."""
    script(e, '\tclearflag FLAG_HEALED_MOOMOO\n\tsetflag FLAG_TALKED_TO_FARMER_ABOUT_MOOMOO\n'
              '\tsetvar VAR_CRYSTAL_MOO_MOO_BERRIES, 0\n\tremoveitem ITEM_BERRY, 99\n\tadditem ITEM_BERRY, 7\n')
    fed = 0
    for fed in range(1, 9):
        t, why = visit(e, 'Route39Barn', 'Route39Barn_MoomooScript_GiveBerry')
        if why or flag(e, 'FLAG_HEALED_MOOMOO'):
            break
    check('the seventh Berry heals the Miltank', flag(e, 'FLAG_HEALED_MOOMOO') and fed == 7 and not has_item(e, 'ITEM_BERRY'),
          why or (fed, t[-1:]))
    script(e, '\tremoveitem ITEM_MOOMOO_MILK, 99\n')
    t, why = visit(e, 'Route39Farmhouse', 'ITEM_MOOMOO_MILK')
    check('the farmer then sells Moomoo Milk', has_item(e, 'ITEM_MOOMOO_MILK'), why or t[-2:])


def moon(e):
    """Monday night on Mt. Moon Square: the Clefairy dance leaves a rock with a Moon Stone under it."""
    script(e, '\tclearflag FLAG_ENGINE_MT_MOON_SQUARE_CLEFAIRY\n\tremoveitem ITEM_MOON_STONE, 99\n')
    for day, tod, dance in ((2, 'TIME_NIGHT', False), (1, 'TIME_DAY', False), (1, 'TIME_NIGHT', True)):
        check('clock: weekday %d, %s' % (day, tod), GE.clock(e, [day], tod))
        warp(e, 'MAP_MOUNT_MOON_SQUARE', 20, 6)
        EG.walk_to(e, 7, 11)
        talk(e, press=False)
        rock = any(o[0] == 3 for o in objects(e))
        check('Mt. Moon Square, weekday %d %s: %s' % (day, tod[5:].lower(), 'the Clefairy dance and leave a rock' if dance else 'nothing happens'),
              rock == dance, objects(e))
    script(e, '\tsetmonmove 0, 0, MOVE_ROCK_SMASH\n')
    try:
        talk_to(e, 3)
    except RuntimeError:
        pass
    live = [o[0] for o in objects(e)]
    check('the rock can be smashed (Rock Smash)', 3 not in live, live)
    mj = json.load(open(os.path.join(MAPS, 'MountMoonSquare', 'map.json')))
    hid = [b for b in mj['bg_events'] if b.get('item') == 'ITEM_MOON_STONE']
    if hid:
        EG.walk_to(e, hid[0]['x'], hid[0]['y'] + 1)
        face(e, 'UP')
        talk(e)
    check('a Moon Stone lies under it', bool(hid) and has_item(e, 'ITEM_MOON_STONE'), (pos(e), hid[:1]))


def birds(e):
    """Lugia waits in the Whirl Islands with the Silver Wing, Ho-Oh on the Tin Tower with the Rainbow Wing."""
    for mapc, wing, sp, fl, hide, label in (
            ('MAP_WHIRL_ISLAND_LUGIA_CHAMBER', 'ITEM_SILVER_WING', 'Lugia', 'FLAG_FOUGHT_LUGIA',
             'FLAG_WHIRL_ISLAND_LUGIA_CHAMBER_LUGIA', 'WhirlIslandLugiaChamber_Lugia'),
            ('MAP_TIN_TOWER_ROOF', 'ITEM_RAINBOW_WING', 'Ho-Oh', 'FLAG_FOUGHT_HO_OH',
             'FLAG_TIN_TOWER_ROOF_HO_OH', None)):
        script(e, '\tclearflag %s\n\tremoveitem %s, 1\n' % (fl, wing))
        warp(e, mapc, 9, 13)
        check('%s is away without the wing' % sp, flag(e, hide))
        script(e, '\tadditem %s\n' % wing)
        warp(e, mapc, 9, 13)
        check('%s is there with the %s' % (sp, wing[5:].replace('_', ' ').title()), not flag(e, hide))
        log = []
        if label:                      # Lugia sits in deep water, as in Crystal: start its script from the shore
            run_script(e, '\tgoto %s\n' % label)
            talk(e, press=False, battle_log=log)
        else:
            talk_to(e, 1, battle_log=log)
        check('%s battles at level 60' % sp, flag(e, fl) and (not log or 'Lv60' in str(log[0]) or '60' in str(log[0])), str(log[:1])[:200])


def hidden(e):
    """Hidden items the walkthrough sends the player after (found with the Itemfinder)."""
    want = [('CeruleanCity', 'ITEM_BERSERK_GENE'), ('CeladonCafe', 'ITEM_LEFTOVERS'), ('CeladonCity', 'ITEM_PP_UP'),
            ('CeruleanGym', 'ITEM_MACHINE_PART'), ('Route28', 'ITEM_RARE_CANDY'), ('Route13', 'ITEM_CALCIUM'),
            ('Route12', 'ITEM_ELIXIR'), ('MountMoonSquare', 'ITEM_MOON_STONE')]
    for folder, item in want:
        mj = json.load(open(os.path.join(MAPS, folder, 'map.json')))
        hid = [b for b in mj['bg_events'] if b.get('type') == 'hidden_item' and const(b['item']) == const(item)]
        if not hid:
            B = blocks(folder)
            hid = [b for b in mj['bg_events'] if any(re.search(r'\b%s\b' % item, B.get(l, '')) for l in [b.get('script', '')])]
        check('%s: hidden %s' % (folder, item[5:].replace('_', ' ').title()), bool(hid), [b.get('item') for b in mj['bg_events'] if 'item' in b])


def daisy(e):
    """Daisy grooms the first Pokémon between 3 and 4 in the afternoon."""
    off = e.r32(e.sym['gSaveBlock2Ptr']) + 0x98
    script(e, '\tclearflag FLAG_ENGINE_DAISYS_GROOMING\n')
    for h in range(24):
        e.w8(off + 2, h)
        script(e, '\tgettime\n\tend\n', frames=6)
        if e.r16(e.sym['gSpecialVar_0x8000']) == 15:
            break
    mapc, hits = giver('BluesHouse', 'FLAG_ENGINE_DAISYS_GROOMING')
    t, why = visit(e, 'BluesHouse', 'FLAG_ENGINE_DAISYS_GROOMING')
    check('Daisy grooms a Pokémon at 3 in the afternoon', flag(e, 'FLAG_ENGINE_DAISYS_GROOMING'), why or t[-2:])


SCENES = [tyrogue, eevee, lapras, daisy, odd_egg, moomoo, moon, birds, hidden]


def main():
    which = sys.argv[1:]
    e = Emu(save=OUT + '/ign_guide.sav')
    for row in GIFTS:
        if which and not any(w.lower() in row[0].lower() for w in which):
            continue
        base(e)
        try:
            gift(e, row)
        except Exception as ex:            # noqa: BLE001
            check('%s ran to its end' % row[0], False, repr(ex))
    for row in TRADES:
        if which and 'trade' not in which:
            continue
        base(e)
        try:
            trade(e, row)
        except Exception as ex:            # noqa: BLE001
            check('%s ran to its end' % row[3], False, repr(ex))
    for scene in SCENES:
        if which and scene.__name__ not in which:
            continue
        base(e)
        try:
            scene(e)
        except Exception as ex:            # noqa: BLE001
            check('%s ran to its end' % scene.__name__, False, repr(ex))
    print('%d failed' % len(fails))
    sys.exit(1 if fails else 0)


if __name__ == '__main__':
    main()
