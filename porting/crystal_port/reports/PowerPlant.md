# PowerPlant: items left to port by hand

## Sprites

- object 2 (PowerPlantGymGuide1Script): SPRITE_GYM_GUIDE has no GBA sprite; stand-in OBJ_EVENT_GFX_MAN_2
- object 3 (PowerPlantGymGuide2Script): SPRITE_GYM_GUIDE has no GBA sprite; stand-in OBJ_EVENT_GFX_MAN_2
- object 5 (PowerPlantGymGuide4Script): SPRITE_GYM_GUIDE has no GBA sprite; stand-in OBJ_EVENT_GFX_MAN_2
- object 7 (Forest): SPRITE_GYM_GUIDE has no GBA sprite; stand-in OBJ_EVENT_GFX_MAN_2

## Scripts

- PowerPlantManager: `checkitem MACHINE_PART` item MACHINE_PART is not in the engine yet; treated as not there
- PowerPlantManager.ReturnedMachinePart: `verbosegiveitem TM_ZAP_CANNON` item TM_ZAP_CANNON is not in the engine yet; treated as not there
- PowerPlantManager.FoundMachinePart: `takeitem MACHINE_PART` item MACHINE_PART is not in the engine yet; treated as not there
- Forest: `trade NPC_TRADE_FOREST` (unknown command) skipped
