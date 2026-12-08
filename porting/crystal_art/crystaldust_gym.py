#!/usr/bin/env python3
"""Violet's, Azalea's and Goldenrod's gyms on CrystalDust's rooms.

This game is built on the fan game CrystalDust, which drew these three gyms
for the GBA already: Falkner's ledges, Bugsy's wood, Whitney's hedge maze.
Its tilesets (data/tilesets/secondary/violet_gym, azalea_gym, goldenrod_gym,
on the Building primary) are still in this repo, byte for byte, and still
registered (gTileset_VioletGym, gTileset_AzaleaGym, gTileset_GoldenrodGym).
So nothing is drawn here: each room is CrystalDust's map.bin and border.bin
copied as they are, and Crystal's leader, trainers, guide, statues, doors and
trigger move to the squares CrystalDust has the same ones on, once (a layout
that no longer has Crystal's size is left alone). Each person keeps this
game's own graphics, facing, flags and script; warp numbers stay Crystal's.
Crystal's exits are two squares wide and these rooms' one, so both warps sit
on the one mat square.

CrystalDust's rooms are Crystal's with one more column (the 3-wide carpet up
the middle), walls round them, and:

- Violet: Crystal's top row (where Falkner stands) is gone; Falkner stands in
  the middle of the earth square drawn on the two rows that are left.
- Azalea: a big tree stands in the middle of the ring (one more row), Bugsy
  below it; the ring's lower opening, which Crystal's twins stand in, is
  closed by bushes, and the twins stand a row lower.
- Goldenrod: the maze is Crystal's; the extra column is at x = 13 down to
  row 15, and at x = 3 (the mat's) in the four rows below, the statues' rows.
- The square behind each statue's head can be walked on (Crystal's is solid).
- A trainer who watches a path across the extra column sees one square
  further, as CrystalDust's own does: SIGHT.

Every walkable square of the three rooms has height 3 (Violet's ledges are
walls, not heights), so each person gets his square's height, 3; warps,
signs and the trigger keep 0, which answers at any height.

The statues' metatiles are CrystalDust's MB_SIGNPOST ones: walking up or
down into a statue reads it without A being pressed, and its text comes in
the signs' frame (field_control_avatar.c), as in FireRed. No other room of
this game does that: the rooms taken from FireRed have it switched off
(frlg_gym.py BEHAVIOURS, 'MB_SIGNPOST': 'MB_NORMAL'). --plain-statues does
the same here: it sets those three metatiles' behaviour to MB_NORMAL in the
tilesets' metatile_attributes.bin, the only bytes of CrystalDust's tilesets
that then differ; Crystal's own signs still speak when A is pressed.

Bridget's walk to the player in Goldenrod (GoldenrodGym_BridgetWalksUp/
AwayMovement) needs no change: she is still one square right of and one
below the trigger. Every run steps both walks through the room (walks()).

rebuild.py leaves these layouts alone (their tileset is not a converted
`gTileset_Crystal*` one). Run this after changing anything here:

    python3 -I porting/crystal_art/crystaldust_gym.py --crystaldust ../CrystalDust --repo .
    rm -f build/*/data/maps.o build/*/data/tilesets.o && make

With --crystal (a pret/pokecrystal checkout) it also prints, for each room,
every square that differs from Crystal's, the way from the door to each
person, what each trainer watches in both rooms and whether he can be
walked round.

The CrystalDust checkout is read as data only.
"""
import argparse
import collections
import json
import os
import re
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))

NPM = 640               # primary metatiles, this game's and CrystalDust's
MAT = 'MB_SOUTH_ARROW_WARP'
SIGNPOST, PLAIN = 'MB_SIGNPOST', 'MB_NORMAL'
TILESET_FILES = ('metatiles.bin', 'metatile_attributes.bin', 'tiles.png')

# what a trainer sees: script -> squares. One more than Crystal's where the
# watched path crosses the extra column (the same numbers as CrystalDust's own).
SIGHT = {
    'VioletGym_TrainerBirdKeeperRod': 4,        # 3: looks left along his ledge to the gap in the next
    'VioletGym_TrainerBirdKeeperAbe': 4,        # 3: looks right, the same
    'AzaleaGym_TrainerBugCatcherBenny': 3,      # 2: looks around above the ring's upper opening
    'GoldenrodGym_TrainerLassCarrie': 5,        # 4: looks right to the two ways up from the door
}

