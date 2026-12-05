# BurnedTower1F: items left to port by hand

## Music

- MUSIC_BURNED_TOWER has no GBA arrangement yet; using MUS_UNION_CAVE

## Map header

- LANDMARK_BURNED_TOWER has no region map section; using MAPSEC_NONE

## Scripts

- object 1: BurnedTower1FRock needs porting by hand

## Trainers

- object 3 ObjectEvent: battle not wired yet (needs the trainer data converter); talks only

## Sprites

- object 4 (BurnedTower1FMortyScript): SPRITE_MORTY has no GBA sprite; stand-in OBJ_EVENT_GFX_MAN_1

## Scenes

- coord event 0 at (11,9) runs BurnedTowerRivalBattleScript in SCENE_BURNEDTOWER1F_RIVAL_BATTLE: needs a scene variable (VAR_BURNED_TOWER_1F_SCENE) and the script ported
