# Release patch (RadiantCrystal.bps)

Radiant Crystal is shared as a `.bps` patch so people can play it without
building anything. The patch applies to a clean, unmodified Pokémon Emerald
ROM, which players have to provide themselves. No ROM is ever committed to this
repository or stored by CI.

## Playing (applying the patch)

1. Get your own Pokémon Emerald (USA, Europe) ROM. Check that it is the clean
   one: SHA-1 `f3ae088181bf583e55daf962a92bb46f4f1d07b7`,
   CRC32 `1F1C08FB`, size 16 MiB. A patcher will refuse any other file.
2. Apply `RadiantCrystal.bps` to it with a BPS patcher, for example
   [Rom Patcher JS](https://www.marcrobledo.com/RomPatcher.js/) in a browser
   or [Flips](https://github.com/Alcaro/Flips) on a computer.
3. Play the patched `.gba` in any GBA emulator (mGBA recommended) or on a
   flash cart. The game uses the same 128 KB flash save as Emerald.

## Updating to a new version (keeping your save)

Your progress is in a save file next to the game, not in the ROM, and every
new version loads saves from earlier ones. Patch your clean Emerald ROM with
the new `RadiantCrystal.bps` (always patch the clean ROM, not an older
Radiant Crystal), then:

- **mGBA and most computer emulators:** the emulator finds the save by the
  ROM's file name (`RadiantCrystal.gba` uses `RadiantCrystal.sav` in the same
  folder). Give the new ROM exactly the old name and put it in the old ROM's
  place. Watch for browsers renaming downloads to `RadiantCrystal (1).gba`:
  that name looks for `RadiantCrystal (1).sav`, finds none, and the title
  screen offers only NEW GAME. Your old save is still there; rename the ROM
  (or a copy of the `.sav`) so the names match. Back up the `.sav` first.
- **Delta (iPhone/iPad):** Delta treats a changed ROM as a different game. In
  the old game's long-press menu choose **Export Save File** and save it to
  Files. Import the new ROM, then in its long-press menu choose
  **Import Save File** and pick that file. Save states don't carry over
  between versions, so save in the game (START > SAVE) before updating.
- **Other phone emulators:** export or copy the `.sav` from the old game and
  import it into the new one the same way.

If a save was made by a newer version than the ROM you're running, the game
says so and leaves the save untouched; update the ROM to continue.

## Building the patch

From a clean checkout, one command fetches every pinned dependency into
`.deps/`, rebuilds the Emerald base ROM from
[pret/pokeemerald](https://github.com/pret/pokeemerald) (it comes out
byte-identical to the retail ROM), builds Radiant Crystal and writes
`RadiantCrystal.bps`:

```sh
porting/release/build_patch.sh
```

It needs `git`, `make`, `gcc`/`g++`, `libpng`, `curl`, `unzip`, `python3` with Pillow
and the ARM toolchain (`binutils-arm-none-eabi gcc-arm-none-eabi python3-pil`
on Debian/Ubuntu). See the top of the script for overrides (`CRYSTAL_DIR`,
`BASE_ROM`, `FLIPS`).

If you already have a working build setup, `make patch` does the last step on
its own:

```sh
make patch BASE_ROM=path/to/emerald.gba FLIPS=path/to/flips
```

It refuses a base ROM with the wrong checksum, and it checks that applying the
new patch gives back exactly the ROM that was built.

## Reproducibility

The exact commits of pokecrystal (the dialogue and credits are read from it at
build time), agbcc, pokeemerald and Flips, and the poryscript version, are
pinned in [`porting/release/pins.env`](../porting/release/pins.env). The
build embeds no date or path, so the same commit always produces the same ROM
and the same patch. Bump a pin on purpose when you want newer upstream text.

## Save compatibility

Saves have to keep working across releases. The rules (never move saved data,
never renumber maps/items/species/moves/flags/vars, bump `SAVE_FORMAT_VERSION`
and add a migration when saved data has to change meaning) are in
[`include/game_build.h`](../include/game_build.h), and
[`porting/save_compat`](../porting/save_compat/README.md) checks them on every
build with real saves from earlier releases.

## CI

[`.github/workflows/patch.yml`](../.github/workflows/patch.yml) runs the same
script on every push to `main` and every pull request, then loads saves from
earlier releases on VBA-M and mGBA. The patch is attached to
each run as an artifact, and the run summary lists the checksums. Making a
public GitHub release is a separate, manual step.
