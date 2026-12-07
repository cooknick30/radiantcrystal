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
Radio Towers and the Pokécom admin office use FireRed's Silph Co. art (art/frlg_silph_co.png;
`office.py` squeezes its two-square desks and counters into Crystal's one-square ones). Only the
admin office corner of the Pokécom layout is drawn; the rest of that layout (Crystal's unused
mobile Pokémon Center) keeps Crystal's tiles. The Magnet Train, its tracks and ticket gates keep
Crystal's drawing repainted in FireRed greys (FireRed has no train), like the S.S. Aqua.
`em_<name>.png` sheets (art.E) add Emerald art. `room_variants` gives a whole room layout that many maps share
its own art; `below_wall` shades floor under the back wall. The remaining
interiors and dungeons still use Crystal's tiles.

## Rooms on FireRed's own floor plans

Where FireRed has the same building, its floor plan is used square for square instead of
Crystal's, with Crystal's people, warps and scripts moved into it (`rebuild.py` does not touch
these layouts):

- `frlg_pokecenter.py`: the 21 Pokémon Centers that share Crystal's room use FireRed's
  `PokemonCenter_1F` on the tileset `frlg_pokemon_center`, which keeps FireRed's metatile
  numbers so the engine's escalator animation works as it is. The heal machine and monitor
  use FireRed's positions and monitor flash (`field_effect.c`). `PLACE` in the script says
  where each of Crystal's squares went. The shared 2F and the Indigo Plateau Center still
  use Crystal's rooms.
