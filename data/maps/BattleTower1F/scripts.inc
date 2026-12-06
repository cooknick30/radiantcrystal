BattleTower1F_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, BattleTower1F_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE
	.byte 0

BattleTower1F_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
	map_script_2 VAR_SCENE_BATTLE_TOWER_1F, SCENE_BATTLETOWER1F_CHECKSTATE, BattleTower1FCheckStateScene
	.2byte 0


BattleTower1FCooltrainerFScript::
	msgbox BattleTower1F_Text_Text_BattleTowerCooltrainerF, MSGBOX_NPC
	return


BattleTower1FBugCatcherScript::
	msgbox BattleTower1F_Text_Text_BattleTowerBugCatcher, MSGBOX_NPC
	return


BattleTower1FGrannyScript::
	msgbox BattleTower1F_Text_Text_BattleTowerGranny, MSGBOX_NPC
	return


BattleTower1FCheckStateScene::
	lockall
	setvar VAR_RESULT, 9
	@ TODO: special BattleTowerAction
	compare VAR_RESULT, FALSE
	goto_if_eq BattleTower1FCheckStateScene_SkipEverything
	setvar VAR_RESULT, 2
	@ TODO: special BattleTowerAction
	compare VAR_RESULT, 0
	goto_if_eq BattleTower1FCheckStateScene_SkipEverything
	compare VAR_RESULT, 2
	goto_if_eq BattleTower1FCheckStateScene_LeftWithoutSaving
	compare VAR_RESULT, 3
	goto_if_eq BattleTower1FCheckStateScene_SkipEverything
	compare VAR_RESULT, 4
	goto_if_eq BattleTower1FCheckStateScene_SkipEverything
	message BattleTower1F_Text_WeveBeenWaitingForYou
	waitmessage
	waitbuttonpress
	closemessage
	goto BattleTower1F_Script_ResumeBattleTowerChallenge

BattleTower1FCheckStateScene_SkipEverything::
	setvar VAR_SCENE_BATTLE_TOWER_1F, SCENE_BATTLETOWER1F_NOOP
	goto BattleTower1FNoopScene

BattleTower1FCheckStateScene_LeftWithoutSaving::
	goto BattleTower1F_BattleTower_LeftWithoutSaving


BattleTower1F_Script_ResumeBattleTowerChallenge::
	closemessage
	setvar VAR_RESULT, 8
	@ TODO: special BattleTowerAction
	goto BattleTower1F_Script_WalkToBattleTowerElevator

BattleTower1FNoopScene::
	releaseall
	end

BattleTower1F_BattleTower_LeftWithoutSaving::
	message BattleTower1F_Text_BattleTower_LeftWithoutSaving
	waitmessage
	waitbuttonpress
	goto BattleTower1F_Script_BattleTowerHopeToServeYouAgain

BattleTower1F_Script_WalkToBattleTowerElevator::
	fadeoutbgm 0
	setvar VAR_SCENE_BATTLE_TOWER_BATTLE_ROOM, SCENE_BATTLETOWERBATTLEROOM_ENTER
	setvar VAR_SCENE_BATTLE_TOWER_ELEVATOR, SCENE_BATTLETOWERELEVATOR_ENTER
	setvar VAR_SCENE_BATTLE_TOWER_HALLWAY, SCENE_BATTLETOWERHALLWAY_ENTER
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, OBJ_EVENT_ID_PLAYER
	special Crystal_StartFollow
	applymovement 1, BattleTower1F_MovementData_BattleTower1FWalkToElevator
	waitmovement 0
	setvar VAR_RESULT, 10
	@ TODO: special BattleTowerAction
	@ TODO: warpsound
	removeobject 1
	special Crystal_StopFollow
	applymovement OBJ_EVENT_ID_PLAYER, BattleTower1F_MovementData_BattleTowerHallwayPlayerEntersBattleRoom
	waitmovement 0
	call Crystal_EventScript_WarpCheck
	releaseall
	end


BattleTower1F_Script_BattleTowerHopeToServeYouAgain::
	message BattleTower1F_Text_WeHopeToServeYouAgain
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

BattleTower1F_MovementData_BattleTower1FWalkToElevator:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

BattleTower1F_MovementData_BattleTowerHallwayPlayerEntersBattleRoom:
	walk_up
	step_end


BattleTower1FReceptionistScript::
	lock
	setvar VAR_RESULT, 2
	@ TODO: special BattleTowerAction
	compare VAR_RESULT, 3
	goto_if_eq BattleTower1F_Script_BeatenAllTrainers2
	message BattleTower1F_Text_BattleTowerWelcomesYou
	waitmessage
	waitbuttonpress
	setvar VAR_RESULT, 0
	@ TODO: special BattleTowerAction
	compare VAR_RESULT, 0
	goto_if_ne BattleTower1F_Script_Menu_ChallengeExplanationCancel
	goto BattleTower1F_Script_BattleTowerIntroductionYesNo

