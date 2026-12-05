# BattleTowerHallway: items left to port by hand

## Music

- MUSIC_BATTLE_TOWER_THEME has no GBA arrangement yet; using MUS_VIOLET

## Map header

- LANDMARK_BATTLE_TOWER has no region map section; using MAPSEC_NONE

## Scripts

- BattleTowerHallwayChooseBattleRoomScript: `follow BATTLETOWERHALLWAY_RECEPTIONIST, PLAYER`: the follower stays put (no follow in this engine yet)
- BattleTowerHallwayChooseBattleRoomScript: `callasm .asm_load_battle_room` has no equivalent yet; skipped
- BattleTowerHallwayChooseBattleRoomScript.EnterBattleRoom: `faceobject PLAYER, BATTLETOWERHALLWAY_RECEPTIONIST` has no equivalent yet; skipped
- object 1: script is BattleTowerHallway_MapEvents (map data); left without a script
