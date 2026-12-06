#!/usr/bin/env python3
"""Convert a Crystal song from sound/songs/gbs/*.s into a MIDI file that
mid2agb turns into a normal GBA (m4a) song.

The GBS files are the same note data as pokecrystal's audio/music/*.asm, so
the result plays Crystal's exact melody, harmony, bass line and drum pattern,
with each Game Boy channel given a GBA instrument (see songs.py for the
instrument picked for each channel of each song).

How the Game Boy data maps onto MIDI:
  * one Game Boy note-length unit (note_type speed x length) is one MIDI tick,
    and the MIDI tempo is set from Crystal's tempo value so it plays at the
    same speed as the original;
  * pulse channels: octave N, note C_ is MIDI 36 + 12*(N-1); the wave channel
    sounds an octave lower;
  * volume envelopes become note velocity, and fast fades shorten the note;
  * stereo_panning becomes pan, vibrato becomes m4a MOD;
  * drum_note uses Crystal's drum kits, mapped onto voicegroup002's drum keys;
  * the infinite loop of each channel becomes mid2agb's [ ] loop markers.
    When channels loop at different points, they are unrolled until they line
    up, so the GBA loop is seamless.

Usage: gbs2mid.py <gbs .s file> <out .mid> <ch1 prog> <ch2 prog> <ch3 prog> [options]
(normally driven by build_songs.py).
"""

import math
import re
import struct
import sys

NOTE_NAMES = {
    '__': 0, 'C_': 1, 'Cs': 2, 'D_': 3, 'Ds': 4, 'E_': 5, 'F_': 6,
    'Fs': 7, 'G_': 8, 'Gs': 9, 'A_': 10, 'As': 11, 'B_': 12,
}

# Crystal's drum kits (pokecrystal audio/drumkits.asm), by instrument index.
DRUMKITS = [
    ['Drum00', 'Snare1', 'Snare2', 'Snare3', 'Snare4', 'Drum05', 'Triangle1',
     'Triangle2', 'HiHat1', 'Snare5', 'Snare6', 'Snare7', 'HiHat2'],
    ['Drum00', 'HiHat1', 'Snare5', 'Snare6', 'Snare7', 'HiHat2', 'HiHat3',
     'Snare8', 'Triangle3', 'Triangle4', 'Snare9', 'Snare10', 'Snare11'],
    ['Drum00', 'Snare1', 'Snare9', 'Snare10', 'Snare11', 'Drum05', 'Triangle1',
     'Triangle2', 'HiHat1', 'Snare5', 'Snare6', 'Snare7', 'HiHat2'],
    ['Drum21', 'Snare12', 'Snare13', 'Snare14', 'Kick1', 'Triangle5', 'Drum20',
     'Drum27', 'Drum28', 'Drum29', 'Drum21', 'Kick2', 'Crash2'],
    ['Drum21', 'Drum20', 'Snare13', 'Snare14', 'Kick1', 'Drum33', 'Triangle5',
     'Drum35', 'Drum31', 'Drum32', 'Drum36', 'Kick2', 'Crash1'],
    ['Drum00', 'Snare9', 'Snare10', 'Snare11', 'Drum27', 'Drum28', 'Drum29',
     'Drum05', 'Triangle1', 'Crash1', 'Snare14', 'Snare13', 'Kick2'],
]