BattleTower1F_Script_BeatenAllTrainers2::
	message BattleTower1F_Text_CongratulationsYouveBeatenAllTheTrainers
	waitmessage
	goto BattleTower1F_Script_GivePlayerHisPrize


BattleTower1F_Script_Menu_ChallengeExplanationCancel::
	message BattleTower1F_Text_WantToGoIntoABattleRoom
	waitmessage
	setvar VAR_RESULT, 1
	@ TODO: special Menu_ChallengeExplanationCancel
	compare VAR_RESULT, 1
	goto_if_eq BattleTower1F_Script_ChooseChallenge
	compare VAR_RESULT, 2
	goto_if_eq BattleTower1F_Script_BattleTowerExplanation
	goto BattleTower1F_Script_BattleTowerHopeToServeYouAgain

BattleTower1F_Script_BattleTowerIntroductionYesNo::
	message BattleTower1F_Text_WouldYouLikeToHearAboutTheBattleTower
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq BattleTower1F_Script_BattleTowerSkipExplanation
	goto BattleTower1F_Script_BattleTowerExplanation


BattleTower1F_Script_GivePlayerHisPrize::
	setvar VAR_RESULT, 28
	@ TODO: special BattleTowerAction
	setvar VAR_RESULT, 27
	@ TODO: special BattleTowerAction
	compare VAR_RESULT, 18
	goto_if_eq BattleTower1F_Script_YourPackIsStuffedFull
	@ TODO: getitemname STRING_BUFFER_4, USE_SCRIPT_VAR
	@ TODO: giveitem ITEM_FROM_MEM, BATTLETOWER_REWARD_QUANTITY
	setvar VAR_RESULT, FALSE
	message BattleTower1F_Text_PlayerGotFive
	waitmessage
	setvar VAR_RESULT, 29
	@ TODO: special BattleTowerAction
	closemessage
	releaseall
	end


BattleTower1F_Script_ChooseChallenge::
	setvar VAR_RESULT, 26
	@ TODO: special BattleTowerAction
	@ TODO: special CheckForBattleTowerRules
	compare VAR_RESULT, 0
	goto_if_ne BattleTower1F_Script_WaitButton
	message BattleTower1F_Text_SaveBeforeEnteringBattleRoom
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq BattleTower1F_Script_Menu_ChallengeExplanationCancel
	setvar VAR_SCENE_BATTLE_TOWER_1F, SCENE_BATTLETOWER1F_CHECKSTATE
	setvar VAR_RESULT, TRUE
	compare VAR_RESULT, FALSE
	goto_if_eq BattleTower1F_Script_Menu_ChallengeExplanationCancel
	setvar VAR_SCENE_BATTLE_TOWER_1F, SCENE_BATTLETOWER1F_NOOP
	setvar VAR_RESULT, 1
	@ TODO: special BattleTowerAction
	@ TODO: special BattleTowerRoomMenu
	compare VAR_RESULT, 10
	goto_if_eq BattleTower1F_Script_Menu_ChallengeExplanationCancel
	compare VAR_RESULT, 0
	goto_if_ne BattleTower1F_Script_MobileError
	setvar VAR_RESULT, 17
	@ TODO: special BattleTowerAction
	message BattleTower1F_Text_RightThisWayToYourBattleRoom
	waitmessage
	waitbuttonpress
	closemessage
	setvar VAR_RESULT, 30
	@ TODO: special BattleTowerAction
	goto BattleTower1F_Script_WalkToBattleTowerElevator

BattleTower1F_Script_BattleTowerExplanation::
	message BattleTower1F_Text_BattleTowerIntroduction_2
	waitmessage
	goto BattleTower1F_Script_BattleTowerSkipExplanation


BattleTower1F_Script_BattleTowerSkipExplanation::
	setvar VAR_RESULT, 1
	@ TODO: special BattleTowerAction
	goto BattleTower1F_Script_Menu_ChallengeExplanationCancel

BattleTower1F_Script_YourPackIsStuffedFull::
	message BattleTower1F_Text_YourPackIsStuffedFull
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


BattleTower1F_Script_WaitButton::
	waitbuttonpress
	closemessage
	releaseall
	end


BattleTower1F_Script_MobileError::
	@ TODO: special BattleTowerMobileError
	closemessage
	releaseall
	end




BattleTower1FYoungsterScript::
	lock
	faceplayer
	message BattleTower1F_Text_BattleTowerYoungster
	waitmessage
	waitbuttonpress
	closemessage
	turnobject 2, DIR_EAST
	releaseall
	end


BattleTower1FRulesSign::
	lockall
	message BattleTower1F_Text_ReadBattleTowerRules
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq BattleTower1FRulesSign_skip
	message BattleTower1F_Text_BattleTowerRules
	waitmessage
	waitbuttonpress
	goto BattleTower1FRulesSign_skip


BattleTower1FRulesSign_skip::
	closemessage
	releaseall
	end
