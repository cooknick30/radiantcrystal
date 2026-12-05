# CeruleanGym: items left to port by hand

## Sound

- SFX_TACKLE has no Emerald sound yet; using SE_SELECT

## Sprites

- object 2 (CeruleanGymMistyScript): SPRITE_MISTY has no GBA sprite; stand-in OBJ_EVENT_GFX_MAN_1
- object 6 (CeruleanGymGuideScript): SPRITE_GYM_GUIDE has no GBA sprite; stand-in OBJ_EVENT_GFX_MAN_2

## Hidden items

- CeruleanGymHiddenMachinePart: needs a hidden-item flag before it can be placed

## Scripts

- CeruleanGymHiddenMachinePart: `hiddenitem MACHINE_PART, EVENT_FOUND_MACHINE_PART_IN_CERULEAN_GYM` has no equivalent yet; skipped
