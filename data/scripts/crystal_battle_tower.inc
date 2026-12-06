@ Crystal's Battle Tower: script halves of the specials in src/crystal_battle_tower.c,
@ called by the converted BattleTower* maps (porting/crystal_port/script_translate.py).

@ special CheckForBattleTowerRules: VAR_RESULT FALSE if the party may enter; otherwise
@ Crystal's texts for every broken rule, ending on "please return when ready".
Crystal_EventScript_CheckForBattleTowerRules::
	specialvar VAR_RESULT, Crystal_CheckBattleTowerRules
	compare VAR_RESULT, FALSE
	goto_if_eq Crystal_EventScript_BattleTowerRulesOk
	message CrystalBT_ExcuseMeYoureNotReadyText
	waitmessage
	waitbuttonpress
	compare VAR_0x8004, FALSE
	call_if_ne Crystal_EventScript_BattleTowerRuleThreeMon
	compare VAR_0x8005, FALSE
	call_if_ne Crystal_EventScript_BattleTowerRuleSpecies
	compare VAR_0x8006, FALSE
	call_if_ne Crystal_EventScript_BattleTowerRuleItems
	compare VAR_0x8007, FALSE
	call_if_ne Crystal_EventScript_BattleTowerRuleEgg
	message CrystalBT_BattleTowerReturnWhenReadyText
	waitmessage
	setvar VAR_RESULT, TRUE
Crystal_EventScript_BattleTowerRulesOk::
	return

Crystal_EventScript_BattleTowerRuleThreeMon::
	message CrystalBT_OnlyThreeMonMayBeEnteredText
	waitmessage
	waitbuttonpress
	return

Crystal_EventScript_BattleTowerRuleSpecies::
	message CrystalBT_TheMonMustAllBeDifferentKindsText
	waitmessage
	waitbuttonpress
	return

Crystal_EventScript_BattleTowerRuleItems::
	message CrystalBT_TheMonMustNotHoldTheSameItemsText
	waitmessage
	waitbuttonpress
	return

Crystal_EventScript_BattleTowerRuleEgg::
	message CrystalBT_YouCantTakeAnEggText
	waitmessage
	waitbuttonpress
	return

@ special BattleTowerRoomMenu (offline): choose the level group. VAR_RESULT 0 when
@ a level was chosen, 10 ($a) when the challenge was cancelled.
Crystal_EventScript_BattleTowerRoomMenu::
	message CrystalBT_WhatLevelDoYouWantToChallengeText
	waitmessage
	special Crystal_BattleTowerLevelMenu
	waitstate
	compare VAR_RESULT, 11
	goto_if_eq Crystal_EventScript_BattleTowerRoomMenuCancel
	specialvar VAR_RESULT, Crystal_CheckBattleTowerLevel
	compare VAR_RESULT, 1
	goto_if_eq Crystal_EventScript_BattleTowerRoomMenuTooHigh
	compare VAR_RESULT, 2
	goto_if_eq Crystal_EventScript_BattleTowerRoomMenuUber
	setvar VAR_RESULT, 0
	return

Crystal_EventScript_BattleTowerRoomMenuTooHigh::
	message CrystalBT_PartyMonTopsThisLevelText
	waitmessage
	waitbuttonpress
	goto Crystal_EventScript_BattleTowerRoomMenu

Crystal_EventScript_BattleTowerRoomMenuUber::
	message CrystalBT_UberRestrictionText
	waitmessage
	waitbuttonpress
	goto Crystal_EventScript_BattleTowerRoomMenu

Crystal_EventScript_BattleTowerRoomMenuCancel::
	message CrystalBT_CancelBattleRoomChallengeText
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, NO
	goto_if_eq Crystal_EventScript_BattleTowerRoomMenu
	setvar VAR_RESULT, 10
	return

@ special Menu_ChallengeExplanationCancel: 1 challenge, 2 explanation, else cancel.
Crystal_EventScript_ChallengeExplanationCancel::
	multichoice 0, 0, MULTI_CHALLENGEINFO, FALSE
	addvar VAR_RESULT, 1
	return

@ special BattleTowerBattle: VAR_RESULT 0 when the player won.
Crystal_EventScript_BattleTowerBattle::
	special Crystal_BattleTowerBattle
	waitstate
	return
