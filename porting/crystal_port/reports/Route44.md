# Route44: items left to port by hand

## Music

- MUSIC_LAKE_OF_RAGE has no GBA arrangement yet; using MUS_ROUTE30

## Connections

- east to BlackthornCity: map not converted yet, connection left out

## Scripts

- TrainerFisherWilton1.Script: `loadvar VAR_CALLERID, PHONE_FISHER_WILTON` has no equivalent yet; skipped
- TrainerFisherWilton1.Script: `checkcellnum PHONE_FISHER_WILTON` has no equivalent yet; skipped
- TrainerFisherWilton1.WantsBattle: `readmem wWiltonFightCount` has no equivalent yet; skipped
- TrainerFisherWilton1.AskForNumber: `askforphonenumber PHONE_FISHER_WILTON` has no equivalent yet; skipped
- TrainerFisherWilton1.LoadFight0: `loadmem wWiltonFightCount, 1` has no equivalent yet; skipped
- TrainerFisherWilton1.LoadFight1: `loadmem wWiltonFightCount, 2` has no equivalent yet; skipped
- TrainerBirdKeeperVance1.Script: `loadvar VAR_CALLERID, PHONE_BIRDKEEPER_VANCE` has no equivalent yet; skipped
- TrainerBirdKeeperVance1.Script: `checkcellnum PHONE_BIRDKEEPER_VANCE` has no equivalent yet; skipped
- TrainerBirdKeeperVance1.WantsBattle: `readmem wVanceFightCount` has no equivalent yet; skipped
- TrainerBirdKeeperVance1.AskForNumber: `askforphonenumber PHONE_BIRDKEEPER_VANCE` has no equivalent yet; skipped
- TrainerBirdKeeperVance1.LoadFight0: `loadmem wVanceFightCount, 1` has no equivalent yet; skipped
- TrainerBirdKeeperVance1.LoadFight1: `loadmem wVanceFightCount, 2` has no equivalent yet; skipped

## Sprites

- object 6 (TrainerCooltrainermAllen): SPRITE_COOLTRAINER_M has no GBA sprite; stand-in OBJ_EVENT_GFX_MAN_3
- object 7 (TrainerCooltrainerfCybil): SPRITE_COOLTRAINER_F has no GBA sprite; stand-in OBJ_EVENT_GFX_WOMAN_5
- object 8 (Route44FruitTree): SPRITE_FRUIT_TREE has no GBA sprite; stand-in OBJ_EVENT_GFX_MAN_1

## Fruit trees

- object 8: fruittree FRUITTREE_ROUTE_44 needs a fruit tree entry
