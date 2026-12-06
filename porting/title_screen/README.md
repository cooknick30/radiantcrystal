# Radiant Crystal title screen

Artwork for the title screen: the official Suicune artwork, glowing on a dark night
background. The Pokémon wordmark is cut from the game's own logo sheet
(`graphics/title_screen/pokemon_logo.png`) and "RADIANT CRYSTAL" sits under it as a
version logo; everything else is drawn by code in this folder.

    python3 porting/title_screen/build_title.py

writes `graphics/title_screen/radiant/assets.h` (tiles, maps, palettes) plus
preview PNGs, which `src/title_screen.c` includes.

- `art_backdrop.py`: near-black night with a cold glow and an aurora mist (BG3, 4 palettes).
- `art_suicune.py`: keys the grey paper out of `source/suicune_art.png` (Ken Sugimori's
  Suicune), scales it to 116 px, adds a dark outline and converts it to five 15-colour BG
  palettes (BG2).
- `art_logo.py`: the RADIANT CRYSTAL version logo (`version_logo`): two lines of slanted
  Inter Black letters with ice and amethyst gradients, a bevel, outline, rim and drop shadow.
  The logo layer (BG0) has a brighter copy on BG1 that only shows inside the moving light
  sweep.
- `art_small.py`: PRESS START, twinkle sparkles, rising ice motes and Suicune's halo of light
  rays (OBJ). The halo is one 64x64 affine OBJ shown at double size, turning slowly and
  added onto the sky as a semi-transparent OBJ while Suicune's colours breathe with it.
- `gbaimg.py`: palette quantising, ordered dithering, tile/map packing.

On screen (laid out like FireRed/LeafGreen): the logo sits top-left with a slanted light
sweep every four seconds (window 0 edges set per scanline by HBlank DMA), Suicune fills the
right side, and ice motes rise out of the mist. The music is still
Crystal's title theme (`MUS_TITLE`), and pressing Start plays Suicune's cry.