# Drum name -> (key in voicegroup002, velocity). None = silent.
KICK, SNARE, ORCH_SNARE, CLOSED_HAT, OPEN_HAT, CRASH, TOM = 36, 38, 40, 13, 17, 49, 45
DRUMS = {
    'Drum00': None, 'Drum20': None, 'Drum21': None,
    'Snare1': (SNARE, 112), 'Snare2': (SNARE, 104), 'Snare3': (SNARE, 96), 'Snare4': (SNARE, 84),
    'Drum05': (TOM, 84),
    'Triangle1': (CLOSED_HAT, 64), 'Triangle2': (CLOSED_HAT, 70),
    'Triangle3': (CLOSED_HAT, 72), 'Triangle4': (CLOSED_HAT, 76), 'Triangle5': (CLOSED_HAT, 84),
    'HiHat1': (CLOSED_HAT, 86), 'HiHat2': (CLOSED_HAT, 96), 'HiHat3': (OPEN_HAT, 86),
    'Snare5': (ORCH_SNARE, 88), 'Snare6': (ORCH_SNARE, 88), 'Snare7': (ORCH_SNARE, 88),
    'Snare8': (KICK, 96),
    'Snare9': (SNARE, 100), 'Snare10': (SNARE, 86), 'Snare11': (SNARE, 76),
    'Snare12': (SNARE, 100), 'Snare13': (SNARE, 70), 'Snare14': (SNARE, 88),
    'Kick1': (KICK, 112), 'Kick2': (KICK, 122),
    'Drum27': (OPEN_HAT, 80), 'Drum28': (CLOSED_HAT, 86), 'Drum29': (CLOSED_HAT, 86),
    'Crash1': (CRASH, 96), 'Crash2': (CRASH, 90),
    'Drum31': (SNARE, 64), 'Drum32': (KICK, 76), 'Drum33': (SNARE, 104),
    'Drum35': (CLOSED_HAT, 80), 'Drum36': (SNARE, 84),
}

GB_FRAME_RATE = 59.7275


class Song:
    def __init__(self, path):
        import os
        self.dir = os.path.dirname(path)
        self.cmds = []          # (op, args)
        self.labels = {}        # name -> index into cmds
        self.channels = []      # (channel number 0-7, start index)
        self.loaded = set()
        header_ptrs = self.load(path)
        for ptr in header_ptrs:
            idx = self.labels[ptr]
            op, args = self.cmds[idx]
            assert op == 'gbs_switch', (ptr, op)
            self.channels.append((int(args[0]), idx + 1))

    def label(self, name):
        """Look a label up, loading the song file it belongs to if needed
        (a few Crystal songs reuse parts of another song)."""
        import os
        if name not in self.labels:
            m = re.match(r'(gbs_\w+?)_(Ch\d|Header)', name)
            path = os.path.join(self.dir, m.group(1) + '.s')
            if path not in self.loaded:
                self.load(path)
        return self.labels[name]

    def load(self, path):
        self.loaded.add(path)
        header_ptrs = []
        in_header = False
        for raw in open(path, encoding='utf-8'):
            line = raw.split('@')[0].strip()
            if not line:
                continue
            m = re.match(r'^([\w.]+):+$', line)
            if m:
                name = m.group(1)
                in_header = name.endswith('_Header')
                self.labels[name] = len(self.cmds)
                continue
            if in_header:
                m = re.match(r'\.int (\w+_Ch\d)$', line)
                if m:
                    header_ptrs.append(m.group(1))
                continue
            if line.startswith('.'):
                continue
            parts = line.split(None, 1)
            op = parts[0]
            args = [a.strip() for a in parts[1].split(',')] if len(parts) > 1 else []
            self.cmds.append((op, args))
        # a file's last command never falls through into the next file
        self.cmds.append(('sound_ret', []))
        return header_ptrs


def gb_bool(s):
    return s.upper() not in ('FALSE', '0')


