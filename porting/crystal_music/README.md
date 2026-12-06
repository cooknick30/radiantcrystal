# Crystal music on the GBA engine

`build_songs.py` makes the GBA (m4a) versions of the Crystal songs that had none,
straight from Crystal's own note data in `sound/songs/gbs/`. Run it from the repo root:

    python3 porting/crystal_music/build_songs.py

It writes `sound/songs/midi/<song>.mid` and keeps the `songs.mk` rule for each song
in step. `gbs2mid.py` does the conversion (tempo, notes, drum kits, loops); the
instruments come from `sound/voicegroups/voicegroup191.inc`, and `STYLES` in
`build_songs.py` picks which instrument plays melody, harmony and bass for each song.

Crystal tracks that already had a real GBA arrangement play that one instead
(see the aliases after `PH_NURSE_SOLO` in `include/constants/songs.h`):
Viridian City (`MUS_GSC_PEWTER`), Route 37 (`MUS_GSC_ROUTE38`), Suicune battle
(`MUS_C_VS_LEGEND_BEAST`), Hiker encounter (`MUS_ENCOUNTER_FISHERMAN`), and the Kanto
towns, routes and wild battle (FireRed/LeafGreen songs).

Not converted: the two Gold/Silver openings and the two Mobile Adapter songs, which
international Crystal never plays.
