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
STRINGS, PAD_STRINGS, LOW_STRINGS, CHOIR, PAD_CHOIR = 48, 49, 50, 52, 53
TRUMPET, TROMBONE, HORN = 56, 58, 60
OBOE, CLARINET, FLUTE, SHAKUHACHI, WHISTLE = 68, 71, 73, 77, 78
SQUARE1, SQUARE2, WAVE, SOFT_SQUARE, THIN_SQUARE, KOTO = 80, 81, 82, 84, 85, 107

# lowest key of each keysplit instrument in voicegroup191
KEYSPLIT_LOW = {PIANO: 36, STRINGS: 36, PAD_STRINGS: 36, LOW_STRINGS: 36,
                TRUMPET: 36, TROMBONE: 24, HORN: 36}

# How each kind of song is arranged. Crystal has three tuned channels: the
# melody (M), the harmony/counter-line (H) and the wave channel (B: a bass
# line, or a second tune when it sits high). Each one is played by a main
# instrument and filled out the way the Emerald/FireRed arrangements are:
#   echo    a soft, delayed copy of the melody panned away from it
#   double  the melody doubled by a second instrument (or a square wave)
#   pad     the harmony line held legato on slow-attack strings or choir,
#           so the chords sustain instead of plinking
#   layer   a second instrument under the bass line
# Values: (instrument, ...options). None leaves that part out.
STYLES = {
    'town':    dict(lead=FLUTE, echo=0.18, harm=HARP, pad=PAD_STRINGS, bass=FRETLESS, tune=HARP),
    'gentle':  dict(lead=FLUTE, echo=0.20, harm=HARP, pad=PAD_STRINGS, bass=FRETLESS, tune=HARP),
    'route':   dict(lead=TRUMPET, double=(HORN, -1, 0.55), harm=GUITAR, pad=PAD_STRINGS, bass=PICK_BASS, tune=HORN),
    'kanto':   dict(lead=CLARINET, echo=0.15, harm=GUITAR, pad=PAD_STRINGS, bass=PICK_BASS, tune=HORN),
    'mystic':  dict(lead=SHAKUHACHI, echo=0.26, harm=KOTO, pad=PAD_CHOIR, bass=FRETLESS, tune=KOTO),
    'tower':   dict(lead=OBOE, echo=0.22, harm=PIZZ, pad=PAD_STRINGS, bass=FRETLESS, layer=(LOW_STRINGS, 1, 0.5), tune=STRINGS),
    'cave':    dict(lead=HORN, echo=0.22, harm=HARP, pad=PAD_STRINGS, bass=FRETLESS, layer=(LOW_STRINGS, 1, 0.5), tune=STRINGS),
    'heroic':  dict(lead=TRUMPET, double=(STRINGS, 0, 0.5), harm=HORN, pad=PAD_STRINGS, bass=FRETLESS, layer=(LOW_STRINGS, 1, 0.45), tune=HORN),
    'battle':  dict(lead=TRUMPET, double=(SOFT_SQUARE, 0, 0.6), harm=STRINGS, pad=PAD_STRINGS, bass=SYNTH_BASS, layer=(PICK_BASS, 0, 0.55), tune=HORN, drum_vel=1.05),
    'fanfare': dict(lead=TRUMPET, double=(SOFT_SQUARE, 0, 0.5), harm=HORN, pad=PAD_STRINGS, bass=TROMBONE, timpani=True, tune=HORN, min_gate=0.8),
    'eusine':  dict(lead=FLUTE, echo=0.18, harm=PIZZ, pad=PAD_STRINGS, bass=FRETLESS, tune=PIZZ),
    'radio':   dict(lead=SQUARE1, harm=SQUARE2, bass=WAVE, tune=WAVE, vibrato=False),
    'printer': dict(lead=GLOCK, echo=0.15, harm=PIANO, bass=PIZZ, tune=PIANO),
    'lobby':   dict(lead=PIANO, harm=GUITAR, pad=PAD_STRINGS, bass=FRETLESS, tune=HARP),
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


def arrange(song_path, style):
    """Pick the channel roles and build the list of MIDI tracks."""
    st = STYLES[style]
    song = gbs2mid.Song(song_path)
    sims = {}
    for chan, start in song.channels:
        sim = gbs2mid.ChannelSim(song, chan, start)
        sim.run_until(6000)
        sims[chan & 3] = sim
    M, H = 1, 0
    k0 = mean_key(sims[0]) if 0 in sims else None
    k1 = mean_key(sims[1]) if 1 in sims else None
    if k0 is not None and k1 is not None and k0 > k1 + 2:
        M, H = 0, 1                     # channel 1 carries the tune
    k2 = mean_key(sims[2]) if 2 in sims else None
    wave_is_tune = k2 is not None and k2 >= 66 and st['bass'] != WAVE
    bass_oct = 0
    if k2 is not None and not wave_is_tune and st['bass'] != WAVE:
        # Bass line: drop it into the bass instrument's range (around G2),
        # as the hand-made Crystal arrangements in this repo do.
        bass_oct = -max(0, round((k2 - 43) / 12.0))

    L = []
    # melody
    L.append(dict(src=M, prog=st['lead'], vol=100, pan_spread=0.5))
    if st.get('double'):
        prog, octv, vel = st['double']
        L.append(dict(src=M, prog=prog, vol=100 if prog < 80 else 60, oct=octv, vel=vel, pan=72, mod=prog < 80))
    if st.get('echo'):
        L.append(dict(src=M, prog=st['lead'], vol=100, echo=st['echo'], vel=0.36, pan=96))
    # harmony, and the same line held as a pad
    L.append(dict(src=H, prog=st['harm'], vol=86, pan=40))
    if st.get('pad'):
        L.append(dict(src=H, prog=st['pad'], vol=72, vel=0.8, legato=0.5, thin=0.22, pan=90, mod=False,
                      lo=48, hi=84))
    # wave channel: bass line, or a second tune
    if wave_is_tune:
        L.append(dict(src=2, prog=st['tune'], vol=90, pan=56))
    else:
        L.append(dict(src=2, prog=st['bass'], vol=100, oct=bass_oct, pan=64))
        if st.get('layer'):
            prog, octv, vel = st['layer']
            L.append(dict(src=2, prog=prog, vol=90, oct=bass_oct + octv, vel=vel, pan=70,
                          lo=36, mod=False))
        if st.get('timpani'):
            # a timpani roll-off on the long bass notes of a jingle
            L.append(dict(src=2, prog=TIMPANI, vol=96, oct=bass_oct, vel=0.75, pan=64,
                          lo=36, hi=55, filter=lambda n, i, ns: n['dur'] >= 24 or i == 0))
    # drums
    L.append(dict(src=3, prog=0, vol=100, vel=st.get('drum_vel', 1.0)))
    # keysplit instruments only cover part of the keyboard (keysplit_tables.inc);
    # a note outside it would pick a stray sample, so fold it into range
    for layer in L:
        lo = KEYSPLIT_LOW.get(layer['prog'])
        if lo is not None:
            layer['lo'] = max(layer.get('lo', 0), lo)
            layer['hi'] = min(layer.get('hi', 127), 107)
    opts = {k: st[k] for k in ('min_gate', 'vibrato') if k in st}
    return L, opts


def main():
    mk = open(os.path.join(ROOT, 'songs.mk')).read()
    for gbs, mid, const, style, vol, new in SONGS:
        src = os.path.join(ROOT, 'sound', 'songs', 'gbs', 'gbs_%s.s' % gbs)
        dst = os.path.join(ROOT, 'sound', 'songs', 'midi', mid + '.mid')
        layers, opts = arrange(src, style)
        scale = gbs2mid.convert(src, dst, layers, opts)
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
        print('%-26s <- gbs_%-22s %-8s tracks=%d scale=%d %s' % (mid, gbs, style, len(layers), scale, status))
    open(os.path.join(ROOT, 'songs.mk'), 'w').write(mk)


if __name__ == '__main__':
    main()