class ChannelSim:
    """Runs one channel of the Crystal sound engine and records note events."""

    def __init__(self, song, chan, start):
        self.song = song
        self.chan = chan          # 0..7 (4..7 = sfx channels)
        self.kind = chan & 3      # 0,1 pulse, 2 wave, 3 noise
        self.pc = start
        self.ret = None
        self.looping = False
        self.loopcount = 0
        self.octave = 4
        self.speed = 12
        self.vol = 15
        self.fade = 0
        self.transpose = (0, 0)
        self.kit = 0
        self.noise_on = False
        self.pan = (True, True)
        self.vibrato = (0, 0, 0)
        self.time = 0            # in note-length units
        self.events = []         # (time, kind, data)
        self.done = False

    def state_key(self):
        return (self.pc, self.ret, self.looping, self.loopcount, self.octave,
                self.speed, self.vol, self.fade, self.transpose, self.kit,
                self.noise_on, self.pan, self.vibrato)

    def step(self):
        """Execute one command. Returns ('jump', target) for infinite loops."""
        op, args = self.song.cmds[self.pc]
        self.pc += 1
        label = self.song.label
        if op == 'note':
            length = int(args[1])
            dur = length * self.speed
            name = args[0]
            pitch = NOTE_NAMES[name] if name in NOTE_NAMES else int(name)
            if pitch and self.kind == 3:
                self.events.append((self.time, 'drum', (pitch, dur, self.kit)))
            elif pitch:
                key = 36 + 12 * (self.octave - 1) + (pitch - 1)
                key += -12 * self.transpose[0] + self.transpose[1]
                if self.kind == 2:
                    key -= 12
                self.events.append((self.time, 'note', (key, dur)))
            self.time += dur
        elif op == 'drum_note':
            inst, length = int(args[0]), int(args[1])
            dur = length * self.speed
            if inst:
                self.events.append((self.time, 'drum', (inst, dur, self.kit)))
            self.time += dur
        elif op == 'rest':
            self.time += int(args[0]) * self.speed
        elif op == 'octave':
            self.octave = int(args[0])
        elif op in ('note_type', 'drum_speed'):
            self.speed = int(args[0])
            if len(args) >= 3:
                self.vol, self.fade = int(args[1]), int(args[2])
                self.events.append((self.time, 'env', (self.vol, self.fade)))
        elif op == 'volume_envelope':
            self.vol, self.fade = int(args[0]), int(args[1])
            self.events.append((self.time, 'env', (self.vol, self.fade)))
        elif op == 'transpose':
            self.transpose = (int(args[0]), int(args[1]))
        elif op == 'tempo':
            self.events.append((self.time, 'tempo', int(args[0])))
        elif op == 'toggle_noise' or op == 'sfx_toggle_noise':
            if args:
                self.kit = int(args[0])
                self.noise_on = True
            else:
                self.noise_on = not self.noise_on
        elif op == 'stereo_panning' or op == 'force_stereo_panning':
            self.pan = (gb_bool(args[0]), gb_bool(args[1]))
            self.events.append((self.time, 'pan', self.pan))
        elif op == 'vibrato':
            self.vibrato = (int(args[0]), int(args[1]), int(args[2]))
            self.events.append((self.time, 'vibrato', self.vibrato))
        elif op == 'sound_call':
            self.ret = self.pc
            self.pc = label(args[0])
        elif op == 'sound_ret':
            if self.ret is None:
                self.done = True
            else:
                self.pc = self.ret
                self.ret = None
        elif op == 'sound_jump':
            self.pc = label(args[0])
            return ('jump', self.pc)
        elif op == 'sound_loop':
            count = int(args[0])
            target = label(args[1])
            if count == 0:
                self.pc = target
                return ('jump', target)
            if not self.looping:
                self.looping = True
                self.loopcount = count
            self.loopcount -= 1
            if self.loopcount == 0:
                self.looping = False
            else:
                self.pc = target
        elif op in ('volume', 'duty_cycle', 'pitch_offset', 'gbs_switch', 'toggle_sfx',
                    'pitch_sweep', 'pitch_slide', 'duty_cycle_pattern', 'unknownmusic0xe2',
                    'tempo_relative', 'sfx_priority_on', 'sfx_priority_off'):
            pass
        elif op in ('square_note', 'noise_note'):
            # raw sound-effect notes; music never uses them
            pass
        else:
            raise ValueError('unhandled command %s %s' % (op, args))
        return None

    def run(self, max_units=1 << 22):
        """Run until the channel ends or its infinite loop repeats.
        Returns (loop_start_time, loop_length) or None for a one-shot."""
        seen = {}
        arrivals = {}
        targets = set()
        for op, args in list(self.song.cmds):
            if op == 'sound_jump':
                targets.add(self.song.label(args[0]))
            elif op == 'sound_loop' and int(args[0]) == 0:
                targets.add(self.song.label(args[1]))
        while not self.done:
            if self.pc in targets and self.ret is None:
                key = self.state_key()
                if key in seen:
                    start = seen[key]
                    length = self.time - start
                    return (self.earliest_start(arrivals[self.pc], start, length), length)
                seen[key] = self.time
                arrivals.setdefault(self.pc, []).append(self.time)
            res = self.step()
            if res and res[0] == 'jump' and self.ret is None:
                targets.add(res[1])
            if self.time > max_units:
                raise RuntimeError('channel %d never loops' % self.chan)
        return None

    def earliest_start(self, times, start, length):
        """The repeat was found by matching engine state, which can be one
        pass late (e.g. the octave left over from the intro differs). Move the
        loop start back to the first pass whose notes repeat exactly."""
        def notes(a, b):
            return [(t - a, k, d) for (t, k, d) in self.events
                    if a <= t < b and k in ('note', 'drum')]
        for s in sorted(times):
            if s >= start:
                break
            if notes(s, start) == notes(s + length, start + length):
                return s
        return start

    def run_until(self, t_end):
        while not self.done and self.time < t_end:
            self.step()


