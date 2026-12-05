# TeamRocketBaseB3F: items left to port by hand

## Text

- LanceGetPasswordText: unresolved constant in "<PLAY_G>, let's go"

## Sprites

- object 1 (LanceGetPasswordScript): SPRITE_LANCE has no GBA sprite; stand-in OBJ_EVENT_GFX_MAN_1
- object 3 (RocketBaseMurkrow): SPRITE_MOLTRES has no GBA sprite; stand-in OBJ_EVENT_GFX_MAN_1

## Sound

- SFX_TACKLE has no Emerald sound yet; using SE_SELECT
- SFX_TACKLE has no Emerald sound yet; using SE_SELECT

## Signs

- bg event 0 (TeamRocketBaseB3FLockedDoor) is conditional (BGEVENT_IFNOTSET); ported as always active
- bg event 1 (TeamRocketBaseB3FLockedDoor) is conditional (BGEVENT_IFNOTSET); ported as always active

## Scripts

- TeamRocketBaseB3FLockedDoor: `conditional_event EVENT_OPENED_DOOR_TO_GIOVANNIS_OFFICE, .Script` (unknown command) skipped
