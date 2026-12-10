# GBA art for the converted Crystal tilesets

`porting/crystal_port/convert_maps.py` gives every Crystal block quadrant its
own metatile. This folder decides what those metatiles look like, so maps keep
Crystal's exact layouts while drawing FireRed/Emerald-quality art.

- `specs/<crystal tileset>.py`: `RULES` maps a metatile id (as in
  `crystal_<tileset>_*` secondaries) to art: `G(n)` a General metatile,
  `A(sheet, col, row)` a cell of `art/<sheet>`, `F(sheet, id)` a FireRed
  secondary metatile, `over`/`flat`/`roof`/`recolor`/`piece` to combine them.
  Quadrants without a rule keep Crystal's own tiles.
- `VARIANTS` add extra metatiles chosen from the map around each square:
  FireRed's 32px forests from Crystal's tree blocks, 2x2 grass, and whole
  Marts/Centers (`template_variants`). `variants.txt` in each tileset records
  them so rebuilds can re-point old maps.
- `INHERIT = 'johto'` reuses another tileset's art for quadrants drawn with
  identical Crystal tiles.
- `art/` sheets are cut from pret/pokefirered by `make_johto_art.py`.
- `gba.py` packs the art: 8x8 tiles that exist in General are referenced there
  (keeping animated water/flowers), the rest is packed into the six secondary
  palettes.

After editing a spec or sheet:

```sh
python3 porting/crystal_art/make_johto_art.py ../pokefirered   # only if art/ changes
python3 porting/crystal_art/rebuild.py --crystal ../pokecrystal  # tilesets + map.bin variants
rm -f build/*/data/maps.o && make                             # map.bin edits aren't tracked by make
```

