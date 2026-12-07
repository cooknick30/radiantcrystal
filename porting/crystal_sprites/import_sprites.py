#!/usr/bin/env python3
"""Add GBA overworld sprites for Crystal characters that had stand-ins.

Each new graphic reuses a graphics-ID slot that only Hoenn content used
(those maps are unreachable in the Crystal port). The old constant name is
kept as an alias so the Hoenn data still builds.

Sources:
  frlg:<Name>   - the real FireRed/LeafGreen overworld sprite (pret/pokefirered);
                  this port's NPC palettes 0-3 are FRLG's npc_blue/pink/green/white,
                  so indices carry over. frlg:<Name>@<n> forces NPC palette n.
  art:<file>    - sprite drawn for this port in GBA style (porting/crystal_sprites/art/).

Run from the repo root:  python3 porting/crystal_sprites/import_sprites.py [path/to/pokefirered]
It rewrites graphics/object_events/pics/crystal/, src/data/object_events/crystal_object_events.h
and patches event_objects.h / object_event_graphics_info_pointers.h idempotently.
"""
import json, os, re, sys
from PIL import Image

ROOT = os.getcwd()
FRLG = sys.argv[1] if len(sys.argv) > 1 else '../pokefirered'
HERE = os.path.dirname(os.path.abspath(__file__))
ART = os.path.join(HERE, 'art')
OUT = 'graphics/object_events/pics/crystal'

