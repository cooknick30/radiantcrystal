# Crystal character sprites

The map converter used to put stand-in Emerald sprites (often `MAN_1`) on
Crystal characters that had no GBA overworld sprite. Those 397 objects now use
61 new GBA-style graphics:

- **From FireRed/LeafGreen (real GBA art):** Cooltrainer M/F, Beauty, Rocker,
  Biker, Captain, Gym Guide, Fishing Guru, Brock, Misty, Lt. Surge, Erika, Koga,
  Sabrina, Blaine, Blue, Lance, Bruno, Daisy, Red's Mom, Suicune, Entei, Raikou,
  Voltorb, Clefairy, Machop, Lapras, Meowth, Nidoran F/M, Nidorino, Psyduck,
  Poliwrath, Fearow, Spearow, Doduo, Chansey, Snorlax and the Pokédex.
  The port's four NPC palettes (`palettes/00-03.pal`) are FRLG's npc_blue/pink/
  green/white, so FRLG sprites keep their exact colours. Raikou, Entei and
  Poliwrath were never shown in FRLG and carry an odd palette there (a green
  Raikou), so `import_sprites.py` gives them a better one (`frlg:Raikou@0`).
- **Drawn for the port in GBA style (`art/`):** Morty, Jasmine, Chuck, Pryce,
  Clair, Will, Karen, Janine, Kimono Girl, Teacher, Miltank, red Gyarados,
  Rhydon, Zubat, Dratini, Dragonite, Abra, Bayleef, Diglett, Ampharos, Murkrow
  and the fruit tree. Most are edits of a close FRLG sprite, so proportions and
  walk cycles match.

Crystal reuses generic sprites for many Pokémon (one "Growlithe" sprite for
Meowth, Persian, Nidoran...). `OBJECT_SPRITES` in `convert_maps.py` gives those
objects their real species instead.

## Graphics ID slots

The graphics ID is a `u8` and all 239 slots were used, so each new graphic takes
over a slot only Hoenn content used (Elite Four, Kyogre/Groudon, rival bikes,
unused dolls, the truck...). The old names stay as aliases in
`include/constants/event_objects.h` so the unreachable Hoenn data still builds.

## Files

- `import_sprites.py [pokefirered]`: builds `graphics/object_events/pics/crystal/`,
  `src/data/object_events/crystal_object_events.h`, and patches the constants
  and pointer table. Rerunning it is safe.
- `apply_to_maps.py`: applies the converter's choices to maps converted before
  and removes the resolved lines from the reports. `convert_maps.py` picks the
  same sprites itself for future conversions.

## Emerald sprites and the FRLG palettes

Sprites taken straight from pokeemerald (Lass, Pokéfan F, Link receptionist,
Pikachu, Clefairy doll...) are indexed for Emerald's npc_1-4 palettes, which put
colours at other indices, so in game they showed wrong colours (pink Pikachu,
grey-haired Pokéfan F). `fix_emerald_palettes.py` re-indexes those PNGs onto the
closest FRLG palette, moving whole shade ramps, and retags their graphics info.
It has already been applied; rerunning it changes nothing.

## Room decorations

The player's room decorations use real sprites: Emerald's Pikachu, Clefairy,
Jigglypuff, Squirtle, Big Snorlax and Big Lapras dolls, the FRLG Diglett/Voltorb/
Machop, and 14 dolls drawn for the port in Emerald's doll style (`art/*_doll.png`:
Bulbasaur, Charmander, Poliwag, Staryu, Magikarp, Oddish, Gengar, Shellder,
Grimer, Weedle, Unown, Geodude, Tentacool and the 32x32 Big Onix, which is
Crystal's own sprite recoloured). They take the unused Hoenn doll slots. Oddish
uses palette 19 (the unused moving-box palette, now NPC green with a blue ramp)
in the special-object slot 10, which nothing else in the bedroom uses. Big dolls
use `gObjectEventSpriteOamTables_BigDoll`, which draws them over the 2x2 tiles
above-right of their object like Crystal does; the object sits on (0,2) and
`Crystal_BlockBigDollTiles` makes the other two tiles solid. The
Route 34 Day-Care Pokémon use `OBJ_EVENT_GFX_VAR_E/F`.