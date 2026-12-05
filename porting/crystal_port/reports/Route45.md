# Route45: items left to port by hand

## Connections

- north to BlackthornCity: map not converted yet, connection left out

## Scripts

- TrainerHikerParry.Script: `loadvar VAR_CALLERID, PHONE_HIKER_PARRY` has no equivalent yet; skipped
- TrainerHikerParry.Script: `checkcellnum PHONE_HIKER_PARRY` has no equivalent yet; skipped
- TrainerHikerParry.WantsBattle: `readmem wParryFightCount` has no equivalent yet; skipped
- TrainerHikerParry.AskForNumber: `askforphonenumber PHONE_HIKER_PARRY` has no equivalent yet; skipped
- TrainerHikerParry.LoadFight0: `loadmem wParryFightCount, 1` has no equivalent yet; skipped
- TrainerHikerParry.LoadFight1: `loadmem wParryFightCount, 2` has no equivalent yet; skipped
- TrainerBlackbeltKenji.Script: `loadvar VAR_CALLERID, PHONE_BLACKBELT_KENJI` has no equivalent yet; skipped
- TrainerBlackbeltKenji.Script: `checkcellnum PHONE_BLACKBELT_KENJI` has no equivalent yet; skipped
- TrainerBlackbeltKenji.Script: `special SampleKenjiBreakCountdown` has no equivalent yet; skipped
- TrainerBlackbeltKenji.Registered: `readvar VAR_KENJI_BREAK` has no equivalent yet; skipped
- TrainerBlackbeltKenji.Registered: `special SampleKenjiBreakCountdown` has no equivalent yet; skipped
- TrainerBlackbeltKenji.AskForNumber: `askforphonenumber PHONE_BLACKBELT_KENJI` has no equivalent yet; skipped

## Sprites

- object 6 (TrainerCooltrainermRyan): SPRITE_COOLTRAINER_M has no GBA sprite; stand-in OBJ_EVENT_GFX_MAN_3
- object 7 (TrainerCooltrainerfKelly): SPRITE_COOLTRAINER_F has no GBA sprite; stand-in OBJ_EVENT_GFX_WOMAN_5
- object 8 (Route45FruitTree): SPRITE_FRUIT_TREE has no GBA sprite; stand-in OBJ_EVENT_GFX_MAN_1

## Fruit trees

- object 8: fruittree FRUITTREE_ROUTE_45 needs a fruit tree entry
