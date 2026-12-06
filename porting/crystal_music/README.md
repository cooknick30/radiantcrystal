# Crystal music on the GBA engine

`build_songs.py` makes the GBA (m4a) versions of the Crystal songs that had none,
straight from Crystal's own note data in `sound/songs/gbs/`. Run it from the repo root:

    python3 porting/crystal_music/build_songs.py

It writes `sound/songs/midi/<song>.mid` and keeps the `songs.mk` rule for each song
in step. `gbs2mid.py` does the conversion (tempo, notes, drum kits, loops); the
instruments come from `sound/voicegroups/voicegroup191.inc`.

Crystal only has three tuned channels, so each song is arranged out to 5-7 GBA
tracks the way the Emerald/FireRed songs are built. `STYLES` in `build_songs.py`
says, for each kind of song, which instrument plays the melody, the harmony and the
bass, and which of these fill-ins it gets:

- **echo**: a soft copy of the melody a fraction of a second behind, panned away;
- **double**: the melody doubled by a second instrument (or a quiet square wave);
- **pad**: the harmony line held legato on slow-attack strings or choir
  (voicegroup191 programs 49 and 53), so the chords sustain;
- **layer**: sustained strings or a second bass under the bass line;
- **timpani** under the long bass notes of the jingles.

The notes are still exactly Crystal's. The game mixes up to 8 direct-sound voices at
once (`m4aSoundInit` in `src/m4a.c`; Emerald used 5) so the extra parts don't cut
each other off.

Crystal tracks that already had a real GBA arrangement play that one instead
(see the aliases after `PH_NURSE_SOLO` in `include/constants/songs.h`):
Viridian City (`MUS_GSC_PEWTER`), Route 37 (`MUS_GSC_ROUTE38`), Suicune battle
(`MUS_C_VS_LEGEND_BEAST`), Hiker encounter (`MUS_ENCOUNTER_FISHERMAN`), and the Kanto
towns, routes and wild battle (FireRed/LeafGreen songs).

Not converted: the two Gold/Silver openings and the two Mobile Adapter songs, which
international Crystal never plays.
