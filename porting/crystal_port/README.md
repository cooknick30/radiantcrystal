# Crystal map converter

Converts maps from [pret/pokecrystal](https://github.com/pret/pokecrystal) into this engine with Crystal's exact layouts.

```sh
python3 porting/crystal_port/convert_maps.py --crystal ../pokecrystal EcruteakCity Route37
python3 porting/crystal_port/render_layout.py EcruteakCity /tmp/ecruteak.png --crystal ../pokecrystal
make
```

## What it converts

- **Layout:** every Crystal 32x32 block becomes the same 2x2 grid of 16x16 metatiles, so a Crystal map of W x H blocks becomes 2W x 2H metatiles. The border block, warps, signs and NPCs keep their original coordinates.
- **Collision:** walls, grass, water, ledges, doors, ladders, warp carpets, counters, bookshelves, PCs, TVs, ice, waterfalls and headbutt trees map to engine behaviors (table at the top of `convert_maps.py`).
- **Tilesets:** each Crystal tileset becomes a secondary tileset `crystal_<tileset>[_<roof>]_<env>[_g<group>]`. Its metatiles are Crystal's block quadrants, drawn with Crystal's tiles, roof tiles and day palettes, three GBC palettes packed into each GBA palette. Changing the art later means redrawing that tileset. No map needs to change.
- **Map header:** music, region map section, map type, cycling, escape rope, phone service and connections.
- **Scripts:** `script_translate.py` translates every Crystal script reachable from a map's NPCs, signs, coord events, scene scripts and callbacks, command by command, into a raw block in `scripts.pory`: text, flags, scene variables, movement, items, marts, money, music and sound, emotes, `changeblock`, warps, trainer battles (through `porting/crystal_trainers/trainer_ids.json`, with line of sight), time of day, weekday and badge checks. Crystal's std scripts become `data/scripts/crystal_std_scripts.inc`; hand-written helpers are in `data/scripts/crystal_script_support.inc`. Commands with no equivalent yet stay as `@ TODO` lines with the Crystal original and are listed in the report.
- **Flags and variables:** `gen_flags.py` gives every Crystal event flag, engine flag (badges, fly points, ...) and per-map scene variable a slot in SaveBlock1 (`crystalFlags`, `crystalVars`). Run it before the converter when pokecrystal changes.

`render_layout.py` draws the converted layout from the engine's own files and, with `--crystal`, compares it pixel by pixel against a render straight from pokecrystal. All 38 converted maps match exactly.

## What it leaves for a person

Each converted map gets `reports/<Map>.md` listing what is left, for example:

- phone numbers and rematches, link/mobile features, `follow`, and items the engine does not have yet (Clear Bell, Crystal-only TMs)
- warps to maps that are not converted yet (they loop back to the same door for now)
- seams with maps that still use CrystalDust's enlarged layouts
- sprites and music with no GBA version yet (stand-ins are listed)
- time-of-day NPCs, fruit trees, Cut trees and whirlpools

## Converted so far

Ecruteak chapter: EcruteakCity, EcruteakPokecenter1F, Pokecenter2F, EcruteakMart, EcruteakGym, EcruteakLugiaSpeechHouse, EcruteakItemfinderHouse, DanceTheater, EcruteakTinTowerEntrance, WiseTriosRoom, BurnedTower1F, BurnedTowerB1F, Route37, Route38, Route38EcruteakGate, Route39, Route39Barn, Route39Farmhouse, Route42EcruteakGate.

Olivine chapter: OlivineCity, OlivinePokecenter1F, OlivineGym, OlivineTimsHouse, OlivineHouseBeta, OlivinePunishmentSpeechHouse, OlivineGoodRodHouse, OlivineCafe, OlivineMart, OlivineLighthouse1F, OlivineLighthouse2F, OlivineLighthouse3F, OlivineLighthouse4F, OlivineLighthouse5F, OlivineLighthouse6F, OlivinePort, OlivinePortPassage, Route40, Route40BattleTowerGate.

Regenerate them all with:

```sh
python3 porting/crystal_port/convert_maps.py --crystal ../pokecrystal EcruteakCity Route37 Route38 Route38EcruteakGate Route39 Route39Barn Route39Farmhouse Route42EcruteakGate EcruteakPokecenter1F Pokecenter2F EcruteakLugiaSpeechHouse DanceTheater EcruteakMart EcruteakGym EcruteakItemfinderHouse EcruteakTinTowerEntrance WiseTriosRoom BurnedTower1F BurnedTowerB1F OlivineCity OlivinePokecenter1F OlivineGym OlivineTimsHouse OlivineHouseBeta OlivinePunishmentSpeechHouse OlivineGoodRodHouse OlivineCafe OlivineMart OlivineLighthouse1F OlivineLighthouse2F OlivineLighthouse3F OlivineLighthouse4F OlivineLighthouse5F OlivineLighthouse6F OlivinePort OlivinePortPassage Route40 Route40BattleTowerGate
```
