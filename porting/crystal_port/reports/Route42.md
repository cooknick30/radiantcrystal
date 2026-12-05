# Route42: items left to port by hand

## Field moves

- CUT_TREE square at (24,13) is solid until Cut is wired up

## Music

- MUSIC_LAKE_OF_RAGE has no GBA arrangement yet; using MUS_ROUTE30

## Scripts

- TrainerFisherTully.Script: `loadvar VAR_CALLERID, PHONE_FISHER_TULLY` has no equivalent yet; skipped
- TrainerFisherTully.Script: `checkcellnum PHONE_FISHER_TULLY` has no equivalent yet; skipped
- TrainerFisherTully.WantsBattle: `readmem wTullyFightCount` has no equivalent yet; skipped
- TrainerFisherTully.AskForNumber: `askforphonenumber PHONE_FISHER_TULLY` has no equivalent yet; skipped
- TrainerFisherTully.LoadFight0: `loadmem wTullyFightCount, 1` has no equivalent yet; skipped
- TrainerFisherTully.LoadFight2: `loadmem wTullyFightCount, 3` has no equivalent yet; skipped
- TrainerFisherTully.LoadFight1: `loadmem wTullyFightCount, 2` has no equivalent yet; skipped

## Sprites

- object 4 (Route42FruitTree1): SPRITE_FRUIT_TREE has no GBA sprite; stand-in OBJ_EVENT_GFX_MAN_1
- object 5 (Route42FruitTree2): SPRITE_FRUIT_TREE has no GBA sprite; stand-in OBJ_EVENT_GFX_MAN_1
- object 6 (Route42FruitTree3): SPRITE_FRUIT_TREE has no GBA sprite; stand-in OBJ_EVENT_GFX_MAN_1
- object 9 (ObjectEvent): SPRITE_SUICUNE has no GBA sprite; stand-in OBJ_EVENT_GFX_MAN_1

## Fruit trees

- object 4: fruittree FRUITTREE_ROUTE_42_1 needs a fruit tree entry
- object 5: fruittree FRUITTREE_ROUTE_42_2 needs a fruit tree entry
- object 6: fruittree FRUITTREE_ROUTE_42_3 needs a fruit tree entry
