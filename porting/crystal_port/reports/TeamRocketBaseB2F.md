# TeamRocketBaseB2F: items left to port by hand

## Sprites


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