# map folder (the layout's too), Crystal's label and size, tileset (its folder
# and label), then this game's people by script -> CrystalDust's by script,
# and how the room's squares line up with Crystal's (lineup()).
GYMS = [
    dict(map='VioletCity_Gym', label='VioletGym', crystal=(10, 16), tileset=('violet_gym', 'gTileset_VioletGym'),
         people={
             'VioletGymFalknerScript': 'VioletCity_Gym_EventScript_Falkner',
             'VioletGym_TrainerBirdKeeperRod': 'VioletCity_Gym_EventScript_Rod',
             'VioletGym_TrainerBirdKeeperAbe': 'VioletCity_Gym_EventScript_Abe',
             'VioletGymGuideScript': 'VioletCity_Gym_EventScript_GymGuide',
         },
         # rows of the new room as Crystal's rows (None: not Crystal's); Crystal's row 1 is not there
         rows=[None, 0] + list(range(2, 16)) + [None],
         cols=lambda y: [None, 0, 1, 2, 3, 4, None, 5, 6, 7, 8, 9, None]),
    dict(map='AzaleaTown_Gym', label='AzaleaGym', crystal=(10, 16), tileset=('azalea_gym', 'gTileset_AzaleaGym'),
         people={
             'AzaleaGymBugsyScript': 'AzaleaTown_Gym_EventScript_Bugsy',
             'AzaleaGym_TrainerBugCatcherBenny': 'AzaleaTown_Gym_EventScript_Benny',
             'AzaleaGym_TrainerBugCatcherAl': 'AzaleaTown_Gym_EventScript_Al',
             'AzaleaGym_TrainerBugCatcherJosh': 'AzaleaTown_Gym_EventScript_Josh',
             'AzaleaGym_TrainerTwinsAmyandmay1': 'AzaleaTown_Gym_EventScript_Amy',      # the left one
             'AzaleaGym_TrainerTwinsAmyandmay2': 'AzaleaTown_Gym_EventScript_May',
             'AzaleaGymGuideScript': 'AzaleaTown_Gym_EventScript_GymGuide',
         },
         # one more row through the tree (7) and one in the hall by the door (16)
         rows=[0, 1, 2, 3, 4, 5, 6, None, 7, 8, 9, 10, 11, 12, 13, 14, None, 15, None],
         cols=lambda y: [None, 0, 1, 2, 3, 4, None, 5, 6, 7, 8, 9, None]),
    dict(map='GoldenrodCity_Gym', label='GoldenrodGym', crystal=(20, 18), tileset=('goldenrod_gym', 'gTileset_GoldenrodGym'),
         people={
             'GoldenrodGymWhitneyScript': 'GoldenrodCity_Gym_EventScript_Whitney',
             'GoldenrodGym_TrainerLassCarrie': 'GoldenrodCity_Gym_EventScript_Carrie',
             'GoldenrodGym_TrainerLassBridget': 'GoldenrodCity_Gym_EventScript_Bridget',
             'GoldenrodGym_TrainerBeautyVictoria': 'GoldenrodCity_Gym_EventScript_Victoria',
             'GoldenrodGym_TrainerBeautySamantha': 'GoldenrodCity_Gym_EventScript_Samantha',
             'GoldenrodGymGuideScript': 'GoldenrodCity_Gym_EventScript_Guide',
         },
         rows=[None, None] + list(range(18)) + [None],
         # the extra column: x = 13 above the statues' heads, x = 3 from there down
         cols=lambda y: (list(range(13)) + [None] + list(range(13, 20)) if y < 16
                         else [0, 1, 2, None] + list(range(3, 20)))),
]

# a walk a script makes somebody do: map, the walker's script, the movements
# there and back, where the player stands (the trigger: 'coord', or a
# square), and where the walk there must end relative to the player
WALKS = [
    ('GoldenrodCity_Gym', 'GoldenrodGym_TrainerLassBridget', 'GoldenrodGym_BridgetWalksUpMovement',
     'GoldenrodGym_BridgetWalksAwayMovement', 'coord', (0, 1)),
]
STEP = {'walk_left': (-1, 0), 'walk_right': (1, 0), 'walk_up': (0, -1), 'walk_down': (0, 1)}
FACING = {'MOVEMENT_TYPE_FACE_LEFT': (-1, 0), 'MOVEMENT_TYPE_FACE_RIGHT': (1, 0),
          'MOVEMENT_TYPE_FACE_UP': (0, -1), 'MOVEMENT_TYPE_FACE_DOWN': (0, 1)}
AROUND = [(-1, 0), (1, 0), (0, -1), (0, 1)]


