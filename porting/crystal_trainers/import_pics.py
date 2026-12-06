#!/usr/bin/env python3
"""Import Crystal trainer portraits the engine has no GBA version of yet.

    python3 porting/crystal_trainers/import_pics.py --crystal ../pokecrystal

Each 56x56 Crystal pic (gfx/trainers/<name>.png, four colours) becomes a
64x64 4bpp front pic with its own palette, bottom-centred like the GBA pics.
White connected to the edge becomes the transparent colour; white inside the
trainer stays white. These are faithful stand-ins until GBA-style art is drawn:
replace the PNG and palette under graphics/trainers/ and nothing else changes.
Also adds the new classes' names and money entries. Re-runnable.
"""
import argparse, os, re, sys
from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from convert_trainers import CLASS_MAP, NEW_CLASSES, RENAME_CLASSES

# engine pic key -> pokecrystal gfx/trainers file
PIC_SOURCES = {
    'LEADER_MORTY': 'morty', 'LEADER_PRYCE': 'pryce', 'LEADER_JASMINE': 'jasmine',
    'LEADER_CHUCK': 'chuck', 'LEADER_CLAIR': 'clair', 'PROF_OAK': 'oak',
    'ELITE_FOUR_WILL': 'will', 'CAL': 'cal', 'ELITE_FOUR_BRUNO': 'bruno',
    'ELITE_FOUR_KAREN': 'karen', 'ELITE_FOUR_KOGA': 'koga', 'CHAMPION_LANCE': 'champion',
    'LEADER_BROCK': 'brock', 'LEADER_MISTY': 'misty', 'LEADER_LT_SURGE': 'lt_surge',
    'SCIENTIST': 'scientist', 'LEADER_ERIKA': 'erika', 'LEADER_JANINE': 'janine',
    'SKIER': 'skier', 'TEACHER': 'teacher', 'LEADER_SABRINA': 'sabrina', 'RIVAL2': 'rival2',
    'BIKER': 'biker', 'LEADER_BLAINE': 'blaine', 'BURGLAR': 'burglar',
    'EXECUTIVE_M': 'executive_m', 'EXECUTIVE_F': 'executive_f', 'MEDIUM': 'medium',
    'BOARDER': 'boarder', 'KIMONO_GIRL': 'kimono_girl', 'LEADER_BLUE': 'blue',
    'MYSTICALMAN': 'mysticalman',
}
BG = (32, 180, 74)  # transparent colour, as in the engine's other trainer palettes
# Crystal's class money for the new classes is applied per trainer by the
# Crystal class table; these engine entries only matter for non-Crystal use.
NEW_CLASS_MONEY = {'POKEMON_PROF': 25, 'SCIENTIST': 12, 'SKIER': 16, 'TEACHER': 11, 'BIKER': 4,
                   'BURGLAR': 22, 'MEDIUM': 7, 'BOARDER': 16, 'KIMONO_GIRL': 17, 'MYSTICALMAN': 25}


def camel(key):
    return ''.join(p.capitalize() for p in key.split('_'))


def convert(src, dst_png, dst_pal):
    im = Image.open(src).convert('RGB')
    w, h = im.size
    px = im.load()
    white = (255, 255, 255)
    # flood-fill outside white
    outside = set()
    stack = [(x, y) for x in range(w) for y in (0, h - 1)] + [(x, y) for y in range(h) for x in (0, w - 1)]
    while stack:
        x, y = stack.pop()
        if (x, y) in outside or not (0 <= x < w and 0 <= y < h) or px[x, y] != white:
            continue
        outside.add((x, y))
        stack += [(x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)]
    colours = sorted({px[x, y] for x in range(w) for y in range(h)}, key=lambda c: -sum(c))
    pal = [BG] + colours
    assert len(pal) <= 16
    out = Image.new('P', (64, 64), 0)
    flat = []
    for c in pal + [(0, 0, 0)] * (16 - len(pal)):
        flat += list(c)
    out.putpalette(flat)
    ox, oy = (64 - w) // 2, 64 - h
    for y in range(h):
        for x in range(w):
            out.putpixel((ox + x, oy + y), 0 if (x, y) in outside else pal.index(px[x, y]))
    out.save(dst_png, bits=4)
    with open(dst_pal, 'w', newline='\r\n') as f:
        f.write('JASC-PAL\n0100\n16\n')
        for c in pal + [(0, 0, 0)] * (16 - len(pal)):
            # GBC colours are 5-bit; keep them on the GBA 8-step grid
            f.write('%d %d %d\n' % tuple(v & 0xF8 for v in c))


