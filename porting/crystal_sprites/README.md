# Crystal character sprites

The map converter used to put stand-in Emerald sprites (often `MAN_1`) on
Crystal characters that had no GBA overworld sprite. Those 397 objects now use
61 new GBA-style graphics:

- **From FireRed/LeafGreen (real GBA art):** Cooltrainer M/F, Beauty, Rocker,
  Biker, Captain, Gym Guide, Fishing Guru, Brock, Misty, Lt. Surge, Erika, Koga,
  Sabrina, Blaine, Blue, Lance, Bruno, Daisy, Red's Mom, Suicune, Entei, Raikou,
  Voltorb, Clefairy, Machop, Lapras, Meowth, Nidoran F/M, Nidorino, Psyduck,
  Poliwrath, Fearow, Spearow, Doduo, Chansey, Snorlax and the Pokédex.
  FRLG's NPC palettes are identical to Emerald's, so no colours change.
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

## Still stand-ins

Six variable sprites set by scripts at runtime: the player's room decorations
(console, two dolls, big doll) and the two Day-Care Pokémon on Route 34. They
need the `OBJ_EVENT_GFX_VAR_*` mechanism wired into those scripts.