def u16(path):
    d = open(path, 'rb').read()
    return list(struct.unpack('<%dH' % (len(d) // 2), d))


def same_file(a, b):
    return os.path.exists(a) and os.path.exists(b) and open(a, 'rb').read() == open(b, 'rb').read()


def same_tileset(mine, its, f, numbers):
    """Whether a tileset's file is CrystalDust's. The attributes may differ
    in the behaviour of its signpost metatiles, made plain (--plain-statues)."""
    if same_file(os.path.join(mine, f), os.path.join(its, f)):
        return True
    if f != 'metatile_attributes.bin' or not os.path.exists(os.path.join(mine, f)):
        return False
    a, b = u16(os.path.join(mine, f)), u16(os.path.join(its, f))
    return len(a) == len(b) and all(x == y or (y & 0xFF == numbers[SIGNPOST] and x == (y & 0xFF00) | numbers[PLAIN])
                                    for x, y in zip(a, b))


def plain_statues(repo, gym, room, signs, numbers):
    """The statues' metatiles made MB_NORMAL in the tileset: lines for the log."""
    path = os.path.join(repo, 'data/tilesets/secondary', gym['tileset'][0], 'metatile_attributes.bin')
    attr, log = u16(path), []
    for n in sorted({room.rows[y][x] & 0x3FF for x, y in signs}):
        elsewhere = [(x, y) for y in range(room.h) for x in range(room.w)
                     if room.rows[y][x] & 0x3FF == n and (x, y) not in signs]
        if n < NPM or elsewhere:
            raise SystemExit('%s: statue metatile 0x%03X is the primary\'s or also at %s' % (gym['map'], n, elsewhere))
        if attr[n - NPM] & 0xFF == numbers[SIGNPOST]:
            attr[n - NPM] = (attr[n - NPM] & 0xFF00) | numbers[PLAIN]
            log.append('  metatile 0x%03X of %s: %s -> %s' % (n, gym['tileset'][0], SIGNPOST, PLAIN))
    if log:
        open(path, 'wb').write(struct.pack('<%dH' % len(attr), *attr))
    return log


def layout_of(layouts, folder):
    return next(l for l in layouts['layouts']
                if l and l.get('blockdata_filepath', '').split('/')[-2:-1] == [folder])


class Room:
    """A layout as rows of map.bin values, with its tilesets' behaviours."""
    def __init__(self, root, lay, names, primary='building', secondary=None):
        w = lay['width']
        v = u16(os.path.join(root, lay['blockdata_filepath']))
        assert len(v) == w * lay['height'], lay['name']
        self.w, self.h = w, lay['height']
        self.rows = [v[y * w:(y + 1) * w] for y in range(self.h)]
        self.attr = u16(os.path.join(root, 'data/tilesets/primary', primary, 'metatile_attributes.bin'))
        self.attr += [0] * (NPM - len(self.attr))
        self.attr += u16(os.path.join(root, 'data/tilesets/secondary', secondary, 'metatile_attributes.bin'))
        self.names = names

    def inside(self, x, y):
        return 0 <= x < self.w and 0 <= y < self.h

    def solid(self, x, y):
        return not self.inside(x, y) or bool(self.rows[y][x] & 0xC00)

    def height(self, x, y):
        return self.rows[y][x] >> 12

    def behaviour(self, x, y):
        return self.names[self.attr[self.rows[y][x] & 0x3FF] & 0xFF]


def behaviour_names(repo):
    text = open(os.path.join(repo, 'include/constants/metatile_behaviors.h')).read()
    return {int(n, 0): name for name, n in re.findall(r'#define\s+(MB_\w+)\s+(0x[0-9A-Fa-f]+|\d+)\b', text)}


def by_script(events, script, what):
    found = [e for e in events if e['script'] == script]
    if len(found) != 1:
        raise SystemExit('%s: %d events with script %s' % (what, len(found), script))
    return found[0]


def places(gym, m, cd):
    """Where each of the map's events goes: (objects {script: (x, y)}, the
    mat, signs [(x, y)] in this game's order, coords [(x, y)]), and
    CrystalDust's own events they were matched with."""
    objects, theirs = {}, {}
    if {o['script'] for o in m['object_events']} != set(gym['people']) or len(m['object_events']) != len(gym['people']):
        raise SystemExit('%s: its people are not the ones this tool places' % gym['map'])
    if len(cd['object_events']) != len(gym['people']):
        raise SystemExit('%s: CrystalDust has %d people' % (gym['map'], len(cd['object_events'])))
    for o in m['object_events']:
        t = by_script(cd['object_events'], gym['people'][o['script']], gym['map'] + ' in CrystalDust')
        objects[o['script']] = (t['x'], t['y'])
        theirs[o['script']] = t
    (mat,) = cd['warp_events']
    # the statues, left to right in both games
    signs = sorted(cd['bg_events'], key=lambda b: (b['x'], b['y']))
    ours = sorted(range(len(m['bg_events'])), key=lambda i: (m['bg_events'][i]['x'], m['bg_events'][i]['y']))
    if len(signs) != len(ours) or len(m['coord_events']) != len(cd['coord_events']):
        raise SystemExit('%s: signs or triggers do not pair up with CrystalDust\'s' % gym['map'])
    sign_at = [None] * len(ours)
    for i, t in zip(ours, signs):
        sign_at[i] = (t['x'], t['y'])
    coords = [(t['x'], t['y']) for t in cd['coord_events']]
    return objects, (mat['x'], mat['y']), sign_at, coords, theirs, mat, signs


def move(gym, m, cd):
    """Crystal's events into CrystalDust's room. Returns lines for the log."""
    objects, mat, sign_at, coords, theirs, _, _ = places(gym, m, cd)
    log = []
    for o in m['object_events']:
        x, y = objects[o['script']]
        was = '(%d,%d)' % (o['x'], o['y'])
        o['x'], o['y'] = x, y
        note = ''
        if o['script'] in SIGHT:
            note = ', sees %s -> %d' % (o['trainer_sight_or_berry_tree_id'], SIGHT[o['script']])
            o['trainer_sight_or_berry_tree_id'] = str(SIGHT[o['script']])
        log.append('  %-38s %-8s -> (%d,%d)%s' % (o['script'], was, x, y, note))
    for k, w in enumerate(m['warp_events']):
        log.append('  warp %d %-31s (%d,%d)  -> (%d,%d)' % (k, w['dest_map'], w['x'], w['y'], mat[0], mat[1]))
        w['x'], w['y'] = mat
    for b, (x, y) in zip(m['bg_events'], sign_at):
        log.append('  sign %-33s (%d,%d)  -> (%d,%d)' % (b['script'], b['x'], b['y'], x, y))
        b['x'], b['y'] = x, y
    for c, (x, y) in zip(m['coord_events'], coords):
        log.append('  trigger %-30s (%d,%d)   -> (%d,%d)' % (c['script'], c['x'], c['y'], x, y))
        c['x'], c['y'] = x, y
    return log


def check(gym, m, cd, room, counts):
    """What must hold once the events are in the room. Sets each person's
    height to his square's. Returns lines for the log."""
    name = gym['map']
    objects, mat, sign_at, coords, theirs, their_mat, their_signs = places(gym, m, cd)
    log = []

    def bad(text):
        raise SystemExit('%s: %s' % (name, text))
    if counts != (len(m['object_events']), len(m['warp_events']), len(m['bg_events']), len(m['coord_events'])):
        bad('the number of events changed')
    seen = set()
    for o in m['object_events']:
        x, y = o['x'], o['y']
        if (x, y) != objects[o['script']]:
            bad('%s is at (%d,%d), CrystalDust\'s is at %s: was the map edited by hand? '
                '(git checkout the map.json and the layout, run again)' % (o['script'], x, y, objects[o['script']]))
        if room.solid(x, y):
            bad('%s stands on a solid square (%d,%d)' % (o['script'], x, y))
        if (x, y) in seen:
            bad('two people on (%d,%d)' % (x, y))
        seen.add((x, y))
        h = room.height(x, y)
        if not h or h == 15:
            bad('%s: square (%d,%d) has height %d' % (o['script'], x, y, h))
        t = theirs[o['script']]
        # the engine gives a person his square's height in his first frame
        # (ObjectEventUpdateZCoord); the map says the same from the start
        o['elevation'] = h
        sees = ''
        if o['trainer_type'] != 'TRAINER_TYPE_NONE':
            sees = ', sees %s (CrystalDust\'s %s)' % (o['trainer_sight_or_berry_tree_id'], t['trainer_sight_or_berry_tree_id'])
        log.append('  %-38s (%d,%d) height %d (CrystalDust\'s map.json says %d)%s'
                   % (o['script'], x, y, h, t['elevation'], sees))
    # the player's height on the squares a sign, warp or trigger is used from
    for k, w in enumerate(m['warp_events']):
        x, y = w['x'], w['y']
        if (x, y) != mat:
            bad('warp %d is not on the mat' % k)
        beh = room.behaviour(x, y)
        if beh != MAT or room.solid(x, y):
            bad('warp %d (%d,%d): the square is %s%s' % (k, x, y, beh, ', solid' if room.solid(x, y) else ''))
        if not room.solid(x, y + 1):
            bad('the square below the mat is open')
        if w['elevation'] not in (0, room.height(x, y)) or their_mat['elevation'] not in (0, room.height(x, y)):
            bad('warp %d: height %d on a square of height %d' % (k, w['elevation'], room.height(x, y)))
        log.append('  warp %d (%d,%d) %s, metatile 0x%03X, square height %d, event height %d (CrystalDust\'s %d)'
                   % (k, x, y, beh, room.rows[y][x] & 0x3FF, room.height(x, y), w['elevation'], their_mat['elevation']))
    for b, at, t in zip(sorted(m['bg_events'], key=lambda b: (b['x'], b['y'])), sorted(sign_at), their_signs):
        x, y = b['x'], b['y']
        if (x, y) != at:
            bad('sign at (%d,%d), CrystalDust\'s at %s' % (x, y, at))
        if not room.solid(x, y):
            bad('sign (%d,%d) is on an open square' % (x, y))
        front = {room.height(x + dx, y + dy) for dx, dy in AROUND if not room.solid(x + dx, y + dy)}
        if not front or any(e not in (0, h) for h in front for e in (b['elevation'], t['elevation'])):
            bad('sign (%d,%d): height %d, read from heights %s' % (x, y, b['elevation'], sorted(front)))
        log.append('  sign (%d,%d) solid, %s, read from height %s, event height %d (CrystalDust\'s %d)'
                   % (x, y, room.behaviour(x, y), '/'.join(map(str, sorted(front))), b['elevation'], t['elevation']))
    for c, at, t in zip(m['coord_events'], coords, cd['coord_events']):
        x, y = c['x'], c['y']
        if (x, y) != at or room.solid(x, y) or (x, y) in seen:
            bad('trigger (%d,%d): CrystalDust\'s is at %s, and it must be open floor' % (x, y, at))
        if c['elevation'] not in (0, room.height(x, y)) or t['elevation'] not in (0, room.height(x, y)):
            bad('trigger (%d,%d): height %d on a square of height %d' % (x, y, c['elevation'], room.height(x, y)))
        log.append('  trigger (%d,%d) open, square height %d, event height %d (CrystalDust\'s %d)'
                   % (x, y, room.height(x, y), c['elevation'], t['elevation']))
    heights = {room.height(x, y) for y in range(room.h) for x in range(room.w) if not room.solid(x, y)}
    log.append('  heights of the room\'s open squares: %s' % sorted(heights))
    return log


def walks(repo, gym, m, room):
    """The scripted walks of WALKS, stepped through the room: the walk there
    must end beside the player and the walk back where the walker stands, on
    open squares all the way. Returns lines for the log."""
    log = []
    for name, script, there, back, where, end in WALKS:
        if name != gym['map']:
            continue
        walker = by_script(m['object_events'], script, name)
        home = (walker['x'], walker['y'])
        px, py = (m['coord_events'][0]['x'], m['coord_events'][0]['y']) if where == 'coord' else where
        shut = ({(o['x'], o['y']) for o in m['object_events']} - {home}) | {(px, py)}
        for fname in ('scripts.inc', 'scripts.pory'):
            text = open(os.path.join(repo, 'data/maps', name, fname)).read()
            x, y = home
            for label, want in ((there, (px + end[0], py + end[1])), (back, home)):
                found = re.search(r'^%s:+\n((?:[ \t]+\w+\n)+)' % re.escape(label), text, re.M)
                if not found:
                    raise SystemExit('%s/%s: no movement %s' % (name, fname, label))
                steps, start = found.group(1).split(), (x, y)
                for s in steps:
                    if s in STEP:
                        x, y = x + STEP[s][0], y + STEP[s][1]
                        if room.solid(x, y) or (x, y) in shut:
                            raise SystemExit('%s/%s: %s walks into (%d,%d)' % (name, fname, label, x, y))
                if (x, y) != want:
                    raise SystemExit('%s/%s: %s ends at (%d,%d), not at %s (the player is on (%d,%d)): '
                                     'the steps must change' % (name, fname, label, x, y, want, px, py))
                log.append('  %s %s: (%d,%d) %s -> (%d,%d), the player on (%d,%d)'
                           % (fname, label, start[0], start[1], ' '.join(steps[:-1]), x, y, px, py))
    return log


# ---- the room against Crystal's (--crystal) -------------------------------------------
def crystal_rows(crystal, label):
    sys.path.insert(0, HERE)
    import johto_gym
    return johto_gym.crystal_squares(crystal, label)


def reach(start, solid, blocked=()):
    seen, todo = {start: None}, collections.deque([start])
    while todo:
        x, y = todo.popleft()
        for dx, dy in AROUND:
            n = (x + dx, y + dy)
            if n not in seen and not solid(*n) and n not in blocked:
                seen[n] = (x, y)
                todo.append(n)
    return seen


def watched(o, solid, people):
    """The squares a trainer sees, by the way he faces: {facing: [squares]}."""
    out = {}
    rng = int(o['trainer_sight_or_berry_tree_id'])
    for name, (dx, dy) in FACING.items():
        if o['movement_type'] not in (name, 'MOVEMENT_TYPE_LOOK_AROUND'):
            continue
        sq, (x, y) = [], (o['x'], o['y'])
        for _ in range(rng):
            x, y = x + dx, y + dy
            if solid(x, y) or (x, y) in people:
                break
            sq.append((x, y))
        out[name[len('MOVEMENT_TYPE_FACE_'):].lower()] = sq
    return out


def compare(gym, crystal, before, m, room):
    """The room against Crystal's: lines for the log. before: this game's
    events on Crystal's floor plan (the map.json as git has it), or None."""
    cr = crystal_rows(crystal, gym['label'])
    cw, ch = gym['crystal']
    assert (len(cr[0]), len(cr)) == (cw, ch)
    # Crystal's events: both warps on Crystal's own mat squares, or they are not
    if before and not all(0 <= w['x'] < cw and 0 <= w['y'] < ch and cr[w['y']][w['x']][0] == MAT
                          for w in before['warp_events']):
        before = None
    log = ['  against Crystal\'s %s (%dx%d); here (x,y), Crystal\'s [x,y]:' % (gym['label'], cw, ch)]

    def csolid(x, y):
        return not (0 <= x < cw and 0 <= y < ch) or cr[y][x][1]
    rows, cols = gym['rows'], gym['cols']
    assert len(rows) == room.h and all(len(cols(y)) == room.w for y in range(room.h))
    gone = sorted(set(range(ch)) - {r for r in rows if r is not None})
    for r in gone:
        log.append('    Crystal\'s row %d is not in the room: %s' % (r, ''.join('#' if csolid(x, r) else '.' for x in range(cw))))
    to_new = {}
    for y in range(room.h):
        line = ''.join('#' if room.solid(x, y) else '.' for x in range(room.w))
        if rows[y] is None:
            if '.' in line:
                opens = [x for x in range(room.w) if not room.solid(x, y)]
                # the wall rows: an open square there that nothing leads to is not a difference
                log.append('    row %d is not Crystal\'s: %s%s' % (y, line, '' if any(
                    not room.solid(x, y + dy) for x in opens for dy in (-1, 1)) else ' (walled in)'))
            continue
        for x in range(room.w):
            cx = cols(y)[x]
            if cx is None:
                # the extra column or a side wall: a difference only if it is
                # not what stands beside it in Crystal's row
                beside = {csolid(c, rows[y]) for c in (cols(y)[x - 1] if x else None,
                                                       cols(y)[x + 1] if x + 1 < room.w else None) if c is not None}
                if 0 < x < room.w - 1 and room.solid(x, y) not in beside:
                    log.append('    (%d,%d) in the extra column is %s, both squares beside it are not'
                               % (x, y, 'solid' if room.solid(x, y) else 'open'))
                elif x in (0, room.w - 1) and not room.solid(x, y):
                    log.append('    (%d,%d) in the side wall is open' % (x, y))
                continue
            to_new[(cx, rows[y])] = (x, y)
            if room.solid(x, y) != csolid(cx, rows[y]):
                log.append('    (%d,%d) is %s, Crystal\'s [%d,%d] is %s'
                           % (x, y, 'solid' if room.solid(x, y) else 'open', cx, rows[y],
                              'solid' if csolid(cx, rows[y]) else 'open'))
    # what can be walked to from the door, people in the way or not
    mat = (m['warp_events'][0]['x'], m['warp_events'][0]['y'])
    people = {(o['x'], o['y']) for o in m['object_events']}
    for blocked, what in ((set(), 'nobody in the way'), (people, 'people standing where they are')):
        got = reach(mat, room.solid, blocked)
        log.append('    from the mat, %s: %d of the room\'s %d open squares'
                   % (what, len(got), sum(not room.solid(x, y) for y in range(room.h) for x in range(room.w))))
        if before and blocked:
            old_people = {(o['x'], o['y']) for o in before['object_events']}
            old = set()
            for w in before['warp_events']:
                old |= set(reach((w['x'], w['y']), csolid, old_people))
            lost = sorted(to_new[c] for c in old if c in to_new and to_new[c] not in got
                          and to_new[c] not in people and not room.solid(*to_new[c]))
            new = sorted(n for c, n in to_new.items() if n in got and c not in old and c not in old_people)
            shut = sorted(s for s in ((x, y) for y in range(room.h) for x in range(room.w))
                          if not room.solid(*s) and s not in got and s not in people)
            log.append('    open squares he cannot reach (walled in, or somebody stands in the way): %s' % (shut or 'none'))
            log.append('    squares Crystal\'s player reaches and this room\'s does not: %s' % (lost or 'none'))
            log.append('    squares this room\'s player reaches and Crystal\'s does not: %s' % (new or 'none'))
    got = reach(mat, room.solid, people)
    for o in m['object_events']:
        beside = [(o['x'] + dx, o['y'] + dy) for dx, dy in AROUND if (o['x'] + dx, o['y'] + dy) in got]
        if not beside:
            raise SystemExit('%s: no way from the door to %s' % (gym['map'], o['script']))
        best, n = None, 0
        for b in beside:
            k, c = 0, b
            while got[c] is not None:
                c, k = got[c], k + 1
            if best is None or k < n:
                best, n = b, k
        log.append('    way to %-38s %d steps from the mat to (%d,%d)' % (o['script'], n, best[0], best[1]))
    if not before:
        log.append('    (what each trainer watched in Crystal\'s room is compared when the map.json git has is Crystal\'s)')
        return log
    old_people = {(o['x'], o['y']) for o in before['object_events']}
    leader, old_leader = m['object_events'][0], before['object_events'][0]

    def must_fight(o, solid, folk, start, boss, rng=None):
        """Whether every way from the door to a square beside the leader
        crosses what the trainer (who looks one way) sees."""
        o = dict(o, trainer_sight_or_berry_tree_id=rng or o['trainer_sight_or_berry_tree_id'])
        (sq,) = watched(o, solid, folk).values()
        free = reach(start, solid, folk | set(sq))
        return not any((boss['x'] + dx, boss['y'] + dy) in free for dx, dy in AROUND)
    for o in m['object_events']:
        if o['trainer_type'] == 'TRAINER_TYPE_NONE':
            continue
        b = by_script(before['object_events'], o['script'], gym['map'])
        was, now = watched(b, csolid, old_people), watched(o, room.solid, people)
        stayed = to_new.get((b['x'], b['y'])) == (o['x'], o['y'])
        for facing in now:
            want = [to_new.get(c) for c in was[facing]]
            missing = [w for w in want if w not in now[facing]] if stayed else []
            more = [s for s in now[facing] if s not in want and cols(s[1])[s[0]] is not None] if stayed else []
            log.append('    %s looking %s: Crystal\'s sees %d %s, here %d %s%s%s%s'
                       % (o['script'], facing, len(was[facing]), ''.join('[%d,%d]' % c for c in was[facing]),
                          len(now[facing]), ''.join('(%d,%d)' % c for c in now[facing]),
                          '' if stayed else ' (not on Crystal\'s square: the same squares counted from where he stands)',
                          ': NOT SEEN ' + str(missing) if missing else '',
                          ', and beyond Crystal\'s: ' + str(more) if more else ''))
        if len(now) == 1:
            old_start = (before['warp_events'][0]['x'], before['warp_events'][0]['y'])
            log.append('      must be fought on the way to the leader: Crystal\'s %s, here %s%s'
                       % ('yes' if must_fight(b, csolid, old_people, old_start, old_leader) else 'no',
                          'yes' if must_fight(o, room.solid, people, mat, leader) else 'no',
                          '' if o['trainer_sight_or_berry_tree_id'] == b['trainer_sight_or_berry_tree_id'] else
                          ' (seeing %s as in Crystal: %s)' % (b['trainer_sight_or_berry_tree_id'], 'yes' if must_fight(
                              o, room.solid, people, mat, leader, b['trainer_sight_or_berry_tree_id']) else 'no')))
    return log


def original(repo, name):
    """The map.json as git has it (Crystal's floor plan, until this is committed), or None."""
    import subprocess
    try:
        out = subprocess.run(['git', '-C', repo, 'show', 'HEAD:data/maps/%s/map.json' % name],
                             capture_output=True, check=True).stdout
        return json.loads(out)
    except (OSError, subprocess.CalledProcessError, ValueError):
        return None


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--crystaldust', default='../CrystalDust')
    ap.add_argument('--repo', default='.')
    ap.add_argument('--crystal', default=None, help='pret/pokecrystal: also compare each room with Crystal\'s')
    ap.add_argument('--plain-statues', action='store_true',
                    help='statues answer to A only, as everywhere else in this game (see the top of this file)')
    a = ap.parse_args()
    repo, cd = a.repo, a.crystaldust
    names = behaviour_names(repo)
    numbers = {name: n for n, name in names.items()}
    lj = os.path.join(repo, 'data/layouts/layouts.json')
    layouts = json.load(open(lj))
    theirs = json.load(open(os.path.join(cd, 'data/layouts/layouts.json')))
    headers = open(os.path.join(repo, 'data/tilesets/headers.inc')).read()
    # the tilesets the rooms are drawn with must be CrystalDust's
    for folder in ['primary/building'] + ['secondary/' + g['tileset'][0] for g in GYMS]:
        mine, its = (os.path.join(r, 'data/tilesets', folder) for r in (repo, cd))
        files = list(TILESET_FILES) + ['palettes/' + f for f in sorted(os.listdir(os.path.join(its, 'palettes')))]
        for f in files:
            if not same_tileset(mine, its, f, numbers):
                raise SystemExit('data/tilesets/%s/%s is not CrystalDust\'s' % (folder, f))
    moved = 0
    for gym in GYMS:
        name = gym['map']
        lay, src = layout_of(layouts, name), layout_of(theirs, name)
        if src['primary_tileset'] != 'gTileset_Building' or src['secondary_tileset'] != gym['tileset'][1] \
                or ('\n%s::' % gym['tileset'][1]) not in headers or '\ngTileset_Building::' not in headers:
            raise SystemExit('%s: tilesets are not as expected' % name)
        mp = os.path.join(repo, 'data/maps', name, 'map.json')
        m = json.load(open(mp))
        their_map = json.load(open(os.path.join(cd, 'data/maps', name, 'map.json')))
        counts = (len(m['object_events']), len(m['warp_events']), len(m['bg_events']), len(m['coord_events']))
        before = json.loads(json.dumps(m))
        print('%s: %dx%d on %s' % (name, src['width'], src['height'], gym['tileset'][1]))
        crystals = (lay['width'], lay['height']) == gym['crystal'] and 'gTileset_Crystal' in lay['secondary_tileset']
        if crystals:                    # still Crystal's room: its events move once
            print(' events moved:')
            print('\n'.join(move(gym, m, their_map)))
            moved += 1
        elif (lay['width'], lay['height']) != (src['width'], src['height']):
            raise SystemExit('%s: the layout is neither Crystal\'s nor CrystalDust\'s' % name)
        for key in ('blockdata_filepath', 'border_filepath'):
            data = open(os.path.join(cd, src[key]), 'rb').read()
            path = os.path.join(repo, lay[key])
            if not os.path.exists(path) or open(path, 'rb').read() != data:
                open(path, 'wb').write(data)
        lay.update(width=src['width'], height=src['height'], border_width=src['border_width'],
                   border_height=src['border_height'], primary_tileset=src['primary_tileset'],
                   secondary_tileset=src['secondary_tileset'])
        room = Room(repo, lay, names, secondary=gym['tileset'][0])
        if a.plain_statues:
            made = plain_statues(repo, gym, room, {(b['x'], b['y']) for b in their_map['bg_events']}, numbers)
            if made:
                print(' statues:')
                print('\n'.join(made))
                room = Room(repo, lay, names, secondary=gym['tileset'][0])
        print(' checked:')
        print('\n'.join(check(gym, m, their_map, room, counts)))
        print('\n'.join(walks(repo, gym, m, room)), end='\n' if gym['map'] in [w[0] for w in WALKS] else '')
        text = json.dumps(m, indent=2) + '\n'
        if text != open(mp).read():
            open(mp, 'w').write(text)
        if a.crystal:
            print('\n'.join(compare(gym, a.crystal, before if crystals else original(repo, name), m, room)))
    text = json.dumps(layouts, indent=2) + '\n'
    if text != open(lj).read():
        open(lj, 'w').write(text)
    print('%d layouts, events moved in %d maps' % (len(GYMS), moved))


if __name__ == '__main__':
    main()
