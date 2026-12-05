# BurnedTowerB1F: items left to port by hand

## Music

- MUSIC_BURNED_TOWER has no GBA arrangement yet; using MUS_UNION_CAVE

## Map header

- LANDMARK_BURNED_TOWER has no region map section; using MAPSEC_NONE

## Scripts

- object 1: BurnedTowerB1FBoulder needs porting by hand
- object 2: ObjectEvent needs porting by hand
- object 8: BurnedTowerB1FTMEndure needs porting by hand
- object 9: BurnedTowerB1FEusine needs porting by hand

## Sprites

- object 2 (ObjectEvent): SPRITE_RAIKOU has no GBA sprite; stand-in OBJ_EVENT_GFX_MAN_1
- object 3 (ObjectEvent): SPRITE_ENTEI has no GBA sprite; stand-in OBJ_EVENT_GFX_MAN_1
- object 4 (ObjectEvent): SPRITE_SUICUNE has no GBA sprite; stand-in OBJ_EVENT_GFX_MAN_1
- object 5 (ObjectEvent): SPRITE_RAIKOU has no GBA sprite; stand-in OBJ_EVENT_GFX_MAN_1
- object 6 (ObjectEvent): SPRITE_ENTEI has no GBA sprite; stand-in OBJ_EVENT_GFX_MAN_1
- object 7 (ObjectEvent): SPRITE_SUICUNE has no GBA sprite; stand-in OBJ_EVENT_GFX_MAN_1

## Scenes

- coord event 0 at (10,6) runs ReleaseTheBeasts in SCENE_BURNEDTOWERB1F_RELEASE_THE_BEASTS: needs a scene variable (VAR_BURNED_TOWER_B1F_SCENE) and the script ported