def simulate(song):
    sims = []
    loops = []
    for chan, start in song.channels:
        sim = ChannelSim(song, chan, start)
        loops.append(sim.run())
        sims.append(sim)
    looping = [l for l in loops if l]
    if looping:
        loop_start = max(l[0] for l in looping)
        loop_len = 1
        for l in looping:
            loop_len = loop_len * l[1] // math.gcd(loop_len, l[1])
        end = loop_start + loop_len
        # re-run every channel far enough to cover [0, end)
        out = []
        for (chan, start), l in zip(song.channels, loops):
            sim = ChannelSim(song, chan, start)
            sim.run_until(end + 1)
            out.append(sim)
        return out, (loop_start, end)
    return sims, None


# ---------------------------------------------------------------- MIDI out

def vlq(n):
    out = [n & 0x7F]
    n >>= 7
    while n:
        out.append(0x80 | (n & 0x7F))
        n >>= 7
    return bytes(reversed(out))


def track_bytes(events):
    """events: list of (tick, order, bytes). Returns an MTrk chunk."""
    events.sort(key=lambda e: (e[0], e[1]))
    data = bytearray()
    last = 0
    for tick, _, msg in events:
        data += vlq(tick - last) + msg
        last = tick
    data += vlq(0) + b'\xff\x2f\x00'
    return b'MTrk' + struct.pack('>I', len(data)) + bytes(data)


def meta_text(text):
    b = text.encode()
    return b'\xff\x01' + vlq(len(b)) + b


def velocity_for(kind, vol):
    if kind == 2:  # wave channel: 0 mute, 1 full, 2 half, 3 quarter
        return {0: 0, 1: 112, 2: 92, 3: 70}.get(vol, 92)
    if vol <= 0:
        return 0
    return max(24, min(127, round(127 * (vol / 15.0) ** 0.6)))


