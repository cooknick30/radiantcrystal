#!/usr/bin/env python3
"""Port every trainer from pret/pokecrystal into this engine's trainer tables.

    python3 porting/crystal_trainers/convert_trainers.py --crystal ../pokecrystal

What it writes (all re-runnable; a second run changes nothing):

* include/constants/opponents.h   one TRAINER_ constant per Crystal trainer.
  Trainers already ported keep their IDs (and so their saved defeat flags).
  The rest take over leftover Emerald slots; the Emerald names those slots had
  stay defined as aliases at the bottom so the unused Emerald maps still build.
* src/data/trainers.h             the gTrainers entry of every Crystal trainer.
* src/data/crystal_trainer_parties.h   every Crystal party, exactly as in
  pokecrystal (levels, species, held items, movesets). Parties with no moves
  listed use the level-up moves, as Crystal does.
* src/data/crystal_trainer_classes.h  per trainer: its original Crystal class;
  per class: DVs, base reward, AI flags, item/switch flags and class items.
  The engine uses this for Crystal's DVs and prize money.
* porting/crystal_trainers/trainer_ids.json   "CLASS,ID" -> TRAINER_ constant,
  for the map converter (trainer CLASS, ID macros in Crystal map scripts).
* porting/crystal_trainers/REPORT.md   what is not 1:1 yet.
"""
import argparse, json, os, re, sys
from collections import OrderedDict

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import crystal_data, engine_data

