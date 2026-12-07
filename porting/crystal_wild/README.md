# Crystal wild encounters

`gen_crystal_wild.py` turns pret/pokecrystal's wild data into C tables the engine
reads directly, so encounters match Crystal exactly.

```
git clone https://github.com/pret/pokecrystal /tmp/pokecrystal
python3 porting/crystal_wild/gen_crystal_wild.py --pokecrystal /tmp/pokecrystal
```

It writes three headers (do not edit them by hand):

| File | Contents |
| --- | --- |
| `include/crystal_map_ids.h` | `CRYSTAL_MAP_<CONST>` for every Crystal map that exists in the engine |
| `include/crystal_wild_data.h` | grass/cave (morning, day, night), swarms, surf, all 13 fishing groups with day/night fish, Bug Catching Contest, Rock Smash maps |
| `include/crystal_treemon_data.h` | headbutt and Rock Smash sets, and which map uses which set |

## Radiant Crystal changes

`radiant_changes.py` lists the slots Radiant Crystal changes on purpose; the
generator applies them after reading pokecrystal and stops if a replaced slot no
longer holds the species it expects. Edit that list and rerun the generator.

| Map | When | Slot (chance) | Pokémon |
| --- | --- | --- | --- |
| Route 36 | night | 5% | Houndour L5 (was Hoothoot) |
| Route 37 | night | 10% | Murkrow L15 (was Stantler L16) |
| Burned Tower 1F | always | 20% / 5% | Houndour L14, Slugma L14 (were Rattata) |
| Burned Tower B1F | always | 20% / 4% | Slugma L15, Houndour L16 (were Koffing) |
| Mt. Mortar 1F (inside) | always / night | 4% / 10% | Larvitar L15 (was Golbat), Misdreavus L14 at night (was Zubat) |
| Mt. Mortar B1F | always / night | 4% / 5% | Larvitar L17 (was Raticate), Misdreavus L16 at night (was Geodude) |
| Dark Cave (Blackthorn side) | always / night | 4% / 5% | Larvitar L21 (was Golbat), Misdreavus L22 at night (was Wobbuffet L25) |

The old twelve-slot tables in `src/data/wild_encounters.json` mirror these too
(only match-call text still reads them for these maps).

## How data attaches to maps

Each row is wrapped in `#ifdef CRYSTAL_MAP_<CONST>`. That macro resolves to
`MAP_<CONST>` (the name the map converter uses, e.g. `MAP_ROUTE_37`), or to the
older CrystalDust id (`MAP_ROUTE29`, `MAP_DARK_CAVE_SOUTH`, ...). A map that is
not converted yet has no macro, so its rows drop out. When the converter adds or
renames a map, rerun nothing: just rebuild.

## Rules ported (src/wild_encounter.c, src/fldeff_headbutt.c)

- Grass: one roll against the map's rate for the current period (morning 4-10,
  day 10-18, night 18-4), Pokémon March / Unown signal double it, Lullaby and a
  Cleanse Tag halve it. Slots 30/30/20/10/5/4/1, fixed levels. CAVE and DUNGEON
  maps roll on any walkable tile, not only grass.
- Surf: Crystal's surf rate, 60/30/10 slots, level +0..+4 (35/30/20/10/5%).
- Fishing: 50% bite, per-rod tables, Corsola/Staryu style day/night slots,
  Qwilfish (Route 32) and Remoraid (Route 44) swarms from the phone.
- Swarms: Dunsparce (Dark Cave) and Yanma (Route 35) replace the whole table,
  rates included. Yanma uses `FLAG_CRYSTAL_PHONE_YANMA_SWARM`; Arnie's call
  should set it with `CrystalPhoneActivateYanmaSwarm()`.
- Headbutt: tree score from trainer ID and tree coordinates, 80/50/10% by score,
  the map's tree set, sleeping species by time of day.
- Rock Smash: only Cianwood, Route 40, Dark Cave (Violet side) and Slowpoke Well,
  40% chance, Krabby 90% / Shuckle 10% at level 15. Other Crystal maps never
  give a battle.
- Bug Catching Contest: 40% in tall-tall grass, 20% elsewhere, weighted
  contest table with random levels between min and max.

## Tests

```
gcc -std=gnu11 -Wall -Wno-missing-braces -iquote include -iquote gflib \
    -o /tmp/test_crystal_wild porting/crystal_wild/test_crystal_wild.c && /tmp/test_crystal_wild
```
