# IlexForest: items left to port by hand

## Field moves

- CUT_TREE square at (8,25) is solid until Cut is wired up

## Sprites

- object 1 (IlexForestFarfetchdScript): SPRITE_BIRD has no GBA sprite; stand-in OBJ_EVENT_GFX_MAN_1
- object 4 (IlexForestHeadbuttGuyScript): SPRITE_ROCKER has no GBA sprite; stand-in OBJ_EVENT_GFX_MAN_5

## Scripts

- IlexForestShrineScript.ForestIsRestless: `checkitem GS_BALL` item GS_BALL is not in the engine yet; treated as not there
- IlexForestShrineScript.CelebiEvent: `takeitem GS_BALL` item GS_BALL is not in the engine yet; treated as not there
- IlexForestShrineScript.CelebiEvent: `special CelebiShrineEvent` has no equivalent yet; skipped
- IlexForestShrineScript.CelebiEvent: `special CheckCaughtCelebi` has no equivalent yet; skipped
