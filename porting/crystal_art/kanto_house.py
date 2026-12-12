#!/usr/bin/env python3
"""Red's house and Copycat's house on the player's house's rooms.

Both houses were Crystal's small rooms (8x8, 8x8, 8x8 and 10x6) drawn with
the house art squeezed to fit: the stairs stood cut off in the middle of the
floor, the PC sat half inside its desk, a table ran into the back wall and
the bed into the side of the room. The player's own house had the same
trouble and was rebuilt on a full-size room (frlg_house.py). These two
houses are the same kind of home, so they now use that room too: this tool
copies the player's house's two layouts as they are in this repository
(data/layouts/NewBarkTown_PlayersHouse_1F and _2F, with their tilesets) and
moves each house's people, signs and warps to the matching spots, once (a
layout that already has the new width is left alone). Warp numbers stay
Crystal's. No art is made here.

    python3 porting/crystal_art/kanto_house.py
    python3 porting/crystal_art/rebuild.py      (once: the old rooms' wall frames go)
    rm -f build/*/data/maps.o && make

Upstairs the copy is the bedroom as the layout file has it (the bed, the
rug, the picture by the stairs): the player's own decorations are set by his
room's script and do not show here.
"""
import json
import os
import shutil
import sys

SRC_1F, SRC_2F = 'NewBarkTown_PlayersHouse_1F', 'NewBarkTown_PlayersHouse_2F'
NORTH = 'BG_EVENT_PLAYER_FACING_NORTH'

# map folder -> (source layout, people by script (in the map's order for a
# script used twice), warps in order, signs by script: squares and facing)
ROOMS = {
    'RedsHouse1F': (SRC_1F, {
        'RedsHouse1F_RedsMom': [(8, 4)],                    # on the chair right of the table, as in Crystal
    }, [(4, 8), (4, 8), (10, 2)], {
        'RedsHouse1FBookshelf': ([(3, 1), (4, 1)], None),   # the cabinet on the back wall
        'RedsHouse1FTV': ([(6, 1)], None),
    }),
    'RedsHouse2F': (SRC_2F, {}, [(10, 2)], {
        'RedsHouse2FPCScript': ([(1, 1)], NORTH),
        'RedsHouse2FN64Script': ([(6, 4), (6, 5)], None),   # the TV on the rug and its stand
    }),
    'CopycatsHouse1F': (SRC_1F, {
        'CopycatsHouse1FPokefanMScript': [(5, 4)],          # left of the table
        'CopycatsHouse1FPokefanFScript': [(8, 5)],          # right of it, one square down
        'CopycatsHouse1FBlisseyScript': [(10, 7)],          # the open floor to the lower right
    }, [(4, 8), (4, 8), (10, 2)], {}),
    'CopycatsHouse2F': (SRC_2F, {
        'CopycatsHouse2F_Copycat': [(5, 6), (5, 6)],        # the middle of the room (two people, one shows)
        'CopycatsHouse2F_CopycatsDodrio': [(8, 7)],         # right of her and one square down, as in Crystal
        # the dolls: along the back wall, Rhydon left, the other two side by side
        'CopycatsHouse2FDoll': [(6, 2), (3, 2), (7, 2)],
    }, [(10, 2)], {
        'CopycatsHouse2FBookshelf': ([(4, 1), (5, 1)], None),
    }),
}


def main():
    repo = sys.argv[1] if len(sys.argv) > 1 else '.'
    path = os.path.join(repo, 'data/layouts/layouts.json')
    layouts = json.load(open(path))
    by_name = {l['name']: l for l in layouts['layouts'] if l}
    for room, (src, people, warps, signs) in ROOMS.items():
        s, lay = by_name[src + '_Layout'], by_name[room + '_Layout']
        moved = (lay['width'], lay['height']) == (s['width'], s['height'])
        for key in ('blockdata_filepath', 'border_filepath'):
            shutil.copyfile(os.path.join(repo, s[key]), os.path.join(repo, lay[key]))
        for key in ('width', 'height', 'border_width', 'border_height', 'primary_tileset', 'secondary_tileset'):
            lay[key] = s[key]
        # the old room's wall frame (the frame engine) belongs to its old size
        frame = os.path.join(repo, 'data/layouts', room, 'frame.bin')
        if os.path.exists(frame):
            os.remove(frame)
        if moved:
            continue
        mp = os.path.join(repo, 'data/maps', room, 'map.json')
        m = json.load(open(mp))
        left = {k: list(v) for k, v in people.items()}
        for o in m['object_events']:
            o['x'], o['y'] = left[o['script']].pop(0)
        assert not any(left.values()), (room, left)
        assert len(m['warp_events']) == len(warps), room
        for w, (x, y) in zip(m['warp_events'], warps):
            w['x'], w['y'] = x, y
        assert {b['script'] for b in m['bg_events']} == set(signs), room
        out = []
        for script, (squares, facing) in signs.items():
            old = next(b for b in m['bg_events'] if b['script'] == script)
            out += [dict(old, x=x, y=y, player_facing_dir=facing or 'BG_EVENT_PLAYER_FACING_ANY') for x, y in squares]
        m['bg_events'] = out
        assert not m.get('coord_events'), room
        json.dump(m, open(mp, 'w'), indent=2)
        open(mp, 'a').write('\n')
    json.dump(layouts, open(path, 'w'), indent=2)
    open(path, 'a').write('\n')


if __name__ == '__main__':
    main()
