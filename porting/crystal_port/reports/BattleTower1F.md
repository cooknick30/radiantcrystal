# BattleTower1F: items left to port by hand

## Music

- MUSIC_BATTLE_TOWER_LOBBY has no GBA arrangement yet; using MUS_VIOLET

## Map header

- LANDMARK_BATTLE_TOWER has no region map section; using MAPSEC_NONE

## Scripts

- BattleTower1FCheckStateScene: `special BattleTowerAction` has no equivalent yet; skipped
- BattleTower1FCheckStateScene: `special BattleTowerAction` has no equivalent yet; skipped
- Script_ResumeBattleTowerChallenge: `special BattleTowerAction` has no equivalent yet; skipped
- Script_WalkToBattleTowerElevator: `follow BATTLETOWER1F_RECEPTIONIST, PLAYER`: the follower stays put (no follow in this engine yet)
- Script_WalkToBattleTowerElevator: `special BattleTowerAction` has no equivalent yet; skipped
- Script_WalkToBattleTowerElevator: `warpsound` has no equivalent yet; skipped
- BattleTower1FReceptionistScript: `special BattleTowerAction` has no equivalent yet; skipped
- BattleTower1FReceptionistScript: `special BattleTowerAction` has no equivalent yet; skipped
- Script_Menu_ChallengeExplanationCancel: `special Menu_ChallengeExplanationCancel` has no equivalent yet; skipped
- Script_GivePlayerHisPrize: `special BattleTowerAction` has no equivalent yet; skipped
- Script_GivePlayerHisPrize: `special BattleTowerAction` has no equivalent yet; skipped
- Script_GivePlayerHisPrize: `getitemname STRING_BUFFER_4, USE_SCRIPT_VAR` has no equivalent yet; skipped
- Script_GivePlayerHisPrize: `giveitem ITEM_FROM_MEM, BATTLETOWER_REWARD_QUANTITY` item ITEM_FROM_MEM is not in the engine yet; treated as not there
- Script_GivePlayerHisPrize: `special BattleTowerAction` has no equivalent yet; skipped
- Script_ChooseChallenge: `special BattleTowerAction` has no equivalent yet; skipped
- Script_ChooseChallenge: `special CheckForBattleTowerRules` has no equivalent yet; skipped
- Script_ChooseChallenge: `special BattleTowerAction` has no equivalent yet; skipped
- Script_ChooseChallenge: `special BattleTowerRoomMenu` has no equivalent yet; skipped
- Script_ChooseChallenge: `special BattleTowerAction` has no equivalent yet; skipped
- Script_ChooseChallenge: `special BattleTowerAction` has no equivalent yet; skipped
- Script_BattleTowerSkipExplanation: `special BattleTowerAction` has no equivalent yet; skipped
- Script_MobileError: `special BattleTowerMobileError` has no equivalent yet; skipped

## Sprites

- object 3 (BattleTower1FCooltrainerFScript): SPRITE_COOLTRAINER_F has no GBA sprite; stand-in OBJ_EVENT_GFX_WOMAN_5