# Crystal class -> (engine trainer class, engine pic, unused, female). Encounter
# music comes from Crystal's own table (data/trainers/encounter_music.asm) via MUSIC_MAP.
# New engine classes are added by this tool (see NEW_CLASSES); pics marked
# with a * are new pics imported from Crystal by import_pics.py.
M, F = False, True
CLASS_MAP = {
    'FALKNER':      ('LEADER', 'LEADER_FALKNER', 'MALE', M),
    'WHITNEY':      ('LEADER', 'LEADER_WHITNEY', 'LASS', F),
    'BUGSY':        ('LEADER', 'LEADER_BUGSY', 'MALE', M),
    'MORTY':        ('LEADER', '*LEADER_MORTY', 'OFFICER', M),
    'PRYCE':        ('LEADER', '*LEADER_PRYCE', 'OFFICER', M),
    'JASMINE':      ('LEADER', '*LEADER_JASMINE', 'LASS', F),
    'CHUCK':        ('LEADER', '*LEADER_CHUCK', 'OFFICER', M),
    'CLAIR':        ('LEADER', '*LEADER_CLAIR', 'FEMALE', F),
    'RIVAL1':       ('RIVAL', 'RIVAL', 'MALE', M),
    'POKEMON_PROF': ('POKEMON_PROF', '*PROF_OAK', 'FISHERMAN', M),
    'WILL':         ('ELITE_FOUR', '*ELITE_FOUR_WILL', 'FISHERMAN', M),
    'CAL':          ('PKMN_TRAINER_1', '*CAL', 'FISHERMAN', M),
    'BRUNO':        ('ELITE_FOUR', '*ELITE_FOUR_BRUNO', 'OFFICER', M),
    'KAREN':        ('ELITE_FOUR', '*ELITE_FOUR_KAREN', 'FISHERMAN', F),
    'KOGA':         ('ELITE_FOUR', '*ELITE_FOUR_KOGA', 'FISHERMAN', M),
    'CHAMPION':     ('CHAMPION', '*CHAMPION_LANCE', 'FISHERMAN', M),
    'BROCK':        ('LEADER', '*LEADER_BROCK', 'MALE', M),
    'MISTY':        ('LEADER', '*LEADER_MISTY', 'FEMALE', F),
    'LT_SURGE':     ('LEADER', '*LEADER_LT_SURGE', 'OFFICER', M),
    'SCIENTIST':    ('SCIENTIST', '*SCIENTIST', 'ROCKET', M),
    'ERIKA':        ('LEADER', '*LEADER_ERIKA', 'FEMALE', F),
    'YOUNGSTER':    ('YOUNGSTER', 'YOUNGSTER', 'MALE', M),
    'SCHOOLBOY':    ('SCHOOL_KID', 'SCHOOL_KID_M', 'MALE', M),
    'BIRD_KEEPER':  ('BIRD_KEEPER', 'BIRD_KEEPER', 'MALE', M),
    'LASS':         ('LASS', 'LASS', 'LASS', F),
    'JANINE':       ('LEADER', '*LEADER_JANINE', 'FISHERMAN', F),
    'COOLTRAINERM': ('COOLTRAINER', 'COOLTRAINER_M', 'FEMALE', M),
    'COOLTRAINERF': ('COOLTRAINER', 'COOLTRAINER_F', 'FEMALE', F),
    'BEAUTY':       ('BEAUTY', 'BEAUTY', 'FEMALE', F),
    'POKEMANIAC':   ('POKEMANIAC', 'POKEMANIAC', 'SUSPICIOUS', M),
    'GRUNTM':       ('TEAM_ROCKET', 'ROCKET_GRUNT_M', 'ROCKET', M),
    'GENTLEMAN':    ('GENTLEMAN', 'GENTLEMAN', 'FEMALE', M),
    'SKIER':        ('SKIER', '*SKIER', 'FEMALE', F),
    'TEACHER':      ('TEACHER', '*TEACHER', 'LASS', F),
    'SABRINA':      ('LEADER', '*LEADER_SABRINA', 'FEMALE', F),
    'BUG_CATCHER':  ('BUG_CATCHER', 'BUG_CATCHER', 'MALE', M),
    'FISHER':       ('FISHERMAN', 'FISHERMAN', 'FISHERMAN', M),
    'SWIMMERM':     ('SWIMMER_M', 'SWIMMER_M', 'FEMALE', M),
    'SWIMMERF':     ('SWIMMER_F', 'SWIMMER_F', 'FEMALE', F),
    'SAILOR':       ('SAILOR', 'SAILOR', 'FISHERMAN', M),
    'SUPER_NERD':   ('SUPER_NERD', 'SUPER_NERD', 'SUSPICIOUS', M),
    'RIVAL2':       ('RIVAL', '*RIVAL2', 'MALE', M),
    'GUITARIST':    ('GUITARIST', 'GUITARIST', 'FISHERMAN', M),
    'HIKER':        ('HIKER', 'HIKER', 'FISHERMAN', M),
    'BIKER':        ('BIKER', '*BIKER', 'FISHERMAN', M),
    'BLAINE':       ('LEADER', '*LEADER_BLAINE', 'SUSPICIOUS', M),
    'BURGLAR':      ('BURGLAR', '*BURGLAR', 'SUSPICIOUS', M),
    'FIREBREATHER': ('FIREBREATHER', 'FIREBREATHER', 'FISHERMAN', M),
    'JUGGLER':      ('JUGGLER', 'JUGGLER', 'SUSPICIOUS', M),
    'BLACKBELT_T':  ('BLACK_BELT', 'BLACK_BELT', 'FISHERMAN', M),
    'EXECUTIVEM':   ('TEAM_ROCKET', '*EXECUTIVE_M', 'ROCKET', M),
    'PSYCHIC_T':    ('PSYCHIC', 'PSYCHIC_M', 'SUSPICIOUS', M),
    'PICNICKER':    ('PICNICKER', 'PICNICKER', 'LASS', F),
    'CAMPER':       ('CAMPER', 'CAMPER', 'MALE', M),
    'EXECUTIVEF':   ('TEAM_ROCKET', '*EXECUTIVE_F', 'ROCKET', F),
    'SAGE':         ('SAGE', 'SAGE', 'SAGE', M),
    'MEDIUM':       ('MEDIUM', '*MEDIUM', 'SAGE', F),
    'BOARDER':      ('BOARDER', '*BOARDER', 'FISHERMAN', M),
    'POKEFANM':     ('POKEFAN', 'POKEFAN_M', 'FEMALE', M),
    'KIMONO_GIRL':  ('KIMONO_GIRL', '*KIMONO_GIRL', 'KIMONO', F),
    'TWINS':        ('TWINS', 'TWINS', 'LASS', F),
    'POKEFANF':     ('POKEFAN', 'POKEFAN_F', 'FEMALE', F),
    'RED':          ('PKMN_TRAINER_1', 'RED', 'FISHERMAN', M),
    'BLUE':         ('LEADER', '*LEADER_BLUE', 'FISHERMAN', M),
    'OFFICER':      ('OFFICER', 'OFFICER', 'OFFICER', M),
    'GRUNTF':       ('TEAM_ROCKET', 'ROCKET_GRUNT_F', 'ROCKET', F),
    'MYSTICALMAN':  ('MYSTICALMAN', '*MYSTICALMAN', 'SAGE', M),
}

