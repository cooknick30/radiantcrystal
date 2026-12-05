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
- **Scripts:** `jumptext`, `jumptextfaceplayer`, `jumpstd` sign text and `itemball` become Poryscript. Everything else is written as a stub that keeps the original Crystal source as comments, ready to port.

`render_layout.py` draws the converted layout from the engine's own files and, with `--crystal`, compares it pixel by pixel against a render straight from pokecrystal. All 19 Ecruteak-chapter maps match exactly.

## What it leaves for a person

Each converted map gets `reports/<Map>.md` listing what is left, for example:

- trainers, which need the trainer data converter
- event flags, hidden-item flags and scene variables, which need flag allocation
- warps to maps that are not converted yet (they loop back to the same door for now)
- seams with maps that still use CrystalDust's enlarged layouts
- sprites and music with no GBA version yet (stand-ins are listed)
- time-of-day NPCs, fruit trees, Cut trees and whirlpools

## Converted so far

Ecruteak chapter: EcruteakCity, EcruteakPokecenter1F, Pokecenter2F, EcruteakMart, EcruteakGym, EcruteakLugiaSpeechHouse, EcruteakItemfinderHouse, DanceTheater, EcruteakTinTowerEntrance, WiseTriosRoom, BurnedTower1F, BurnedTowerB1F, Route37, Route38, Route38EcruteakGate, Route39, Route39Barn, Route39Farmhouse, Route42EcruteakGate.

Regenerate them all with:

```sh
python3 porting/crystal_port/convert_maps.py --crystal ../pokecrystal EcruteakCity Route37 Route38 Route38EcruteakGate Route39 Route39Barn Route39Farmhouse Route42EcruteakGate EcruteakPokecenter1F Pokecenter2F EcruteakLugiaSpeechHouse DanceTheater EcruteakMart EcruteakGym EcruteakItemfinderHouse EcruteakTinTowerEntrance WiseTriosRoom BurnedTower1F BurnedTowerB1F
```