def insert_after(text, anchor_regex, addition, marker):
    if marker in text:
        return text
    m = re.search(anchor_regex, text, re.M)
    assert m, anchor_regex
    return text[:m.end()] + addition + text[m.end():]


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--crystal', required=True)
    ap.add_argument('--repo', default=os.path.normpath(os.path.join(HERE, '..', '..')))
    a = ap.parse_args()
    repo = a.repo
    rd = lambda p: open(os.path.join(repo, p), encoding='utf-8').read()
    wr = lambda p, s: open(os.path.join(repo, p), 'w', encoding='utf-8').write(s)

    keys = [k for k in PIC_SOURCES]
    needed = {v[1].lstrip('*') for v in CLASS_MAP.values() if v[1].startswith('*')}
    assert needed == set(keys), needed ^ set(keys)

    for k in keys:
        low = k.lower()
        convert(os.path.join(a.crystal, 'gfx/trainers/%s.png' % PIC_SOURCES[k]),
                os.path.join(repo, 'graphics/trainers/front_pics/%s_front_pic.png' % low),
                os.path.join(repo, 'graphics/trainers/palettes/%s.pal' % low))

    # constants
    p = 'include/constants/trainers.h'
    s = rd(p)
    marker = '// Crystal trainer pics (porting/crystal_trainers/import_pics.py)'
    if marker not in s:
        last = int(re.search(r'#define TRAINER_PIC_EM_MAY\s+(\d+)', s).group(1))
        add = '\n' + marker + '\n' + ''.join('#define TRAINER_PIC_%-30s %d\n' % (k, last + 1 + i) for i, k in enumerate(keys))
        s = insert_after(s, r'^#define TRAINER_PIC_EM_MAY\s+\d+\n', add, marker)
    cmarker = '// Crystal trainer classes (porting/crystal_trainers/convert_trainers.py)'
    if cmarker not in s:
        last = int(re.search(r'#define TRAINER_CLASS_RS_PROTAG\s+0x([0-9a-fA-F]+)', s).group(1), 16)
        add = '\n' + cmarker + '\n' + ''.join('#define TRAINER_CLASS_%-14s 0x%x\n' % (k, last + 1 + i) for i, k in enumerate(NEW_CLASSES))
        s = insert_after(s, r'^#define TRAINER_CLASS_RS_PROTAG\s+0x[0-9a-fA-F]+\n', add, cmarker)
    wr(p, s)

    # graphics
    p = 'include/graphics.h'
    s = rd(p)
    s = insert_after(s, r'^extern const u32 gTrainerFrontPic_EmeraldMay\[\];\n',
                     ''.join('extern const u32 gTrainerFrontPic_%s[];\n' % camel(k) for k in keys), 'gTrainerFrontPic_%s[]' % camel(keys[0]))
    s = insert_after(s, r'^extern const u32 gTrainerPalette_EmeraldMay\[\];\n',
                     ''.join('extern const u32 gTrainerPalette_%s[];\n' % camel(k) for k in keys), 'gTrainerPalette_%s[]' % camel(keys[0]))
    wr(p, s)
    p = 'src/data/graphics/trainers.h'
    s = rd(p)
    add = ''.join('const u32 gTrainerFrontPic_%s[] = INCBIN_U32("graphics/trainers/front_pics/%s_front_pic.4bpp.lz");\n'
                  'const u32 gTrainerPalette_%s[] = INCBIN_U32("graphics/trainers/palettes/%s.gbapal.lz");\n'
                  % (camel(k), k.lower(), camel(k), k.lower()) for k in keys)
    s = insert_after(s, r'^const u32 gTrainerPalette_EmeraldMay\[\] = .*\n', add, 'gTrainerFrontPic_%s[]' % camel(keys[0]))
    wr(p, s)
    p = 'src/data/trainer_graphics/front_pic_tables.h'
    s = rd(p)
    mk = 'TRAINER_PIC_%s]' % keys[0]
    s = insert_after(s, r'^    \[TRAINER_PIC_EM_MAY\] = \{\.size = 8, \.y_offset = 1\},\n',
                     ''.join('    [TRAINER_PIC_%s] = {.size = 8, .y_offset = 1},\n' % k for k in keys), mk)
    s = insert_after(s, r'^    TRAINER_SPRITE\(EM_MAY, .*\n',
                     ''.join('    TRAINER_SPRITE(%s, gTrainerFrontPic_%s, 0x800),\n' % (k, camel(k)) for k in keys), 'TRAINER_SPRITE(%s,' % keys[0])
    s = insert_after(s, r'^    TRAINER_PAL\(EM_MAY, .*\n',
                     ''.join('    TRAINER_PAL(%s, gTrainerPalette_%s),\n' % (k, camel(k)) for k in keys), 'TRAINER_PAL(%s,' % keys[0])
    wr(p, s)
    p = 'src/data/trainer_graphics/front_pic_anims.h'
    s = rd(p)
    s = insert_after(s, r'^    \[TRAINER_PIC_EM_MAY\] = sAnims_EmMay,\n',
                     ''.join('    [TRAINER_PIC_%s] = sAnims_Crystal,\n' % k for k in keys), '[TRAINER_PIC_%s]' % keys[0])
    s = insert_after(s, r'^const union AnimCmd \*const \*const gTrainerFrontAnimsPtrTable\[\] =\n', '', 'sAnims_Crystal[]')
    if 'sAnims_Crystal[]' not in s:
        s = s.replace('const union AnimCmd *const *const gTrainerFrontAnimsPtrTable[] =',
                      '// Crystal pics are a single frame.\nstatic const union AnimCmd *const sAnims_Crystal[] ={\n    sAnim_GeneralFrame0,\n};\n\n'
                      'const union AnimCmd *const *const gTrainerFrontAnimsPtrTable[] =', 1)
    wr(p, s)

    # class names
    p = 'src/data/text/trainer_class_names.h'
    s = rd(p)
    for k, v in RENAME_CLASSES.items():
        s = re.sub(r'(\[TRAINER_CLASS_%s\] = _\(")[^"]*("\))' % k, lambda m: m.group(1) + v + m.group(2), s)
    s = insert_after(s, r'^    \[TRAINER_CLASS_RS_PROTAG\] = .*\n',
                     ''.join('    [TRAINER_CLASS_%s] = _("%s"),\n' % (k, v) for k, v in NEW_CLASSES.items()),
                     '[TRAINER_CLASS_%s]' % next(iter(NEW_CLASSES)))
    wr(p, s)
    p = 'src/battle_main.c'
    s = rd(p)
    s = insert_after(s, r'^    \{TRAINER_CLASS_RIVAL, 10\},\n',
                     ''.join('    {TRAINER_CLASS_%s, %d},\n' % (k, (NEW_CLASS_MONEY[k] + 3) // 4) for k in NEW_CLASSES),
                     '{TRAINER_CLASS_%s,' % next(iter(NEW_CLASSES)))
    wr(p, s)
    print('imported %d pics, %d classes' % (len(keys), len(NEW_CLASSES)))


if __name__ == '__main__':
    main()