# Crystal's encounter-music constant -> the engine's TRAINER_ENCOUNTER_MUSIC_
# (the engine plays Crystal's GBS tracks for these).
MUSIC_MAP = {
    'MUSIC_YOUNGSTER_ENCOUNTER': 'MALE',
    'MUSIC_BEAUTY_ENCOUNTER': 'FEMALE',
    'MUSIC_LASS_ENCOUNTER': 'LASS',
    'MUSIC_SAGE_ENCOUNTER': 'SAGE',
    'MUSIC_OFFICER_ENCOUNTER': 'OFFICER',
    'MUSIC_ROCKET_ENCOUNTER': 'ROCKET',
    'MUSIC_POKEMANIAC_ENCOUNTER': 'SUSPICIOUS',
    'MUSIC_KIMONO_ENCOUNTER': 'KIMONO',
    'MUSIC_HIKER_ENCOUNTER': 'FISHERMAN',   # MUS_ENCOUNTER_FISHERMAN is the hiker "mountain" theme
    'MUSIC_RIVAL_ENCOUNTER': 'MALE',        # rival battles start their music from the map script
}

# New engine trainer classes, with Crystal's class name text.
NEW_CLASSES = OrderedDict([
    ('POKEMON_PROF', '{PKMN} PROF.'),
    ('SCIENTIST', 'SCIENTIST'),
    ('SKIER', 'SKIER'),
    ('TEACHER', 'TEACHER'),
    ('BIKER', 'BIKER'),
    ('BURGLAR', 'BURGLAR'),
    ('MEDIUM', 'MEDIUM'),
    ('BOARDER', 'BOARDER'),
    ('KIMONO_GIRL', 'KIMONO GIRL'),
    ('MYSTICALMAN', 'MYSTICALMAN'),
])
# Existing engine classes whose text differs from Crystal's.
RENAME_CLASSES = {
    'TEAM_ROCKET': 'ROCKET',
    'SCHOOL_KID': 'SCHOOLBOY',
    'FISHERMAN': 'FISHER',
    'BLACK_BELT': 'BLACKBELT',
}

MOVE_FIX = {
    'NO_MOVE': 'NONE', 'ANCIENTPOWER': 'ANCIENT_POWER', 'BUBBLEBEAM': 'BUBBLE_BEAM',
    'CONVERSION2': 'CONVERSION_2', 'DOUBLESLAP': 'DOUBLE_SLAP', 'DRAGONBREATH': 'DRAGON_BREATH',
    'DYNAMICPUNCH': 'DYNAMIC_PUNCH', 'EXTREMESPEED': 'EXTREME_SPEED', 'POISONPOWDER': 'POISON_POWDER',
    'PSYCHIC_M': 'PSYCHIC', 'SELFDESTRUCT': 'SELF_DESTRUCT', 'SOFTBOILED': 'SOFT_BOILED',
    'SOLARBEAM': 'SOLAR_BEAM', 'SONICBOOM': 'SONIC_BOOM', 'THUNDERPUNCH': 'THUNDER_PUNCH',
    'THUNDERSHOCK': 'THUNDER_SHOCK', 'VICEGRIP': 'VICE_GRIP',
}
SPECIES_FIX = {'FARFETCH_D': 'FARFETCHD', 'MR__MIME': 'MR_MIME'}
ITEM_FIX = {'NO_ITEM': 'NONE'}

