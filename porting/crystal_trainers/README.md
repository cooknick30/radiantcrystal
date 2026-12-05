# Crystal trainer port

Every trainer in [pret/pokecrystal](https://github.com/pret/pokecrystal) (541 parties in 67 classes) is in the engine's trainer tables, generated from pokecrystal's `data/trainers/` and checked against it in the built ROM.

```sh
python3 porting/crystal_trainers/convert_trainers.py --crystal ../pokecrystal   # trainer data
python3 porting/crystal_trainers/import_pics.py --crystal ../pokecrystal        # portraits, class names
make
python3 porting/crystal_trainers/verify_rom.py --crystal ../pokecrystal         # 541 trainers checked, 0 mismatches
```

Both tools are re-runnable: a second run changes nothing.

## What is ported

| Crystal data | Where it lives now |
|---|---|
| Parties: levels, species, held items, movesets (`parties.asm`) | `src/data/crystal_trainer_parties.h`; parties without moves use level-up moves, as Crystal does |
| Trainer names, classes, portraits | `src/data/trainers.h` |
| Class DVs (`dvs.asm`) | `gCrystalTrainerClassInfo`, applied to every Crystal trainer's Pokémon in `CreateNPCTrainerParty` |
| Base prize money (`attributes.asm`) | `gCrystalTrainerClassInfo`, with the Crystal reward formula the engine already used for the ported chapters |
| Class items the AI may use (`attributes.asm`) | `.items` of each trainer and `gCrystalTrainerClassInfo` |
| AI and switch/item flags (`attributes.asm`) | stored as `CRYSTAL_AI_*` in `gCrystalTrainerClassInfo`; mapped to engine AI (below) |
| Encounter music (`encounter_music.asm`) | `.encounterMusic_gender` |
| Battle and victory music (`start_battle.asm`, `leaders.asm`) | `GetBattleBGM` and victory BGM: champion theme for Lance, Red and the Indigo rival, Kanto/Johto leader themes, Rocket theme for grunts only (Crystal's own bug), Kanto trainer theme in Kanto |
| Gym-battle friendship bonus (`leaders.asm`) | `IS_LEAGUE_BATTLE` also counts Red |
| Gym leaders, Elite Four, Lance, Red, Blue, Kanto leaders, rivals, Rockets, phone rematch parties | all included |

`include/crystal_trainers.h` is the lookup: `GetCrystalTrainerClass(id)` and `GetCrystalTrainerClassInfo(id)`.

## Trainer IDs

`trainer_ids.json` maps each Crystal `CLASS,ID` (as written in map scripts: `trainer PSYCHIC_T, GREG, ...`) to its `TRAINER_` constant, for the map converter.

- The 113 trainers already ported (through Whitney, including the phone rematches) keep their IDs, so saved defeat flags still line up.
- The other 428 take over leftover Emerald trainer slots below `MAX_TRAINERS_COUNT`, so each one has its own saved defeat flag and the save layout is unchanged. Slots still used by Johto maps, engine code or shared scripts are never taken.
- Names are `TRAINER_<CLASS>_<ID>` (`TRAINER_PSYCHIC_GREG`, `TRAINER_GRUNT_M_14`), or the trainer's name for one-trainer classes (`TRAINER_MORTY`, `TRAINER_KOGA`, `TRAINER_RED`). The Emerald names of taken-over slots stay defined as aliases at the bottom of `opponents.h`, because Emerald's own maps and tables still mention them.
- Existing rival constants were named after the player's starter; new ones follow Crystal (`TRAINER_RIVAL1_3_CHIKORITA` is the rival who has Chikorita). Use the JSON rather than guessing.

## Portraits

32 classes had no GBA portrait (Morty, Pryce, Jasmine, Chuck, Clair, the Elite Four, Lance, the Kanto leaders, Blue, Rival 2, Oak, Cal, Scientist, Teacher, Skier, Biker, Burglar, Executives, Medium, Boarder, Kimono Girl, Mysticalman). `import_pics.py` converts Crystal's own 56×56 pics into 64×64 GBA pics with their Crystal colours. They are stand-ins until GBA-style art exists: replace `graphics/trainers/front_pics/<name>_front_pic.png` and `graphics/trainers/palettes/<name>.pal` and nothing else needs to change.

Class names now match Crystal: ROCKET (was TEAM ROCKET), SCHOOLBOY, FISHER, BLACKBELT, plus new SCIENTIST, SKIER, TEACHER, BIKER, BURGLAR, MEDIUM, BOARDER, KIMONO GIRL, MYSTICALMAN and {PKMN} PROF.

## Not 1:1 yet

- **AI.** Crystal's AI layers are not ported. Trainers use the engine's AI scripts: AI_BASIC → check bad moves, AI_AGGRESSIVE → try to faint, AI_SMART → check viability. Crystal's flags are kept in `gCrystalTrainerClassInfo` for a real port. Whitney keeps her exact Crystal AI.
- **Phone rematches.** Rematch parties exist for every phone trainer, but only the seven contacts already wired (Joey, Wade, Ralph, Liz, Anthony, Todd, Gina) can call for rematches.
- **Battle Tower** trainers (`data/battle_tower/`) are not included.
- **Wild battle music** (Kanto wild theme, Johto night theme) was not touched.
- Map scripts still have to start these battles; the map converter does that from `trainer_ids.json`.
