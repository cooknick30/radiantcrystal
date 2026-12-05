# Route26: items left to port by hand

## Music

- MUSIC_ROUTE_26 has no GBA arrangement yet; using MUS_ROUTE30

## Sprites

- object 1 (TrainerCooltrainermJake): SPRITE_COOLTRAINER_M has no GBA sprite; stand-in OBJ_EVENT_GFX_MAN_3
- object 2 (TrainerCooltrainermGaven3): SPRITE_COOLTRAINER_M has no GBA sprite; stand-in OBJ_EVENT_GFX_MAN_3
- object 3 (TrainerCooltrainerfJoyce): SPRITE_COOLTRAINER_F has no GBA sprite; stand-in OBJ_EVENT_GFX_WOMAN_5
- object 4 (TrainerCooltrainerfBeth1): SPRITE_COOLTRAINER_F has no GBA sprite; stand-in OBJ_EVENT_GFX_WOMAN_5
- object 7 (Route26FruitTree): SPRITE_FRUIT_TREE has no GBA sprite; stand-in OBJ_EVENT_GFX_MAN_1

## Scripts

- TrainerCooltrainermGaven3.Script: `loadvar VAR_CALLERID, PHONE_COOLTRAINERM_GAVEN` has no equivalent yet; skipped
- TrainerCooltrainermGaven3.Script: `checkcellnum PHONE_COOLTRAINERM_GAVEN` has no equivalent yet; skipped
- TrainerCooltrainermGaven3.WantsBattle: `readmem wGavenFightCount` has no equivalent yet; skipped
- TrainerCooltrainermGaven3.AskForNumber: `askforphonenumber PHONE_COOLTRAINERM_GAVEN` has no equivalent yet; skipped
- TrainerCooltrainermGaven3.LoadFight0: `loadmem wGavenFightCount, 1` has no equivalent yet; skipped
- TrainerCooltrainermGaven3.LoadFight1: `loadmem wGavenFightCount, 2` has no equivalent yet; skipped
- TrainerCooltrainerfBeth1.Script: `loadvar VAR_CALLERID, PHONE_COOLTRAINERF_BETH` has no equivalent yet; skipped
- TrainerCooltrainerfBeth1.Script: `checkcellnum PHONE_COOLTRAINERF_BETH` has no equivalent yet; skipped
- TrainerCooltrainerfBeth1.WantsBattle: `readmem wBethFightCount` has no equivalent yet; skipped
- TrainerCooltrainerfBeth1.AskForNumber: `askforphonenumber PHONE_COOLTRAINERF_BETH` has no equivalent yet; skipped
- TrainerCooltrainerfBeth1.LoadFight0: `loadmem wBethFightCount, 1` has no equivalent yet; skipped
- TrainerCooltrainerfBeth1.LoadFight1: `loadmem wBethFightCount, 2` has no equivalent yet; skipped

## Fruit trees

- object 7: fruittree FRUITTREE_ROUTE_26 needs a fruit tree entry