# (new constant, struct suffix, source, reused Hoenn slot)
SPRITES = [
    ('COOLTRAINER_M', 'CooltrainerM', 'frlg:CooltrainerM', 'SIDNEY'),
    ('COOLTRAINER_F', 'CooltrainerF', 'frlg:CooltrainerF', 'PHOEBE'),
    ('BEAUTY', 'Beauty', 'frlg:Beauty', 'GLACIA'),
    ('ROCKER', 'Rocker', 'frlg:Rocker', 'DRAKE'),
    ('BIKER', 'Biker', 'frlg:Biker', 'FLANNERY'),
    ('CAPTAIN', 'Captain', 'frlg:Captain', 'NORMAN'),
    ('GYM_GUIDE', 'GymGuide', 'frlg:GymGuy', 'WINONA'),
    ('FISHING_GURU', 'FishingGuru', 'frlg:OldMan2', 'LIZA'),
    ('BROCK', 'Brock', 'frlg:Brock', 'TATE'),
    ('MISTY', 'Misty', 'frlg:Misty', 'WALLACE'),
    ('SURGE', 'Surge', 'frlg:LtSurge', 'STEVEN'),
    ('ERIKA', 'Erika', 'frlg:Erika', 'JUAN'),
    ('KOGA', 'Koga', 'frlg:Koga', 'ARCHIE'),
    ('SABRINA', 'Sabrina', 'frlg:Sabrina', 'MAXIE'),
    ('BLAINE', 'Blaine', 'frlg:Blaine', 'MAGMA_MEMBER_M'),
    ('BLUE', 'Blue', 'frlg:Blue', 'MAGMA_MEMBER_F'),
    ('LANCE', 'Lance', 'frlg:Lance', 'LATIAS'),
    ('BRUNO', 'Bruno', 'frlg:Bruno', 'LATIOS'),
    ('DAISY', 'Daisy', 'frlg:Daisy', 'KYOGRE_1'),
    ('REDS_MOM', 'RedsMom', 'frlg:Mom', 'KYOGRE_2'),
    ('SUICUNE', 'Suicune', 'frlg:Suicune', 'KYOGRE_3'),
    ('ENTEI', 'Entei', 'frlg:Entei@3', 'GROUDON_1'),
    ('RAIKOU', 'Raikou', 'frlg:Raikou@0', 'GROUDON_2'),
    ('VOLTORB', 'Voltorb', 'frlg:Voltorb', 'GROUDON_3'),
    ('CLEFAIRY', 'Clefairy', 'frlg:Clefairy', 'RAYQUAZA_1'),
    ('MACHOP', 'Machop', 'frlg:Machop', 'RAYQUAZA_2'),
    ('LAPRAS', 'Lapras', 'frlg:Lapras', 'REGIROCK'),
    ('MEOWTH', 'Meowth', 'frlg:Meowth', 'REGICE'),
    ('NIDORAN_F', 'NidoranF', 'frlg:NidoranF', 'REGISTEEL'),
    ('NIDORAN_M', 'NidoranM', 'frlg:NidoranM', 'DEOXYS'),
    ('NIDORINO', 'Nidorino', 'frlg:Nidorino', 'DEOXYS_TRIANGLE'),
    ('PSYDUCK', 'Psyduck', 'frlg:Psyduck', 'QUINTY_PLUMP'),
    ('POLIWRATH', 'Poliwrath', 'frlg:Poliwrath@1', 'RIVAL_BRENDAN_MACH_BIKE'),
    ('FEAROW', 'Fearow', 'frlg:Fearow', 'RIVAL_BRENDAN_ACRO_BIKE'),
    ('SPEAROW', 'Spearow', 'frlg:Spearow', 'RIVAL_BRENDAN_SURFING'),
    ('DODUO', 'Doduo', 'frlg:Doduo', 'RIVAL_BRENDAN_FIELD_MOVE'),
    ('CHANSEY', 'Chansey', 'frlg:Chansey', 'RIVAL_MAY_MACH_BIKE'),
    ('SNORLAX', 'Snorlax', 'frlg:Snorlax', 'RIVAL_MAY_ACRO_BIKE'),
    ('POKEDEX', 'Pokedex', 'frlg:Pokedex', 'RIVAL_MAY_SURFING'),
    ('MORTY', 'Morty', 'art:morty.png@0', 'RIVAL_MAY_FIELD_MOVE'),
    ('JASMINE', 'Jasmine', 'art:jasmine.png@3', 'UNUSED_NATU_DOLL'),
    ('CHUCK', 'Chuck', 'art:chuck.png@3', 'UNUSED_MAGNEMITE_DOLL'),
    ('PRYCE', 'Pryce', 'art:pryce.png@3', 'UNUSED_SQUIRTLE_DOLL'),
    ('CLAIR', 'Clair', 'art:clair.png@1', 'UNUSED_WOOPER_DOLL'),
    ('WILL', 'Will', 'art:will.png@0', 'UNUSED_PIKACHU_DOLL'),
    ('KAREN', 'Karen', 'art:karen.png@3', 'UNUSED_PORYGON2_DOLL'),
    ('JANINE', 'Janine', 'art:janine.png@0', 'ROOFTOP_SALE_WOMAN'),
    ('KIMONO_GIRL', 'KimonoGirl', 'art:kimono_girl.png@1', 'MR_BRINEYS_BOAT'),
    ('TEACHER', 'Teacher', 'art:teacher.png@3', 'TRUCK'),
    ('MILTANK', 'Miltank', 'art:miltank.png@1', 'VIGOROTH_FACING_AWAY'),
    ('GYARADOS_RED', 'GyaradosRed', 'art:gyarados_red.png@3', 'BIRCHS_BAG'),
    ('RHYDON', 'Rhydon', 'art:rhydon.png@3', 'FIREBREATHER'),
    ('ZUBAT', 'Zubat', 'art:zubat.png@1', 'LITTLE_BOY_3'),
    ('DRATINI', 'Dratini', 'art:dratini.png@1', 'HOT_SPRINGS_OLD_WOMAN'),
    ('DRAGONITE', 'Dragonite', 'art:dragonite.png@0', 'TRICK_HOUSE_STATUE'),
    ('ABRA', 'Abra', 'art:abra.png@0', 'TUBER_M_SWIMMING'),
    ('BAYLEEF', 'Bayleef', 'art:bayleef.png@2', 'BOY_2'),
    ('DIGLETT', 'Diglett', 'art:diglett.png@3', 'BOY_3'),
    ('AMPHAROS', 'Ampharos', 'art:ampharos.png@0', 'CABLE_CAR'),
    ('MURKROW', 'Murkrow', 'art:murkrow.png@0', 'SUBMARINE_SHADOW'),
    ('FRUIT_TREE', 'FruitTree', 'art:fruit_tree.png@2', 'MOVING_BOX'),
    ('CONSOLE', 'Console', 'art:console.png@1', 'TREECKO_DOLL'),
    # Crystal's room dolls that Emerald has no sprite for (src/crystal_decorations.c).
    ('BULBASAUR_DOLL', 'BulbasaurDoll', 'art:bulbasaur_doll.png@2', 'TORCHIC_DOLL'),
    ('CHARMANDER_DOLL', 'CharmanderDoll', 'art:charmander_doll.png@0', 'MUDKIP_DOLL'),
    ('POLIWAG_DOLL', 'PoliwagDoll', 'art:poliwag_doll.png@1', 'DUSKULL_DOLL'),
    ('STARYU_DOLL', 'StaryuDoll', 'art:staryu_doll.png@3', 'WYNAUT_DOLL'),
    ('MAGIKARP_DOLL', 'MagikarpDoll', 'art:magikarp_doll.png@3', 'KECLEON_DOLL'),
    ('ODDISH_DOLL', 'OddishDoll', 'art:oddish_doll.png@19', 'AZURILL_DOLL'),
    ('GENGAR_DOLL', 'GengarDoll', 'art:gengar_doll.png@0', 'SKITTY_DOLL'),
    ('SHELLDER_DOLL', 'ShellderDoll', 'art:shellder_doll.png@0', 'SWABLU_DOLL'),
    ('GRIMER_DOLL', 'GrimerDoll', 'art:grimer_doll.png@2', 'GULPIN_DOLL'),
    ('WEEDLE_DOLL', 'WeedleDoll', 'art:weedle_doll.png@3', 'LOTAD_DOLL'),
    ('UNOWN_DOLL', 'UnownDoll', 'art:unown_doll.png@3', 'SEEDOT_DOLL'),
    ('GEODUDE_DOLL', 'GeodudeDoll', 'art:geodude_doll.png@3', 'SMOOCHUM_DOLL'),
    ('TENTACOOL_DOLL', 'TentacoolDoll', 'art:tentacool_doll.png@1', 'DITTO_DOLL'),
    ('BIG_ONIX_DOLL', 'BigOnixDoll', 'art:big_onix_doll.png@3', 'BIG_REGIROCK_DOLL'),
]
FRLG_TAG = {'OBJ_EVENT_PAL_TAG_NPC_BLUE': 0, 'OBJ_EVENT_PAL_TAG_NPC_PINK': 1,
            'OBJ_EVENT_PAL_TAG_NPC_GREEN': 2, 'OBJ_EVENT_PAL_TAG_NPC_WHITE': 3}
