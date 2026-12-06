#!/usr/bin/env python3
"""Regenerate the GBA versions of the Crystal songs that had none.

    python3 porting/crystal_music/build_songs.py

Reads sound/songs/gbs/gbs_<song>.s (Crystal's own note data), writes
sound/songs/midi/<name>.mid, and checks that songs.mk has a rule for each.
The instruments come from voicegroup191; STYLES below says which instrument
plays the melody, the harmony and the bass for each kind of song.
"""

import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, '..', '..'))
sys.path.insert(0, HERE)
import gbs2mid  # noqa: E402

# voicegroup191 programs (General MIDI numbering)
PIANO, GLOCK, XYLO, BELL, ORGAN, ACCORDION, GUITAR = 1, 9, 13, 14, 17, 21, 24
PICK_BASS, FRETLESS, SYNTH_BASS, PIZZ, HARP, TIMPANI = 33, 35, 38, 45, 46, 47
STRINGS, CHOIR, TRUMPET, TROMBONE, HORN = 48, 52, 56, 58, 60
OBOE, CLARINET, FLUTE, SHAKUHACHI, WHISTLE = 68, 71, 73, 77, 78
SQUARE1, SQUARE2, WAVE, KOTO = 80, 81, 82, 107

# style -> (melody, harmony, bass, wave-channel-as-melody, options)
STYLES = {
    'town':     (FLUTE, STRINGS, FRETLESS, HARP, {}),
    'route':    (TRUMPET, STRINGS, FRETLESS, HORN, {}),
    'kanto':    (CLARINET, STRINGS, PICK_BASS, HORN, {}),
    'mystic':   (SHAKUHACHI, KOTO, FRETLESS, KOTO, {}),
    'tower':    (OBOE, STRINGS, FRETLESS, STRINGS, {}),
    'cave':     (HORN, STRINGS, FRETLESS, STRINGS, {}),
    'heroic':   (TRUMPET, STRINGS, FRETLESS, HORN, {}),
    'battle':   (TRUMPET, STRINGS, SYNTH_BASS, HORN, {'drum_vel': 1.05}),
    'fanfare':  (TRUMPET, HORN, TROMBONE, HORN, {'min_gate': 0.8}),
    'gentle':   (FLUTE, HARP, FRETLESS, HARP, {}),
    'eusine':   (FLUTE, PIZZ, FRETLESS, PIZZ, {}),
    'radio':    (SQUARE1, SQUARE2, WAVE, WAVE, {'vibrato': False}),
    'printer':  (GLOCK, PIANO, PIZZ, PIANO, {}),
    'lobby':    (PIANO, STRINGS, FRETLESS, HARP, {}),
}

# (Crystal song file, GBA song file, song constant, style, master volume, new?)
# new=True songs get a new song ID; the others replace an Emerald/FRLG song
# that was standing in for the Crystal one in the same slot.
SONGS = [
    ('magnettrain',           'mus_magnet_train',         'MUS_MAGNET_TRAIN',         'heroic',  80, True),
    ('route2',                'mus_route2',               'MUS_ROUTE2',               'kanto',   80, True),
    ('mtmoonsquare',          'mus_mt_moon_square',       'MUS_MT_MOON_SQUARE',       'gentle',  80, True),
    ('ecruteakcity',          'mus_ecruteak',             'MUS_ECRUTEAK',             'mystic',  84, True),
    ('lookmysticalman',       'mus_encounter_mysticalman', 'MUS_ENCOUNTER_MYSTICALMAN', 'eusine', 80, True),
    ('tintower',              'mus_tin_tower',            'MUS_TIN_TOWER',            'mystic',  84, True),
    ('burnedtower',           'mus_burned_tower',         'MUS_BURNED_TOWER',         'tower',   84, True),
    ('lighthouse',            'mus_lighthouse',           'MUS_LIGHTHOUSE',           'tower',   80, True),
    ('lakeofrage',            'mus_lake_of_rage',         'MUS_LAKE_OF_RAGE',         'town',    80, True),
    ('indigoplateau',         'mus_indigo_plateau',       'MUS_INDIGO_PLATEAU',       'heroic',  80, True),
    ('dragonsden',            'mus_dragons_den',          'MUS_DRAGONS_DEN',          'cave',    84, True),
    ('johtowildbattlenight',  'mus_vs_johto_wild_night',  'MUS_VS_JOHTO_WILD_NIGHT',  'battle',  88, True),
    ('route26',               'mus_route26',              'MUS_ROUTE26',              'route',   80, True),
    ('dancinghall',           'mus_dancing_hall',         'MUS_DANCING_HALL',         'mystic',  80, True),
    ('lakeofragerocketradio', 'mus_rocket_radio',         'MUS_ROCKET_RADIO',         'radio',   70, True),
    ('printer',               'mus_printer',              'MUS_PRINTER',              'printer', 76, True),
    ('postcredits',           'mus_post_credits',         'MUS_POST_CREDITS',         'gentle',  80, True),
    ('clair',                 'mus_clair',                'MUS_CLAIR',                'heroic',  84, True),
    ('battletowertheme',      'mus_battle_tower',         'MUS_BATTLE_TOWER',         'heroic',  80, True),
    ('battletowerlobby',      'mus_battle_tower_lobby',   'MUS_BATTLE_TOWER_LOBBY',   'lobby',   78, True),
    ('ssaqua',                'mus_ss_aqua',              'MUS_SS_AQUA',              'route',   80, True),
    # Emerald/FRLG songs that were standing in for Crystal's
    ('healpokemon',           'mus_heal',                 'MUS_HEAL',                 'gentle',  90, False),
    ('levelup',               'mus_level_up',             'MUS_LEVEL_UP',             'fanfare', 90, False),
    ('item',                  'mus_obtain_item',          'MUS_OBTAIN_ITEM',          'fanfare', 90, False),
    ('keyitem',               'mus_rg_obtain_key_item',   'MUS_RG_OBTAIN_KEY_ITEM',   'fanfare', 90, False),
    ('getbadge',              'mus_obtain_badge',         'MUS_OBTAIN_BADGE',         'fanfare', 90, False),
    ('gettm',                 'mus_obtain_tmhm',          'MUS_OBTAIN_TMHM',          'fanfare', 90, False),
    ('caughtmon',             'mus_evolved',              'MUS_EVOLVED',              'fanfare', 90, False),
    ('evolution',             'mus_evolution',            'MUS_EVOLUTION',            'cave',    84, False),
    ('surf',                  'mus_surf',                 'MUS_SURF',                 'town',    84, False),
    ('trainervictory',        'mus_victory_trainer',      'MUS_VICTORY_TRAINER',      'fanfare', 84, False),
    ('gymleadervictory',      'mus_victory_gym_leader',   'MUS_VICTORY_GYM_LEADER',   'fanfare', 84, False),
    ('championbattle',        'mus_vs_champion',          'MUS_VS_CHAMPION',          'battle',  90, False),
    ('victoryroad',           'mus_victory_road',         'MUS_VICTORY_ROAD',         'heroic',  84, False),
    ('halloffame',            'mus_hall_of_fame',         'MUS_HALL_OF_FAME',         'heroic',  84, False),
    ('credits',               'mus_credits',              'MUS_CREDITS',              'town',    84, False),
]

