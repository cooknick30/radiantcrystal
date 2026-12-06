# TeamRocketBaseB2F: items left to port by hand

## Sprites


## Scripts

- RocketBaseElectrodeScript: `verbosegiveitem HM_WHIRLPOOL` item HM_WHIRLPOOL is not in the engine yet; treated as not there
- LanceHealsCommon: `special StubbedTrainerRankings_Healings` has no equivalent yet; skipped
- RocketBaseBossFScript: `follow TEAMROCKETBASEB2F_LANCE, PLAYER`: the follower stays put (no follow in this engine yet)
- TeamRocketBaseB2FLockedDoor: `conditional_event EVENT_OPENED_DOOR_TO_ROCKET_HIDEOUT_TRANSMITTER, .Script` (unknown command) skipped

## Text

- RocketBaseLanceMonMasterText: unresolved constant in "<PLAY_G>…"
- LanceHealsText2: unresolved constant in "LANCE: <PLAY_G>,"
- RocketBaseLancePowerOffText: unresolved constant in "Sorry, <PLAY_G>."
- RockerBaseLanceElectrodeFaintText: unresolved constant in "<PLAY_G>, let's"

## Signs

- bg event 0 (TeamRocketBaseB2FLockedDoor) is conditional (BGEVENT_IFNOTSET); ported as always active
- bg event 1 (TeamRocketBaseB2FLockedDoor) is conditional (BGEVENT_IFNOTSET); ported as always active