EMPAL = 'graphics/object_events/palettes/%02d.pal'

def readpal(n):
    L = open(EMPAL % n).read().split('\n')
    return [c for i in range(16) for c in map(int, L[3 + i].split())]

def frlg_info():
    d = FRLG + '/src/data/object_events/'
    src = open(d + 'object_event_graphics_info.h').read()
    gfx = open(d + 'object_event_graphics.h').read()
    pics = open(d + 'object_event_pic_tables.h').read()
    info = {}
    for m in re.finditer(r'gObjectEventGraphicsInfo_(\w+) = \{(.*?)\};', src, re.S):
        name, body = m.groups()
        f = dict(re.findall(r'\.(\w+) = ([^,\n]+),', body))
        t = re.search(r'SpriteFrameImage ' + re.escape(f['images']) + r'\[\] = \{(.*?)\};', pics, re.S)
        frames = re.findall(r'overworld_frame\((\w+), (\d+), (\d+), (\d+)\)', t.group(1))
        png = re.search(frames[0][0] + r'\[\] = INCBIN_U(?:32|16)\("([^"]+)"\)', gfx).group(1).replace('.4bpp', '.png')
        info[name] = dict(pal=FRLG_TAG.get(f['paletteTag']), w=int(f['width']), h=int(f['height']),
                          png=FRLG + '/' + png, frames=[int(x[3]) for x in frames])
    return info

