# Radiant Crystal title screen

Original artwork for the title screen: Suicune galloping across a moonlit lake
under an aurora, with a faceted "RADIANT CRYSTAL" logo. Everything is drawn by
code in this folder; no title-screen art is taken from another game.

    python3 porting/title_screen/build_title.py

writes `graphics/title_screen/radiant/assets.h` (tiles, maps, palettes) plus
preview PNGs, which `src/title_screen.c` includes.

- `art_sky.py`: sky gradient, aurora, moon, stars, mountains and lake (BG3, 4 palettes).
- `art_water.py`: 256 px wide ripple strip that scrolls and wraps (BG1).
- `art_logo.py`: the logo, from Inter Black letter outlines with crystal shading (BG0).
- `art_suicune.py`: a skeleton rig drawn into six 128x96 gallop frames (OBJ).
- `art_small.py`: PRESS START, twinkle sparkles and water splashes (OBJ).
- `gbaimg.py`: palette quantising, ordered dithering, tile/map packing.

On screen: Suicune runs in from the left, then keeps galloping while the lake
streams past, with splashes at each footfall and a blended reflection. The logo
glints every few seconds and sparkles twinkle over it. The music is still Crystal's
title theme (`MUS_TITLE`), and pressing Start plays Suicune's cry.
