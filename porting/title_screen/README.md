# Radiant Crystal title screen

Original artwork for the title screen: a full-body Suicune on a dark night
background. The Pokémon wordmark is cut from the game's own logo sheet
(`graphics/title_screen/pokemon_logo.png`) and "RADIANT CRYSTAL" sits under it as the
version subtitle; everything else is drawn by code in this folder.

    python3 porting/title_screen/build_title.py

writes `graphics/title_screen/radiant/assets.h` (tiles, maps, palettes) plus
preview PNGs, which `src/title_screen.c` includes.

- `art_backdrop.py`: near-black night with a cold glow and an aurora mist (BG3, 4 palettes).
- `art_fullbody.py`: full-body Suicune from a skeleton rig in a proud standing pose (BG2),
  shaded with the ramps in `art_portrait.py` (the earlier close-up, kept for its shading).
- `art_logo.py`: the RADIANT CRYSTAL subtitle, from Inter Black letter outlines with crystal
  shading. The logo layer (BG0) has a brighter copy on BG1 that only shows inside the moving
  light sweep.
- `art_small.py`: PRESS START, twinkle sparkles and rising ice motes (OBJ).
- `gbaimg.py`: palette quantising, ordered dithering, tile/map packing.

On screen (laid out like FireRed/LeafGreen): the logo sits top-left with a slanted light
sweep every four seconds (window 0 edges set per scanline by HBlank DMA), Suicune fills the
right side with a shimmering mane, and ice motes rise out of the mist. The music is still
Crystal's title theme (`MUS_TITLE`), and pressing Start plays Suicune's cry.