# Constant-name prefix per Crystal class (TRAINER_<prefix>_<id>).
CLASS_PREFIX = {
    'COOLTRAINERM': 'COOLTRAINER_M', 'COOLTRAINERF': 'COOLTRAINER_F', 'GRUNTM': 'GRUNT_M',
    'GRUNTF': 'GRUNT_F', 'SWIMMERM': 'SWIMMER_M', 'SWIMMERF': 'SWIMMER_F', 'EXECUTIVEM': 'EXECUTIVE_M',
    'EXECUTIVEF': 'EXECUTIVE_F', 'POKEFANM': 'POKEFAN_M', 'POKEFANF': 'POKEFAN_F',
    'PSYCHIC_T': 'PSYCHIC', 'BLACKBELT_T': 'BLACKBELT', 'CHAMPION': 'CHAMPION',
}

# Engine IDs that code outside the trainer tables relies on; never reuse.
RESERVED = {'TRAINER_NONE'}


def engine_move(m):
    return 'MOVE_' + MOVE_FIX.get(m, m)

def engine_species(s):
    return 'SPECIES_' + SPECIES_FIX.get(s, s)

def engine_item(i):
    return 'ITEM_' + ITEM_FIX.get(i, i)

def camel(const):
    return ''.join(p.capitalize() for p in const.replace('TRAINER_', '', 1).split('_'))


def const_name(cls, tid, n_in_class):
    prefix = CLASS_PREFIX.get(cls, cls)
    # one-trainer classes named after the trainer: TRAINER_MORTY, TRAINER_KOGA, TRAINER_RED
    if n_in_class == 1 and tid in (cls + '1', cls):
        return 'TRAINER_' + cls
    ident = tid
    for p in (prefix + '_', cls + '_'):
        if ident.startswith(p):
            ident = ident[len(p):]
    ident = re.sub(r'(?<=[A-Z])(\d+)$', r'_\1', ident)
    return 'TRAINER_%s_%s' % (prefix, ident)