def frame(im, w, h, n):
    per_row = im.width // w
    x, y = (n % per_row) * w, (n // per_row) * h
    return im.crop((x, y, x + w, y + h))

def build():
    info = frlg_info()
    os.makedirs(OUT, exist_ok=True)
    entries = []
    for const, name, source, slot in SPRITES:
        kind, arg = source.split(':')
        if kind == 'frlg':
            arg, _, override = arg.partition('@')
            i = info[arg]
            im = Image.open(i['png']); w, h, pal = i['w'], i['h'], i['pal']
            if override:
                # Some FRLG Pokemon sprites were never shown in FRLG and carry the
                # wrong NPC palette (a green Raikou); same indices, better palette.
                pal = int(override)
            order = i['frames'][:9]
            if len(order) == 1:
                order = [0]
        else:
            fn, pal = arg.split('@'); pal = int(pal)
            im = Image.open(os.path.join(ART, fn))
            h = im.height; w = 32 if im.width == h == 32 else 16  # 32x32: one-frame big doll
            n = im.width // w
            order = list(range(9)) if n == 9 else ([0, 1, 2, 0, 0, 1, 1, 2, 2] if n == 3 else [0])
        assert im.mode == 'P', source
        frames = [frame(im, w, h, k) for k in order]
        sheet = Image.new('P', (w * len(frames), h), 0)
        for k, f in enumerate(frames):
            sheet.paste(f, (k * w, 0))
        sheet.putpalette(readpal(pal))
        sub = '%dx%d' % (w, h)
        os.makedirs(os.path.join(OUT, sub), exist_ok=True)
        fn = '%s/%s/%s.png' % (OUT, sub, const.lower())
        sheet.save(fn, transparency=0)
        entries.append(dict(const=const, name=name, slot=slot, w=w, h=h, pal=pal,
                            n=len(frames), path=fn, inanimate=len(frames) == 1))
    write_header(entries)
    patch_constants(entries)
    patch_pointers(entries)
    json.dump(entries, open(os.path.join(HERE, 'sprites.json'), 'w'), indent=2)
    print('wrote', len(entries), 'sprites')

def write_header(entries):
    L = ['// Generated by porting/crystal_sprites/import_sprites.py. Do not edit by hand.', '']
    for e in entries:
        L.append('const u32 gObjectEventPic_Crystal%s[] = INCBIN_U32("%s");' % (e['name'], e['path'].replace('.png', '.4bpp')))
    L.append('')
    for e in entries:
        L.append('const struct SpriteFrameImage gObjectEventPicTable_Crystal%s[] = {' % e['name'])
        for k in range(e['n']):
            L.append('    overworld_frame(gObjectEventPic_Crystal%s, %d, %d, %d),' % (e['name'], e['w'] // 8, e['h'] // 8, k))
        L.append('};')
    L.append('')
    for e in entries:
        sz = '%dx%d' % (e['w'], e['h'])
        shadow = {'16x16': 'SHADOW_SIZE_S', '16x32': 'SHADOW_SIZE_M'}.get(sz, 'SHADOW_SIZE_L')
        anim = 'gObjectEventImageAnimTable_Inanimate' if e['inanimate'] else 'gObjectEventImageAnimTable_Standard'
        # Palette 19 is the decoration palette (NPC green with a blue ramp), loaded
        # into the special-object slot 10; 0-3 are the FRLG NPC palettes in slots 2-5.
        slot = 10 if e['pal'] == 19 else e['pal'] + 2
        # Big dolls cover the 2x2 tiles right of and below their object, as in Crystal.
        tables = 'BigDoll' if e['const'].startswith('BIG_') and e['const'].endswith('_DOLL') else sz
        L.append('const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_Crystal%s = {0xFFFF, OBJ_EVENT_PAL_TAG_%d, OBJ_EVENT_PAL_TAG_NONE, %d, %d, %d, %d, %s, %s, FALSE, %s, &gObjectEventBaseOam_%s, gObjectEventSpriteOamTables_%s, %s, gObjectEventPicTable_Crystal%s, gDummySpriteAffineAnimTable};'
                 % (e['name'], e['pal'], e['w'] * e['h'] // 2, e['w'], e['h'], slot, shadow,
                    'TRUE' if e['inanimate'] else 'FALSE', 'TRACKS_NONE' if e['inanimate'] else 'TRACKS_FOOT', sz, tables, anim, e['name']))
    open('src/data/object_events/crystal_object_events.h', 'w').write('\n'.join(L) + '\n')

def patch_constants(entries):
    p = 'include/constants/event_objects.h'
    t = open(p).read()
    aliases = []
    for e in entries:
        old = 'OBJ_EVENT_GFX_' + e['slot']; new = 'OBJ_EVENT_GFX_' + e['const']
        m = re.search(r'#define ' + old + r'(\s+)(\d+)\n', t)
        if m:
            t = t.replace(m.group(0), '#define %s%s%s\n' % (new, ' ' * max(1, len(old) + len(m.group(1)) - len(new)), m.group(2)))
            aliases.append('#define %s %s' % (old, new))
    if aliases:
        block = ('\n// Hoenn-only graphics whose slots now hold Crystal characters\n'
                 '// (porting/crystal_sprites). Kept so the unused Hoenn data still builds.\n' + '\n'.join(aliases) + '\n')
        t = t.replace('#define NUM_OBJ_EVENT_GFX', block.lstrip('\n') + '\n#define NUM_OBJ_EVENT_GFX', 1)
    open(p, 'w').write(t)

def patch_pointers(entries):
    p = 'src/data/object_events/object_event_graphics_info_pointers.h'
    t = open(p).read()
    for e in entries:
        for c in ('OBJ_EVENT_GFX_' + e['slot'], 'OBJ_EVENT_GFX_' + e['const']):
            t = re.sub(r'\[' + c + r'\](\s*)=\s*&gObjectEventGraphicsInfo_\w+,',
                       '[OBJ_EVENT_GFX_%s] = &gObjectEventGraphicsInfo_Crystal%s,' % (e['const'], e['name']), t)
        decl = 'const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_Crystal%s;\n' % e['name']
        if decl not in t:
            t = decl + t
    open(p, 'w').write(t)

if __name__ == '__main__':
    build()
