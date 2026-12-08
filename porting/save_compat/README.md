# Save compatibility

Players keep one save across every update, so every build is checked against
real saves from earlier releases.

- `fixtures/*.sav` are saves made by earlier releases (the commit is in each
  `.json`, together with what the save held: party, bag, money, map and
  position, every flag and var). Some are made on mGBA, some on VBA-M (Delta's
  core), and some set up states a migration has to handle (`run`: RUN toggle
  on; `wade`: Wade registered in the phone; `at=X,Y`: standing where an
  update redrew a few tiles of Cherrygrove; `center=X,Y`: standing inside
  Cherrygrove's Pokémon Center as it was before its floor plan was replaced;
  `upstairs=X,Y`: on the floor above it, having come up its stairs;
  `map=MAP_X` with `at=X,Y`: standing in any other map).
- `savetool.py check` loads each one into the current build, presses
  CONTINUE and compares the game it gets back with the record. It fails on a
  new game, a garbled map around the player (compared with the same spot drawn
  fresh by a warp), a refused or corrupt save, or any change to the saved data that is
  not a migration listed in `migrated.txt` (whose results it works out from
  the old save on its own and checks too).
- `check_ids.py` fails when a map, item, species or move changes its number
  from an earlier release (`ids.json`), or when two flags or vars share a
  number.

CI runs all three on every pull request (VBA-M and mGBA).

## Rules for changes

See the save format notes in `include/game_build.h`. In short: never move or
resize saved structs (the build fails if their sizes change), put new data in
a filler field or an audited unused flag/var, and when saved data has to mean
something new, bump `SAVE_FORMAT_VERSION` and add a step to `MigrateSaveData`
in `src/game_build.c`, plus its flags/vars to `migrated.txt`.

Redrawing a map is free, replacing its floor plan is not: a position saved in
the old room can be inside a wall of the new one. A change like that needs a
format bump and a migration step that re-enters the room by a warp (see
`MigrateFromFormat1`), a fixture saved inside the old room (`center=X,Y`
shows how; `map=MAP_X at=X,Y` does it for any room) and an entry in
`rebuilt_rooms` in `savetool.py`, which tells the check where such a save has
to continue.

The check does not depend on the date: when a day has passed on the clock
since a fixture was made, the game's own new-day step resets the daily flags
and a few vars on CONTINUE (not inside a Pokémon Center), and the check
leaves those out (`NEW_DAY_FLAGS`, `NEW_DAY_VARS`).

## For each release

Build the release commit and add a fixture from it, so later builds keep
loading its saves:

```sh
git worktree add ../rc-old <release commit> && (cd ../rc-old && porting/release/build_patch.sh)
ROM_DIR=../rc-old python3 porting/save_compat/savetool.py make <commit>-mgba
ROM_DIR=../rc-old EMU_HOST=hr VBAM_CORE=$PWD/.deps/vbam/vbam_libretro.so \
    python3 porting/save_compat/savetool.py make <commit>-vbam
python3 porting/save_compat/check_ids.py --update   # if the release added maps/items/...
```

(`gcc -O2 -o porting/playtest/h porting/playtest/h.c -lmgba` and
`gcc -O2 -o porting/playtest/hr porting/playtest/hr.c -ldl` build the two
emulator hosts; `porting/release/vbam_smoke.sh` builds the VBA-M core.)
