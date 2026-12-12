# Headless play-test harness

Drives the built ROM in mGBA (libmgba) with no window, so trainer battles, wild
encounters and item use can be checked against pret/pokecrystal in a real
running game instead of only in the data tables.

## Setup

```sh
sudo apt-get install libmgba-dev python3-pil      # plus the normal build tools (agbcc, poryscript 2.14)
make                                               # builds CrystalDust_legacy.gba/.elf
gcc -O2 -o porting/playtest/h porting/playtest/h.c -lmgba
python3 porting/playtest/boot.py                   # new game -> out/ow.ss (standing in the player's room)
```

`POKECRYSTAL` points at a pret/pokecrystal checkout (default `../pokecrystal`).
Output goes to `porting/playtest/out/` (or `PLAYTEST_OUT`).

## Pieces

- `hr.c` + `smoke.py`: the same protocol on VBA-M's libretro core (Delta's
  emulator). `porting/release/vbam_smoke.sh` builds the pinned core and runs
  `smoke.py` (boot, title, new game, save, reload); CI runs it on every build.
  Any script here runs on VBA-M with `EMU_HOST=hr VBAM_CORE=.deps/vbam/vbam_libretro.so`.

- `h.c`: line-based emulator server: run frames with keys, read/write memory,
  screenshots, save states, and a controllable RTC (`time <unix>`).
- `emu.py`: Python client. Symbols come from the `.elf`; `run_script(e, body)`
  assembles any event-script text with the game's own macros and runs it from
  EWRAM, so a test can `givemon`, `additem`, `warp`, `setflag` or start a
  `trainerbattle` without walking there.
- `battle.py`: plays a battle to the end (best-power move each turn) and logs
  every battle message and the enemy party as loaded in RAM.
- `batch_trainers.py SPECIES_X [count]`: fights every Crystal trainer
  (`LVADD` = player level over the trainer's top level, default 5);
  `check_tr.py out/trainers_SPECIES_X.json` compares species, levels, held
  items, moves, class DVs and prize money (Crystal pays base x level x 4)
  with pokecrystal.
- `batch_enc.py N [workers] [MAP,MAP]`: for every Crystal grass/cave map that
  is converted, walks back and forth on a grass (or cave floor) tile at
  morning, day and night and compares the species/level spread with
  pokecrystal's grass tables.
- `kanto.py`: story helpers. `base(e)` makes a post-League save (Lv.100 party,
  Johto badges, E4 flags, S.S. Ticket, HMs, fast text, SET battle style);
  `warp`, `goto(x, y)` (BFS over the collision map, warp pads included),
  `talk_to(localId)` / `talk()` (press A through a script, answer yes/no, play
  battles), `flag`/`var`/`has_item`/`beaten` with engine constant names,
  `radio(e, 20.0)` (tune the Pokégear radio), `last_heal`.
- `kanto_story.py [step ...]`: plays Crystal's Kanto post-game from the S.S. Aqua
  to Lt. Surge, the Power Plant, Misty, the EXPN Card, Snorlax, the Copycat's
  Pass, the Magnet Train and the Saffron/Celadon/Fuchsia/Pewter gyms, checking
  each step; every step saves `out/story_<step>.ss` for the next.
- `mapinfo.py Map...`: a converted map's warps, objects, coord events and signs.
- `endgame.py [scene ...]`: plays the end of Crystal's Kanto post-game with a
  Lv.100 party: Blue's teleport on Cinnabar, Blaine, Blue in Viridian Gym,
  Oak's Mt. Silver permission at 7 and 8 Kanto badges, the Victory Road Gate,
  the walk from Route 26 through Route 28 and Silver Cave to Red, Red's battle,
  the credits, the return to Mt. Silver and a save + Continue. Its `walk_to`
  finds paths on the live map (ledges, elevation, one-way edges) and plays
  through any scene or battle on the way.
- `bg_shots.py [case ...]`: starts a battle in each area-matched map (routes,
  caves, Ilex Forest, towers, Ruins of Alph, Tin Tower roof, Rocket base, Radio
  Tower, Ice Path, gyms, each Elite Four room, Lance, Red) and saves the battle
  screen to `out/bg_<case>.png`.
- `nav.py in.ss out.ss KEYS...`: step through menus by hand (`A`, `DOWN`,
  `w60` waits 60 frames, `shot` saves a screenshot, `script:file` runs a script).

Notes: set the RTC (`e.time`) before loading a state, or the game sees the day
change and clears daily flags (swarms, rematches). The Crystal phone storage
initialises lazily, so a test that writes phone vars directly must also set
`VAR_CRYSTAL_PHONE_FORMAT`.

## In-game visual checks (regress/)

These look at what the running game draws, which offline map renders cannot
show. Each writes pictures under `out/regress/<emu>/` for review; all take an
optional `MAP_X,MAP_Y` list and run on VBA-M with `EMU_HOST=hr`.

- `live_seams.py [--night]`: for every map connection, the same view from both
  sides of the edge; tiles that change colour by side are outlined (neighbour
  strip drawn with the current map's palettes).
- `seam_flicker.py`: walks across one edge tile of every connection and
  checks that the next map's tiles, colours and redrawn squares reach video
  memory in the same frame (apart, the view flickers for a few frames).
- `walk_shots.py [--all]`: walks each map to waypoints spread over it, one
  contact sheet per map, and on every tile walked draws the player visible
  and hidden to list tiles that cover the standing player (tree tips, walls).
- `night_check.py`: day vs night at the same spots; pixels that are not just
  the night tint were repainted by a night palette override.
- `anim_check.py`: pixels that tile animations change, to catch animations
  writing over redrawn tiles.
- `reflect_check.py`: the player's reflection beside every outdoor pond.
- `ui_tour.py`: start menu screens, summary pages, bag, Pokégear, trainer
  card, save, options, Mart, a wild battle and the overworld at night.
- `cut_trees.py [ilex] [all]`: every Cut tree square is cut with A, walked onto and found
  back after leaving the map; in Ilex Forest also the badge and move checks, Cut from the
  party menu and a save + Continue on the tree's square. Exit status 1 on any failure.
- `roamers.py`: Raikou and Entei as Crystal's roaming Pokémon: the Burned
  Tower scene (seen in the Pokédex, set loose on Routes 42 and 37), their
  moves by doors, route joins, Fly and Continue, the meeting rate in the
  grass (25 in 256 each), HP kept between meetings, gone once knocked out or
  caught, the Pokédex AREA page, and saves made after the scene by older
  builds (`saves/roamers_*.sav`). Exit status 1 on any failure.
- `pc_screen.py`: switches on every PC the player can use (all Centers, the
  floor upstairs, the house PCs) and checks the square that lights up is the
  room's own lit PC, that nothing beside it changes, and that it is the off
  PC again after closing. Off / lit / off pictures per map in `pc_screen/`.
- `pokecenter.py`: every Pokémon Center on FireRed's floor plan played
  through: door in, everyone talked to, heal, PC, escalator both ways, mat
  out, the scripted scenes (Bill, Elm's aide, Eusine, the GS Ball
  receptionist), save + Continue. Upstairs: the attendants, the gates, the
  PC, and the walks into and out of the link rooms. The Indigo Plateau's
  Center: both doors, nurse, shop (and the room shown beside its list), PC,
  wall map, the man who teleports you home, the Elite Four's door and the
  rival's ambush from every square it can start on (`pokecenter.py indigo`
  runs that room alone). Exit status 1 on any failure.
