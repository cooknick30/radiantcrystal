# TeamRocketBaseB2F: items left to port by hand

## Sprites

- object 3 (ObjectEvent): SPRITE_LANCE has no GBA sprite; stand-in OBJ_EVENT_GFX_MAN_1
- object 4 (ObjectEvent): SPRITE_DRAGON has no GBA sprite; stand-in OBJ_EVENT_GFX_MAN_1
- object 5 (RocketElectrode1): SPRITE_VOLTORB has no GBA sprite; stand-in OBJ_EVENT_GFX_MAN_1
- object 6 (RocketElectrode2): SPRITE_VOLTORB has no GBA sprite; stand-in OBJ_EVENT_GFX_MAN_1
- object 7 (RocketElectrode3): SPRITE_VOLTORB has no GBA sprite; stand-in OBJ_EVENT_GFX_MAN_1
- object 8 (ObjectEvent): SPRITE_VOLTORB has no GBA sprite; stand-in OBJ_EVENT_GFX_MAN_1
- object 9 (ObjectEvent): SPRITE_VOLTORB has no GBA sprite; stand-in OBJ_EVENT_GFX_MAN_1
- object 10 (ObjectEvent): SPRITE_VOLTORB has no GBA sprite; stand-in OBJ_EVENT_GFX_MAN_1

## Text

- RocketBaseLanceMonMasterText: unresolved constant <PLAY_G>
- LanceHealsText2: unresolved constant <PLAY_G>
- RocketBaseLancePowerOffText: unresolved constant <PLAY_G>
- RockerBaseLanceElectrodeFaintText: unresolved constant <PLAY_G>

## Scripts

- LanceHealsCommon: `special StubbedTrainerRankings_Healings` has no equivalent yet; skipped
- RocketBaseBossFScript: `follow TEAMROCKETBASEB2F_LANCE, PLAYER`: the follower stays put (no follow in this engine yet)
- TeamRocketBaseB2FLockedDoor: `conditional_event EVENT_OPENED_DOOR_TO_ROCKET_HIDEOUT_TRANSMITTER, .Script` (unknown command) skipped

## Signs

- bg event 0 (TeamRocketBaseB2FLockedDoor) is conditional (BGEVENT_IFNOTSET); ported as always active
- bg event 1 (TeamRocketBaseB2FLockedDoor) is conditional (BGEVENT_IFNOTSET); ported as always active