def channel_notes(sim, tempos, end, opts):
    """One Game Boy channel as a list of notes plus its control changes.

    Notes are dicts with t, len (sounding length), dur (time until the next
    note on the channel's grid), key and vel; drums carry the GBA drum key.
    Controls are (t, cc, value) for pan and vibrato."""
    kind = sim.kind
    is_drums = kind == 3
    notes, ctrls = [], []
    vol, fade = 15, 0
    pan = None
    vib_on = False
    for t, k, d in sorted(sim.events, key=lambda e: e[0]):
        if t >= end:
            break
        if k == 'env':
            vol, fade = d
        elif k == 'pan':
            p = 64 if d[0] == d[1] else (44 if d[0] else 84)
            if p != pan:
                pan = p
                ctrls.append((t, 10, p))
        elif k == 'vibrato':
            on = d[1] > 0 and not is_drums
            if on != vib_on:
                vib_on = on
                if on:
                    ctrls.append((t, 21, 44))                  # LFO speed
                    ctrls.append((t, 26, min(127, d[0] * 2)))  # LFO delay
                ctrls.append((t, 1, 3 if on else 0))
        elif k == 'drum':
            if not is_drums:
                continue
            pitch, dur, kit = d
            kitname = DRUMKITS[kit % len(DRUMKITS)]
            name = kitname[pitch] if pitch < len(kitname) else None
            hit = DRUMS.get(name)
            if not hit:
                continue
            key, vel = hit
            notes.append(dict(t=t, key=key, vel=vel, dur=dur, len=max(1, min(dur, 12))))
        elif k == 'note':
            if is_drums:
                continue
            key, dur = d
            vel = velocity_for(kind, vol)
            if vel == 0:
                continue
            length = dur
            if kind != 2 and fade > 0 and vol > 0:
                # Game Boy volume envelope: -1 step every fade/64 s
                audible_s = vol * fade / 64.0 * 0.6
                tempo_now = [v for tt, _, v in tempos if tt <= t][-1]
                unit_s = tempo_now / 256.0 / GB_FRAME_RATE
                gate = max(int(audible_s / unit_s), 3)
                length = max(min(dur, gate), min(dur, int(dur * opts.get('min_gate', 0.5))))
            notes.append(dict(t=t, key=key, vel=vel, dur=dur, len=length))
    return notes, ctrls


def layer_notes(notes, layer, unit_s, end, loop_start=None):
    """Apply one arrangement layer's treatment to a channel's notes."""
    out = []
    delay = 0
    if layer.get('echo'):
        # a soft repeat of the line, like a delay pedal (FRLG/Emerald do this
        # with a second track a fraction of a beat behind)
        delay = max(1, round(layer['echo'] / unit_s))
    shift = 12 * layer.get('oct', 0)
    velmul = layer.get('vel', 1.0)
    legato = layer.get('legato')
    keep = layer.get('filter')
    if keep:
        notes = [n for i, n in enumerate(notes) if keep(n, i, notes)]
    if layer.get('thin'):
        # a pad only follows the longer notes of a busy line (an arpeggio
        # becomes one held note per beat or so)
        short = layer['thin'] / unit_s
        kept, last = [], None
        for n in notes:
            if n['dur'] >= short or last is None or n['t'] - last >= 2 * short:
                kept.append(n)
                last = n['t']
        notes = kept
    for i, n in enumerate(notes):
        key = n['key'] + shift
        while key < layer.get('lo', 0):
            key += 12
        while key > layer.get('hi', 127):
            key -= 12
        length = n['len']
        if legato:
            # hold the note until the next one starts (or for at most
            # `legato` seconds of silence), so the line becomes a pad
            nxt = notes[i + 1]['t'] if i + 1 < len(notes) else end
            gap_max = max(1, round(legato / unit_s))
            length = max(length, min(nxt - n['t'], n['dur'] + gap_max))
        else:
            length = round(length * layer.get('gate', 1.0)) or 1
        t = n['t'] + delay
        if t >= end:
            if loop_start is None or not delay:
                continue
            t -= end - loop_start   # an echo past the loop end sounds after the jump back

        length = min(length, end - t)
        vel = max(1, min(127, round(n['vel'] * velmul)))
        out.append(dict(t=t, key=key, vel=vel, len=length))
    return out