Covered so far: Johto, Johto modern (Goldenrod/Azalea), Kanto outdoors, cave, dark cave,
Pokémon Centers, Marts, houses, tatami houses (art/tatami.png), the player's house,
labs, gates, Johto gyms, the Elite Four and Lance, towers (dojo art), Game
Corners, Magnet Train stations, Radio Towers, Mr. Pokémon's facility tileset, Ilex
Forest, Ice Path, Ruins of Alph, the Lighthouse and Fast Ship, the underground and
Saffron Gym, Cerulean Gym and the ports, Celadon Mansion (roof included), the
Battle Tower (Emerald Battle Frontier art), the Hall of Fame, the Unown word rooms,
National Park, the Battle Tower grounds, the Rocket Base, Power Plant and Trainer House
(FireRed Power Plant walls and tanks, Silph Co. art cut by `make_johto_art.silph_co`),
the cafés (FireRed restaurant tables), Vermilion Gym (FireRed Vermilion Gym), and Kanto's big buildings (FireRed Saffron
art), streets, bridges (Silence Bridge planks), ledges and water edges.
The Celadon Mansion (1F to the roof room) is the exception to Crystal's layouts: it uses FireRed's
own Celadon Condominiums floor plans square for square (`frlg_floors.py`, which `rebuild.py` skips),
with Crystal's people, signs and stair links placed in the matching rooms; its carpet is one plain colour.
Radio Towers and the Pokécom admin office use FireRed's Silph Co. art (art/frlg_silph_co.png;
`office.py` squeezes its two-square desks and counters into Crystal's one-square ones). Only the
admin office corner of the Pokécom layout is drawn; the rest of that layout (Crystal's unused
mobile Pokémon Center) keeps Crystal's tiles. The Magnet Train, its tracks and ticket gates keep
Crystal's drawing repainted in FireRed greys (FireRed has no train), like the S.S. Aqua.
Houses Crystal draws as scenery with a blank front (Ecruteak, Goldenrod, a few in Kanto) get a locked
door where the player can walk up to them (a spec's `LOCKED_DOORS`, `art.locked_doors`): still a wall,
checking it says it is locked (`regress/locked_doors.py`).
`em_<name>.png` sheets (art.E) add Emerald art. `room_variants` gives a whole room layout that many maps share
its own art; `below_wall` shades floor under the back wall. The remaining
interiors and dungeons still use Crystal's tiles.

## Caves

`cave_autotile.py` draws the cave tilesets (`specs/cave.py`, and `dark_cave.py`, which reuses it)
from Crystal's edge squares, not from what a square is drawn with: a plateau's top rim says the
ground is lower to its north, the stud column on its left to the west, the dark side on its right
to the east, the rock face along its front to the south (`DROPS` in the spec; stairs and cave
mouths stand in that face). An edge square shows its side or face where it drops, floor beside it
gets a rim, and rock with no edge of its own stands above the ground next to it. So a plateau on a
plateau has its own cliff and stairs, and a cave whose floor is light ground (Mt. Mortar's
waterfall floor) still has walls. Light ground nobody can walk to is rock. Collision is Crystal's,
untouched.

`tools/cave_audit.py` must print 0: it counts squares that block the player but are drawn exactly
like a square the player can stand on in the same map. `porting/playtest/regress/mount_mortar.py`
checks Mt. Mortar in the running game. Ice Path keeps the older three-height pass in the same
file (a spec that gives no `drops`).

## Rooms on FireRed's own floor plans

Where FireRed has the same building, its floor plan is used square for square instead of
Crystal's, with Crystal's people, warps and scripts moved into it (`rebuild.py` does not touch
these layouts):

- `frlg_pokecenter.py`: every Pokémon Center.
  - The 21 that shared Crystal's room use FireRed's `PokemonCenter_1F`, and the Indigo
    Plateau's uses FireRed's own `IndigoPlateau_PokemonCenter_1F`, both on the tileset
    `frlg_pokemon_center`. It keeps FireRed's metatile numbers, so the engine's escalator
    animation works as it is. The heal machine and monitor use FireRed's positions and
    monitor flash (`field_effect.c`). `PLACE` says where each square of Crystal's standard
    room went, `INDIGO` where each person of the Plateau's stands; the rival's ambush there
    is redrawn by hand in the map's scripts.
  - The floor upstairs they all share uses FireRed's `PokemonCenter_2F` on its own tileset,
    `frlg_pokemon_center_2f` (one tileset for both floors has to merge colours). The
    attendants stand behind FireRed's counter; the walks into and out of the link rooms go
    through the counter's gates, which open and shut with the engine's
    `METATILE_PokemonCenter_*` numbers.
  - Two opt-in arguments of `gba.build` exist for these rooms and leave every other tileset
    as it packs today: `pack_tries` (try other packing orders before merging any colours;
    upstairs fits without a merge, but not in the usual order) and `keep_free` (palette
    slots the art must stay out of: the shop's buy menu shows the room beside its list and
    loads its own colours over palette 11, so a room with a clerk keeps that slot empty).
  - A PC in these rooms is the room's own metatile, not General's `METATILE_Building_PC_Off`;
    `field_specials.c` puts back whatever was there when the PC is switched off.
  - Nothing uses the tileset `crystal_pokecenter_in` any more. `rebuild.py` still builds it;
    it can go together with its spec.

## Johto gyms

The eight Johto gyms keep Crystal's puzzles, so they are not put on another game's floor plan:

- `johto_gym.py` draws Ecruteak, Cianwood, Olivine, Mahogany and both floors of Blackthorn
  from pieces of Emerald's and FireRed's gym tilesets **on Crystal's own floor plan**, square
  for square, with the two-square walls of a GBA room round it. One module per room in
  `johto_gyms/` names the map, the tilesets it takes pieces from (`SOURCES`), where Crystal's
  top-left square went (`OFFSET`, events move by it) and the room itself as rows of squares
  (`room(S)`). `--crystal <pokecrystal>` fails the run if any square is open, solid, ice,
  a hole or a ledge where Crystal's is not; a square that differs on purpose is listed in
  the module's `DIFFERENT` with the reason. `script_tiles` rewrites the `setmetatile` lines
  of a room's scripts (Blackthorn's stepping stones). Each room gets its own tileset,
  `johto_gym_<name>`.

      python3 -I porting/crystal_art/johto_gym.py --emerald <pokeemerald> --firered <pokefirered> \
          --crystal <pokecrystal>

- `crystaldust_gym.py` takes Violet, Azalea and Goldenrod from CrystalDust, whose tilesets
  for them were already here (`violet_gym`, `azalea_gym`, `goldenrod_gym` on the `Building`
  primary). Their plans differ a little from Crystal's (a row or a column more, one mat
  instead of two door squares); people and signs are moved by script name.

      python3 -I porting/crystal_art/crystaldust_gym.py --crystaldust <CrystalDust> --repo . --plain-statues

`rebuild.py` leaves all nine layouts alone. `porting/playtest/regress/johto_gym.py` walks
every square of every room against the floor plan (ice slides, ladders and holes included),
talks to everyone, reads the statues, checks each trainer's line of sight, pushes the
boulders of Cianwood and Blackthorn, crosses Blackthorn's lava on the fallen boulders and
saves and continues in each room, on mGBA and on VBA-M.
