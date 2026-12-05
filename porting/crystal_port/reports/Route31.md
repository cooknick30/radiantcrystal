# Route31: items left to port by hand

## Field moves

- CUT_TREE square at (13,5) is solid until Cut is wired up
- CUT_TREE square at (25,10) is solid until Cut is wired up

## Scripts

- Route31CheckMomCallCallback.DoMomCall: `specialphonecall SPECIALCALL_WORRIED` has no equivalent yet; skipped
- Route31MailRecipientScript.TryGiveKenya: `checkpokemail ReceivedSpearowMailText` has no equivalent yet; skipped
- TrainerBugCatcherWade1.Script: `loadvar VAR_CALLERID, PHONE_BUG_CATCHER_WADE` has no equivalent yet; skipped
- TrainerBugCatcherWade1.Script: `checkcellnum PHONE_BUG_CATCHER_WADE` has no equivalent yet; skipped
- TrainerBugCatcherWade1.WadeRematch: `readmem wWadeFightCount` has no equivalent yet; skipped
- TrainerBugCatcherWade1.Continue: `askforphonenumber PHONE_BUG_CATCHER_WADE` has no equivalent yet; skipped
- TrainerBugCatcherWade1.LoadFight0: `loadmem wWadeFightCount, 1` has no equivalent yet; skipped
- TrainerBugCatcherWade1.LoadFight3: `loadmem wWadeFightCount, 4` has no equivalent yet; skipped
- TrainerBugCatcherWade1.LoadFight2: `loadmem wWadeFightCount, 3` has no equivalent yet; skipped
- TrainerBugCatcherWade1.LoadFight1: `loadmem wWadeFightCount, 2` has no equivalent yet; skipped

## Sprites

- object 4 (Route31CooltrainerMScript): SPRITE_COOLTRAINER_M has no GBA sprite; stand-in OBJ_EVENT_GFX_MAN_3
- object 5 (Route31FruitTree): SPRITE_FRUIT_TREE has no GBA sprite; stand-in OBJ_EVENT_GFX_MAN_1

## Fruit trees

- object 5: fruittree FRUITTREE_ROUTE_31 needs a fruit tree entry
