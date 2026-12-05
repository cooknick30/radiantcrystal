# BattleTowerBattleRoom: items left to port by hand

## Music

- MUSIC_BATTLE_TOWER_THEME has no GBA arrangement yet; using MUS_VIOLET

## Map header

- LANDMARK_BATTLE_TOWER has no region map section; using MAPSEC_NONE

## Scripts

- Script_BattleRoomLoop: `special LoadOpponentTrainerAndPokemonWithOTSprite` has no equivalent yet; skipped
- Script_BattleRoomLoop: `warpsound` has no equivalent yet; skipped
- Script_BattleRoomLoop: `battletowertext BATTLETOWERTEXT_INTRO` (unknown command) skipped
- Script_BattleRoomLoop: `special BattleTowerBattle` has no equivalent yet; skipped
- Script_BattleRoomLoop: `readmem wNrOfBeatenBattleTowerTrainers` has no equivalent yet; skipped
- Script_BattleRoomLoop: `warpsound` has no equivalent yet; skipped
- Script_BattleRoomLoop: `special LoadMapPalettes` has no equivalent yet; skipped
- Script_FailedBattleTowerChallenge: `special BattleTowerFade` has no equivalent yet; skipped
- Script_FailedBattleTowerChallenge: `special BattleTowerAction` has no equivalent yet; skipped
- Script_BeatenAllTrainers: `special BattleTowerFade` has no equivalent yet; skipped
- Script_DontBattleNextOpponent: `special BattleTowerAction` has no equivalent yet; skipped
- Script_DontBattleNextOpponent: `special BattleTowerAction` has no equivalent yet; skipped
- Script_DontBattleNextOpponent: `special BattleTowerAction` has no equivalent yet; skipped
- Script_DontBattleNextOpponent: `special Reset` has no equivalent yet; skipped
- Script_DontSaveAndEndTheSession: `special BattleTowerAction` has no equivalent yet; skipped
- Script_DontSaveAndEndTheSession: `special BattleTowerAction` has no equivalent yet; skipped
- Script_GivePlayerHisPrize: `special BattleTowerAction` has no equivalent yet; skipped
- Script_GivePlayerHisPrize: `special BattleTowerAction` has no equivalent yet; skipped
- Script_GivePlayerHisPrize: `getitemname STRING_BUFFER_4, USE_SCRIPT_VAR` has no equivalent yet; skipped
- Script_GivePlayerHisPrize: `giveitem ITEM_FROM_MEM, BATTLETOWER_REWARD_QUANTITY` item ITEM_FROM_MEM is not in the engine yet; treated as not there
- Script_GivePlayerHisPrize: `special BattleTowerAction` has no equivalent yet; skipped