VOICEGROUP = 191


def mean_key(sim):
    notes = [(d[0], d[1]) for t, k, d in sim.events if k == 'note']
    total = sum(d for _, d in notes)
    return sum(k * d for k, d in notes) / total if total else None


def pick_programs(song_path, style):
    melody, harmony, bass, wave_lead, opts = STYLES[style]
    song = gbs2mid.Song(song_path)
    sims = {}
    for chan, start in song.channels:
        sim = gbs2mid.ChannelSim(song, chan, start)
        sim.run_until(6000)
        sims[chan & 3] = sim
    progs = {0: harmony, 1: melody, 2: bass}
    k0 = mean_key(sims[0]) if 0 in sims else None
    k1 = mean_key(sims[1]) if 1 in sims else None
    if k0 is not None and k1 is not None and k0 > k1 + 2:
        progs[0], progs[1] = melody, harmony   # channel 1 carries the tune
    opts = dict(opts)
    k2 = mean_key(sims[2]) if 2 in sims else None
    if k2 is not None and bass != WAVE:
        if k2 >= 66:
            progs[2] = wave_lead                # wave channel plays a tune, not bass
        else:
            # Bass line: drop it into the bass instrument's range (around G2),
            # as the hand-made Crystal arrangements in this repo do.
            opts['octave'] = {2: -max(0, round((k2 - 43) / 12.0))}
    return progs, opts


def main():
    mk = open(os.path.join(ROOT, 'songs.mk')).read()
    for gbs, mid, const, style, vol, new in SONGS:
        src = os.path.join(ROOT, 'sound', 'songs', 'gbs', 'gbs_%s.s' % gbs)
        dst = os.path.join(ROOT, 'sound', 'songs', 'midi', mid + '.mid')
        progs, opts = pick_programs(src, style)
        opts.setdefault('vol', {0: 90, 1: 104, 2: 100})
        scale = gbs2mid.convert(src, dst, progs, opts)
        prio = {'fanfare': ' -P5', 'battle': ' -P1'}.get(style, '')
        if gbs in ('trainervictory', 'gymleadervictory'):
            prio = ''   # looping victory themes, not fanfares
        rule = '$(MID_SUBDIR)/%s.s: %%.s: %%.mid\n\t$(MID) $< $@ -E -R$(STD_REVERB) -G%03d -V%03d%s\n' % (mid, VOICEGROUP, vol, prio)
        head = '$(MID_SUBDIR)/%s.s: %%.s: %%.mid\n' % mid
        if rule in mk:
            status = 'ok'
        elif head in mk:
            a = mk.index(head)
            b = mk.index('\n', a + len(head)) + 1
            mk = mk[:a] + rule + mk[b:]
            status = 'songs.mk rule updated'
        else:
            mk = mk.rstrip('\n') + '\n\n' + rule
            status = 'songs.mk rule added'
        print('%-26s <- gbs_%-22s %-8s progs=%s scale=%d %s' % (mid, gbs, style, progs, scale, status))
    open(os.path.join(ROOT, 'songs.mk'), 'w').write(mk)


if __name__ == '__main__':
    main()