def convert(src, dst, layers, opts):
    """Write a MIDI arrangement of a Crystal song.

    layers: list of dicts, one per MIDI track, each taking the notes of one
    Game Boy channel (`src`: 0/1 pulse, 2 wave, 3 noise) and playing them on
    `prog` with these optional treatments:
        vol   track volume (CC7)          pan   fixed pan (else the GB panning)
        oct   octave shift                vel   velocity multiplier
        echo  delay in seconds (an echo track)
        legato  hold notes over gaps of up to this many seconds (pads)
        thin  drop notes shorter than this many seconds, keeping about
              one every 2x that (so a pad doesn't chase an arpeggio)
        filter  function(note, index, notes) -> keep the note?
        gate  note-length multiplier      mod   keep Crystal's vibrato (default
        lo/hi  fold notes into this key range                       True)
    """
    song = Song(src)
    sims, loop = simulate(song)
    # global tempo map (Crystal tempo is global; the last channel to set it wins)
    tempos = sorted((t, i, v) for i, s in enumerate(sims) for (t, k, v) in s.events if k == 'tempo')
    if not tempos or tempos[0][0] != 0:
        tempos.insert(0, (0, -1, opts.get('default_tempo', 256)))
    end = loop[1] if loop else max(s.time for s in sims)
    scale = 1
    # m4a tempo tops out at 510 BPM (24 clocks/beat). Halve the tick rate if needed.
    fastest = min(v for _, _, v in tempos)
    def bpm_for(tempo, scale):
        unit_s = tempo / 256.0 / GB_FRAME_RATE
        return 60.0 / (24 * unit_s * scale)
    while bpm_for(fastest, scale) > 500:
        scale *= 2
    # one tempo is enough to size echoes and pads
    main_tempo = max(((v, sum(1 for x in tempos if x[2] == v)) for _, _, v in tempos), key=lambda p: p[1])[0]
    unit_s = main_tempo / 256.0 / GB_FRAME_RATE

    def tick(t):
        return t // scale

    tracks = []
    meta = []
    for t, _, v in tempos:
        if t <= end:
            us = round(24 * scale * v / 256.0 / GB_FRAME_RATE * 1e6)
            meta.append((tick(t), 0, b'\xff\x51\x03' + struct.pack('>I', us)[1:]))
    if loop:
        meta.append((tick(loop[0]), 1, meta_text('[')))
        meta.append((tick(loop[1]), 9, meta_text(']')))
    tracks.append(track_bytes(meta))

    by_kind = {}
    for sim in sims:
        by_kind[sim.kind] = channel_notes(sim, tempos, end, opts)

    ch = 0
    for layer in layers:
        if layer['src'] not in by_kind:
            continue
        notes, ctrls = by_kind[layer['src']]
        if not notes:
            continue
        evs = []
        prog = layer['prog']
        def setup(at, order):
            evs.append((tick(at), order, bytes([0xC0 | ch, prog])))
            evs.append((tick(at), order, bytes([0xB0 | ch, 7, layer.get('vol', 100)])))
            if layer.get('pan') is not None:
                evs.append((tick(at), order, bytes([0xB0 | ch, 10, layer['pan']])))
        setup(0, 0)
        delay = max(1, round(layer['echo'] / unit_s)) if layer.get('echo') else 0
        use_mod = layer.get('mod', True) and opts.get('vibrato', True)
        for t, cc, v in ctrls:
            if cc == 10 and layer.get('pan') is not None:
                continue
            if cc in (1, 21, 26) and not use_mod:
                continue
            if cc == 10 and layer.get('pan_spread'):
                v = max(0, min(127, 64 + round((v - 64) * layer['pan_spread'])))
            if t + delay < end:
                evs.append((tick(t + delay), 1, bytes([0xB0 | ch, cc, v])))
        for n in layer_notes(notes, layer, unit_s, end, loop[0] if loop else None):
            st, en = tick(n['t']), tick(n['t'] + n['len'])
            if en <= st:
                en = st + 1
            evs.append((st, 3, bytes([0x90 | ch, n['key'], n['vel']])))
            evs.append((en, 2, bytes([0x80 | ch, n['key'], 0])))
        if loop:
            # after the jump back, re-establish what was in effect at the loop start
            setup(loop[0], 1)
            lt = tick(loop[0])
            for cc in (10, 1, 21, 26):
                last = [e for e in sorted(evs, key=lambda e: (e[0], e[1]))
                        if e[0] <= lt and e[2][0] == (0xB0 | ch) and e[2][1] == cc]
                if last:
                    evs.append((lt, 1, last[-1][2]))
        tracks.append(track_bytes(evs))
        ch += 1
        if ch == 16:
            raise ValueError('more than 16 layers')
    header = b'MThd' + struct.pack('>IHHH', 6, 1, len(tracks), 24)
    with open(dst, 'wb') as f:
        f.write(header + b''.join(tracks))
    return scale


if __name__ == '__main__':
    print(__doc__)