def signature(mons):
    return tuple((m['level'], m['species'].replace('SPECIES_', '')) for m in mons)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--crystal', required=True, help='path to a pret/pokecrystal checkout')
    ap.add_argument('--repo', default=os.path.normpath(os.path.join(HERE, '..', '..')))
    args = ap.parse_args()
    repo = args.repo

    classes = crystal_data.load(args.crystal)
    ids, engine = engine_data.load(repo)
    report = []

    # ---- 1. match trainers that are already ported (same name and party)
    by_sig = {}
    for k, t in engine.items():
        by_sig.setdefault(signature(t['party']), []).append(k)
    used_existing = set()
    crystal_list = []      # (class info, trainer, engine const)
    for c in classes:
        for t in c['trainers']:
            sig = tuple((m['level'], SPECIES_FIX.get(m['species'], m['species'])) for m in t['mons'])
            cands = [k for k in by_sig.get(sig, []) if k not in used_existing
                     and engine[k]['name'] is not None
                     and (engine[k]['name'] == t['name'] or (t['name'] == '?' and (engine[k]['name'] in ('???', '?') or engine[k]['class'] == 'TRAINER_CLASS_RIVAL')))
                     and (engine[k]['party_label'] or '').startswith('sParty_')]
            # prefer a candidate that this tool named itself on an earlier run
            want = const_name(c['class'], t['id'], len(c['trainers']))
            cands.sort(key=lambda k: (k != want, ids[k]))
            if cands:
                used_existing.add(cands[0])
                crystal_list.append((c, t, cands[0]))
            else:
                crystal_list.append((c, t, None))

    # ---- 2. which engine slots may be reused
    refs = set()
    for root, _, files in os.walk(repo):
        if any(x in root for x in ('/build', '/.git', '/tools', '/porting')):
            continue
        for fn in files:
            if not fn.endswith(('.c', '.h', '.inc', '.s', '.pory', '.json')):
                continue
            p = os.path.join(root, fn)
            if p.endswith(('src/data/trainers.h', 'include/constants/opponents.h')):
                continue
            try:
                txt = open(p, encoding='utf-8', errors='ignore').read()
            except OSError:
                continue
            rel = os.path.relpath(p, repo)
            for line in txt.splitlines():
                # Emerald's rematch/match-call/gym tables only drive Emerald trainers on
                # Emerald phone contacts; a reused slot there is harmless.
                where = rel
                if rel in EMERALD_ONLY_FILES or (rel == 'src/battle_setup.c' and 'REMATCH(' in line):
                    where = 'emerald:' + rel
                for m in re.finditer(r'\bTRAINER_[A-Z0-9_]+', line):
                    refs.add((m.group(0), where))
    referenced = {}
    for name, p in refs:
        referenced.setdefault(name, set()).add(p)

    def in_crystal_region(path):
        # Emerald's own maps and frontier/contest scripts are dead content here;
        # anything else (Johto maps, engine code, shared scripts) must keep its trainer.
        if path.startswith('emerald:'):
            return False
        m = re.match(r'data/maps/([^/]+)/', path)
        if not m:
            return True
        return not re.match(EMERALD_MAPS, m.group(1))

    data_only_floor = ids.get('MAX_TRAINERS_COUNT', 864)
    pool = []
    for k, v in sorted(ids.items(), key=lambda x: x[1]):
        if not k.startswith('TRAINER_') or k in RESERVED or k in used_existing:
            continue
        if k in ('TRAINERS_COUNT', 'MAX_TRAINERS_COUNT') or v <= 0 or v >= data_only_floor:
            continue
        if k not in engine:
            continue
        if any(in_crystal_region(p) for p in referenced.get(k, ())):
            continue
        pool.append(k)

    # ---- 3. allocate
    final = []    # dicts: const, slot, crystal class info, trainer, old_name (if slot taken over)
    taken_names = set(ids)
    pool_by_name = {k: True for k in pool}
    for c, t, existing in crystal_list:
        if existing:
            final.append(dict(const=existing, slot=ids[existing], c=c, t=t, old=None))
            continue
        want = const_name(c['class'], t['id'], len(c['trainers']))
        if want in pool_by_name:              # e.g. Emerald's TRAINER_RED slot for Crystal's Red
            slot_name = want
        else:
            if want in taken_names and want not in pool_by_name:
                want = 'TRAINER_%s_%s' % (CLASS_PREFIX.get(c['class'], c['class']), t['id'])
                assert want not in taken_names, want
            slot_name = next(k for k in pool if pool_by_name.get(k))
        pool_by_name[slot_name] = False
        taken_names.add(want)
        final.append(dict(const=want, slot=ids[slot_name], c=c, t=t,
                          old=slot_name if slot_name != want else None))

    # ---- 4. opponents.h
    opp_path = os.path.join(repo, 'include/constants/opponents.h')
    opp = open(opp_path).read()
    alias_start = '// Emerald trainer names whose slots now hold Crystal trainers'
    aliases = []
    if alias_start in opp:
        head, rest = opp.split(alias_start, 1)
        block, rest = rest.split('// END_EMERALD_ALIASES\n', 1)
        aliases = re.findall(r'#define\s+(TRAINER_\w+)\s+(TRAINER_\w+)', block)
        opp = head.rstrip('\n') + '\n\n' + rest.lstrip('\n')
    for f in final:
        if f['old']:
            opp, n = re.subn(r'#define %s(\s+)%d\b' % (re.escape(f['old']), f['slot']),
                             lambda m: '#define %s%s%d' % (f['const'], m.group(1), f['slot']), opp)
            assert n == 1, f
            if f['old'] in referenced:
                aliases.append((f['old'], f['const']))
    if aliases:
        block = [alias_start, '// (only their unused Emerald maps still refer to them).']
        block += ['#define %-40s %s' % a for a in sorted(set(aliases))]
        block += ['// END_EMERALD_ALIASES', '']
        opp = opp.replace('#endif  // GUARD_CONSTANTS_OPPONENTS_H',
                          '\n'.join(block) + '\n#endif  // GUARD_CONSTANTS_OPPONENTS_H')
    open(opp_path, 'w').write(opp)

    # ---- 5. parties
    party_label = {}
    lines = ['// Generated by porting/crystal_trainers/convert_trainers.py from pret/pokecrystal',
             '// data/trainers/parties.asm. Do not edit by hand; edit the converter.', '']
    for f in final:
        t = f['t']
        label = 'sParty_' + camel(f['const'])
        party_label[f['const']] = label
        has_item = t['type'] in ('TRAINERTYPE_ITEM', 'TRAINERTYPE_ITEM_MOVES')
        has_moves = t['type'] in ('TRAINERTYPE_MOVES', 'TRAINERTYPE_ITEM_MOVES')
        struct = 'TrainerMon%s%s' % ('Item' if has_item else 'NoItem', 'CustomMoves' if has_moves else 'DefaultMoves')
        f['struct'] = struct
        f['flags'] = ' | '.join([x for x, on in (('F_TRAINER_PARTY_CUSTOM_MOVESET', has_moves),
                                                ('F_TRAINER_PARTY_HELD_ITEM', has_item)) if on]) or '0'
        f['union'] = struct.replace('TrainerMon', '')
        lines.append('// %s %s (%s %d)' % (f['c']['class'], t['id'], f['c']['class'], t['index']))
        lines.append('static const struct %s %s[] = {' % (struct, label))
        for mon in t['mons']:
            lines.append('    {')
            lines.append('        .iv = 0,')
            lines.append('        .lvl = %d,' % mon['level'])
            lines.append('        .species = %s,' % engine_species(mon['species']))
            if has_item:
                lines.append('        .heldItem = %s,' % engine_item(mon['item']))
            if has_moves:
                lines.append('        .moves = {%s},' % ', '.join(engine_move(m) for m in mon['moves']))
            lines.append('    },')
        lines.append('};')
        lines.append('')
    open(os.path.join(repo, 'src/data/crystal_trainer_parties.h'), 'w').write('\n'.join(lines))

    # remove superseded parties from trainer_parties.h
    pt_path = os.path.join(repo, 'src/data/trainer_parties.h')
    pt = open(pt_path).read()
    tr_path = os.path.join(repo, 'src/data/trainers.h')
    tr = open(tr_path).read()
    replaced_labels = set()
    for f in final:
        for k in (f['const'], f['old']):
            if k and k in engine and engine[k]['party_label']:
                replaced_labels.add(engine[k]['party_label'])
    still_used = set()
    for k, t in engine.items():
        if k not in {f['const'] for f in final} | {f['old'] for f in final if f['old']}:
            if t['party_label']:
                still_used.add(t['party_label'])
    pt = '\n' + pt
    for label in sorted(replaced_labels - still_used):
        pt, n = re.subn(r'\nstatic const struct \w+ %s\[\] = \{.*?\n\};\n' % re.escape(label), '\n', pt, flags=re.S)
    pt = re.sub(r'\n{3,}', '\n\n', pt).lstrip('\n')
    open(pt_path, 'w').write(pt)

    # ---- 6. trainers.h entries
    def entry(f):
        c, t = f['c'], f['t']
        ecls, pic, _music, female = CLASS_MAP[c['class']]
        music = MUSIC_MAP[c['music']]
        pic = pic.lstrip('*')
        ai = []
        if 'AI_BASIC' in c['ai']: ai.append('AI_SCRIPT_CHECK_BAD_MOVE')
        if 'AI_AGGRESSIVE' in c['ai']: ai.append('AI_SCRIPT_TRY_TO_FAINT')
        if 'AI_SMART' in c['ai']: ai.append('AI_SCRIPT_CHECK_VIABILITY')
        items = ', '.join(engine_item(i) for i in c['items'])
        name = '???' if t['name'] == '?' else t['name']
        gender = 'F_TRAINER_FEMALE | ' if female else ''
        return ('    [%s] =\n    {\n'
                '        .partyFlags = %s,\n'
                '        .trainerClass = TRAINER_CLASS_%s,\n'
                '        .encounterMusic_gender = %sTRAINER_ENCOUNTER_MUSIC_%s,\n'
                '        .trainerPic = TRAINER_PIC_%s,\n'
                '        .trainerName = _("%s"),\n'
                '        .items = {%s},\n'
                '        .doubleBattle = FALSE,\n'
                '        .aiFlags = %s,\n'
                '        .partySize = ARRAY_COUNT(%s),\n'
                '        .party = {.%s = %s},\n'
                '    },') % (f['const'], f['flags'], ecls, gender, music, pic, name, items,
                            ' | '.join(ai) or '0', party_label[f['const']], f['union'], party_label[f['const']])

    for f in final:
        key = f['old'] or f['const']
        pat = re.compile(r'    \[%s\] =\s*\{.*?\n    \},?' % re.escape(key), re.S)
        tr, n = pat.subn(lambda m: entry(f), tr)
        assert n == 1, (key, n)
    open(tr_path, 'w').write(tr)

    # ---- 7. class tables
    cls_lines = ['// Generated by porting/crystal_trainers/convert_trainers.py from pret/pokecrystal',
                 '// data/trainers/{attributes,dvs}.asm. Do not edit by hand.', '',
                 '// Crystal trainer class of each trainer ID (0 = not a Crystal trainer).',
                 'const u8 gCrystalTrainerClass[TRAINERS_COUNT] = {']
    for f in sorted(final, key=lambda f: f['slot']):
        cls_lines.append('    [%s] = CRYSTAL_TRAINER_CLASS_%s,' % (f['const'], f['c']['class']))
    # rematch IDs that live outside the flag range (phone rematch data)
    cls_lines.append('};')
    cls_lines.append('')
    cls_lines.append('const struct CrystalTrainerClassInfo gCrystalTrainerClassInfo[CRYSTAL_TRAINER_CLASS_COUNT] = {')
    for c in classes:
        cls_lines.append('    [CRYSTAL_TRAINER_CLASS_%s] = {' % c['class'])
        cls_lines.append('        .dvs = {%d, %d, %d, %d},' % c['dvs'])
        cls_lines.append('        .baseReward = %d,' % c['reward'])
        cls_lines.append('        .aiFlags = %s,' % (' | '.join('CRYSTAL_' + a for a in c['ai'] if a != 'NO_AI') or '0'))
        cls_lines.append('        .itemSwitchFlags = %s,' % ' | '.join('CRYSTAL_' + a for a in c['switch']))
        cls_lines.append('        .items = {%s},' % ', '.join(engine_item(i) for i in (c['items'] + ['NO_ITEM', 'NO_ITEM'])[:2]))
        cls_lines.append('    },')
    cls_lines.append('};')
    cls_lines.append('')
    open(os.path.join(repo, 'src/data/crystal_trainer_classes.h'), 'w').write('\n'.join(cls_lines))

    hdr = ['#ifndef GUARD_CONSTANTS_CRYSTAL_TRAINER_CLASSES_H', '#define GUARD_CONSTANTS_CRYSTAL_TRAINER_CLASSES_H', '',
           '// Generated by porting/crystal_trainers/convert_trainers.py. Crystal trainer classes,',
           '// in pokecrystal order (constants/trainer_constants.asm).', '',
           '#define CRYSTAL_TRAINER_CLASS_NONE 0']
    for c in classes:
        hdr.append('#define CRYSTAL_TRAINER_CLASS_%s %d' % (c['class'], c['index']))
    hdr.append('#define CRYSTAL_TRAINER_CLASS_COUNT %d' % (len(classes) + 1))
    hdr += ['', '// TRNATTR_AI_MOVE_WEIGHTS', ]
    for i, a in enumerate(['AI_BASIC', 'AI_SETUP', 'AI_TYPES', 'AI_OFFENSIVE', 'AI_SMART', 'AI_OPPORTUNIST',
                           'AI_AGGRESSIVE', 'AI_CAUTIOUS', 'AI_STATUS', 'AI_RISKY']):
        hdr.append('#define CRYSTAL_%s (1 << %d)' % (a, i))
    hdr += ['', '// TRNATTR_AI_ITEM_SWITCH']
    for a, b in [('SWITCH_OFTEN', 0), ('SWITCH_RARELY', 1), ('SWITCH_SOMETIMES', 2), ('ALWAYS_USE', 4),
                 ('UNKNOWN_USE', 5), ('CONTEXT_USE', 6)]:
        hdr.append('#define CRYSTAL_%s (1 << %d)' % (a, b))
    hdr += ['', '#endif // GUARD_CONSTANTS_CRYSTAL_TRAINER_CLASSES_H', '']
    open(os.path.join(repo, 'include/constants/crystal_trainer_classes.h'), 'w').write('\n'.join(hdr))

    # ---- 8. lookup for the map converter
    lookup = OrderedDict()
    for f in final:
        lookup['%s,%s' % (f['c']['class'], f['t']['id'])] = f['const']
    json.dump(lookup, open(os.path.join(HERE, 'trainer_ids.json'), 'w'), indent=1)
    json.dump({f['const']: {'slot': f['slot'], 'class': f['c']['class'], 'id': f['t']['id']} for f in final},
              open(os.path.join(HERE, 'allocation.json'), 'w'), indent=1, sort_keys=True)

    new = [f for f in final if f['old'] or f['const'] not in engine]
    print('%d Crystal trainers: %d kept their IDs, %d took over Emerald slots; %d aliases'
          % (len(final), len(final) - len(new), len(new), len(aliases)))
    print('pool left:', sum(1 for v in pool_by_name.values() if v))


