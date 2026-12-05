# Route30: items left to port by hand

## Field moves

- CUT_TREE square at (8,6) is solid until Cut is wired up

## Music

- MUSIC_JOHTO_TRAINER_BATTLE (script music) has no GBA arrangement yet; skipped

## Sound

- SFX_TACKLE has no Emerald sound yet; using SE_SELECT
- SFX_TACKLE has no Emerald sound yet; using SE_SELECT

## Scripts

- TrainerYoungsterJoey.Script: `loadvar VAR_CALLERID, PHONE_YOUNGSTER_JOEY` has no equivalent yet; skipped
- TrainerYoungsterJoey.Script: `checkcellnum PHONE_YOUNGSTER_JOEY` has no equivalent yet; skipped
- TrainerYoungsterJoey.Rematch: `readmem wJoeyFightCount` has no equivalent yet; skipped
- TrainerYoungsterJoey.RequestNumber: `askforphonenumber PHONE_YOUNGSTER_JOEY` has no equivalent yet; skipped
- TrainerYoungsterJoey.LoadFight0: `loadmem wJoeyFightCount, 1` has no equivalent yet; skipped
- TrainerYoungsterJoey.LoadFight3: `loadmem wJoeyFightCount, 4` has no equivalent yet; skipped
- TrainerYoungsterJoey.LoadFight2: `loadmem wJoeyFightCount, 3` has no equivalent yet; skipped
- TrainerYoungsterJoey.LoadFight1: `loadmem wJoeyFightCount, 2` has no equivalent yet; skipped

## Sprites

- object 6 (ObjectEvent): SPRITE_MONSTER has no GBA sprite; stand-in OBJ_EVENT_GFX_MAN_1
- object 7 (ObjectEvent): SPRITE_MONSTER has no GBA sprite; stand-in OBJ_EVENT_GFX_MAN_1
- object 8 (Route30FruitTree1): SPRITE_FRUIT_TREE has no GBA sprite; stand-in OBJ_EVENT_GFX_MAN_1
- object 9 (Route30FruitTree2): SPRITE_FRUIT_TREE has no GBA sprite; stand-in OBJ_EVENT_GFX_MAN_1
- object 10 (Route30CooltrainerFScript): SPRITE_COOLTRAINER_F has no GBA sprite; stand-in OBJ_EVENT_GFX_WOMAN_5

## Fruit trees

- object 8: fruittree FRUITTREE_ROUTE_30_1 needs a fruit tree entry
- object 9: fruittree FRUITTREE_ROUTE_30_2 needs a fruit tree entry