EMERALD_ONLY_FILES = {'src/match_call.c', 'data/scripts/set_gym_trainers.inc', 'data/scripts/gabby_and_ty.inc'}

EMERALD_MAPS = (r'(AbandonedShip|AlteringCave|AncientTomb|AquaHideout|ArtisanCave|BattleColosseum|BattleFrontier|'
                r'BattlePyramid|BirthIsland|CaveOfOrigin|ContestHall|DesertRuins|DesertUnderpass|Dewford|EverGrande|'
                r'FallarborTown|FarawayIsland|FieryPath|FortreeCity|GraniteCave|InsideOfTruck|IslandCave|JaggedPass|'
                r'LavaridgeTown|LilycoveCity|LittlerootTown|MagmaHideout|MarineCave|MauvilleCity|MeteorFalls|'
                r'MirageTower|MossdeepCity|MtChimney|MtPyre|NavelRock|NewMauville|OldaleTown|PacifidlogTown|'
                r'PetalburgCity|PetalburgWoods|RecordCorner|Route1[0-3]\d|RustboroCity|RusturfTunnel|SSTidal|'
                r'SafariZone|ScorchedSlab|SeafloorCavern|SealedChamber|SecretBase|ShoalCave|SkyPillar|SlateportCity|'
                r'SootopolisCity|SouthernIsland|TerraCave|TradeCenter|TrainerHill|TrickHouse|Underwater|UnionRoom|'
                r'VerdanturfTown|VictoryRoad|LinkContest|SingleBattleColosseum|DoubleBattleColosseum)')

if __name__ == '__main__':
    main()
